#!/bin/bash
# From the project root. Provide a fresh W inside the PM scratch area, shared DE
# slice and cached SOFA tarball as absolute paths. Everything produced goes to W.
set -eu
: "${W:?new PM output directory}" "${DE:?path to slice}" "${SOFA:?path to cached tarball}"
PY=${PY:-python3}
export W VECLIB_MAXIMUM_THREADS=1
root=$PWD
P="$root/_analysis/23-probes/PM"
test "$(shasum -a 256 "$DE" | cut -d' ' -f1)" = e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b
test "$(shasum -a 256 "$SOFA" | cut -d' ' -f1)" = d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2
mkdir "$W"
# build.py edits the sources as measured, at 21337aa, and checks their digests.
git archive 21337aa -- src | tar -xf - -C "$W"
tar -xzf "$SOFA" -C "$W"
S="$W/sofa/20231011/c/src"
(
    cd "$S"
    for src in *.c; do
        if [ "$src" != t_sofa_c.c ]; then clang -std=c99 -O2 -w -I. -c "$src"; fi
    done
    ar rcs "$W/libsofa.a" *.o
    clang -I. -O2 t_sofa_c.c "$W/libsofa.a" -o "$W/test"
    "$W/test"
)
bash "$P/compile.sh"
cd "$W"
for name in ref events horizon check; do
    clang++ -std=c++17 -O2 -Isrc -I"$S" "$P/$name.cpp" src/moon/lunar_series.cpp opt/*.o libsofa.a -o "$name"
    "./$name" "$DE"
done
"$PY" -B "$P/check.py" "$root/tools/planets" "$DE"
clang++ -I. -Isrc -O3 -std=c++17 -dynamiclib "$P/fit.cpp" src/math/{frames,nutation,utils}.cpp -o fit.dylib
"$PY" -B "$P/fit.py"
"$PY" -B "$P/refine.py"
clang++ -std=c++17 -Isrc -O2 "$P/retime.cpp" src/moon/lunar_series.cpp opt/{frames,nutation,utils}.o -o retime
./retime > retime.bin
"$PY" -B "$P/retime.py"
names=(base raw direct range bias LT G11 fitLT mean nut5 nutB sec long tilt slow S5 I32 I96 SI
       P80 S80 A80 M80 F32 F128 F256 F384 F544 F736 M256 Q384 Q480 Q544 Q608 Q672 Q5 Q24 Q640 Rslow R256 portable)
more=(B128 B608 N30)
"$PY" -B "$P/build.py" build "${names[@]}"
"$PY" -B "$P/bench.py"
"$PY" -B "$P/build.py" build "${more[@]}"
"$PY" -B "$P/bench.py" "${more[@]}"
"$PY" -B "$P/build.py" run "${names[@]}" "${more[@]}"
clang++ -std=c++17 -O2 -Isrc "$P/lead.cpp" src/moon/Q672.cpp opt/*.o -o lead
./lead
for v in base Q608; do
    clang++ -std=c++17 -O2 -Isrc "$P/phase.cpp" "src/moon/$v.cpp" opt/*.o -o "$v-phase"
    "./$v-phase" "$v.ph" > "$v.polish"
done
clang++ -std=c++17 -Isrc -O2 -DEclipticGeoMoon=Candidate -DLunarArgumentCorrection=CandidateFit \
    -DCalcLunarSeries=CandidateSeries -c src/moon/Q608.cpp -o candidate.o
clang++ -std=c++17 -Isrc -I"$S" -O2 "$P/hourly.cpp" src/moon/lunar_series.cpp opt/*.o candidate.o libsofa.a -o hourly
./hourly "$DE"
"$PY" -B "$P/stats.py"
"$PY" -B "$P/report.py"
