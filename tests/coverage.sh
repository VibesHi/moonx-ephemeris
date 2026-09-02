#!/bin/bash
# Build the suite instrumented, run it, and print a line-coverage report for src/.
# The vendored Catch2 TU is linked uninstrumented — the report covers engine code only.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

SRCS="src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp"
TESTS="tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/api_tests.cpp tests/characterization_tests.cpp \
       tests/v2_tests.cpp"

CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.o
if [ ! -f "$CATCH_OBJ" ] || [ "$CATCH_SRC" -nt "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

# Vendored astronomy-engine TU, compiled AS C (upstream's tested configuration) and cached the same
# way. Built with the same flags as in run_tests.sh so the two scripts share one cached object.
ASTRO_SRC=src/astronomy/astronomy.c
ASTRO_OBJ=tests/.build/astronomy.o
if [ ! -f "$ASTRO_OBJ" ] || [ "$ASTRO_SRC" -nt "$ASTRO_OBJ" ]; then
    echo "compiling vendored astronomy-engine (one-time)..."
    clang -std=c99 -O2 -g -w -c "$ASTRO_SRC" -o "$ASTRO_OBJ"
fi

# llvm coverage tools: prefer xcrun, fall back to the CommandLineTools path.
PROFDATA=$(xcrun -f llvm-profdata 2>/dev/null || echo /Library/Developer/CommandLineTools/usr/bin/llvm-profdata)
LLVMCOV=$(xcrun -f llvm-cov 2>/dev/null || echo /Library/Developer/CommandLineTools/usr/bin/llvm-cov)

clang++ -std=c++17 -O0 -g -fprofile-instr-generate -fcoverage-mapping -I. \
    $SRCS $TESTS "$CATCH_OBJ" "$ASTRO_OBJ" -o tests/.build/mc_tests_cov
LLVM_PROFILE_FILE=tests/.build/mc.profraw tests/.build/mc_tests_cov "$@" > /dev/null
"$PROFDATA" merge -sparse tests/.build/mc.profraw -o tests/.build/mc.profdata
echo
# Our sources only — vendored TUs (Catch2, astronomy-engine) are deliberately out of coverage scope.
"$LLVMCOV" report tests/.build/mc_tests_cov -instr-profile=tests/.build/mc.profdata \
    src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp
