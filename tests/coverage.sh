#!/bin/bash
# Build the suite instrumented, run it, and print a line-coverage report for src/.
# The vendored Catch2 TU is linked uninstrumented — the report covers engine code only.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

SRCS="$MDC_SRCS"
TESTS="$MDC_TESTS"

CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.o
if [ ! -f "$CATCH_OBJ" ] || [ "$CATCH_SRC" -nt "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

# The vendored astronomy-engine, needed here only because tests/oracle_tests.cpp compares this
# repo's ported ephemeris against it; it is not part of the library. Compiled AS C (upstream's
# tested configuration) with the same flags as in run_tests.sh, so the two scripts share one cached
# object. Deliberately uninstrumented and out of the coverage report below.
ASTRO_SRC=tests/third_party/astronomy/astronomy.c
ASTRO_OBJ=tests/.build/astronomy.o
if [ ! -f "$ASTRO_OBJ" ] || [ "$ASTRO_SRC" -nt "$ASTRO_OBJ" ]; then
    echo "compiling vendored astronomy-engine (one-time)..."
    clang -std=c99 -O2 -g -w -c "$ASTRO_SRC" -o "$ASTRO_OBJ"
fi

# llvm coverage tools: xcrun's on macOS, then the ones on PATH (Linux), then the CommandLineTools path.
CLT=/Library/Developer/CommandLineTools/usr/bin
PROFDATA=$(xcrun -f llvm-profdata 2>/dev/null || command -v llvm-profdata || echo "$CLT/llvm-profdata")
LLVMCOV=$(xcrun -f llvm-cov 2>/dev/null || command -v llvm-cov || echo "$CLT/llvm-cov")

clang++ -std=c++17 -O0 -g -fprofile-instr-generate -fcoverage-mapping -I. \
    $SRCS $TESTS "$CATCH_OBJ" "$ASTRO_OBJ" -o tests/.build/mc_tests_cov
LLVM_PROFILE_FILE=tests/.build/mc.profraw tests/.build/mc_tests_cov "$@" > /dev/null
"$PROFDATA" merge -sparse tests/.build/mc.profraw -o tests/.build/mc.profdata
echo
# Our sources only — vendored TUs (Catch2, astronomy-engine) are deliberately out of coverage scope.
"$LLVMCOV" report tests/.build/mc_tests_cov -instr-profile=tests/.build/mc.profdata \
    $MDC_SRCS
