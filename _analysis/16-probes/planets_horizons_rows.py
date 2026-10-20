#!/usr/bin/env python3
"""Every row of fetch_horizons_planets.sh's tables, one line each, for planets_horizons_check:
  kind (0 q31 apparent ecliptic of date, 1 q1 astrometric ICRF) NAIF JD(TT) angle1 angle2 (deg) distance (au)
usage: python3 -I planets_horizons_rows.py DIR > rows.txt"""
import os, sys

for kind, q in ((0, 'q31'), (1, 'q1')):
    for b in [1, 2, 4, 5, 6, 7, 8, 9]:
        raw = open(os.path.join(sys.argv[1], '%s_%d.txt' % (q, b))).read()
        for line in raw.split('$$SOE')[1].split('$$EOE')[0].strip().splitlines():
            f = [x.strip() for x in line.split(',')]
            print(kind, b, f[0], f[3], f[4], f[5])
