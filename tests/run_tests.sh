#!/bin/bash
# Build and run the full native test suite. Optional arg = substring filter on test names.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

SRCS="src/mcapi.cpp src/mcobject.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp"
TESTS="tests/main.cpp tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/api_tests.cpp tests/characterization_tests.cpp"

clang++ -std=c++17 -O2 -g -Wall -Wextra -I. $SRCS $TESTS -o tests/.build/mc_tests
exec tests/.build/mc_tests "$@"
