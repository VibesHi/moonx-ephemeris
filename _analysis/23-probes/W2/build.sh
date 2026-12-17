#!/bin/bash
# bash _analysis/23-probes/W2/build.sh /path/to/p23 roots|sky|events
set -euo pipefail
p=_analysis/23-probes/W2
r=_analysis/23-probes/R
d="$1/W2"
"$1/sofa/build/t_sofa_c"
. tests/sources.sh
clang++ -std=c++17 -O3 -Isrc -I"$r" -I"$1/sofa/x/sofa/20231011/c/src" \
  $MDC_SRCS "$p/$2.cpp" "$r/refchain.cpp" "$1/sofa/build/libsofa_c.a" -o "$d/$2"
