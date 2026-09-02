#!/bin/bash
# Regenerate tests/goldens/engine_characterization.h from the CURRENT build.
# Run this ONLY when an engine output change is intended; review the diff like code.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build tests/goldens
clang++ -std=c++17 -O2 -I. \
    src/mcapi.cpp src/mcobject.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp \
    tests/gen_characterization.cpp -o tests/.build/gen_characterization
tests/.build/gen_characterization > tests/goldens/engine_characterization.h
echo "wrote tests/goldens/engine_characterization.h"
