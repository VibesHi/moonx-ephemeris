#!/bin/bash
# Heliocentric ecliptic-J2000 position vectors (au, TDB) of the outer-planet barycentres from DE441,
# every 10 days over the library domain, in three spans per body (Horizons output-size limit).
set -u
OUT="$1"; mkdir -p "$OUT"
B='https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&CENTER=%27500@10%27&REF_PLANE=%27ECLIPTIC%27&REF_SYSTEM=%27ICRF%27&VEC_TABLE=%271%27&OUT_UNITS=%27AU-D%27&CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD'
SPANS=("990600.5 1599600.5" "1599600.5 2208600.5" "2208600.5 2817600.5")
for body in 5 6 7 8 9; do
  i=0
  for sp in "${SPANS[@]}"; do set -- $sp
    f="$OUT/vec_${body}_$i.txt"
    [ -s "$f" ] || curl -sS -m 600 -o "$f" "$B&COMMAND=%27$body%27&START_TIME=%27JD$1%27&STOP_TIME=%27JD$2%27&STEP_SIZE=%2710%20d%27"
    echo "body $body span $i rows $(sed -n '/\$\$SOE/,/\$\$EOE/p' "$f" | grep -c '^ *[0-9]')"; i=$((i+1))
  done
done
