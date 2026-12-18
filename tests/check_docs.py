#!/usr/bin/env python3
"""Fail when the documentation falls out of step with the code (CONTRIBUTING.md, steps 3-6).

- Every relative link in a public Markdown file points to an existing file, and every #anchor
  to a heading or an <a id> in that file.
- Every public function (MDC_API in src/mdc.h, src/mdc_astro.h, src/mdc_planets.h) is described
  in docs/api.md and docs/sources.md, measured in tests/bench/bench.cpp and docs/performance.md,
  and called by the characterization snapshot and the thread-safety check.
- Every measured figure that another page repeats is still in its home, docs/accuracy.md or
  docs/performance.md. Thousands separators are ignored.
- Every golden in tests/goldens/ is described in tests/README.md, every test file is in its
  table, every page in docs/ is listed in docs/README.md, and the vendored code in
  tests/third_party/ matches the SHA-256 its README pins.
Run from anywhere: python3 tests/check_docs.py
"""
import hashlib
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
errors = []


def text(path):
    return (ROOT / path).read_text(encoding="utf-8")


def public_markdown():
    try:
        listed = subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard", "*.md"],
                                cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
    except (OSError, subprocess.CalledProcessError):
        listed = [str(p.relative_to(ROOT)) for p in ROOT.rglob("*.md")]
    # Skip the working record (the top-level folder whose name starts with "_"), vendored code and
    # build outputs.
    return sorted(p for p in listed
                  if not p.startswith(("_", "tests/third_party/", "tests/.build/", "build/"))
                  and (ROOT / p).is_file())


# --- Links and anchors -------------------------------------------------------------------------
def slug(heading):
    heading = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", heading)  # [text](url) -> text
    heading = heading.replace("`", "").strip().lower()
    heading = re.sub(r"[^\w\- ]", "", heading)
    return heading.replace(" ", "-")


def anchors(path):
    found, seen = set(), {}
    in_code = False
    for line in text(path).splitlines():
        if line.lstrip().startswith("```"):
            in_code = not in_code
            continue
        if in_code:
            continue
        m = re.match(r"#{1,6}\s+(.*?)\s*#*\s*$", line)
        if m:
            base = slug(m.group(1))
            n = seen.get(base, 0)
            seen[base] = n + 1
            found.add(base if n == 0 else f"{base}-{n}")
        found.update(re.findall(r'<a\s+(?:id|name)="([^"]+)"', line))
    return found


LINK = re.compile(r"\[[^\]]*\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
anchor_cache = {}
for md in public_markdown():
    in_code = False
    for number, line in enumerate(text(md).splitlines(), 1):
        if line.lstrip().startswith("```"):
            in_code = not in_code
            continue
        if in_code:
            continue
        for target in LINK.findall(re.sub(r"`[^`]*`", "", line)):
            if re.match(r"[a-z][a-z0-9+.-]*:", target):
                continue  # https:, mailto: and other schemes
            file_part, _, anchor = target.partition("#")
            dest = (ROOT / md).parent / file_part if file_part else ROOT / md
            dest = dest.resolve()
            if not dest.exists():
                errors.append(f"{md}:{number}: link to a missing file: {target}")
                continue
            if anchor and dest.suffix == ".md":
                rel = dest.relative_to(ROOT)
                if rel not in anchor_cache:
                    anchor_cache[rel] = anchors(rel)
                if anchor not in anchor_cache[rel]:
                    errors.append(f"{md}:{number}: no heading for #{anchor} in {rel}")

# --- Public functions --------------------------------------------------------------------------
functions = sorted(set(re.findall(r"MDC_API\s+int\s+(mdc[A-Za-z0-9]+)\s*\(",
                                  "".join(text(h) for h in ("src/mdc.h", "src/mdc_astro.h",
                                                            "src/mdc_planets.h")))))
# mdcVersion only reports the header's version macros: it has no data source, output or cost.
homes = {
    "docs/api.md": set(),
    "docs/sources.md": {"mdcVersion"},
    "tests/bench/bench.cpp": {"mdcVersion"},
    "docs/performance.md": {"mdcVersion"},
    "tests/characterization_common.h": {"mdcVersion"},
    "tests/thread_safety_check.cpp": {"mdcVersion"},
}
for home, exempt in homes.items():
    body = text(home)
    for fn in functions:
        if fn not in exempt and not re.search(rf"\b{fn}\b", body):
            errors.append(f"{home}: does not mention the public function {fn}")

# --- Repeated figures --------------------------------------------------------------------------
# A figure is a number followed by a unit. Defined constants are not measurements; list one here
# only if its home is docs/conventions.md or the cited source.
CONSTANTS = {
    "64.184", "0.184",  # TT - UTC at the epoch, and the epoch's offset
    "1737.4", "695700",  # lunar and solar radii (NASA, IAU 2015 B3)
}
# A symbol unit may touch the number (0.957″); a letter unit follows a space (6.16 s), so that
# "Table 5.2d" is not read as days.
UNIT = r"(?:[″\"′°%]|\s(?:ms|µs|ns|s|km|m|pp|au|mas|min|h|d|MB|KB|B))(?![A-Za-z0-9])"
NUMBER = r"\d[\d  ,]*(?:\.\d+)?"
FIGURE = re.compile(rf"(?<![\w.])({NUMBER})(?:\s*/\s*({NUMBER}))?{UNIT}")


def normalise(n):
    return re.sub(r"[  ,]", "", n).rstrip(".")


def measured(n):
    """Written to measurement precision: three significant digits, or an integer of four or more
    digits. Round definitions such as 180°, 0.01 s or 1.4° are left alone."""
    if "." in n:
        return len(n.replace(".", "").lstrip("0")) >= 3
    return len(n) >= 4


home_numbers = set()
for home in ("docs/accuracy.md", "docs/performance.md"):
    home_numbers.update(normalise(n) for n in re.findall(NUMBER, text(home)))
# Pages that repeat measurements. api.md and conventions.md hold definitions and cite accuracy.md
# instead (CONTRIBUTING.md, "Where each kind of statement goes"); references.md holds citations.
repeating = ["README.md"] + [p for p in public_markdown() if p.startswith("docs/")
                             and p not in ("docs/accuracy.md", "docs/performance.md",
                                           "docs/references.md", "docs/api.md",
                                           "docs/conventions.md")]
for page in repeating:
    for number, line in enumerate(text(page).splitlines(), 1):
        for pair in FIGURE.findall(line):
            for raw in pair:
                n = normalise(raw)
                if n and measured(n) and n not in home_numbers and n not in CONSTANTS:
                    errors.append(f"{page}:{number}: {raw.strip()} is not in docs/accuracy.md or "
                                  "docs/performance.md (update the repeat, or list a defined "
                                  "constant in tests/check_docs.py)")

# --- Goldens and pages -------------------------------------------------------------------------
tests_readme = text("tests/README.md")
for golden in sorted((ROOT / "tests/goldens").glob("*.h")):
    if golden.name not in tests_readme:
        errors.append(f"tests/README.md: does not describe tests/goldens/{golden.name}")
for suite in sorted((ROOT / "tests").glob("*_tests.cpp")):
    if suite.name not in tests_readme:
        errors.append(f"tests/README.md: does not list tests/{suite.name} in its table")
# Vendored code must be the version its README pins (lines "SHA-256  file", "upstream" ones aside).
for readme in sorted((ROOT / "tests/third_party").glob("*/README.md")):
    for sha, name, tag in re.findall(r"\b([0-9a-f]{64})\s+([\w.-]+)[ \t]*(\w*)", readme.read_text()):
        vendored = readme.parent / name
        if tag != "upstream" and (not vendored.is_file() or hashlib.sha256(vendored.read_bytes()).hexdigest() != sha):
            errors.append(f"{vendored.relative_to(ROOT)}: does not match the SHA-256 in {readme.relative_to(ROOT)}")
index = text("docs/README.md")
for page in sorted((ROOT / "docs").glob("*.md")):
    if page.name != "README.md" and f"({page.name}" not in index:
        errors.append(f"docs/README.md: does not list docs/{page.name}")

# --- Scripts -----------------------------------------------------------------------------------
# The docs run shell scripts directly (tools/accuracy/build.sh ...), so a script with a #! line
# must be committed executable. Sourced files such as tests/sources.sh have no #! line.
try:
    staged = subprocess.run(["git", "ls-files", "-s", "*.sh"], cwd=ROOT, capture_output=True,
                            text=True, check=True).stdout.splitlines()
except (OSError, subprocess.CalledProcessError):
    staged = []
for line in staged:
    mode, path = line.split()[0], line.split("\t", 1)[1]
    if path.startswith("_") or mode == "100755":
        continue
    if (ROOT / path).read_bytes().startswith(b"#!"):
        errors.append(f"{path}: has a #! line but is not executable (git update-index --chmod=+x)")

if errors:
    print("check_docs: FAILED")
    for e in errors:
        print("  " + e)
    sys.exit(1)
print(f"check_docs: OK ({len(functions)} public functions, links and repeated figures)")
