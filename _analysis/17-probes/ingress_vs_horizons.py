"""The library's sign changes (gen_ingresses output, 1990-2050) against tests/goldens/horizons_ingress.h:
match by count, sign and direction; the longitude offset at each crossing (library minus Horizons,
= (t_Horizons - t_library) x rate) by era; and the residual after the frame model of _analysis/17
section 4.4. usage (repo root): python3 -I ingress_vs_horizons.py GEN_INGRESSES_OUTPUT"""
import sys, re, collections, math
SER = {0: 1, 1: 2, 3: 4, 4: 5, 5: 6, 6: 7, 7: 8, 8: 9, 9: 2002060}
NAMES = {1: 'Mercury', 2: 'Venus', 4: 'Mars', 5: 'Jupiter', 6: 'Saturn', 7: 'Uranus', 8: 'Neptune', 9: 'Pluto', 2002060: 'Chiron'}
GOLDEN = open('tests/goldens/horizons_ingress.h').read()
TEOP = float(re.search(r'kEopPredictionEndJd = ([\d.]+)', GOLDEN).group(1))  # Horizons' predictions end


def nut(jd):  # IAU 2000A minus IAU 1980 nutation in longitude, the Omega term (SOFA), arcsec
    om = math.radians(125.04455501 - 1934.1361849 * (jd - 2451545.0) / 36525.0)
    return -0.0068161 * math.sin(om) + 0.0033386 * math.cos(om)


def frame(t):  # library minus Horizons, arcsec: the equinox constant; after Horizons' predictions end,
    # its frozen frame lets IAU 1976 precession (0.29965"/century fast) and IAU 1980 nutation drift
    if t <= TEOP:
        return 0.047
    return 0.047 - (0.29965 / 36525.0) * (t - TEOP) + nut(t) - nut(TEOP)


ours = collections.defaultdict(list)
for l in open(sys.argv[1]):
    p = l.split()
    if 2447892.5 <= float(p[2]) < 2469807.5:
        ours[SER[int(p[1])]].append((float(p[2]), int(p[3]), int(p[4])))
hz = collections.defaultdict(list)
for m in re.finditer(r'\{(\d+), ([\d.]+), (\d+), (\d), (-?[\d.]+)\}', GOLDEN):
    hz[int(m.group(1))].append((float(m.group(2)), int(m.group(3)), int(m.group(4)), float(m.group(5))))
allt, allo = [], []
for b in NAMES:
    a, h = ours[b], hz[b]
    same = len(a) == len(h) and all((x[1], x[2]) == (y[1], y[2]) for x, y in zip(a, h))
    off = [(y[0] - x[0]) * y[3] for x, y in zip(a, h)]
    res = [o - frame(y[0]) for o, y in zip(off, h)]
    sec = sorted(abs(e / y[3] * 86400) for e, y in zip(res, h))
    allt += [y[0] for y in h]; allo += off
    print('%-8s n %3d same %-5s residual RMS %.4f" worst %.4f" time median %5.1f s worst %6.1f s'
          % (NAMES[b], len(a), same, math.sqrt(sum(e * e for e in res) / len(res)), max(abs(e) for e in res),
             sec[len(sec) // 2], sec[-1]))
for lo, hi in [(1990, 2000), (2000, 2010), (2010, 2020), (2020, 2027), (2027, 2030), (2030, 2035), (2035, 2040), (2040, 2045), (2045, 2050)]:
    v = [o for t, o in zip(allt, allo) if lo <= 2000 + (t - 2451545.0) / 365.25 < hi]
    mean = sum(v) / len(v)
    print('%d-%d n %4d mean offset %+.4f" RMS about it %.4f"' % (lo, hi, len(v), mean, math.sqrt(sum((x - mean) ** 2 for x in v) / len(v))))
