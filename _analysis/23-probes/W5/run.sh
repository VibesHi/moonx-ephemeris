#!/bin/bash
set -euo pipefail
S=${TMPDIR:?set TMPDIR to the directory containing p23}
D=$S/p23/W5
F=$S/p23/sofa
W=_analysis/23-probes/W5
mkdir -p "$D"
"$F/build/t_sofa_c"
. tests/sources.sh
for name in "$@"; do
    clang++ -O3 -std=c++17 -Isrc -I"$F/x/sofa/20231011/c/src" $MDC_SRCS "$W/../R/refchain.cpp" "$W/$name.cpp" "$F/build/libsofa_c.a" -o "$D/$name"
    "$D/$name" "$S" > "$D/$name.txt" 2> "$D/$name.log"
done
