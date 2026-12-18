#!/bin/bash
# Fetch JPL Horizons geocentric tables for the planets module's goldens:
#   q31_<NAIF>.txt  apparent ecliptic of date + distance, EOP era 1962-2026 (Horizons' frame is measured there)
#   q1_<NAIF>.txt   astrometric ICRF RA/Dec + distance, the whole domain -1999..+2999 (frame-free)
# Read by tests/gen_horizons_planets.py.
# usage: tests/fetch_horizons_planets.sh DIR   (an empty directory; needs network access to ssd.jpl.nasa.gov)
set -euo pipefail
out=$1
[ -d "$out" ] || { echo "no dir $out"; exit 1; }
api='https://ssd.jpl.nasa.gov/api/horizons.api'
fetch() { # body quantities start stop step file
  curl --fail --silent --show-error --get "$api" \
    --data-urlencode "format=text" --data-urlencode "EPHEM_TYPE=OBSERVER" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TIME_TYPE='TT'" --data-urlencode "QUANTITIES='$2'" --data-urlencode "ANG_FORMAT=DEG" \
    --data-urlencode "CSV_FORMAT=YES" --data-urlencode "EXTRA_PREC=YES" --data-urlencode "CAL_FORMAT=JD" \
    --data-urlencode "COMMAND='$1'" --data-urlencode "START_TIME='$3'" --data-urlencode "STOP_TIME='$4'" \
    --data-urlencode "STEP_SIZE='$5'" -o "$out/$6"
  grep -q '\$\$SOE' "$out/$6" || { echo "no table in $6"; head -40 "$out/$6"; exit 1; }
}
for b in 1 2 4 5 6 7 8 9; do
  fetch $b '31,20' 'JD 2437700.5' 'JD 2461330.5' '5 d' "q31_$b.txt"
  fetch $b '1,20' 'JD 990600.5' 'JD 2816700.5' '97 d' "q1_$b.txt"
  echo "body $b ok"
done
