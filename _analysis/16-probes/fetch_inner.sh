#!/bin/bash
# DE441 barycentric (SSB) ecliptic-J2000 vectors, 1-day step, 1750-2250, for the bodies a JPL-faithful
# geocentric chain needs at short period: Mercury(1) Venus(2) Earth-Moon barycentre(3) Mars(4) Sun(10).
# And the Earth's heliocentric ICRF-equatorial vector (399 from 500@10), 10-day step, whole domain,
# to measure the library's own Earth (src/sun/solar_series.cpp) against DE441.
set -u
OUT="$1"; mkdir -p "$OUT"
H='https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&VEC_TABLE=%271%27&OUT_UNITS=%27AU-D%27&CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD&REF_SYSTEM=%27ICRF%27'
SPANS=("2360000.5 2420866.5" "2420866.5 2481733.5" "2481733.5 2542600.5")
for body in 1 2 3 4 10; do i=0
  for sp in "${SPANS[@]}"; do set -- $sp; f="$OUT/inner_${body}_$i.txt"
    [ -s "$f" ] || curl -sS -m 600 -o "$f" "$H&CENTER=%27500@0%27&REF_PLANE=%27ECLIPTIC%27&COMMAND=%27$body%27&START_TIME=%27JD$1%27&STOP_TIME=%27JD$2%27&STEP_SIZE=%271%20d%27"
    i=$((i+1)); done
  echo "inner body $body: $(cat $OUT/inner_${body}_*.txt | sed -n '/\$\$SOE/,/\$\$EOE/p' | grep -c '^ *[0-9]') rows"
done
SPW=("990600.5 1599600.5" "1599600.5 2208600.5" "2208600.5 2817600.5"); i=0
for sp in "${SPW[@]}"; do set -- $sp; f="$OUT/earth_helio_$i.txt"
  [ -s "$f" ] || curl -sS -m 600 -o "$f" "$H&CENTER=%27500@10%27&REF_PLANE=%27FRAME%27&COMMAND=%27399%27&START_TIME=%27JD$1%27&STOP_TIME=%27JD$2%27&STEP_SIZE=%2710%20d%27"
  i=$((i+1)); done
echo "earth helio: $(cat $OUT/earth_helio_*.txt | sed -n '/\$\$SOE/,/\$\$EOE/p' | grep -c '^ *[0-9]') rows"
