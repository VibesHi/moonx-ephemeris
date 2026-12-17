#!/bin/bash
set -eu
d=$(dirname "$0")
p=$1
"$p/sofa/build/t_sofa_c"
. tests/sources.sh
clang++ -std=c++17 -O2 -Isrc -I"$d/../R" -I"$p/sofa/x/sofa/20231011/c/src" \
    -shared -fPIC $MDC_SRCS "$d/../R/refchain.cpp" "$d/events.cpp" \
    "$p/sofa/build/libsofa_c.a" -o "$p/W1/events.so"
