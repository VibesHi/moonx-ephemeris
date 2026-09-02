#!/bin/bash
# Build the suite instrumented, run it, and print a line-coverage report for src/.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

SRCS="src/mcapi.cpp src/mcobject.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp"
TESTS="tests/main.cpp tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/api_tests.cpp tests/characterization_tests.cpp"

# llvm coverage tools: prefer xcrun, fall back to the CommandLineTools path.
PROFDATA=$(xcrun -f llvm-profdata 2>/dev/null || echo /Library/Developer/CommandLineTools/usr/bin/llvm-profdata)
LLVMCOV=$(xcrun -f llvm-cov 2>/dev/null || echo /Library/Developer/CommandLineTools/usr/bin/llvm-cov)

clang++ -std=c++17 -O0 -g -fprofile-instr-generate -fcoverage-mapping -I. \
    $SRCS $TESTS -o tests/.build/mc_tests_cov
LLVM_PROFILE_FILE=tests/.build/mc.profraw tests/.build/mc_tests_cov "$@" > /dev/null
"$PROFDATA" merge -sparse tests/.build/mc.profraw -o tests/.build/mc.profdata
echo
"$LLVMCOV" report tests/.build/mc_tests_cov -instr-profile=tests/.build/mc.profdata \
    src/mcapi.cpp src/mcobject.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp
