#!/bin/bash
# Horizons fetch for the Phase 0/1 planet measurement (_analysis/16). Barycentres 1..9 (DE441 full span).
set -u
OUT="$1"; mkdir -p "$OUT"
B='https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=OBSERVER&CENTER=%27500@399%27&TIME_TYPE=%27TT%27&ANG_FORMAT=DEG&CSV_FORMAT=YES&EXTRA_PREC=YES&CAL_FORMAT=JD'
for body in 1 2 4 5 6 7 8 9; do
  # narrow: apparent ecliptic of date (the chart's frame) + range, daily 2020-2030
  [ -s "$OUT/narrow_$body.txt" ] || curl -sS -m 300 -o "$OUT/narrow_$body.txt" \
    "$B&COMMAND=%27$body%27&START_TIME=%272020-01-01%27&STOP_TIME=%272030-01-01%27&STEP_SIZE=%271%20d%27&QUANTITIES=%2731,20%27"
  # wide: astrometric ICRF RA/Dec (no precession/nutation model enters) + range, every 100 d over the domain
  [ -s "$OUT/wide_$body.txt" ] || curl -sS -m 600 -o "$OUT/wide_$body.txt" \
    "$B&COMMAND=%27$body%27&START_TIME=%27JD990600.5%27&STOP_TIME=%27JD2816700.5%27&STEP_SIZE=%27100%20d%27&QUANTITIES=%271,20%27"
  echo "body $body: narrow $(grep -c '^ *[0-9]' "$OUT/narrow_$body.txt" 2>/dev/null) wide $(grep -c '^ *[0-9]' "$OUT/wide_$body.txt" 2>/dev/null)"
done
# the London sample chart's instant (charts_probe.cpp), all bodies incl. Sun/Moon, apparent of date
for body in 10 301 1 2 4 5 6 7 8 9 199 299 499 599 699 799 899 999; do
  [ -s "$OUT/sample_$body.txt" ] || curl -sS -m 60 -o "$OUT/sample_$body.txt" \
    "${B/TIME_TYPE=%27TT%27/TIME_TYPE=%27UT%27}&COMMAND=%27$body%27&TLIST=%272448946.833333333%27&QUANTITIES=%2731,20%27"
done
echo done
