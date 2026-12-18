#!/bin/bash
# Regenerate tests/goldens/engine_characterization.h from the current build.
# Run this only for intentional changes to engine output. Review the diff like code.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build tests/goldens
# Build the generator with the shipping sources and write the snapshot to the header.
clang++ -std=c++17 -O2 -I. \
    $MDC_SRCS \
    tests/gen_characterization.cpp -o tests/.build/gen_characterization
tests/.build/gen_characterization > tests/goldens/engine_characterization.h
echo "wrote tests/goldens/engine_characterization.h"
python3 -I tests/fingerprints.py record characterization  # the sources behind this output
