#!/bin/bash
# Run from repository root with the shared p23 folder as argument.
set -euo pipefail
p=${1:?pass p23 path}
o="$p/A"
a=_analysis/23-probes/A
r=_analysis/23-probes/R
slice="$p/../de441/de441_rec125225_182977.bin"
sofa="$p/sofa/build/libsofa_c.a"
inc="$p/sofa/x/sofa/20231011/c/src"
mkdir -p "$o"
"$p/sofa/build/t_sofa_c"
clang++ -std=c++17 -O3 -I"$inc" "$r"/{refchain,test}.cpp "$sofa" -o "$o/test"
"$o/test" "$slice"
. tests/sources.sh
clang++ -O3 -std=c++17 -Isrc -I"$r" -I"$inc" $MDC_SRCS "$r/refchain.cpp" "$a/timing.cpp" "$sofa" -o "$o/timing"
python3 -B "$a/walk.py" "$o" "$slice"
bash "$a/horizon.sh" "$p"
python3 -B "$a/planets.py" "$o" "$slice" > "$o/planets.md"
python3 -B "$a/tables.py" "$o" > "$o/events.md"
