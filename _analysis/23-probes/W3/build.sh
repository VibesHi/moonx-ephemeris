#!/bin/bash
set -eu
W="${TMPDIR:?set TMPDIR to the directory containing p23 and de441}/p23/W3"
D=_analysis/23-probes/W3
mkdir -p "$W"
. tests/sources.sh
clang++ -O2 -std=c++17 -Isrc $MDC_SRCS "$D/public.cpp" -o "$W/normal"
"$W/normal" > "$W/api"
clang++ -O2 -std=c++17 -Isrc -DINSPECT_SHADOW ${MDC_SRCS/src\/astro\/eclipses.cpp/} "$D/public.cpp" -o "$W/public"
"$W/public" > "$W/inspected"
cmp "$W/api" "$W/inspected"
"$W/../sofa/build/t_sofa_c"
R=_analysis/23-probes/R
slice="$W/../../de441/de441_rec125225_182977.bin"
for app in "$R/test" "$D/reference"; do
    clang++ -O3 -std=c++17 -I"$R" -I"$W/../sofa/x/sofa/20231011/c/src" "$R/refchain.cpp" "$app.cpp" \
      "$W/../sofa/build/libsofa_c.a" -o "$W/${app##*/}"
done
"$W/test" "$slice"
"$W/reference" "$slice" > "$W/ref.new"
if test -f "$W/ref"; then
    cmp "$W/ref.new" "$W/ref"
else
    cp "$W/ref.new" "$W/ref"
fi
