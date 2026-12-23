#!/usr/bin/env python3
"""Fail when the documentation falls out of step with the code (CONTRIBUTING.md, steps 3-6).

- Every relative link in a public Markdown file points to an existing file, and every
  #anchor to a heading or an <a id> in that file. Every repository path these files name exists.
- The public headers are the three below, and each MDC_API declaration is an int-returning mdc...
  function, the form the export, size and documentation checks read.
- Every public function (MDC_API in src/mdc.h, src/mdc_astro.h, src/mdc_planets.h) is described
  in docs/api.md and docs/sources.md, measured in tests/bench/bench.cpp and docs/performance.md,
  and called by the characterization snapshot and the thread-safety check. Every mdc... name in
  those pages is a declared function.
- Every measured figure that another page repeats is still in its home, docs/accuracy.md or
  docs/performance.md; an "RMS / worst" pair must be a pair there (a / b, adjacent table columns
  or "a RMS and b worst"). Thousands separators are ignored. Which quantity a pair belongs to is
  not checked: read the repeat against its home.
- CHANGELOG.md has a section for the version in src/mdc.h.
- Every golden in tests/goldens/ is described in tests/README.md, every test file is in its
  table, every page in docs/ (subfolders included) is listed in docs/README.md, and each README
  in tests/third_party/ pins the SHA-256 of every vendored source file, which must match.
- THIRD_PARTY_NOTICES.md names every site that a generator, a fetch script or an input list
  downloads from. Whether it states the site's reuse terms correctly is for the reviewer.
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

# --- Repository paths named in public files ----------------------------------------------------
# A path under src/, tests/, tools/ or docs/ must exist, from the root or from the page's folder.
# Build folders, globs and placeholders (XXXXXX, YEAR, a trailing _) are not paths.
for page in public_markdown():
    for number, line in enumerate(text(page).splitlines(), 1):
        for named in re.findall(r"(?<![\w/.$-])((?:src|tests|tools|docs)/[\w./-]*\w)(?![\w/*-])", line):
            if named.startswith(("tests/.build", "tests/.usno_cache")) or re.search(r"XXXX|YEAR|_$", named):
                continue
            if not (ROOT / named).exists() and not ((ROOT / page).parent / named).exists():
                errors.append(f"{page}:{number}: names {named}, which does not exist")

# --- Download sites ----------------------------------------------------------------------------
notices = text("THIRD_PARTY_NOTICES.md")
for pattern in ("tests/gen_*", "tests/fetch_*", "tools/*/*.py", "tools/*/*.sh", "tools/accuracy/inputs/*.tsv"):
    for path in sorted(ROOT.glob(pattern)):
        for site in sorted(set(re.findall(r"https?://([\w.-]+\.\w+)", path.read_text(encoding="utf-8")))):
            # Without its first label, so that datacenter.iers.org is covered by www.iers.org.
            if site.split(".", 1)[1] not in notices:
                errors.append(f"{path.relative_to(ROOT)}: downloads from {site}, which THIRD_PARTY_NOTICES.md "
                              "does not name with its reuse terms")

# --- Public functions --------------------------------------------------------------------------
PUBLIC_HEADERS = ["src/mdc.h", "src/mdc_astro.h", "src/mdc_planets.h"]
found_headers = sorted(p.relative_to(ROOT).as_posix() for p in (ROOT / "src").glob("mdc*.h"))
if found_headers != sorted(PUBLIC_HEADERS):
    errors.append(f"src/: the public headers are {', '.join(found_headers)}. Add a new module's header to the "
                  "lists in tests/check_docs.py, tests/check_exports.sh, tests/check_wasm_split.sh and "
                  "tests/measure_sizes.sh (CONTRIBUTING.md, new module)")
for header in PUBLIC_HEADERS:
    for number, line in enumerate(text(header).splitlines(), 1):
        if re.search(r"\bMDC_API\b", line) and not line.lstrip().startswith("#") \
                and not re.search(r"MDC_API\s+int\s+mdc[A-Z]\w*\s*\(", line):
            errors.append(f"{header}:{number}: a public function must return int and be named mdc...: the "
                          "export, size and documentation checks read only that form")
functions = sorted(set(re.findall(r"MDC_API\s+int\s+(mdc[A-Za-z0-9]+)\s*\(",
                                  "".join(text(h) for h in PUBLIC_HEADERS))))
for page in public_markdown():
    for number, line in enumerate(text(page).splitlines(), 1):
        for name in re.findall(r"\bmdc[A-Z]\w*", line):
            if name not in functions:
                errors.append(f"{page}:{number}: {name} is not a public function (removed or renamed?)")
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
    # General precession per century: Simon et al. (1994), 3.4(b.2) and (b.3), and IAU 2006 (P03).
    "5029.0966", "5028.8200", "5028.796195",
    "31.36",  # seconds of the Fagan-Bradley ayanamsa at 1950.0, 24 02 31.36 (Primer, p. 13)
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


home_numbers, home_pairs = set(), set()
for home in ("docs/accuracy.md", "docs/performance.md"):
    body = text(home)
    home_numbers.update(normalise(n) for n in re.findall(NUMBER, body))
    # RMS / worst pairs: "a / b", "a RMS and b worst", or adjacent number columns of a table row.
    home_pairs.update((normalise(a), normalise(b)) for a, b in re.findall(rf"({NUMBER})\s*/\s*({NUMBER})", body))
    home_pairs.update((normalise(a), normalise(b))
                      for a, b in re.findall(rf"({NUMBER})\S*\s+RMS and ({NUMBER})\S*\s+worst", body))
    for row in body.splitlines():
        if row.startswith("|"):
            cells = [normalise(c.strip()) for c in row.strip("|").split("|")]
            numbers = [c for c in cells if re.fullmatch(r"\d+(?:\.\d+)?", c)]
            home_pairs.update(zip(numbers, numbers[1:]))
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
            a, b = (normalise(raw) for raw in pair)
            if b and (a, b) not in home_pairs and all(n in home_numbers for n in (a, b)):
                errors.append(f"{page}:{number}: {pair[0].strip()} / {pair[1].strip()} is not a pair in "
                              "docs/accuracy.md or docs/performance.md (the two figures come from different "
                              "measurements)")

# --- Changelog ---------------------------------------------------------------------------------
# The current version has its section in CHANGELOG.md (CONTRIBUTING.md, Versions); check_exports.sh
# checks against the latest tag that the section lists a change once results have moved.
version = ".".join(re.search(rf"#define MDC_VERSION_{part} (\d+)", text("src/mdc.h")).group(1)
                   for part in ("MAJOR", "MINOR", "PATCH"))
if not (ROOT / "CHANGELOG.md").is_file() or not re.search(rf"^## {re.escape(version)}\s*$",
                                                          text("CHANGELOG.md"), re.M):
    errors.append(f"CHANGELOG.md: no section \"## {version}\" for the version in src/mdc.h")

# --- Goldens and pages -------------------------------------------------------------------------
tests_readme = text("tests/README.md")
for golden in sorted((ROOT / "tests/goldens").glob("*.h")):
    if golden.name not in tests_readme:
        errors.append(f"tests/README.md: does not describe tests/goldens/{golden.name}")
for suite in sorted((ROOT / "tests").glob("*_tests.cpp")):
    if suite.name not in tests_readme:
        errors.append(f"tests/README.md: does not list tests/{suite.name} in its table")
# Vendored code must be the version its README pins (lines "SHA-256  file", "upstream" ones aside),
# and the README must pin every vendored source file.
for readme in sorted((ROOT / "tests/third_party").glob("*/README.md")):
    pinned = set()
    for sha, name, tag in re.findall(r"\b([0-9a-f]{64})\s+([\w.-]+)[ \t]*(\w*)", readme.read_text()):
        vendored = readme.parent / name
        pinned.add(name)
        if tag != "upstream" and (not vendored.is_file() or hashlib.sha256(vendored.read_bytes()).hexdigest() != sha):
            errors.append(f"{vendored.relative_to(ROOT)}: does not match the SHA-256 in {readme.relative_to(ROOT)}")
    for vendored in sorted(readme.parent.iterdir()):
        if vendored.suffix in (".c", ".cpp", ".h", ".hpp") and vendored.name not in pinned:
            errors.append(f"{readme.relative_to(ROOT)}: does not pin the SHA-256 of {vendored.name}")
index = text("docs/README.md")
for page in sorted((ROOT / "docs").rglob("*.md")):
    rel = page.relative_to(ROOT / "docs").as_posix()
    if rel != "README.md" and f"({rel}" not in index:
        errors.append(f"docs/README.md: does not list docs/{rel}")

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
