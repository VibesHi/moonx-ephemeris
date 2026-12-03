"""Compare mdcPhaseInfo's illuminated fraction and mdcMoonEquatorial's RA/Dec with JPL Horizons
QUANTITIES='2,10' (apparent RA/Dec, Illu%), both sides at the same Terrestrial Time.

usage: python3 -I tests/horizons/horizons_illum_eq_compare.py <horizons_illum_eq_eval> <horizons.txt> [--by-century]

Residuals are ours - Horizons: illumination in percentage points, RA*cos(Dec) and Dec in arcseconds,
and the total direction difference in arcseconds. The fetch and the measured results are in README.md.
"""
import math
import subprocess
import sys


def read(path):
    rows, on, decimals = [], False, set()
    with open(path) as f:
        for line in f:
            if line.startswith('$$SOE'):
                on = True
                continue
            if line.startswith('$$EOE'):
                break
            if on:
                c = [x.strip() for x in line.split(',')]
                rows.append((float(c[0]), float(c[3]), float(c[4]), float(c[5])))
                decimals.add(len(c[5].split('.')[1]) if '.' in c[5] else 0)
    return rows, decimals


def stats(v):
    n = len(v)
    mean = sum(v) / n
    rms = math.sqrt(sum(x * x for x in v) / n)
    worst = max(v, key=abs)
    return n, mean, rms, worst


def main():
    exe, path = sys.argv[1], sys.argv[2]
    rows, dec_places = read(path)
    out = subprocess.run([exe], input='\n'.join('%.9f' % r[0] for r in rows), capture_output=True,
                         text=True, check=True).stdout.strip().splitlines()[1:]
    il, dra, ddec, sep, years = [], [], [], [], []
    for r, o in zip(rows, out):
        jd, ra_h, dec_h, illu_h = r
        _, illum, ra, dec, _ = (float(x) for x in o.split(','))
        il.append(illum * 100.0 - illu_h)
        d = (ra - ra_h + 180.0) % 360.0 - 180.0
        dra.append(d * math.cos(math.radians(dec_h)) * 3600.0)
        ddec.append((dec - dec_h) * 3600.0)
        sep.append(math.hypot(dra[-1], ddec[-1]))
        years.append(2000.0 + (jd - 2451545.0) / 365.25)
    print('Horizons Illu%% printed to %s decimals' % sorted(dec_places))
    for name, v, unit in (('illum (ours-JPL)', il, 'pp'), ('RA*cos(dec)', dra, '"'), ('Dec', ddec, '"'),
                          ('direction', sep, '"')):
        n, mean, rms, worst = stats(v)
        print('%-18s n=%d mean %+.5f RMS %.5f worst %+.5f %s' % (name, n, mean, rms, worst, unit))
    if '--by-century' in sys.argv:
        for c0 in range(1700, 2300, 100):
            idx = [i for i, y in enumerate(years) if c0 <= y < c0 + 100]
            f = lambda v: stats([v[i] for i in idx])
            print('%d: illum RMS %.5f pp worst %+.5f | RA RMS %.3f" | Dec RMS %.3f" worst %+.3f" | dir RMS %.3f"'
                  % (c0, f(il)[2], f(il)[3], f(dra)[2], f(ddec)[2], f(ddec)[3], f(sep)[2]))


main()
