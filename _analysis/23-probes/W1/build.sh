#!/bin/bash
set -eu
d=$(cd "$(dirname "$0")" && pwd)
p=$1
"$p/sofa/build/t_sofa_c"
# The probe uses the library as measured, at 21337aa (it calls mdc::EclipticInclination).
B=$p/W1/base
if [ ! -d "$B" ]; then
    mkdir -p "$B"
    git archive 21337aa -- src tests/sources.sh | tar -xf - -C "$B"
fi
cd "$B"
. tests/sources.sh
clang++ -std=c++17 -O2 -Isrc -I"$d/../R" -I"$p/sofa/x/sofa/20231011/c/src" \
    -shared -fPIC $MDC_SRCS "$d/../R/refchain.cpp" "$d/events.cpp" \
    "$p/sofa/build/libsofa_c.a" -o "$p/W1/events.so"
