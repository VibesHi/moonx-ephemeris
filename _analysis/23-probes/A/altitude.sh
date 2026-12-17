#!/bin/bash
set -euo pipefail
p=${1:?pass p23 path}
o="$p/A"
a=_analysis/23-probes/A
. tests/sources.sh
clang++ -O3 -std=c++17 -Isrc -I"$p/sofa/x/sofa/20231011/c/src" $MDC_SRCS \
    "$a/altitude.cpp" "$p/sofa/build/libsofa_c.a" -o "$o/altitude"
jobs=()
for i in 0 1 2 3; do
    "$o/altitude" < "$o/local$i.txt" > "$o/altitude$i.txt" &
    jobs+=($!)
done
for pid in "${jobs[@]}"; do wait "$pid"; done
