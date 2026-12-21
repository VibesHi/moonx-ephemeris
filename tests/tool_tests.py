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
import fingerprints as fp
import solar_inputs
import tables


class FingerprintTests(unittest.TestCase):
    def test_failed_sweep_cannot_mark_stale_outputs_current(self):
        # The houses group needs no downloads. Omit its executable so the
        # sweep fails after input verification and before publishing results.
        out = Path(tempfile.mkdtemp(prefix="mdc-sweep-"))
        self.addCleanup(out.rmdir)
        (out / "sources.tsv").write_text("current\n")
        self.addCleanup((out / "sources.tsv").unlink)
        group = out / "houses"
        group.mkdir()
        self.addCleanup(group.rmdir)
        for name in ("sources.tsv", "houses.log", "houses.txt", "times.txt"):
            self.addCleanup((group / name).unlink, missing_ok=True)
        marker = group / "sources.tsv"
        marker.write_text("previous\n")
        result = subprocess.run(["bash", ROOT / "tools/accuracy/run.sh", out, out, "houses"],
                                text=True, capture_output=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("sweep houses failed", result.stderr)
        self.assertEqual(marker.read_text(), "")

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
