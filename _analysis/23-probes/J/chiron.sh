#!/bin/bash
set -euo pipefail
. tests/sources.sh
R=$PWD/_analysis/23-probes/R
for id in today candidate small; do
(
    cd "${T:?}/$id"
    clang++ -O3 -std=c++17 -I"$H" -Isrc $MDC_SRCS "$R/refchain.cpp" "$R/check.cpp" "$S/libsofa_c.a" -o chiron
    ./chiron "$D" 2002060 "${P:?}/R/chiron.txt" > chiron.res
)
done
