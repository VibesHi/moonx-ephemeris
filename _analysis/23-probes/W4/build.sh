#!/bin/bash
set -eu
P="${P:-${TMPDIR:?set P to the shared input directory or set TMPDIR}/p23}"
W=$P/W4
root=$PWD
mkdir -p "$W"
"$P/sofa/build/t_sofa_c"
# The probe uses the library as measured, at 21337aa (it calls mdc::Nutation2000B).
B=$W/base
if [ ! -d "$B" ]; then
    mkdir "$B"
    git archive 21337aa -- src tests/sources.sh | tar -xf - -C "$B"
fi
cd "$B"
. tests/sources.sh
clang++ -O2 -std=c++17 -Isrc -I"$P/sofa/x/sofa/20231011/c/src" $MDC_SRCS \
  -I"$root/_analysis/23-probes/R" "$root/_analysis/23-probes/R/refchain.cpp" \
  "$root/_analysis/23-probes/W4/probe.cpp" "$P/sofa/build/libsofa_c.a" -o "$W/probe"
