#!/bin/bash
# Build and run the full native test suite (Catch2 v3, vendored).
# Optional args go to the Catch2 CLI: a test-name glob ("phase_*"), a tag ("[phase]"),
# -s for successful-assertion output, --reporter junit for CI XML, etc.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

# The whole shipping library. src/math/{deltat,nutation,frames}.cpp are this repo's own frame
# layer, src/moon/lunar_series.cpp its lunar series and src/sun/solar_series.cpp its solar chain —
# all four transcribed from astronomy-engine, which no longer ships (see the oracle note below).
SRCS="$MDC_SRCS"
TESTS="$MDC_TESTS"

# Vendored Catch2 TU compiled once and cached (it is large; it never changes between runs).
CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.o
if [ ! -f "$CATCH_OBJ" ] || [ "$CATCH_SRC" -nt "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

# The vendored astronomy-engine, linked HERE AND NOWHERE ELSE IN A BUILD OF THE LIBRARY. It is a
# TEST-ONLY ORACLE: tests/oracle_tests.cpp compares this repo's own ported ephemeris against it over
# a dense sweep, which is what keeps the transcription honest. Compiled AS C (upstream's tested
# configuration) and cached — it is large and never changes between runs. -w: third-party code is
# not ours to warn about. See tests/third_party/astronomy/README.md.
ASTRO_SRC=tests/third_party/astronomy/astronomy.c
ASTRO_OBJ=tests/.build/astronomy.o
if [ ! -f "$ASTRO_OBJ" ] || [ "$ASTRO_SRC" -nt "$ASTRO_OBJ" ]; then
    echo "compiling vendored astronomy-engine (one-time)..."
    clang -std=c99 -O2 -g -w -c "$ASTRO_SRC" -o "$ASTRO_OBJ"
fi

# -DMDC_ORACLE_STRICT: this is the one build that compiles our sources at the SAME -O2 the oracle
# object above is built with, so it is the only one where "bit-identical to the reference engine"
# is a meaningful claim rather than a claim about FMA contraction. tests/oracle_tests.cpp asserts
# bit equality only under this macro; every other build path still runs the tolerance gate.
clang++ -std=c++17 -O2 -g -Wall -Wextra -DMDC_ORACLE_STRICT=1 -I. \
    $SRCS $TESTS "$CATCH_OBJ" "$ASTRO_OBJ" -o tests/.build/mc_tests
exec tests/.build/mc_tests "$@"
