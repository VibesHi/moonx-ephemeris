#!/bin/bash
set -eu
P="${P:-${TMPDIR:?set P to the shared input directory or set TMPDIR}/p23}"
W=$P/W4
mkdir -p "$W"
"$P/sofa/build/t_sofa_c"
. tests/sources.sh
clang++ -O2 -std=c++17 -Isrc -I"$P/sofa/x/sofa/20231011/c/src" $MDC_SRCS \
  -I_analysis/23-probes/R _analysis/23-probes/R/refchain.cpp \
  _analysis/23-probes/W4/probe.cpp "$P/sofa/build/libsofa_c.a" -o "$W/probe"
