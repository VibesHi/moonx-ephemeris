#!/bin/bash
# Compile, without linking, the programs outside the test suite that include library headers: the
# demo, README.md's C example, the benchmark, the Horizons evaluators, the generators and the planet
# event tools (raw and packed builds). An internal change that breaks one then fails here instead
# of at its next use. Also compile every source in src/math, src/moon and src/sun, the folders
# tools/sunmoon/generate.py builds from, with that driver's strict warning flags, so a new warning
# fails here instead of at the next refit. The accuracy sweeps in
# tools/accuracy that include IAU SOFA, which is not vendored, are checked only when ACCURACY_SOFA
# names a directory with sofa.h (tools/accuracy/build.sh extracts one to OUT/sofa/src).
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build
LOG=tests/.build/check_side_builds.log
FAILED=0

compile() { # label, clang++ arguments...
    local label=$1
    shift
    if ! clang++ -std=c++17 -fsyntax-only -I. "$@" > "$LOG" 2>&1; then
        echo "check_side_builds: $label does not compile:"
        cat "$LOG"
        FAILED=1
    fi
}

compile demo demo.cpp
compile benchmark tests/bench/bench.cpp
# The C examples in these pages, compiled as C against the public header.
for page in README.md docs/choosing-a-phase.md; do
    awk '/^```c$/ {f = 1; next} /^```/ {f = 0} f' "$page" > tests/.build/page_example.c
    if [ ! -s tests/.build/page_example.c ] ||
        ! clang -std=c11 -fsyntax-only -Wall -I. tests/.build/page_example.c > "$LOG" 2>&1; then
        echo "check_side_builds: the C example in $page is missing or does not compile:"
        cat "$LOG"
        FAILED=1
    fi
done
for f in tests/horizons/*.cpp; do compile "$f" "$f"; done
compile tests/gen_characterization.cpp tests/gen_characterization.cpp
compile tests/gen_de441_moon.cpp tests/gen_de441_moon.cpp
for tool in gen_stations gen_ingresses; do
    compile "tools/planets/$tool.cpp (packed)" "tools/planets/$tool.cpp"
    compile "tools/planets/$tool.cpp (raw)" -DRAW_BACKEND "tools/planets/$tool.cpp"
done
compile tools/planets/ephemeris_raw.cpp -DRAW_BACKEND tools/planets/ephemeris_raw.cpp
compile tools/sunmoon/check.cpp -I src -I src/math -I src/moon -I src/sun tools/sunmoon/check.cpp
# tools/sunmoon/generate.py compiles files from these folders with stricter flags; check them all,
# so that a renamed or split file is covered too.
for f in src/math/*.cpp src/moon/*.cpp src/sun/*.cpp; do
    compile "$f (tools/sunmoon flags)" -Wall -Wextra -Werror -pedantic-errors \
        -I src -I src/math -I src/moon -I src/sun "$f"
done
ACC=tools/accuracy/src
for f in constellation_starts eclipse_census eclipses_api houses naoj_events relative usno_bridge; do
    compile "$ACC/$f.cpp" -I src -I "$ACC" "$ACC/$f.cpp"
done
if [ -n "${ACCURACY_SOFA:-}" ]; then
    for f in "$ACC"/*.cpp; do compile "$f (SOFA)" -I src -I "$ACC" -I "$ACCURACY_SOFA" "$f"; done
else
    echo "check_side_builds: skipped the tools/accuracy programs that include SOFA (set ACCURACY_SOFA)"
fi

[ "$FAILED" -eq 0 ] || exit 1
echo "check_side_builds: OK"
