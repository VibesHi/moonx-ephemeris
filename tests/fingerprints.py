#!/usr/bin/env python3
"""Fingerprints of every generated file and of the sources it was computed from.

Each generated file (a golden, a fitted include, a data table, a measured table in docs/) is
computed by a generator, often with the library's own code. tests/fingerprints.tsv records, for
each entry below:
- source: a digest of every source it was computed from: the generator, the modules it imports,
  every library file it compiles with the headers those include, its fetch script, and the code
  blocks of the README section that regenerates it (the recipe's parameters);
- output: a digest of each generated file as the generator wrote it;
- expect: for a generated part of a hand-written file (a table in a page, values pinned in a
  test), each line or figure that must stay as it was printed.

`check`, run by tests/run_tests.sh, fails when a source has changed since the entry was recorded,
when an output was edited after it was generated, when an expected line is gone, and when a
golden, a file marked as generated, a generator or a fetch script has no entry. Rerun what the
message names. Comments and blank lines in C, C++, Python and shell sources do not count, so a
comment-only edit needs no rerun.

Generators that write into the checkout record their entry when they run. Recipes that write
elsewhere record with --same (refused unless the fresh file is byte-identical with the checkout's)
or --built (refused unless the sources a build noted match the current ones). Partial outputs
need --expect, a file of "path<TAB>text" lines that must all appear in the checkout.

usage:
  fingerprints.py check
  fingerprints.py record NAME [--same NEW CHECKOUT]... [--built SNAPSHOT] [--expect FILE]
  fingerprints.py snapshot NAME > FILE      the current source digests, for record --built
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
HZ = TR + "planet-and-chiron-tables-from-horizons"
DE = TR + "de441-earth-moon-and-lunar-node"
USNO = TR + "usno-almanacs-and-sidereal-time"
# The almanacs group also reads goldens besides the files it downloads. One build
# snapshot serves every group, so every group lists it.
ACCURACY = ["$MDC_SRCS", "tools/accuracy/src/*.cpp", "tools/accuracy/src/*.h", "tools/accuracy/*.py",
            "tools/accuracy/*.sh", "tools/accuracy/*.csv", "tools/accuracy/inputs/*.tsv", G + "iae_tithi.h",
            G + "usno_twilight.h", "tests/twilight_grid.h", "tests/test_helpers.h", G + "horizons_aspects.h",
            G + "annual_ayanamsa.h", G + "apogee.h", G + "horizons_asteroids.h"]
RUN = "tools/accuracy/README.md#run: build.sh, run.sh {0}, then tables.py {0} OUT/{0} --compare docs/accuracy.md"
# The Sun and Moon fit and the planet event tools compile named files from these folders; taking
# the folders whole keeps a renamed or split file among the sources.
FIT_FOLDERS = [f"src/{d}/*.{e}" for d in ("math", "moon", "sun") for e in ("cpp", "h")]

# name: (generated files, sources, how to regenerate). A generated file is a path, or path#part
# for a generated part of a hand-written file. Sources are paths, globs or a source-list variable
# from tests/sources.sh; the C and C++ headers they include and the Python modules they import from
# their own folder are added automatically, and so are the code blocks of the README section that
# "how" names.
ARTIFACTS = {
    "phase_angle": ([G + "phase_angle.h"], ["tests/gen_phase_angle.py", "tools/accuracy/inputs/phase.tsv"],
                    TR + "physical-lunar-phase-angle"),
    "observer": ([G + "horizons_sun_moon.h"], ["tests/gen_observer.py", "tools/accuracy/inputs/observer.tsv"],
                 TR + "sun-equatorial-and-moon-longitude"),
    "solar_local": ([G + "solar_local.h"], ["tests/gen_solar_local.py", "tools/accuracy/solar.py",
                                           "tools/accuracy/inputs/solar.tsv"], TR + "local-solar-eclipses"),
    "moon_apsides": ([G + "moon_apsides.h"], ["tests/gen_moon_apsides.py", "tools/accuracy/apsides.py",
                                              "tools/accuracy/inputs/almanacs.tsv"], TR + "perigees-and-apogees"),
    "asteroids": (["src/planets/asteroid_data.cpp", G + "horizons_asteroids.h", "tools/accuracy/inputs/asteroids.tsv"],
                  ["tools/planets/gen_asteroids.py", "tools/planets/fetch_asteroids.py"],
                  "tools/planets/README.md#four-asteroids"),
    "apogee": ([G + "apogee.h"], ["tests/gen_apogee.py", "tests/gen_apogee.c"], TR + "lunar-apogee"),
    "annual_ayanamsa": (["src/astro/ayanamsa_tables.inc", G + "annual_ayanamsa.h"],
                        ["tools/ayanamsa/gen_tables.py", "tools/ayanamsa/kp.tsv",
                         "tools/ayanamsa/raman.tsv", "tools/ayanamsa/fagan.tsv"],
                        "tools/ayanamsa/README.md"),
    "usno_goldens": ([G + "usno_phases.h", G + "usno_riseset.h", G + "usno_daynames.h", G + "usno_twilight.h"],
                     ["tests/gen_usno_goldens.py"], USNO),
    "usno_sidereal": ([G + "usno_sidereal.h"], ["tests/gen_usno_sidereal.py"], USNO),
    "usno_seasons": ([G + "usno_seasons.h"], ["tests/gen_usno_seasons.py"], USNO),
    "sofa_astro": ([G + "sofa_astro.h"], ["tests/gen_sofa_goldens.sh", "tests/gen_sofa_goldens.c"], TR + "iau-sofa"),
    "de441_earth": ([G + "de441_earth.h"], ["tests/gen_de441_earth.py"], DE),
    "de441_moon_node": ([G + "de441_moon_node.h"], ["tests/gen_de441_node.sh", "tests/gen_de441_node.c"], DE),
    "de441_moon": ([G + "de441_moon.h"], ["tests/gen_de441_moon.sh", "tests/gen_de441_moon.cpp", "$MDC_CORE_SRCS"],
                   DE),
    "horizons_planets": ([G + "horizons_planets.h"], ["tests/gen_horizons_planets.py",
                                                      "tests/fetch_horizons_planets.sh"], HZ),
    "horizons_stations": ([G + "horizons_stations.h"], ["tests/gen_horizons_stations.py"], HZ),
    "horizons_aspects": ([G + "horizons_aspects.h"], ["tests/gen_horizons_aspects.py"],
                         TR + "exact-moon-aspects-from-horizons"),
    "horizons_chiron": ([G + "horizons_chiron.h"], ["tests/gen_horizons_chiron.py",
                                                    "tools/planets/fetch_horizons_chiron.sh"], HZ),
    "horizons_ingress": ([G + "horizons_ingress.h"], ["tests/gen_horizons_ingress.py",
                                                      "tests/fetch_horizons_ingress.sh"], HZ),
    "iae_ayanamsa": ([G + "iae_ayanamsa.h"], ["tests/gen_iae_ayanamsa.sh", "tests/gen_iae_parse_table.py",
                                              "tests/gen_iae_pdfpages.swift"], TR + "indian-astronomical-ephemeris"),
    "iae_tithi": ([G + "iae_tithi.h"], ["tests/gen_iae_tithi.py"], TR + "indian-astronomical-ephemeris-tithi-ends"),
    "nasa_phases": ([G + "nasa_phases.h"], ["tests/gen_nasa_phases.py", "tools/accuracy/lists.py",
                                            "tools/accuracy/inputs/almanacs.tsv"], TR + "nasa-phases"),
    "nasa_eclipses": ([G + "nasa_eclipses.h"], ["tests/gen_nasa_eclipses.py"], TR + "nasa-eclipses"),
    "swe_houses": ([G + "swe_houses.h"], ["tests/gen_swe_houses.py"], TR + "swiss-ephemeris-house-calculations"),
    "characterization": ([G + "engine_characterization.h"],
                         ["tests/regen_characterization.sh", "tests/gen_characterization.cpp", "$MDC_SRCS"],
                         TR + "characterization"),
    # planet_data.cpp holds DE441 minus the Keplerian orbits that ephemeris.cpp adds back.
    "planets_data": (["src/planets/planet_data.cpp", G + "de441_planets.h"],
                     ["tools/planets/gen_tables.sh", "tools/planets/gen_planets.py", "src/planets/ephemeris.cpp"],
                     "tools/planets/README.md#regenerate"),
    "planets_events": ([G + "de441_stations.h", G + "de441_ingress.h"],
                       ["tools/planets/gen_tables.sh", "tools/planets/gen_stations.cpp", "tools/planets/gen_ingresses.cpp",
                        "tools/planets/ephemeris_raw.cpp", "$MDC_CORE_SRCS", "src/planets/*.cpp", "src/planets/*.h"],
                       "tools/planets/README.md#regenerate"),
    "chiron_data": (["src/planets/chiron_data.cpp"],
                    ["tools/planets/gen_planets.py", "tools/planets/fetch_horizons_chiron.sh"],
                    "tools/planets/README.md#chiron"),
    "constellation_data": (["src/astro/constellation_data.cpp"], ["tools/constellations/gen_constellations.py"],
                           "tools/constellations/README.md#regenerate"),
    "sunmoon_fit": (["src/sun/solar_fit.inc", "src/moon/lunar_fit.inc", "src/math/terms.inc", "src/math/origins.inc",
                     "tools/sunmoon/README.md#accuracy-spot-check"],
                    ["tools/sunmoon/generate.py", "tools/sunmoon/*.cpp", "tools/planets/de441.py", *FIT_FOLDERS],
                    "tools/sunmoon/README.md#regenerate-and-compare"),
    "sizes": (["docs/performance.md#linked-size"], ["tests/measure_sizes.sh", "$MDC_SRCS"], "tests/measure_sizes.sh"),
    **{f"accuracy_{g}": ([f"docs/accuracy.md#{g}"], ACCURACY, RUN.format(g))
       for g in ("reference", "houses", "eclipses", "almanacs")},
    "accuracy_tests": (["tests/astro_eclipses_tests.cpp#pinned", "tests/moonday_zodiac_tests.cpp#pinned",
                        "tests/astro_constellations_tests.cpp#pinned"], ACCURACY, RUN.format("tests")),
}
# Scripts that generate or download what an entry is built from must be a source of one.
GENERATORS = ["tests/gen_*", "tests/regen_*.sh", "tests/fetch_*", "tools/*/gen_*", "tools/*/fetch_*",
              "tools/sunmoon/generate.py"]

C_FILES = {".c", ".cpp", ".h", ".inc"}
C_TOKENS = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
IMPORT = re.compile(r"^\s*(?:from\s+(\w+)\s+import|import\s+([\w ,.]+?)(?:\s+as\s+\w+)?\s*$)", re.M)
RECIPE = re.compile(r"^([\w/.-]+\.md)(?:#([\w-]+))?(?::|$)")


def source_lists():
    script = '. tests/sources.sh; for v in ${!MDC_@}; do printf "%s=%s\\n" "$v" "${!v}"; done'
    lines = subprocess.run(["bash", "-c", script], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.splitlines()
    return {"$" + line.split("=", 1)[0]: line.split("=", 1)[1].split() for line in lines}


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


def short(data):
    return hashlib.sha256(data).hexdigest()[:16]


@functools.lru_cache(maxsize=None)
def digest(rel):
    """A source's digest; rel may be README.md#anchor for the code blocks of one section."""
    path, _, anchor = rel.partition("#")
    if not anchor and not path.endswith(".md"):
        return short(normalize(ROOT / path))
    return short("\n".join(code_blocks(ROOT / path, anchor)).encode())


def slug(heading):
    heading = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", heading).replace("`", "").strip().lower()
    return re.sub(r"[^\w\- ]", "", heading).replace(" ", "-")


def code_blocks(path, anchor):
    """The lines inside fenced code blocks of one section (the whole page without an anchor)."""
    lines, inside, level, fenced = [], not anchor, 0, False
    for line in path.read_text(encoding="utf-8").splitlines():
        if line.lstrip().startswith("```"):
            fenced = not fenced
            continue
        heading = None if fenced else re.match(r"(#{1,6})\s+(.*?)\s*#*\s*$", line)
        if heading and anchor:
            if slug(heading.group(2)) == anchor:
                inside, level = True, len(heading.group(1))
            elif inside and len(heading.group(1)) <= level:
                inside = False
        elif fenced and inside:
            lines.append(line.rstrip())
    if anchor and level == 0:
        raise SystemExit(f"fingerprints: {path.relative_to(ROOT)} has no section #{anchor}")
    return lines


def sources(name, lists):
    """Repository-relative paths of every source of one entry, and its README recipe section."""
    outputs, items, how = ARTIFACTS[name]
    outputs = {o.split("#")[0] for o in outputs}
    found, queue = set(), []
    for item in items:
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
    recipe = RECIPE.match(how)
    if recipe:
        found.add(recipe.group(1) + ("#" + recipe.group(2) if recipe.group(2) else ""))
    return sorted(found)


def current(name, lists):
    return {rel: digest(rel) for rel in sources(name, lists)}


def present(text, needle):
    """needle appears in text, not as part of a longer number."""
    return re.search(rf"(?<![\d.,]){re.escape(needle)}(?!\d)", text) is not None


def load():
    recorded = {}
    if MANIFEST.exists():
        for line in MANIFEST.read_text(encoding="utf-8").splitlines():
            if line and not line.startswith("#"):
                name, kind, path, value = line.split("\t", 3)
                entry = recorded.setdefault(name, {"source": {}, "output": {}, "expect": []})
                if kind == "expect":
                    entry["expect"].append((path, value))
                else:
                    entry[kind][path] = value
    return recorded


def save(recorded):
    lines = ["# Written by tests/fingerprints.py when each generator last ran. Do not edit by hand.",
             "# entry\tsource|output|expect\tpath\tSHA-256 prefix, or the text that must appear"]
    for name in sorted(recorded):
        entry = recorded[name]
        lines += [f"{name}\tsource\t{rel}\t{sha}" for rel, sha in sorted(entry["source"].items())]
        lines += [f"{name}\toutput\t{rel}\t{sha}" for rel, sha in sorted(entry["output"].items())]
        lines += [f"{name}\texpect\t{rel}\t{text}" for rel, text in entry["expect"]]
    MANIFEST.write_text("\n".join(lines) + "\n", encoding="utf-8")


def marked_generated(path):
    """A file whose header says it is generated."""
    try:
        head = path.read_text(encoding="utf-8").splitlines()[:4]
    except (UnicodeDecodeError, OSError):
        return False
    text = "\n".join(head)
    return bool(head) and ("GENERATED by" in head[0] or (re.search(r"(?i)\bgenerated\b", text) is not None
                                                          and re.search(r"(?i)\bdo not (hand-?)?edit\b", text)))


def tracked():
    try:
        out = subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard"], cwd=ROOT,
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError):
        return []
    # Skip the working record (the top-level folder whose name starts with "_") and vendored code.
    return [p for p in out.splitlines() if not p.startswith(("_", "tests/third_party/"))]


def partial_paths(outputs):
    # Expected lines identify their file but carry no section name.
    # Two sections of one file in a group would be indistinguishable.
    paths = set()
    for output in outputs:
        path, marker, _ = output.partition("#")
        if marker:
            if path in paths:
                raise ValueError(f"duplicate partial output for {path}")
            paths.add(path)
    return paths


def check():
    lists, recorded, problems = source_lists(), load(), []
    for name, (outputs, _, how) in ARTIFACTS.items():
        label = f"{name} ({', '.join(outputs)})"
        entry = recorded.get(name)
        if entry is None:
            problems.append(f"{label}: never recorded\n    regenerate: {how}")
            continue
        whole = {o for o in outputs if "#" not in o}
        try:
            parts = partial_paths(outputs)
        except ValueError as error:
            problems.append(f"{label}: {error}")
            continue
        mismatch = (whole ^ entry["output"].keys()) | (parts ^ {rel for rel, _ in entry["expect"]})
        if mismatch:
            problems.append(f"{label}: declared and recorded outputs differ: {', '.join(sorted(mismatch))}"
                            f"\n    regenerate: {how}")
        now, then = current(name, lists), entry["source"]
        changed = sorted(r for r in now.keys() | then.keys() if now.get(r) != then.get(r))
        edited = sorted(rel for rel, sha in entry["output"].items()
                        if not (ROOT / rel).is_file() or short((ROOT / rel).read_bytes()) != sha)
        gone = [(rel, text) for rel, text in entry["expect"]
                if not (ROOT / rel).is_file() or not present((ROOT / rel).read_text(encoding="utf-8"), text)]
        if changed:
            shown = ", ".join(changed[:6]) + (f" and {len(changed) - 6} more" if len(changed) > 6 else "")
            problems.append(f"{label}: sources changed since it was generated: {shown}\n    regenerate: {how}")
        if edited:
            problems.append(f"{label}: changed after it was generated: {', '.join(edited)}. Never edit a "
                            f"generated file by hand.\n    regenerate: {how}")
        for rel, text in gone[:5]:
            problems.append(f"{label}: {rel} no longer has the generated line or figure: {text}\n"
                            f"    regenerate: {how}")
        if len(gone) > 5:
            problems.append(f"{label}: and {len(gone) - 5} more generated lines are gone")
    for name in sorted(recorded.keys() - ARTIFACTS.keys()):
        problems.append(f"{name}: recorded but not listed in tests/fingerprints.py")
    whole = {o for outputs, _, _ in ARTIFACTS.values() for o in outputs if "#" not in o}
    used = {s for name in ARTIFACTS for s in sources(name, lists)}
    for rel in tracked():
        if (rel.startswith(G) and rel.endswith(".h") or marked_generated(ROOT / rel)) and rel not in whole:
            problems.append(f"{rel}: a generated file with no entry in tests/fingerprints.py")
    for pattern in GENERATORS:
        for path in sorted(ROOT.glob(pattern)):
            if path.relative_to(ROOT).as_posix() not in used:
                problems.append(f"{path.relative_to(ROOT).as_posix()}: a generator or fetch script with no "
                                "entry in tests/fingerprints.py")
    if problems:
        print("fingerprints: FAILED. Generated files must match what their current sources produce:")
        for problem in problems:
            print("  " + problem)
        return 1
    print(f"fingerprints: OK ({len(ARTIFACTS)} generated sets match their sources)")
    return 0


def record(name, same, built, expect):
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
    outputs = ARTIFACTS[name][0]
    lines = [tuple(line.split("\t", 1)) for line in Path(expect).read_text(encoding="utf-8").splitlines()
             if line] if expect else []
    try:
        parts = partial_paths(outputs)
    except ValueError as error:
        raise SystemExit(f"fingerprints: not recorded: {name}: {error}") from error
    missing = parts - {rel for rel, _ in lines}
    if missing:
        raise SystemExit(f"fingerprints: not recorded: {name} needs --expect lines for {', '.join(sorted(missing))}")
    absent = [(rel, text) for rel, text in lines if rel not in parts
              or not present((ROOT / rel).read_text(encoding="utf-8"), text)]
    if absent:
        raise SystemExit(f"fingerprints: not recorded: {absent[0][0]} lacks {absent[0][1]!r} "
                         f"({len(absent)} lines). Update it with the printed lines first.")
    recorded = load()
    recorded[name] = {"source": now, "expect": lines,
                      "output": {o: short((ROOT / o).read_bytes()) for o in outputs if "#" not in o}}
    save(recorded)
    print(f"fingerprints: recorded {name} ({len(now)} sources, {len(recorded[name]['output'])} files, "
          f"{len(lines)} lines)")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("check")
    rec = sub.add_parser("record")
    rec.add_argument("name")
    rec.add_argument("--same", nargs=2, action="append", default=[], metavar=("NEW", "CHECKOUT"))
    rec.add_argument("--built", type=Path)
    rec.add_argument("--expect", type=Path)
    snap = sub.add_parser("snapshot")
    snap.add_argument("name")
    args = parser.parse_args()
    if args.command == "check":
        sys.exit(check())
    if args.command == "record":
        record(args.name, args.same, args.built, args.expect)
    else:
        for rel, sha in current(args.name, source_lists()).items():
            print(f"{rel}\t{sha}")


if __name__ == "__main__":
    main()
