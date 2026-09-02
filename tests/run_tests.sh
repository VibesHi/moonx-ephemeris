#!/bin/bash
# Build and run the full native test suite (Catch2 v3, vendored).
# Optional args go to the Catch2 CLI: a test-name glob ("phase_*"), a tag ("[phase]"),
# -s for successful-assertion output, --reporter junit for CI XML, etc.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

SRCS="src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp"
TESTS="tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/api_tests.cpp tests/characterization_tests.cpp \
       tests/v2_tests.cpp"

# Vendored Catch2 TU compiled once and cached (it is large; it never changes between runs).
CATCH_SRC=tests/third_party/catch2/catch_amalgamated.cpp
CATCH_OBJ=tests/.build/catch_amalgamated.o
if [ ! -f "$CATCH_OBJ" ] || [ "$CATCH_SRC" -nt "$CATCH_OBJ" ]; then
    echo "compiling vendored Catch2 (one-time)..."
    clang++ -std=c++17 -O1 -w -c "$CATCH_SRC" -o "$CATCH_OBJ"
fi

clang++ -std=c++17 -O2 -g -Wall -Wextra -I. $SRCS $TESTS "$CATCH_OBJ" -o tests/.build/mc_tests
exec tests/.build/mc_tests "$@"
