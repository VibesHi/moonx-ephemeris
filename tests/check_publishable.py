"""Fail when the repository holds something that must not be published.

usage: python3 -I tests/check_publishable.py

Reads every file git would publish (tracked, or new and not ignored) and, because a file deleted
later stays in the history, every file version and message of the commits not pushed yet. It looks for:
- documents, images, web pages, archives and other binary files, which are usually someone else's work;
- copyright notices in files that THIRD_PARTY_NOTICES.md does not account for;
- keys and passwords, home directories, and links to private chats;
- identifiers of commits that this repository does not have;
- the private words of this clone, one regular expression per line in .git/info/private-words.
  Git never publishes that file, so it can hold names that must not appear here either.
"""
import fnmatch
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]

# Add an entry only for material the project may publish, with the reason.
BINARY_OK = [
    "*/sources/kernels/*.dat",  # segments of JPL's public DE441 asteroid kernels
]
COPYRIGHT_OK = [
    "LICENSE", "THIRD_PARTY_NOTICES.md",
    "tests/third_party/*",  # vendored with their licences, listed in THIRD_PARTY_NOTICES.md
    "tests/gen_de441_node.sh", "tests/goldens/de441_moon_node.h",  # the SOFA notice described there
    "tests/gen_sofa_goldens.c", "tests/goldens/sofa_astro.h",
]

SIGNATURES = {
    b"%PDF": "PDF document", b"\x89PNG": "image", b"\xff\xd8\xff": "image", b"GIF8": "image",
    b"II*\0": "image", b"MM\0*": "image", b"AT&TFORM": "DjVu document", b"PK\x03\x04": "archive or office document",
    b"\x1f\x8b": "archive", b"{\\rtf": "RTF document",
}
DOCUMENT_NAME = re.compile(r"\.(?:pdf|x?html?|mhtml?|webarchive|docx?|xlsx?|pptx?|odt|rtf|epub|djvu?|zip|gz|7z|tar"
                           r"|png|jpe?g|gif|tiff?|webp|heic|bmp)$", re.I)
WEB_PAGE = re.compile(rb"<(?:!doctype\s+html|html)[\s>]", re.I)  # anywhere: some pages start with other tags
COPYRIGHT = re.compile(r"(?:\u00a9|copyright)\s*(?:\(c\)\s*)?(?:19|20)\d\d|all\s+rights\s+reserved", re.I)
PRIVATE = {
    "home directory": r"/Users/[A-Za-z]|/home/[a-z]|[A-Z]:\\Users\\|/private/(?:tmp|var)/[a-z]",
    "key or password": r"\bAKIA[0-9A-Z]{16}|\bgh[pousr]_\w{30,}|\bgithub_pat_\w{20,}|(?<![\w-])sk-[\w-]{20,}|\bxox[abp]-\w"
                       r"|\bAIza[\w-]{30,}|-----BEGIN [A-Z ]*PRIVATE KEY"
                       r"|(?:api[_-]?key|secret|password|token)[\"']?\s*[:=]\s*[\"'][\w/+-]{16,}[\"']",
    "private chat": r"claude\.ai/(?:chat|share|code|epitaxy)|chatgpt\.com/|\blocal_[0-9a-f]{8}-",
}
COMMIT_ID = re.compile(r"`([0-9a-f]{7,40})`")


def git(*args, data=None):
    return subprocess.run(["git", "-C", str(ROOT), *args], input=data, capture_output=True, check=True).stdout


def private_patterns(words):
    lines = [w.strip() for w in words.splitlines()]
    named = dict(PRIVATE, **{"private word": "|".join(f"(?:{w})" for w in lines if w and not w.startswith("#"))})
    return {what: re.compile(rx, re.I if what == "private word" else 0) for what, rx in named.items() if rx}


def text_problems(text, private, known_commit=lambda _: True):
    found = [f"{what}: {m.group(0)}" for what, rx in private.items() if (m := rx.search(text))]
    lost = {i for i in COMMIT_ID.findall(text) if re.search("[a-f]", i) and not known_commit(i)}
    return found + [f"names commit {i}, which is not in this repository" for i in sorted(lost)]


def file_problems(name, data, private, known_commit=lambda _: True):
    def listed(patterns):
        return any(fnmatch.fnmatchcase(name, p) for p in patterns)

    kind = next((k for magic, k in SIGNATURES.items() if data.startswith(magic)), None)
    if not kind and WEB_PAGE.search(data):
        kind = "saved web page"
    if not kind and DOCUMENT_NAME.search(name):
        kind = "document, image or archive"
    if not kind and b"\0" in data and not listed(BINARY_OK):
        kind = "binary file"
    found = [f"{kind}: cite its source and checksum instead of committing it"] if kind else []
    text = data.decode("utf-8", "replace")
    if not listed(COPYRIGHT_OK) and (m := COPYRIGHT.search(text)):
        found.append(f"copyright notice: {m.group(0)}")
    return found + text_problems(text, private, known_commit)


def main():
    if subprocess.run(["git", "-C", str(ROOT), "rev-parse"], capture_output=True).returncode:
        print("check_publishable: skipped (not a git checkout)")
        return 0
    info = Path(git("rev-parse", "--path-format=absolute", "--git-common-dir").decode().strip()) / "info"
    words = info / "private-words"
    private = private_patterns(words.read_text(encoding="utf-8") if words.exists() else "")
    commits = sorted(git("rev-list", "--all").decode().split())
    shallow = git("rev-parse", "--is-shallow-repository").strip() == b"true"

    def known_commit(prefix):
        return shallow or any(c.startswith(prefix) for c in commits)

    errors = []
    names = git("ls-files", "-z", "--cached", "--others", "--exclude-standard").decode().split("\0")
    for name in sorted(set(filter(None, names))):
        if (ROOT / name).is_file():
            errors += [f"{name}: {p}" for p in file_problems(name, (ROOT / name).read_bytes(), private, known_commit)]

    unpushed = git("rev-list", "HEAD", "--not", "--remotes").decode().split() if git("remote") else []
    for commit in unpushed:
        errors += [f"message of {commit[:8]}: {p}"
                   for p in text_problems(git("log", "-1", "--format=%B", commit).decode("utf-8", "replace"),
                                          private, known_commit)]
        for line in git("diff-tree", "-r", "-m", "--root", "--no-commit-id", "-z", "--diff-filter=d", "--no-renames",
                        "--name-only", commit).decode().split("\0"):
            if line:
                errors += [f"{line} in unpushed commit {commit[:8]}: {p}"
                           for p in file_problems(line, git("show", f"{commit}:{line}"), private, known_commit)]
    if errors:
        print("check_publishable: FAILED. These must not be published:")
        print("\n".join(f"  {e}" for e in dict.fromkeys(errors)))
        return 1
    note = "" if words.exists() else "; no private word list in this clone"
    print(f"check_publishable: OK ({len(names) - 1} files, {len(unpushed)} unpushed commits{note})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
