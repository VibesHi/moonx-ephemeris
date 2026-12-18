#!/bin/bash
# JPL Horizons, 2060 Chiron (small-body solution JPL#171), for the planets module's Chiron series:
#   vec_<k>.txt   barycentric ICRF positions, au, TDB, daily, 1600-01-01 .. 2500-01-01 in five chunks
#   q1.txt        astrometric ICRF RA/Dec + distance, every 97 d over the span
#   q31.txt       apparent ecliptic of date + distance, 1962-2026 every 5 d
#   q31h_<w>.txt  apparent ecliptic of date, hourly, three windows (stations)
# Read by tools/planets/gen_planets.py chiron (the vectors) and tests/gen_horizons_chiron.py (all files).
# usage: tools/planets/fetch_horizons_chiron.sh DIR   (an empty directory; needs network access to ssd.jpl.nasa.gov)
set -euo pipefail
out=$1
[ -d "$out" ] || { echo "no dir $out"; exit 1; }
api='https://ssd.jpl.nasa.gov/api/horizons.api'
common=(--data-urlencode "format=text" --data-urlencode "COMMAND='2060;'" --data-urlencode "CSV_FORMAT=YES" --data-urlencode "CAL_FORMAT=JD")
vec() { # start stop file
  curl --fail --silent --show-error --get "$api" "${common[@]}" --data-urlencode "EPHEM_TYPE=VECTORS" \
    --data-urlencode "CENTER='500@0'" --data-urlencode "REF_PLANE='FRAME'" --data-urlencode "REF_SYSTEM='ICRF'" \
    --data-urlencode "OUT_UNITS='AU-D'" --data-urlencode "VEC_TABLE='1'" --data-urlencode "VEC_CORR='NONE'" \
    --data-urlencode "TIME_TYPE='TDB'" --data-urlencode "START_TIME='$1'" --data-urlencode "STOP_TIME='$2'" \
    --data-urlencode "STEP_SIZE='1 d'" -o "$out/$3"
  grep -q '\$\$SOE' "$out/$3" || { echo "no table in $3"; head -40 "$out/$3"; exit 1; }
}
obs() { # quantities start stop step file
  curl --fail --silent --show-error --get "$api" "${common[@]}" --data-urlencode "EPHEM_TYPE=OBSERVER" \
    --data-urlencode "CENTER='500@399'" --data-urlencode "TIME_TYPE='TT'" --data-urlencode "QUANTITIES='$1'" \
    --data-urlencode "ANG_FORMAT=DEG" --data-urlencode "EXTRA_PREC=YES" --data-urlencode "START_TIME='$2'" \
    --data-urlencode "STOP_TIME='$3'" --data-urlencode "STEP_SIZE='$4'" -o "$out/$5"
  grep -q '\$\$SOE' "$out/$5" || { echo "no table in $5"; head -40 "$out/$5"; exit 1; }
}
# 328 719 days in five chunks; each chunk repeats the next one's first day (dropped when read).
vec 'JD 2305447.5' 'JD 2371191.5' vec_1.txt
vec 'JD 2371191.5' 'JD 2436935.5' vec_2.txt
vec 'JD 2436935.5' 'JD 2502679.5' vec_3.txt
vec 'JD 2502679.5' 'JD 2568423.5' vec_4.txt
vec 'JD 2568423.5' 'JD 2634166.5' vec_5.txt
echo vectors ok
obs '1,20' 'JD 2305448.5' 'JD 2634165.5' '97 d' q1.txt
obs '31,20' 'JD 2437700.5' 'JD 2461330.5' '5 d' q31.txt
obs '31' 'JD 2305448.5' 'JD 2308278.5' '1 h' q31h_1600.txt
obs '31' 'JD 2458484.5' 'JD 2461314.5' '1 h' q31h_2019.txt
obs '31' 'JD 2631335.5' 'JD 2634165.5' '1 h' q31h_2492.txt
echo observer ok
