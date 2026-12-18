#!/bin/bash
# Called from the project root. Use the same SOFA library as for validation.
set -euo pipefail
: "${T:?}" "${H:?}" "${S:?}" "${D:?}"
export PS_OUT="$T/solar" PM_OUT="$T/lunar" PS_DE="$D" VECLIB_MAXIMUM_THREADS=1
B=$PWD/_analysis/23-probes
J=$B/J
mkdir -p "$PS_OUT/src/sun" "$PM_OUT"
# Set VSOP87B_SUBSET to a local copy of the subset described in J-combined.md.
cp "${VSOP87B_SUBSET:-$J/VSOP87B.subset}" "$PS_OUT/VSOP87B.ear"
# PS parses the old Earth tables. Build both references from the same revision.
git archive 21337aa -- src | tar -xf - -C "$PM_OUT"
cp "$PM_OUT/src/sun/solar_series.cpp" "$PS_OUT/src/sun/"
"$S/t_sofa_c"
clang++ -O3 -std=c++17 -I"$H" "$J/rotation.cpp" "$S/libsofa_c.a" -o "$T/rotation"
"$T/rotation" > "$T/rot"
clang++ -O2 -std=c++17 -I"$PM_OUT/src" -I"$H" -shared "$B/PS/ref.cpp" \
  "$PM_OUT"/src/math/{frames,nutation,deltat}.cpp "$S/libsofa_c.a" -o "$PS_OUT/ref.dylib"
python3 -B "$J/train.py" sun
(
 cd "$PM_OUT"
 clang++ -O2 -std=c++17 -Isrc -I"$H" "$B/PM/ref.cpp" src/moon/lunar_series.cpp \
    src/math/{frames,nutation,utils}.cpp "$S/libsofa_c.a" -o ref
 ./ref "$D"
 clang++ -O3 -std=c++17 -Isrc -I. -dynamiclib "$B/PM/fit.cpp" src/math/{frames,nutation,utils}.cpp -o fit.dylib
 python3 -B "$J/train.py" moon
)
mkdir -p "$T/rebuilt"/{math,sun,moon}
python3 -B "$J/generate.py" "$T/rebuilt" 216 304 77 "$T/rot"
for f in sun/solar_fit.inc moon/lunar_fit.inc math/terms.inc math/origins.inc; do
    cmp "$T/rebuilt/$f" "$J/src/$f"
done
