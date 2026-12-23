"""Offline regression tests for the generated-file and accuracy checks."""
import contextlib
import hashlib
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tests"), str(ROOT / "tools/accuracy")]
import check_publishable as cp
import fingerprints as fp
import gen_iae_tithi as iae
import solar_inputs
import tables


class FingerprintTests(unittest.TestCase):
    def sweep_directory(self):
        out = Path(tempfile.mkdtemp(prefix="mdc-sweep-"))
        self.addCleanup(out.rmdir)
        (out / "sources.tsv").write_text("current\n")
        self.addCleanup((out / "sources.tsv").unlink)
        group = out / "houses"
        group.mkdir()
        self.addCleanup(group.rmdir)
        for name in ("sources.tsv", "houses.log", "houses.txt", "partition.log", "partition.txt", "times.txt"):
            self.addCleanup((group / name).unlink, missing_ok=True)
        marker = group / "sources.tsv"
        marker.write_text("previous\n")
        return out, marker

    def test_failed_sweep_cannot_mark_stale_outputs_current(self):
        # The houses group needs no downloads. Omit its executable so the
        # sweep fails after input verification and before publishing results.
        out, marker = self.sweep_directory()
        result = subprocess.run(["bash", ROOT / "tools/accuracy/run.sh", out, out, "houses"],
                                text=True, capture_output=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("sweep houses failed", result.stderr)
        self.assertEqual(marker.read_text(), "")

    def test_failed_build_invalidates_marker_and_prevents_reuse(self):
        out, marker = self.sweep_directory()
        # No reference inputs, so the build must stop at verification.
        build = subprocess.run(["bash", ROOT / "tools/accuracy/build.sh", out, out], capture_output=True)
        self.assertNotEqual(build.returncode, 0)
        self.assertFalse((out / "sources.tsv").read_bytes())
        run = subprocess.run(["bash", ROOT / "tools/accuracy/run.sh", out, out, "houses"],
                             text=True, capture_output=True)
        self.assertNotEqual(run.returncode, 0)
        self.assertIn("incomplete build", run.stderr)
        self.assertEqual(marker.read_text(), "")

    def test_build_change_during_sweep_prevents_publication(self):
        out, marker = self.sweep_directory()
        # Stand in for both sweeps. Replace the build at rendering time,
        # after run.sh has successfully invoked the partition executable.
        binary = out / "bin" / "houses"
        binary.parent.mkdir()
        self.addCleanup(binary.parent.rmdir)
        binary.write_text('#!/bin/sh\n[ "$1" = partition ] && echo partition\n')
        self.addCleanup(binary.unlink)
        binary.chmod(0o700)
        script = """
        python3() {
            if [[ "$3" == */tables.py ]]; then echo replacement > "$OUT/sources.tsv"; fi
        }
        source "$0"
        """
        result = subprocess.run(["bash", "-c", script, ROOT / "tools/accuracy/run.sh", out, out, "houses"],
                                text=True, capture_output=True)
        self.assertEqual((marker.parent / "partition.txt").read_text(), "partition\n")
        self.assertEqual((out / "sources.tsv").read_text(), "replacement\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("build changed", result.stderr)
        self.assertEqual(marker.read_text(), "")

    def test_partial_outputs_must_have_distinct_paths_in_one_group(self):
        name = "fixture"
        declared = {name: (["docs/api.md#one", "docs/api.md#two"], [], "build")}
        entry = {"source": {}, "output": {}, "expect": [("docs/api.md", "Moon")]}
        with patch.object(fp, "ARTIFACTS", declared), patch.object(fp, "load", return_value={name: entry}), \
                patch.object(fp, "tracked", return_value=[]), patch.object(fp, "GENERATORS", []), \
                contextlib.redirect_stdout(io.StringIO()) as log:
            self.assertEqual(fp.check(), 1)
            self.assertIn("duplicate partial output", log.getvalue())
            with self.assertRaisesRegex(SystemExit, "duplicate partial output"):
                fp.record(name, [], None, None)

    def test_a_new_output_needs_a_recorded_digest(self):
        group = "fixture"
        recorded = {group: {"source": {}, "output": {}, "expect": []}}
        for name in ("fixture.h", "page.md#section"):
            with self.subTest(name=name), patch.object(fp, "ARTIFACTS", {group: ([name], [], "build")}), \
                    patch.object(fp, "load", return_value=recorded), patch.object(fp, "tracked", return_value=[]), \
                    patch.object(fp, "GENERATORS", []), contextlib.redirect_stdout(io.StringIO()) as log:
                self.assertEqual(fp.check(), 1)
                self.assertIn(name, log.getvalue())

    def test_eclipse_differences_are_checked_as_complete_rows(self):
        page = tables.Page()
        tables.solar_counts(page, [100, 1, 98, 1, 2], [30, 0, 1])
        for label, n, differences in [
            ("USNO visible instants missed", 30, 0),
            ("Additional visible instants", 30, 1),
            ("Unmatched global eclipses", 100, 1),
            ("Different local overlap", 99, 1),
            ("Different inner contact presence", 98, 2),
        ]:
            self.assertIn(f"| {label} | {n} | {differences} |", page.rows)


class SuiteRunnerTests(unittest.TestCase):
    """The shell functions and scripts that build and run the suite must not turn a failure into a pass."""

    def shell(self, script, *args):
        folder = Path(tempfile.mkdtemp(prefix="mdc-runner-"))
        self.addCleanup(folder.rmdir)
        self.addCleanup(lambda: [f.unlink() for f in folder.iterdir()])
        return subprocess.run(["bash", "-c", "set -euo pipefail; JOBS=3; . tests/sources.sh; " + script, "test",
                               folder, *args], cwd=ROOT, text=True, capture_output=True)

    # A stand-in for the suite: case $2 of the parts behaves as the test asks.
    PROGRAM = """part() { [ "$6" != "$BAD" ] || { eval "$DO"; return; }
        echo "All tests passed (9 assertions in 4 test cases)"; }; mdc_run_suite "$1" part"""

    def test_a_source_that_does_not_compile_fails_the_build(self):
        compiler = "cc() { :; }; printf 'a.cpp\nb.cpp\n' | mdc_compile \"$1\" sh -c "
        self.assertEqual(self.shell(compiler + "'exit 0' && echo built").stdout, "built\n")
        bad = self.shell(compiler + "'case \"$*\" in *b.cpp*) exit 1;; esac' && echo built || exit 1")
        self.assertNotEqual(bad.returncode, 0)
        self.assertNotIn("built", bad.stdout)

    def test_every_part_of_the_suite_must_pass(self):
        good = self.shell("BAD=none; " + self.PROGRAM)
        self.assertEqual(good.returncode, 0, good.stderr)
        self.assertIn("All 12 test cases passed, in 3 parts", good.stdout)
        for what in ("echo 'test cases: 4 | 1 failed'; return 1", "return 0", "echo 'No tests ran'"):
            bad = self.shell(f'BAD=1; DO="{what}"; ' + self.PROGRAM)
            self.assertNotEqual(bad.returncode, 0, what)
            self.assertNotIn("in 3 parts", bad.stdout)

    def test_an_unknown_check_or_variant_is_a_failure(self):
        run = subprocess.run(["bash", ROOT / "tests/run_all.sh", "nonsense"], text=True, capture_output=True)
        self.assertEqual(run.returncode, 1)
        self.assertIn("run_all: FAILED: nonsense", run.stdout)
        run = subprocess.run(["bash", ROOT / "tests/run_variant.sh", "nonsense"], text=True, capture_output=True)
        self.assertEqual(run.returncode, 2)


class PublishableTests(unittest.TestCase):
    """Each planted text is assembled here, so that this file itself passes the check."""

    def found(self, data, name="notes/x.txt", words="", known=lambda _: True):
        data = data if isinstance(data, bytes) else data.encode()
        return cp.file_problems(name, data, cp.private_patterns(words), known)

    def test_other_peoples_documents_are_refused(self):
        page = "<" + "html lang='en'><body>text</body>"
        for name, data in {
            "notes/memo.txt": b"%PDF-1.4 text", "notes/scan.txt": b"\x89PNG\r\n", "notes/photo.txt": b"\xff\xd8\xff\xe0",
            "notes/book.txt": b"PK\x03\x04", "notes/page.txt": page,
            "notes/late.txt": "\r\n<noscript><table>warning</table></noscript>" * 40 + page,
            "notes/page.html": "text only", "notes/scan.JPG": "text only", "src/data.bin": b"ab\0cd",
            "notes/kernel.dat": b"ab\0cd",
        }.items():
            self.assertEqual(len(self.found(data, name)), 1, name)

    def test_copyright_notices_need_an_entry(self):
        for notice in ("Copyright" + " 2021 Someone", "\u00a9" + "2021. Someone", "Copyright" + " (c) 1999 Someone",
                       "All" + " rights reserved."):
            self.assertEqual(len(self.found(notice)), 1, notice)
            self.assertFalse(self.found(notice, "LICENSE") + self.found(notice, "THIRD_PARTY_NOTICES.md"))

    def test_private_text_is_refused(self):
        for text in ("see /Us" + "ers/someone/notes", "in /ho" + "me/someone", "key gh" + "p_" + "a1" * 18,
                     "to" + "ken = '" + "a1" * 10 + "'", "-----BEGIN RSA " + "PRIVATE KEY-----",
                     "from claude" + ".ai/chat/1", "Secret App here"):
            self.assertEqual(len(self.found(text, words="# names\n\nsecret.app\n")), 1, text)

    def test_unknown_commit_ids_are_refused(self):
        self.assertEqual(len(self.found("fixed in `" + "abc1234`", known=lambda _: False)), 1)
        self.assertFalse(self.found("fixed in `" + "abc1234`"))
        self.assertFalse(self.found("offset `946727936`", known=lambda _: False))

    def test_ordinary_files_pass(self):
        self.assertFalse(self.found("// risk-covers-in-reader-priority-order\nint token = 3; // a born chart\n", "src/a.cpp"))
        self.assertFalse(self.found(b"ab\0cd", "notes/sources/kernels/a.dat"))

    def test_a_file_deleted_before_the_push_is_still_found(self):
        commit = "c" * 40
        answers = {"ls-files": b"", "remote": b"origin", "log": b"message", "diff-tree": b"notes/memo.txt\0",
                   "show": b"%PDF-1.4"}

        def git(*args, data=None):
            if args[0] == "rev-parse":
                return b"false" if "--is-shallow-repository" in args else b"/nonexistent"
            return commit.encode() if args[0] == "rev-list" else answers[args[0]]

        with patch.object(cp, "git", git), contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(cp.main(), 1)
        self.assertIn("notes/memo.txt in unpushed commit cccccccc: PDF document", out.getvalue())


class EphemerisTests(unittest.TestCase):
    def test_compact_and_doubled_fortnight_letters(self):
        for prefix in ("K", "S"):
            for label in (prefix+"5", prefix+" 5", prefix+" "+prefix+"5"):
                self.assertEqual(iae.CELL.fullmatch(label+" 30 34.1").groups(),
                                 (prefix, "5", None, "30", "34.1"))
        self.assertIsNone(iae.CELL.fullmatch("S K5 30 34.1"))
        self.assertIsNone(iae.CELL.fullmatch("K S5 30 34.1"))


class SolarInputTests(unittest.TestCase):
    def setUp(self):
        self.key = ("2024-04-08", 32.78, -96.8, 0)
        self.folder = ROOT / "tests/.build/solar-fixture"
        self.path = self.folder / "2024-04-08_site_0.json"
        self.raw = json.dumps({"geometry": {"coordinates": [-96.8, 32.78], "height": "0m"},
                               "properties": {"magnitude": 1.0}}).encode()

    def load(self, entries, files):
        manifest = {p.name: (len(data), hashlib.sha256(data).hexdigest()) for p, data in entries.items()}
        with patch.object(Path, "glob", return_value=files.keys()), \
                patch.object(Path, "read_bytes", lambda path: files[path]):
            return solar_inputs.load(self.folder, manifest)

    def test_unlisted_file_cannot_override_a_site(self):
        extra = self.folder / "2024-04-08_z.json"
        with self.assertRaisesRegex(ValueError, "2024-04-08_z.json"):
            self.load({self.path: self.raw}, {self.path: self.raw, extra: self.raw})

    def test_pinned_files_cannot_repeat_an_observation(self):
        files = {self.path: self.raw, self.folder / "2024-04-08_again.json": self.raw}
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.load(files, files)

    def test_verified_data_and_tampering(self):
        files = {self.path: self.raw}
        self.assertEqual(self.load(files, files)[self.key]["magnitude"], 1.0)
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            self.load(files, {self.path: self.raw.replace(b"1.0", b"0.0")})


if __name__ == "__main__":
    unittest.main()
