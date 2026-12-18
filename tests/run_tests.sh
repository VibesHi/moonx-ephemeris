#!/bin/bash
# Build and run the full native test suite (Catch2 v3, vendored).
# Optional args go to the Catch2 CLI: a test-name glob ("phase_*"), a tag ("[phase]"),
# -s for successful-assertion output, --reporter junit for CI XML, etc.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

# Public files must not link to or name the project's working record.
tests/check_public_links.sh

# Links, the public functions' homes and repeated figures must match the code and their homes.
python3 -I tests/check_docs.py

# A test file missing from MDC_TESTS (tests/sources.sh) would never be compiled or run.
LISTED=" $(echo $MDC_TESTS) "
for f in tests/*_tests.cpp; do
    case "$LISTED" in
        *" $f "*) ;;
        *) echo "run_tests: $f is not in MDC_TESTS in tests/sources.sh"; exit 1 ;;
    esac
done

# Programs outside the suite that include library headers must still compile.
tests/check_side_builds.sh

# MDC_SRCS lists all shipping sources for the core, astro and planets modules.
# Parts of src/math/ and the Moon's base series are transcribed from astronomy-engine
# (see LICENSE). The solar series is fitted to JPL DE441.
SRCS="$MDC_SRCS"
TESTS="$MDC_TESTS"

# Reuse the cached Catch2 object unless the vendored source is newer.
CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.o
if [ ! -f "$CATCH_OBJ" ] || [ "$CATCH_SRC" -nt "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

# Only test executables link the vendored astronomy-engine. tests/oracle_tests.cpp
# uses it to check the transcribed calculations. Compile it as C99 with warnings
# suppressed (-w) and cache the object. See tests/third_party/astronomy/README.md.
ASTRO_SRC=tests/third_party/astronomy/astronomy.c
ASTRO_OBJ=tests/.build/astronomy.o
if [ ! -f "$ASTRO_OBJ" ] || [ "$ASTRO_SRC" -nt "$ASTRO_OBJ" ]; then
    echo "compiling vendored astronomy-engine (one-time)..."
    clang -std=c99 -O2 -g -w -c "$ASTRO_SRC" -o "$ASTRO_OBJ"
fi

# This build compiles both the library and the oracle with -O2 -g. Defining
# MDC_ORACLE_STRICT adds bit-for-bit comparisons to the tolerance checks in
# tests/oracle_tests.cpp.
clang++ -std=c++17 -O2 -g -Wall -Wextra -DMDC_ORACLE_STRICT=1 -I. \
    $SRCS $TESTS "$CATCH_OBJ" "$ASTRO_OBJ" -o tests/.build/mc_tests
exec tests/.build/mc_tests "$@"
