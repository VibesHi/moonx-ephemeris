#!/bin/bash
# Run from the checkout. All probes read the shared reference files, write only to K/K5.
set -euo pipefail
export S="${S:?Set S to the p23 scratch directory}"
O=$S/K/K5
P=$PWD/_analysis/23-probes
D=$S/../de441/de441_rec125225_182977.bin
H=$S/sofa/x/sofa/20231011/c/src
export PYTHONDONTWRITEBYTECODE=1
. tests/sources.sh
build(){
    if [ "$1" = K5/frame ]; then
        # Match the vector sizes in W5's two loop comparisons, private copy only.
        sed 's/<oldCat.size()/<int(oldCat.size())/g' "$P/W5/catalog.h" > "$O/catalog.h"
    fi
    clang++ -O3 -std=c++17 -Isrc -I"$P/R" -I"$H" -I"$O" -I"$P/W5" "$P/$1.cpp" "$O"/obj/*.o "$S/sofa/build/libsofa_c.a" -o "$O/${1##*/}"
}
for group in "$@"; do
case $group in
init)
    "$S/sofa/build/t_sofa_c"
    shasum -a 256 "$D"
    mkdir -p "$O"/{obj,p23/W5}
    for path in de441 p23/R; do
        test -L "$O/$path" || ln -s "$S/../$path" "$O/$path"
    done
    for f in $MDC_SRCS "$P/R/refchain.cpp"; do
        clang++ -O3 -std=c++17 -Isrc -I"$H" -c "$f" -o "$O/obj/${f##*/}.o"
    done ;;
events)
    build A/timing
    python3 "$P/A/walk.py" "$O" "$D"
    python3 "$P/A/tables.py" "$O" > "$O/events.md" ;;
cycles)
    for name in rates cycles nodes; do
        build W5/$name
        "$O/$name" "$O" > "$O/$name.txt"
    done ;;
display)
    sed -e '1i\
#include "core.cpp"
' -e '/^double sid(double t)/,/^}/c\
double sid(double t){return mdc::core::HorizonFrame(t,0).local;}
' -e 's/check==km/std::abs(check-km)<.0001/' -e '/parallax reconstruction/c\
        put("H.rebuild",sep(ell,val.m)*DR2AS);
' "$P/W2/sky.cpp" > "$O/sky.cpp"
    clang++ -std=c++17 -O3 -Isrc -I"$P/R" -I"$H" -I"$P/W2" "$O/sky.cpp" \
        ${MDC_CORE_SRCS#src/core.cpp} "$O/obj/refchain.cpp.o" "$S/sofa/build/libsofa_c.a" -o "$O/sky"
    "$O/sky" "$D" "$S/W2" > "$O/h.stats"
    "$O/sky" "$D" daily > "$O/r.stats" ;;
clock)
    build W4/probe
    "$O/probe" > "$O/sofa.dat" ;;
positions)
    sed 's/if (r!=km)/if (std::abs(r-km)>.0001)/' "$P/R/measure.cpp" > "$O/positions.cpp"
    clang++ -O3 -std=c++17 -Isrc -I"$P/R" -I"$H" "$O/positions.cpp" "$O"/obj/*.o "$S/sofa/build/libsofa_c.a" -o "$O/positions"
    "$O/positions" "$D" 4 > "$O/positions.txt" ;;
phases)
    build W2/events
    "$O/events" "$S/W2" roots NASA > "$O/n.stats"
    "$O/events" "$S/W2" IMCCE > "$O/i.stats" ;;
usno)
    mkdir -p "$O/B"
    for path in "$S"/B/*.json; do test -L "$O/B/${path##*/}" || ln -s "$path" "$O/B/"; done
    clang++ -std=c++17 -O2 -Isrc -shared -fPIC "$P/B/bridge.cpp" "$O"/obj/*.o "$S/sofa/build/libsofa_c.a" -o "$O/B/mdc.so"
    python3 "$P/B/measure.py" "$O/B" ;;
calendar)
    sed '/auto m=at.apparent(301)/a\
        m.distKm=at.geometricMoon().distKm;
' "$P/W1/events.cpp" > "$O/grid.cpp"
    build K5/local
    TMPDIR="$O" "$O/local" "$D" > "$O/local.txt" ;;
meridian)
    build K5/meridian
    "$O/meridian" "$S/J" > "$O/meridian.txt" ;;
chiron)
    sed -e 's/double position(int body/Vec coordinates(int body/' \
        -e 's/return lon(mul(m,state(9,d,nullptr,t)));/abort();/' \
        -e 's/return lon(mul(m,app));/auto p0=mul(m,app);return {lon(p0),lat(p0),norm(ray)};/' \
        "$P/W5/common.h" > "$O/sky3.h"
    build K5/chiron
    "$O/chiron" "$S/.." > "$O/chiron.txt" ;;
relative)
    build K5/relative
    "$O/relative" > "$O/relative.txt"
    awk '{printf "%d %d %d %d %.12f\n",NR,$2,($3>=4?0:$3),($3==4),$4+64}' "$O/relative.txt" |
        "$O/timing" "$D" > "$O/relative-de.txt" ;;
ra)
    build K5/right_ascension
    PYTHONPATH="$P/D" python3 -c 'from compare import read, YEARS
for year in YEARS:
    for event in read(year,"tt")[1]:
        if event.k==6:print(event.b,event.stamp)' > "$O/stations.in"
    "$O/right_ascension" "$D" < "$O/stations.in" > "$O/ra.txt" ;;
ranges)
    build K5/ranges
    "$O/ranges" > "$O/ranges.txt" ;;
extended)
    build K5/frame
    "$O/frame" "$S/.." > "$O/frame.txt"
    build K5/ingress
    "$O/ingress" "$O" > "$O/ingress.txt"
    build K5/sidereal
    "$O/sidereal" "$D" > "$O/sidereal.txt" ;;
tables)
    build K5/checks
    "$O/checks" "$S/W2/roots.txt" > "$O/checks.txt"
    clang++ -O3 -std=c++17 -Isrc "$P/E/probe.cpp" "$O"/obj/*.o "$S/sofa/build/libsofa_c.a" -o "$O/houses"
    python3 "$P/E/compare.py" "$O/houses" "$O/houses.csv"
    python3 "$P/K5/dalton.py" "$O" > "$O/dalton.log" ;;
lists)
    build K5/almanac
    echo '-126230400000 0' | "$O/probe" seasons > "$O/seasons.dat"
    clang++ -O3 -std=c++17 -Isrc "$P/D/events.cpp" "$O"/obj/*.o "$S/sofa/build/libsofa_c.a" -o "$O/naoj"
    "$O/naoj" < "$S/D/years.txt" > "$O/ours.txt"
    python3 "$P/K5/publications.py" > "$O/published2.txt" ;;
eclipse)
    build W3/public
    "$O/public" > "$O/after.api"
    cmp "$O/after.api" "$S/K/K4/after.api" ;;
*) build "$group";;
esac
done
