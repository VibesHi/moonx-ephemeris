#!/bin/bash
# Build the accuracy sweeps: IAU SOFA from the pinned ZIP (validated with SOFA's own t_sofa_c),
# the library sources of this checkout, and every sweep program.
# Usage, from anywhere:  tools/accuracy/build.sh DATA OUT
#   DATA  the input directory filled by fetch.py (checked again here)
#   OUT   a build directory outside src/, for example build/accuracy/out
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/../.." && pwd)
DATA=$(cd "${1:?usage: build.sh DATA OUT}" && pwd)
mkdir -p "${2:?usage: build.sh DATA OUT}"
OUT=$(cd "$2" && pwd)
# One writer per directory. Leave no valid marker if a rebuild fails.
mkdir "$OUT/.building"
trap 'rmdir "$OUT/.building"' EXIT
: > "$OUT/sources.tsv"
cd "$ROOT"
sources=$(python3 -I -B tests/fingerprints.py snapshot accuracy_reference)
test -n "$sources"
python3 -I -B "$HERE/fetch.py" --verify "$DATA" reference

# IAU SOFA, compiled unchanged from the ZIP with the flags of SOFA's own makefile.
SOFA=$OUT/sofa
if [ ! -f "$SOFA/libsofa_c.a" ]; then
    mkdir -p "$SOFA/src"
    unzip -q -o -j "$DATA/sofa_c-20231011.zip" 'sofa/20231011/c/src/*' -d "$SOFA/src"
    (
        cd "$SOFA/src"
        for f in *.c; do clang -c -pedantic -Wall -O -I. "$f" -o "${f%.c}.o"; done
        ar rcs ../libsofa_c.a $(ls *.o | grep -v '^t_sofa_c\.o$')
        clang t_sofa_c.o ../libsofa_c.a -lm -o ../t_sofa_c
    )
fi
"$SOFA/t_sofa_c"

# The library, built once with the flags the published figures used (-O3, assertions on).
. tests/sources.sh
mkdir -p "$OUT/obj"
for f in $MDC_SRCS; do
    clang++ -std=c++17 -O3 -Isrc -c "$f" -o "$OUT/obj/${f##*/}.o"
done
clang++ -std=c++17 -O3 -I"$SOFA/src" -c "$HERE/src/reference.cpp" -o "$OUT/obj/reference.o"

# The CDS constellation files in one directory, J2000 boundaries decompressed.
mkdir -p "$OUT/cds"
cp "$DATA/cds/data.dat" "$DATA/cds/bound_18.dat" "$OUT/cds/"
gunzip -c "$DATA/cds/bound_20.dat.gz" > "$OUT/cds/bound_20.dat"

mkdir -p "$OUT/bin"
FLAGS=(-std=c++17 -O3 -I. -Isrc -I"$HERE/src" -I"$SOFA/src")
objects() { # the library and reference objects, except those named
    local f
    for f in "$OUT"/obj/*.o; do
        case " $* " in *" ${f##*/} "*) ;; *) echo "$f" ;; esac
    done
}
program() { # name [objects to leave out]: src/<name>.cpp linked with the library, reference, SOFA
    local name=$1
    shift
    clang++ "${FLAGS[@]}" "$HERE/src/$name.cpp" $(objects "$@") "$SOFA/libsofa_c.a" -o "$OUT/bin/$name"
}
for name in positions chiron ranges crossings octant_roots new_moons definitions sidereal_signs \
            local_events daily_grid site_45n rates stations ingresses nodes frame clocks houses \
            eclipse_census eclipses_api solar_edges almanac naoj_events relative right_ascension lunar_day_case \
            constellation_starts twilight moon_aspects annual_offsets apogee asteroids calendar phase_angle sign_intervals \
            moon_sun_angle moon_apsides planet_longitudes; do
    program "$name"
done
program local_sky core.cpp.o          # compiles the library's core.cpp itself
program continuous_events reference.o  # compiles reference.cpp itself
clang++ "${FLAGS[@]}" -shared -fPIC "$HERE/src/stress_roots.cpp" $(objects) "$SOFA/libsofa_c.a" \
    -o "$OUT/bin/stress_roots.so"
clang++ "${FLAGS[@]}" -shared -fPIC "$HERE/src/usno_bridge.cpp" $(objects reference.o) "$SOFA/libsofa_c.a" \
    -o "$OUT/bin/usno.so"
current=$(python3 -I -B tests/fingerprints.py snapshot accuracy_reference)
if [ "$current" != "$sources" ]; then
    echo "build.sh: sources changed during compilation" >&2
    exit 1
fi
printf '%s\n' "$sources" > "$OUT/.building/sources.tsv"
mv "$OUT/.building/sources.tsv" "$OUT/sources.tsv"
echo "build.sh: built in $OUT"
