#!/bin/bash
# Build and run the full native test suite (Catch2 v3, vendored).
# Optional args go to the Catch2 CLI: a test-name glob ("phase_*"), a tag ("[phase]"),
# -s for successful-assertion output, --reporter junit for CI XML, etc.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

# The checks below run first. A failing one is reported and fails the run at the end, but the
# suite still builds and runs, so one stale file does not hide the test results.
FAILED=()
check() { # description, command...
    local what=$1
    shift
    "$@" || FAILED+=("$what")
}

# Public files must not link to or name the project's working record.
check "public links" tests/check_public_links.sh

# Nothing private and nobody else's documents, in the files or in commits not pushed yet.
check "publishable content" python3 -I -B tests/check_publishable.py

# Links, the public functions' homes and repeated figures must match the code and their homes.
check "documentation" python3 -I tests/check_docs.py

# Every generated file (goldens, fitted data, measured tables) must match its current sources.
check "generated files" python3 -I tests/fingerprints.py check
check "verification tools" python3 -I -B tests/tool_tests.py

# A test file missing from MDC_TESTS (tests/sources.sh) would never be compiled or run.
LISTED=" $(echo $MDC_TESTS) "
for f in tests/*_tests.cpp; do
    case "$LISTED" in
        *" $f "*) ;;
        *) echo "run_tests: $f is not in MDC_TESTS in tests/sources.sh"; FAILED+=("MDC_TESTS") ;;
    esac
done

# CMakeLists.txt, which CI builds, puts every .cpp under src/astro/ and src/planets/ in those
# modules and the rest in the core; the lists in tests/sources.sh must name the same files.
same_files() { # list name, listed sources, sources in the folders
    if [ "$(echo $2 | tr ' ' '\n' | sort)" != "$(echo "$3" | sort)" ]; then
        echo "run_tests: $1 in tests/sources.sh does not match the files CMakeLists.txt builds"
        FAILED+=("$1")
    fi
}
same_files MDC_CORE_SRCS "$MDC_CORE_SRCS" "$(find src -name '*.cpp' ! -path 'src/astro/*' ! -path 'src/planets/*')"
same_files MDC_ASTRO_SRCS "$MDC_ASTRO_SRCS" "$(find src/astro -name '*.cpp')"
same_files MDC_PLANETS_SRCS "$MDC_PLANETS_SRCS" "$(find src/planets -name '*.cpp')"

# README.md forbids relaxed floating point; the CMake build must not turn it on.
if grep -nE -- '-ffast-math|-ffinite-math-only|-Ofast|-funsafe-math-optimizations' CMakeLists.txt; then
    echo "run_tests: CMakeLists.txt relaxes floating point, which README.md forbids"
    FAILED+=("CMake flags")
fi

# Programs outside the suite that include library headers must still compile.
check "side builds" tests/check_side_builds.sh

# MDC_SRCS lists all shipping sources for the core, astro and planets modules.
# Parts of src/math/ and the Moon's base series are transcribed from astronomy-engine
# (see THIRD_PARTY_NOTICES.md). The solar series is fitted to JPL DE441.
SRCS="$MDC_SRCS"
TESTS="$MDC_TESTS"

# Reuse the cached Catch2 object; its name carries the source's digest.
CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.$(shasum -a 256 "$CATCH_SRC" | cut -c1-12).o
if [ ! -f "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

# Only test executables link the vendored astronomy-engine. tests/oracle_tests.cpp
# uses it to check the transcribed calculations. Compile it as C99 with warnings
# suppressed (-w) and cache the object. See tests/third_party/astronomy/README.md.
ASTRO_SRC=tests/third_party/astronomy/astronomy.c
ASTRO_OBJ=tests/.build/astronomy.$(shasum -a 256 "$ASTRO_SRC" | cut -c1-12).o
if [ ! -f "$ASTRO_OBJ" ]; then
    echo "compiling vendored astronomy-engine (one-time)..."
    clang -std=c99 -O2 -g -w -c "$ASTRO_SRC" -o "$ASTRO_OBJ"
fi

# This build compiles both the library and the oracle with -O2 -g. Defining
# MDC_ORACLE_STRICT adds bit-for-bit comparisons to the tolerance checks in
# tests/oracle_tests.cpp.
OBJECTS=tests/.build/native
mkdir -p "$OBJECTS"
rm -f "$OBJECTS"/*.o "$OBJECTS"/part*.txt tests/.build/mc_tests
printf '%s\n' $SRCS $TESTS | mdc_compile "$OBJECTS" clang++ -std=c++17 -O2 -g -Wall -Wextra -DMDC_ORACLE_STRICT=1 -I.
clang++ "$OBJECTS"/*.o "$CATCH_OBJ" "$ASTRO_OBJ" -o tests/.build/mc_tests
status=0
if [ $# -eq 0 ]; then
    mdc_run_suite "$OBJECTS" tests/.build/mc_tests || status=$?
else
    tests/.build/mc_tests "$@" || status=$?
fi
if [ ${#FAILED[@]} -gt 0 ]; then
    echo "run_tests: FAILED checks (see above): ${FAILED[*]}"
    [ "$status" -ne 0 ] || status=1
fi
exit "$status"
