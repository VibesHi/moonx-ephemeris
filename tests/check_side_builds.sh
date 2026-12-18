#!/bin/bash
# Compile, without linking, the programs outside the test suite that include library headers: the
# demo, the benchmark, the Horizons evaluators, the generators and the planet event tools (raw and
# packed builds). An internal change that breaks one then fails here instead of at its next use.
# Also compile the sources that tools/sunmoon/generate.py builds, with that driver's strict
# warning flags, so a new warning fails here instead of at the next refit.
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
for f in tests/horizons/*.cpp; do compile "$f" "$f"; done
compile tests/gen_characterization.cpp tests/gen_characterization.cpp
compile tests/gen_de441_moon.cpp tests/gen_de441_moon.cpp
for tool in gen_stations gen_ingresses; do
    compile "tools/planets/$tool.cpp (packed)" "tools/planets/$tool.cpp"
    compile "tools/planets/$tool.cpp (raw)" -DRAW_BACKEND "tools/planets/$tool.cpp"
done
compile tools/planets/ephemeris_raw.cpp -DRAW_BACKEND tools/planets/ephemeris_raw.cpp
compile tools/sunmoon/check.cpp -I src -I src/math -I src/moon -I src/sun tools/sunmoon/check.cpp
for f in src/moon/lunar_series.cpp src/math/nutation2000b.cpp src/sun/solar_series.cpp src/math/frames.cpp \
         src/math/nutation.cpp src/math/utils.cpp src/math/deltat.cpp; do
    compile "$f (tools/sunmoon flags)" -Wall -Wextra -Werror -pedantic-errors \
        -I src -I src/math -I src/moon -I src/sun "$f"
done

[ "$FAILED" -eq 0 ] || exit 1
echo "check_side_builds: OK"
