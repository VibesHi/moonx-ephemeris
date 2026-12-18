#!/usr/bin/env python3
"""Fingerprints of the sources behind every generated file.

Each generated file (a golden, a fitted include, a data table, a measured table in docs/) is
computed by a generator, often with the library's own code. tests/fingerprints.tsv records the
digest of every source it was computed from: the generator, the modules it imports and every
library file it compiles, with the headers those include. A generator writes its entry when it
runs; a recipe that compares a fresh output with the checkout writes it only when they match.

`check`, run by tests/run_tests.sh, fails when one of those sources has changed since, or when
a generated file or generator has no entry: rerun what the message names. Comments and blank
lines in C, C++, Python and shell sources do not count, so a comment-only edit needs no rerun.

usage:
  fingerprints.py check
  fingerprints.py record NAME [--same NEW CHECKOUT]... [--built SNAPSHOT]
  fingerprints.py snapshot NAME > FILE      the current digests, for record --built

--same refuses to record unless NEW is byte-identical with CHECKOUT. --built refuses unless
SNAPSHOT (written when the outputs were built) matches the current sources.
"""
import argparse
import functools
import hashlib
import io
import re
import subprocess
import sys
import tokenize
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = ROOT / "tests" / "fingerprints.tsv"
G = "tests/goldens/"
TR = "tests/README.md#"
ACCURACY = ["$MDC_SRCS", "tools/accuracy/src/*.cpp", "tools/accuracy/src/*.h", "tools/accuracy/*.py",
            "tools/accuracy/*.sh", "tools/accuracy/*.csv", "tools/accuracy/inputs/*.tsv"]
RUN = "tools/accuracy/README.md: build.sh, run.sh {0}, then tables.py {0} --compare {1}"

# name: (generated files, sources, how to regenerate). Sources are paths, globs or a source-list
# variable from tests/sources.sh; the C and C++ headers they include and the Python modules they
# import from their own folder are added automatically.
ARTIFACTS = {
    "usno_goldens": ([G + "usno_phases.h", G + "usno_riseset.h"], ["tests/gen_usno_goldens.py"],
                     TR + "usno-almanacs-and-sidereal-time"),
    "usno_sidereal": ([G + "usno_sidereal.h"], ["tests/gen_usno_sidereal.py"],
                      TR + "usno-almanacs-and-sidereal-time"),
    "usno_seasons": ([G + "usno_seasons.h"], ["tests/gen_usno_seasons.py"], TR + "usno-almanacs-and-sidereal-time"),
    "sofa_astro": ([G + "sofa_astro.h"], ["tests/gen_sofa_goldens.sh", "tests/gen_sofa_goldens.c"],
                   TR + "iau-sofa"),
    "de441_earth": ([G + "de441_earth.h"], ["tests/gen_de441_earth.py"], TR + "de441-earth-moon-and-lunar-node"),
    "de441_moon_node": ([G + "de441_moon_node.h"], ["tests/gen_de441_node.sh", "tests/gen_de441_node.c"],
                        TR + "de441-earth-moon-and-lunar-node"),
    "de441_moon": ([G + "de441_moon.h"], ["tests/gen_de441_moon.sh", "tests/gen_de441_moon.cpp", "$MDC_CORE_SRCS"],
                   TR + "de441-earth-moon-and-lunar-node"),
    "horizons_planets": ([G + "horizons_planets.h"], ["tests/gen_horizons_planets.py"],
                         TR + "planet-and-chiron-tables-from-horizons"),
    "horizons_stations": ([G + "horizons_stations.h"], ["tests/gen_horizons_stations.py"],
                          TR + "planet-and-chiron-tables-from-horizons"),
    "horizons_chiron": ([G + "horizons_chiron.h"], ["tests/gen_horizons_chiron.py"],
                        TR + "planet-and-chiron-tables-from-horizons"),
    "horizons_ingress": ([G + "horizons_ingress.h"], ["tests/gen_horizons_ingress.py"],
                         TR + "planet-and-chiron-tables-from-horizons"),
    "iae_ayanamsa": ([G + "iae_ayanamsa.h"], ["tests/gen_iae_ayanamsa.sh", "tests/gen_iae_parse_table.py",
                                       "tests/gen_iae_pdfpages.swift"],
                     TR + "indian-astronomical-ephemeris"),
    "nasa_eclipses": ([G + "nasa_eclipses.h"], ["tests/gen_nasa_eclipses.py"], TR + "nasa-eclipses"),
    "swe_houses": ([G + "swe_houses.h"], ["tests/gen_swe_houses.py"], TR + "swiss-ephemeris-house-calculations"),
    "characterization": ([G + "engine_characterization.h"],
                         ["tests/regen_characterization.sh", "tests/gen_characterization.cpp", "$MDC_SRCS"],
                         TR + "characterization"),
    "planets_data": (["src/planets/planet_data.cpp", G + "de441_planets.h"], ["tools/planets/gen_planets.py"],
                     "tools/planets/README.md#regenerate"),
    "planets_events": ([G + "de441_stations.h", G + "de441_ingress.h"],
                       ["tools/planets/gen_stations.cpp", "tools/planets/gen_ingresses.cpp",
                        "tools/planets/ephemeris_raw.cpp", "$MDC_CORE_SRCS", "src/planets/apparent.cpp",
                        "src/planets/stations.cpp"], "tools/planets/README.md#regenerate"),
    "chiron_data": (["src/planets/chiron_data.cpp"], ["tools/planets/gen_planets.py"],
                    "tools/planets/README.md#chiron"),
    "constellation_data": (["src/astro/constellation_data.cpp"], ["tools/constellations/gen_constellations.py"],
                           "tools/constellations/README.md"),
    "sunmoon_fit": (["src/sun/solar_fit.inc", "src/moon/lunar_fit.inc", "src/math/terms.inc",
                     "src/math/origins.inc", "tools/sunmoon/README.md#accuracy-spot-check"],
                    ["tools/sunmoon/generate.py", "tools/sunmoon/*.cpp", "tools/planets/de441.py",
                     "src/moon/lunar_series.cpp",
                     "src/sun/solar_series.cpp", "src/math/nutation2000b.cpp", "src/math/frames.cpp",
                     "src/math/nutation.cpp", "src/math/utils.cpp", "src/math/deltat.cpp"],
                    "tools/sunmoon/README.md#regenerate-and-compare"),
    "sizes": (["docs/performance.md#linked-size"], ["tests/measure_sizes.sh", "$MDC_SRCS"], "tests/measure_sizes.sh"),
    **{f"accuracy_{g}": (["docs/accuracy.md"], ACCURACY, RUN.format(g, "docs/accuracy.md"))
       for g in ("reference", "houses", "eclipses", "almanacs")},
    "accuracy_tests": (["tests/astro_eclipses_tests.cpp", "tests/moonday_zodiac_tests.cpp",
                        "tests/astro_constellations_tests.cpp"], ACCURACY, RUN.format("tests", "(no page)")),
}
# Generated outputs that are themselves sources of other entries are not sources of their own entry.
GENERATORS = ["tests/gen_*", "tests/regen_*.sh", "tools/*/gen_*", "tools/sunmoon/generate.py"]

C_FILES = {".c", ".cpp", ".h", ".inc"}
C_TOKENS = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
IMPORT = re.compile(r"^\s*(?:from\s+(\w+)\s+import|import\s+([\w ,.]+?)(?:\s+as\s+\w+)?\s*$)", re.M)


def source_lists():
    script = '. tests/sources.sh; printf "%s\\n" "$MDC_CORE_SRCS" "$MDC_SRCS"'
    core, every = subprocess.run(["bash", "-c", script], cwd=ROOT, capture_output=True, text=True,
                                 check=True).stdout.splitlines()
    return {"$MDC_CORE_SRCS": core.split(), "$MDC_SRCS": every.split()}


def normalize(path):
    """The text that counts: comments, trailing spaces and blank lines removed from code."""
    data = path.read_bytes()
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        return data
    if path.suffix in C_FILES and not re.search(r"\d'\d|R\"", text):
        # The compiler also replaces each comment with one space before anything else.
        text = C_TOKENS.sub(lambda m: " " if m.group(0)[0] == "/" else m.group(0), text)
    elif path.suffix == ".py":
        lines = text.splitlines(keepends=True)
        try:
            for token in tokenize.generate_tokens(io.StringIO(text).readline):
                if token.type == tokenize.COMMENT:
                    row, column = token.start
                    lines[row - 1] = lines[row - 1][:column] + "\n"
        except (tokenize.TokenError, SyntaxError, IndentationError):
            lines = text.splitlines(keepends=True)
        text = "".join(lines)
    elif path.suffix == ".sh":
        text = "\n".join(line for line in text.splitlines() if not line.lstrip().startswith("#"))
    return "\n".join(line.rstrip() for line in text.splitlines() if line.strip()).encode()


@functools.lru_cache(maxsize=None)
def digest(path):
    return hashlib.sha256(normalize(path)).hexdigest()[:16]


def sources(name, lists):
    """Repository-relative paths of every source of one entry."""
    outputs = {o.split("#")[0] for o in ARTIFACTS[name][0]}
    found, queue = set(), []
    for item in ARTIFACTS[name][1]:
        if item in lists:
            queue += [ROOT / p for p in lists[item]]
        elif any(c in item for c in "*?["):
            queue += sorted(ROOT.glob(item))
        else:
            queue.append(ROOT / item)
    while queue:
        path = queue.pop()
        rel = path.relative_to(ROOT).as_posix()
        if rel in found or rel in outputs:
            continue
        if not path.is_file():
            raise SystemExit(f"fingerprints: {name}: source {rel} does not exist")
        found.add(rel)
        text = path.read_text(encoding="utf-8", errors="replace")
        if path.suffix in C_FILES:
            for include in INCLUDE.findall(text):
                for base in (path.parent, ROOT, ROOT / "src"):
                    if (base / include).is_file():
                        queue.append((base / include).resolve())
                        break
        elif path.suffix == ".py":
            names = {m.strip().split(" ")[0] for a, b in IMPORT.findall(text) for m in (a or b).split(",")}
            queue += [path.parent / f"{m}.py" for m in names if (path.parent / f"{m}.py").is_file()]
    return sorted(found)


def current(name, lists):
    return {rel: digest(ROOT / rel) for rel in sources(name, lists)}


def load():
    recorded = {}
    if MANIFEST.exists():
        for line in MANIFEST.read_text(encoding="utf-8").splitlines():
            if line and not line.startswith("#"):
                name, rel, sha = line.split("\t")
                recorded.setdefault(name, {})[rel] = sha
    return recorded


def save(recorded):
    lines = ["# Written by tests/fingerprints.py when each generator last ran. Do not edit by hand.",
             "# entry\tsource\tSHA-256 prefix (comments and blank lines in code not counted)"]
    for name in sorted(recorded):
        lines += [f"{name}\t{rel}\t{sha}" for rel, sha in sorted(recorded[name].items())]
    MANIFEST.write_text("\n".join(lines) + "\n", encoding="utf-8")


def check():
    lists, recorded, problems = source_lists(), load(), []
    for name, (outputs, _, how) in ARTIFACTS.items():
        now, then = current(name, lists), recorded.get(name)
        if then is None:
            problems.append(f"{name} ({', '.join(outputs)}): never recorded\n    regenerate: {how}")
            continue
        changed = sorted(r for r in now.keys() | then.keys() if now.get(r) != then.get(r))
        if changed:
            shown = ", ".join(changed[:6]) + (f" and {len(changed) - 6} more" if len(changed) > 6 else "")
            problems.append(f"{name} ({', '.join(outputs)}): sources changed since it was generated: "
                            f"{shown}\n    regenerate: {how}")
    for name in sorted(recorded.keys() - ARTIFACTS.keys()):
        problems.append(f"{name}: recorded but not listed in tests/fingerprints.py")
    listed = {o.split("#")[0] for outputs, _, _ in ARTIFACTS.values() for o in outputs}
    used = {s for name in ARTIFACTS for s in sources(name, lists)}
    for path in sorted(ROOT.glob(G + "*.h")):
        if path.relative_to(ROOT).as_posix() not in listed:
            problems.append(f"{path.relative_to(ROOT).as_posix()}: a golden with no entry in tests/fingerprints.py")
    for pattern in GENERATORS:
        for path in sorted(ROOT.glob(pattern)):
            if path.relative_to(ROOT).as_posix() not in used:
                problems.append(f"{path.relative_to(ROOT).as_posix()}: a generator with no entry in "
                                "tests/fingerprints.py")
    if problems:
        print("fingerprints: FAILED. Generated files must be regenerated from their current sources:")
        for problem in problems:
            print("  " + problem)
        return 1
    print(f"fingerprints: OK ({len(ARTIFACTS)} generated sets match their sources)")
    return 0


def record(name, same, built):
    if name not in ARTIFACTS:
        raise SystemExit(f"fingerprints: unknown entry {name}")
    for new, old in same:
        if Path(new).read_bytes() != (ROOT / old).read_bytes():
            raise SystemExit(f"fingerprints: not recorded: {new} differs from {old}. Review the difference "
                             "and copy the intended change into the checkout first.")
    now = current(name, source_lists())
    if built is not None:
        snapshot = dict(line.split("\t") for line in Path(built).read_text().splitlines() if line)
        if snapshot != now:
            moved = sorted(r for r in now.keys() | snapshot.keys() if now.get(r) != snapshot.get(r))
            raise SystemExit(f"fingerprints: not recorded: the outputs were built from other sources "
                             f"({', '.join(moved[:6])}). Build and run again.")
    recorded = load()
    recorded[name] = now
    save(recorded)
    print(f"fingerprints: recorded {name} ({len(now)} sources)")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("check")
    rec = sub.add_parser("record")
    rec.add_argument("name")
    rec.add_argument("--same", nargs=2, action="append", default=[], metavar=("NEW", "CHECKOUT"))
    rec.add_argument("--built", type=Path)
    snap = sub.add_parser("snapshot")
    snap.add_argument("name")
    args = parser.parse_args()
    if args.command == "check":
        sys.exit(check())
    if args.command == "record":
        record(args.name, args.same, args.built)
    else:
        for rel, sha in current(args.name, source_lists()).items():
            print(f"{rel}\t{sha}")


if __name__ == "__main__":
    main()
