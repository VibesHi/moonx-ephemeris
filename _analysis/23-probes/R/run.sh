#!/bin/bash
# Run from the repository root. Build products and raw output stay in p23/R.
set -euo pipefail
p=${1:?pass the p23 path}
out="$p/R"
r=_analysis/23-probes/R
slice="$p/../de441/de441_rec125225_182977.bin"
sofa="$p/sofa/build/libsofa_c.a"
mkdir -p "$out"
"$p/sofa/build/t_sofa_c"
. tests/sources.sh
cxx=(clang++ -O3 -std=c++17 -I"$p/sofa/x/sofa/20231011/c/src")
"${cxx[@]}" "$r/refchain.cpp" "$r/test.cpp" "$sofa" -o "$out/test"
"$out/test" "$slice"
python3 -B "$r/fetch.py" "$out"
for app in check measure; do
    "${cxx[@]}" -Isrc $MDC_SRCS "$r/refchain.cpp" "$r/$app.cpp" "$sofa" -o "$out/$app"
done
for id in 301 10 1 2 4 5 6 7 8 9; do
    for era in modern wide; do
        "$out/check" "$slice" "$id" "$out/$era$id.txt" > "$out/$era$id.res"
    done
done
for f in first chiron last; do
    "$out/check" "$slice" 2002060 "$out/$f.txt" > "$out/$f.res"
done
"$out/measure" "$slice" 4 > "$out/quarters"
"$out/measure" "$slice" 1 > "$out/daily"
python3 -B "$r/tables.py" "$out" > "$out/tables.md"
