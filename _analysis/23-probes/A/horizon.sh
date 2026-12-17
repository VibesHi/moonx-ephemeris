#!/bin/bash
set -euo pipefail
p=${1:?pass p23 path}
o="$p/A"
a=_analysis/23-probes/A
r=_analysis/23-probes/R
slice="$p/../de441/de441_rec125225_182977.bin"
. tests/sources.sh
clang++ -O3 -std=c++17 -Isrc -I"$r" -I"$p/sofa/x/sofa/20231011/c/src" $MDC_SRCS \
    "$r/refchain.cpp" "$a/horizon.cpp" "$p/sofa/build/libsofa_c.a" -o "$o/horizon"
jobs=()
for i in 0 1 2 3; do
    "$o/horizon" "$slice" "$i" 4 > "$o/local$i.txt" &
    jobs+=($!)
done
for pid in "${jobs[@]}"; do wait "$pid"; done
bash "$a/altitude.sh" "$p"
