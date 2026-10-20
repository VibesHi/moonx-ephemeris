#!/bin/bash
# DE441 heliocentric ICRF-equatorial vectors (au, TDB), every 10 days over the library domain, for the
# bodies VSOP87A/VSOP2013 are compared against: Mercury(1) Venus(2) EMB(3) Earth(399) Mars(4)
# Jupiter(5) Saturn(6) Uranus(7) Neptune(8) Pluto(9). Three spans per body (Horizons output limit).
set -u
OUT="$1"; mkdir -p "$OUT"
H='https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&VEC_TABLE=%271%27&OUT_UNITS=%27AU-D%27&CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD&REF_SYSTEM=%27ICRF%27&REF_PLANE=%27FRAME%27&CENTER=%27500@10%27'
SPW=("990600.5 1599600.5" "1599600.5 2208600.5" "2208600.5 2817600.5")
for body in 1 2 3 399 4 5 6 7 8 9; do i=0
  for sp in "${SPW[@]}"; do set -- $sp; f="$OUT/helio_${body}_$i.txt"
    [ -s "$f" ] || curl -sS -m 900 -o "$f" "$H&COMMAND=%27$body%27&START_TIME=%27JD$1%27&STOP_TIME=%27JD$2%27&STEP_SIZE=%2710%20d%27"
    i=$((i+1)); done
  echo "helio $body: $(cat $OUT/helio_${body}_*.txt | sed -n '/\$\$SOE/,/\$\$EOE/p' | grep -c '^ *[0-9]') rows"
done
