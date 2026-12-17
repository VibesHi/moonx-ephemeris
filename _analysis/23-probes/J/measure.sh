#!/bin/bash
set -euo pipefail
. tests/sources.sh
J=$PWD/_analysis/23-probes/J
id=$1
flag=
if [ "$id" = today ]; then flag=-DTODAY; fi
cd "${T:?}/$id"
for f in ref events{0..4}; do ln -sf "../$f" "$f"; done
clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic-errors -Isrc $flag $MDC_SRCS "$J/measure.cpp" -o measure
time ./measure
clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic-errors -Isrc $flag $MDC_SRCS "$J/aux.cpp" -o aux
time ./aux
