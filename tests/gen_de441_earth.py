#!/usr/bin/env python3
"""Fit the core Earth's latitude and longitude corrections to JPL DE441, print their rows for
src/sun/solar_series.cpp, and regenerate tests/goldens/de441_earth.h (_analysis/16 sections 19-20).

The core Sun is the Earth's heliocentric position from a 51-term VSOP87 truncation. Its latitude
series keeps only two t^1 terms, so far from J2000 the Earth drifts off the ecliptic (+288" at -2000,
_analysis/16 section 0.5), and its longitude drifts too (-31.7" mean at -2000...-1500). This script
measures both against DE441, in the series' own frame (the inverse of VsopRotate), with the truncation
read from src/sun/solar_series.cpp itself, and fits the missing part as rows of the series' own form,
A t^s cos(B + C t), t in Julian millennia, at frequencies fixed in advance:
  C = 0    slow terms, t^1 ... t^3;
  C = n    the Earth's mean motion, 6283.07584999140 rad per millennium (the series' own value);
  C = 2n   its double, 12566.15169998280 (the series' own value);
  C = F    the Moon's argument of latitude, 1739527262.8478"/century (IERS Conventions 2010,
           eq. 5.43): the Earth's monthly wobble about the Earth-Moon barycentre.
Amplitudes and phases are a linear least-squares fit; nothing else is tuned.

Input: JPL Horizons heliocentric Earth (399 from 500@10), DE441, ICRF, geometric, AU, TDB, 10-day step
over JD 990600.5 ... 2817600.5 (years -2000 ... +3002), three files (checksums pinned below), from
  https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&VEC_TABLE='1'
  &OUT_UNITS='AU-D'&CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD&REF_SYSTEM='ICRF'&REF_PLANE='FRAME'
  &CENTER='500@10'&COMMAND='399'&START_TIME='JD<a>'&STOP_TIME='JD<b>'&STEP_SIZE='10 d'
for (a, b) = (990600.5, 1599600.5), (1599600.5, 2208600.5), (2208600.5, 2817600.5), saved as
earth_helio_0.txt, earth_helio_1.txt, earth_helio_2.txt (Horizons is TLS-blocked in the development
sandbox: fetch unsandboxed). The golden keeps every 100th epoch and every epoch of 2020-2030.
Needs numpy. Run from the repo root: python3 -I tests/gen_de441_earth.py <dir with the three files>"""
import hashlib, math, os, re, sys
import numpy as np

PIN = {'earth_helio_0.txt': 'e24afab72f5d95fced06c2eaee06d497ed725509f4f4b22f7fb563b647ba15b6',
       'earth_helio_1.txt': '2494187d6a24d2f4e4ca4df2c5e43cce3a90314fd3ceab0cae53f185f0c2dc57',
       'earth_helio_2.txt': '7cf93cf62188c5d3629f0356b4b7f6cd0ac2be3a72441233a3c7a66c0e6560ba'}
ARCSEC = 206264.80624709636
N1, N2 = 6283.07584999140, 12566.15169998280
F = 1739527262.8478 * 10.0 / ARCSEC
# (power s, frequency C) of each fitted row, in the order the C++ tables list them.
LAT_ROWS = [(0, F), (1, 0.0), (2, N1), (2, 0.0), (2, N2), (3, N1), (3, 0.0)]
LON_ROWS = [(2, 0.0), (2, N2), (3, N1), (3, 0.0)]
MODERN = (2458849.5, 2462503.5)  # 2020-01-01 ... 2030-01-01

src = sys.argv[1]
text = {}
for fn, want in PIN.items():
    raw = open(os.path.join(src, fn), 'rb').read()
    got = hashlib.sha256(raw).hexdigest()
    assert got == want, '%s checksum mismatch: %s' % (fn, got)
    text[fn] = raw.decode('ascii')
rows = {}
for fn in sorted(PIN):
    body = text[fn].split('$$SOE')[1].split('$$EOE')[0]
    for line in body.strip().splitlines():
        f = [x.strip() for x in line.split(',')]
        rows[f[0]] = (f[2], f[3], f[4])  # the spans share their boundary epoch: keyed, kept once
keys = sorted(rows, key=float)
jd = np.array([float(k) for k in keys])
v = np.array([[float(x) for x in rows[k]] for k in keys])

# ICRF -> the series' frame: the inverse of VsopRotate (src/sun/solar_series.cpp).
M = np.array([[1.0, 0.000000440360, -0.000000190919],
              [-0.000000479966, 0.917482137087, -0.397776982902],
              [0.0, 0.397776982902, 0.917482137087]])
e = np.linalg.solve(M, v.T).T
t = (jd - 2451545.0) / 365250.0
yr = 2000.0 + (jd - 2451545.0) / 365.25

# The truncation, read from the source: Sum_s t^s Sum_i A cos(B + C t) per coordinate.
cpp = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'sun', 'solar_series.cpp')).read()
def table(name, count):
    body = re.search(r'\b%s = \{\{(.*?)\}\};' % name, cpp, re.S).group(1)
    rows = [tuple(float(x) for x in m.groups())
            for m in re.finditer(r'\{\s*([-\d.]+),\s*([-\d.]+),\s*([-\d.]+)\}', body)]
    assert len(rows) == count, (name, len(rows))
    return rows
def series(powers):
    return sum(t**s * sum(a * np.cos(b + c * t) for a, b, c in rows) for s, rows in enumerate(powers))
lon_series = series([table('kEarthLon0', 28), table('kEarthLon1', 3), table('kEarthLon2', 1)])
lat_series = series([[], table('kEarthLat1', 2)])
lat_resid = np.arcsin(e[:, 2] / np.linalg.norm(e, axis=1)) - lat_series
lon_resid = (np.arctan2(e[:, 1], e[:, 0]) - lon_series + math.pi) % (2 * math.pi) - math.pi

def fit(name, rows, resid):
    cols = []
    for s, c in rows:
        cols += [t**s] if c == 0.0 else [t**s * np.cos(c * t), t**s * np.sin(c * t)]
    A = np.column_stack(cols)
    coef, *_ = np.linalg.lstsq(A, resid, rcond=None)
    after = resid - A @ coef
    print('// %s rows A t^s cos(B + C t): amplitude A (rad), phase B (rad), frequency C (rad/millennium)' % name)
    k = 0
    for s, c in rows:
        if c == 0.0:
            amp, ph = coef[k], 0.0
            k += 1
        else:
            a, b = coef[k], coef[k + 1]
            amp, ph = math.hypot(a, b), math.atan2(-b, a) % (2 * math.pi)
            k += 2
        print('t^%d: {%.14f, %.11f, %.11f},' % (s, amp, ph, c))
    print('%-14s %12s %12s' % ('era', 'before RMS"', 'after RMS/worst"'))
    for b0, b1 in [(-2000, -1500), (-1500, -1000), (-1000, -500), (-500, 0), (0, 500), (500, 1000),
                   (1000, 1500), (1500, 2000), (2000, 2500), (2500, 3003), (2020, 2030)]:
        m = (yr >= b0) & (yr < b1)
        print('%6d..%-6d %12.3f %10.3f/%.3f' % (b0, b1, math.sqrt(np.mean(resid[m]**2)) * ARCSEC,
              math.sqrt(np.mean(after[m]**2)) * ARCSEC, np.max(np.abs(after[m])) * ARCSEC))

fit('latitude', LAT_ROWS, lat_resid)
fit('longitude', LON_ROWS, lon_resid)

keep = [k for i, k in enumerate(keys) if i % 100 == 0 or MODERN[0] <= float(k) < MODERN[1]]
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'goldens', 'de441_earth.h')
with open(out, 'w') as f:
    f.write('// GENERATED by tests/gen_de441_earth.py from JPL DE441 (Horizons heliocentric Earth, 399 from\n'
            '// 500@10, ICRF, geometric, TDB; checksums in the script). Do not edit. Every 100th epoch of a\n'
            '// 10-day grid over years -2000 ... +3002, and every epoch of 2020-2030.\n'
            '// Columns: JD (TDB); x, y, z (au), as Horizons prints them.\n'
            '#pragma once\n\nnamespace de441_earth\n{\n'
            'struct Row { double jdTdb, x, y, z; };\n// clang-format off\nconstexpr Row kRows[] = {\n')
    for k in keep:
        f.write('    {%s, %s, %s, %s},\n' % ((k,) + rows[k]))
    f.write('};\n// clang-format on\n} // namespace de441_earth\n')
print('wrote %s (%d rows of %d)' % (out, len(keep), len(keys)))
