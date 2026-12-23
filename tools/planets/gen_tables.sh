#!/bin/bash
# Regenerate the packed planet data and its three goldens from JPL's DE441, compare them with the
# checkout byte for byte and record their sources (tests/fingerprints.py). Nothing is overwritten:
# where a file differs, review the new one, copy it in and run this again.
# Usage, from anywhere:  tools/planets/gen_tables.sh [SLICE]
#   SLICE  de441_rec125225_182977.bin, the file tools/accuracy/fetch.py also downloads. Without it the
#          470 MB are downloaded from JPL.
# Needs a little-endian host, clang++ and Python 3 with NumPy.
set -euo pipefail
[ $# -eq 0 ] || SLICE=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
cd "$(dirname "$0")/../.."
. tests/sources.sh
d=$(mktemp -d "${TMPDIR:-/tmp}/planet_tables.XXXXXX") || exit 1

# DE441, data records 125225..182977 of JPL's file (JD 979984.5 .. 2828080.5): 470 340 432 bytes.
# A file record is 8144 bytes and the file starts with two header records.
sha=e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b
bin=${SLICE:-$d/de441_rec125225_182977.bin}
if [ -z "${SLICE:-}" ]; then
    curl --fail -r 1019848688-1490189119 -o "$bin" \
        https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441
fi
printf '%s  %s\n' "$sha" "$bin" | shasum -a 256 -c -
source_note="Source: de441_rec125225_182977.bin (SHA-256 $sha)."

# The event tools, reading raw DE441 through the module's solvers.
jobs=()
for tool in gen_stations gen_ingresses; do
    # shellcheck disable=SC2086 # the source list is whitespace-separated paths
    clang++ -std=c++17 -O2 -DRAW_BACKEND -I. $MDC_CORE_SRCS src/planets/apparent.cpp \
        src/planets/stations.cpp tools/planets/ephemeris_raw.cpp "tools/planets/$tool.cpp" -o "$d/$tool" &
    jobs+=($!)
done
for job in "${jobs[@]}"; do wait "$job"; done

# Four independent files at once. The data cover the domain +- 2000 days. The event goldens cover
# eleven windows (TT JD), and the sign changes also 80 days around each of two near-boundary stations.
W=(990910.25 994562.75 1173170.00 1176822.50 1355795.00 1359447.50 1538420.00 1542072.50 1721045.00 1724697.50
   1903670.00 1907322.50 2086295.00 2089947.50 2268920.00 2272572.50 2451545.00 2458850.00 2634170.00 2637822.50
   2812777.25 2816429.75)
python3 -I -B tools/planets/gen_planets.py emit "$bin" "$d/planet_data.cpp" 988545.5 2818795.5 & jobs=($!)
python3 -I -B tools/planets/gen_planets.py golden "$bin" "$d/de441_planets.h" 990545.5 2816795.0 & jobs+=($!)
"$d/gen_stations" "$bin" "${W[@]}" --header "$source_note
// Windows (TT): 10 years from -1999, -1500, -1000, -500, 0, 500, 1000, 1500, 2500 and 2989, 20 from 2000." \
    > "$d/de441_stations.h" & jobs+=($!)
"$d/gen_ingresses" "$bin" "${W[@]}" 2387204.5 2387284.5 2782208.5 2782288.5 \
    --header "$source_note Windows: the eleven of de441_stations.h and 80 days around each of two \
near-boundary stations (Pluto 1823-12-15, 0.85 arcsec and Saturn 2905-06-09, 0.27 arcsec)." \
    > "$d/de441_ingress.h" & jobs+=($!)
for job in "${jobs[@]}"; do wait "$job"; done

differs=0
for pair in planet_data.cpp:src/planets/planet_data.cpp de441_planets.h:tests/goldens/de441_planets.h \
    de441_stations.h:tests/goldens/de441_stations.h de441_ingress.h:tests/goldens/de441_ingress.h; do
    cmp "$d/${pair%%:*}" "${pair#*:}" || { echo "  review, then: cp $d/${pair%%:*} ${pair#*:}"; differs=1; }
done
[ "$differs" -eq 0 ] || { echo "gen_tables: not recorded, because files differ from the checkout"; exit 1; }
python3 -I tests/fingerprints.py record planets_data --same "$d/planet_data.cpp" src/planets/planet_data.cpp \
    --same "$d/de441_planets.h" tests/goldens/de441_planets.h
python3 -I tests/fingerprints.py record planets_events --same "$d/de441_stations.h" tests/goldens/de441_stations.h \
    --same "$d/de441_ingress.h" tests/goldens/de441_ingress.h
echo "gen_tables: OK, all four files are identical (temporary files in $d)"
