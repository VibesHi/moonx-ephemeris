#!/bin/bash
# DE441 heliocentric ICRF vectors at 6-hour steps (Mercury, Venus) in ten 50-year windows spread over the library domain
# (starting years -2000, -1500, ..., 2500), for the fast bodies: Mercury(1) Venus(2) EMB(3) Mars(4).
# Chebyshev compactness of these bodies is time-homogeneous (fixed orbital frequencies), so sizes
# measured on 10 x 50 years scale to the whole 5000-year domain by 10x.
set -u
OUT="$1"; mkdir -p "$OUT"
H='https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&VEC_TABLE=%271%27&OUT_UNITS=%27AU-D%27&CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD&REF_SYSTEM=%27ICRF%27&REF_PLANE=%27FRAME%27&CENTER=%27500@10%27'
for w in 0 1 2 3 4 5 6 7 8 9; do
  jd0=$(python3 -c "print('%.1f' % (2451545.0 + ($w * 500 - 4000) * 365.25 - 0.5))")
  jd1=$(python3 -c "print('%.1f' % ($jd0 + 18262.0))")
  for body in 1 2; do f="$OUT/win6h_${body}_$w.txt"
    [ -s "$f" ] || curl -sS -m 900 -o "$f" "$H&COMMAND=%27$body%27&START_TIME=%27JD$jd0%27&STOP_TIME=%27JD$jd1%27&STEP_SIZE=%276%20h%27"
  done
  echo "window $w JD $jd0..$jd1: $(for b in 1 2; do sed -n '/\$\$SOE/,/\$\$EOE/p' $OUT/win6h_${b}_$w.txt | grep -c '^ *[0-9]'; done | tr '\n' ' ')"
done
