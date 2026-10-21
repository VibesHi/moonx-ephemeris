#!/bin/bash
# Fetch JPL Horizons' hourly apparent ecliptic longitude of date (quantity 31) for the sign-change
# goldens (tests/gen_horizons_ingress.py, _analysis/17): Mercury..Pluto (NAIF 1 2 4..9) and 2060 Chiron,
# 1989-12-30 .. 2050-01-03 TT, in 2 500-day pieces (Horizons answers ~68 000 rows per request):
#   q31h_<NAIF or 2060>_<piece>.txt
# Horizons is TLS-blocked in the development sandbox: run it unsandboxed. usage: fetch DIR (empty)
set -euo pipefail
out=$1
[ -d "$out" ] || { echo "no dir $out"; exit 1; }
api='https://ssd.jpl.nasa.gov/api/horizons.api'
fetch() { # command start stop file
  curl --fail --silent --show-error --get "$api" \
    --data-urlencode "format=text" --data-urlencode "EPHEM_TYPE=OBSERVER" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TIME_TYPE='TT'" --data-urlencode "QUANTITIES='31'" --data-urlencode "ANG_FORMAT=DEG" \
    --data-urlencode "CSV_FORMAT=YES" --data-urlencode "EXTRA_PREC=YES" --data-urlencode "CAL_FORMAT=JD" \
    --data-urlencode "COMMAND='$1'" --data-urlencode "START_TIME='JD $2'" --data-urlencode "STOP_TIME='JD $3'" \
    --data-urlencode "STEP_SIZE='1 h'" -o "$out/$4"
  grep -q '\$\$SOE' "$out/$4" || { echo "no table in $4"; head -40 "$out/$4"; exit 1; }
}
for b in 1 2 4 5 6 7 8 9 2060; do
  cmd=$b
  [ "$b" = 2060 ] && cmd='2060;'
  piece=0
  for start in 2447890.5 2450390.5 2452890.5 2455390.5 2457890.5 2460390.5 2462890.5 2465390.5 2467890.5; do
    stop=$(awk -v s="$start" 'BEGIN { e = s + 2500; if (e > 2469809.5) e = 2469809.5; printf "%.1f", e }')
    fetch "$cmd" "$start" "$stop" "q31h_${b}_${piece}.txt"
    piece=$((piece + 1))
  done
  echo "body $b ok"
done
