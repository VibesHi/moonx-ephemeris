# The longitude half of the core Sun's DE441 corrections (_analysis/16 section 20): the truncated Earth's
# longitude against DE441 per era (the truncation read from src/sun/solar_series.cpp), candidate row sets,
# the chosen four rows with each removed in turn, and the periodogram of what the chosen set leaves.
# Use src/sun/solar_series.cpp from commit 21337aa for the kEarthLon0, kEarthLon1 and kEarthLon2 tables.
# usage (repo root): python3 -I _analysis/16-probes/earth_longitude_study.py <dir with earth_helio_0..2.txt>
import math, re, sys
import numpy as np
cpp = open('src/sun/solar_series.cpp').read()
def table(name):
    body = re.search(r'\b%s = \{\{(.*?)\}\};' % name, cpp, re.S).group(1)
    return [tuple(float(x) for x in m.groups()) for m in re.finditer(r'\{\s*([-\d.]+),\s*([-\d.]+),\s*([-\d.]+)\}', body)]
rows = {}
for i in range(3):
    body = open('%s/earth_helio_%d.txt' % (sys.argv[1], i)).read().split('$$SOE')[1].split('$$EOE')[0]
    for line in body.strip().splitlines():
        f = [x.strip() for x in line.split(',')]
        rows[float(f[0])] = [float(x) for x in f[2:5]]
jd = np.array(sorted(rows)); v = np.array([rows[k] for k in jd])
M = np.array([[1.0, 0.000000440360, -0.000000190919], [-0.000000479966, 0.917482137087, -0.397776982902],
              [0.0, 0.397776982902, 0.917482137087]])
e = np.linalg.solve(M, v.T).T
t = (jd - 2451545.0) / 365250.0; yr = 2000 + (jd - 2451545.0) / 365.25
lon = sum(t**s * sum(a * np.cos(b + c * t) for a, b, c in table(n)) for s, n in enumerate(['kEarthLon0', 'kEarthLon1', 'kEarthLon2']))
dL = ((np.arctan2(e[:, 1], e[:, 0]) - lon + math.pi) % (2 * math.pi) - math.pi) * 206264.806
N1 = 6283.07584999140; N2 = 2 * N1; N3 = 3 * N1; D = 1602961601.2090 * 10 / 206264.80624709636
ERAS = [(-2000, -1500), (-1000, -500), (0, 500), (1500, 2500), (2020, 2030), (-2000, 3003)]

def fit(spec):
    cols = []
    for s, c in spec:
        cols += [t**s] if c == 0 else [t**s * np.cos(c * t), t**s * np.sin(c * t)]
    A = np.column_stack(cols)
    return dL - A @ np.linalg.lstsq(A, dL, rcond=None)[0]

def show(label, r):
    print('%-26s' % label + ' | '.join('%d..%d %.2f/%.2f' % (a, b, math.sqrt(np.mean(r[(yr >= a) & (yr < b)]**2)),
          np.max(np.abs(r[(yr >= a) & (yr < b)]))) for a, b in ERAS))

for a, b in [(-2000, -1500), (-1000, -500), (0, 500), (1500, 2000), (2020, 2030)]:
    m = (yr >= a) & (yr < b)
    print('%6d..%-6d mean %+7.2f RMS %7.2f worst %7.2f' % (a, b, dL[m].mean(), math.sqrt(np.mean(dL[m]**2)), np.max(np.abs(dL[m]))))
show('slow t1-3', fit([(1, 0), (2, 0), (3, 0)]))
show('+ annual t1-3', fit([(1, 0), (2, 0), (3, 0), (1, N1), (2, N1), (3, N1)]))
show('+ semi-annual t1-2 (8)', fit([(1, 0), (2, 0), (3, 0), (1, N1), (2, N1), (3, N1), (1, N2), (2, N2)]))
CHOSEN = [(2, 0), (2, N2), (3, N1), (3, 0)]
NAMES = ['slow t^2', 'semi-annual t^2', 'annual t^3', 'slow t^3']
r = fit(CHOSEN)
show('chosen 4', r)
for k, name in enumerate(NAMES):
    show('without ' + name, fit(CHOSEN[:k] + CHOSEN[k + 1:]))
show('15 rows', fit([(0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (0, N1), (1, N1), (2, N1), (3, N1), (1, N2), (2, N2),
                     (3, N2), (2, N3), (0, D), (1, D)]))
for a, b in [(-2000, -1500), (1900, 2100)]:
    m = (yr >= a) & (yr < b); tt = t[m] * 365250.0; rr = r[m] - r[m].mean()
    freqs = np.linspace(1 / 4000.0, 1 / 20.5, 30000)
    P = np.array([np.mean(rr * np.cos(2 * math.pi * f * tt))**2 + np.mean(rr * np.sin(2 * math.pi * f * tt))**2 for f in freqs])
    seen = []
    for i in np.argsort(P)[::-1]:
        if all(abs(freqs[i] - x) > 3e-5 for x in seen):
            seen.append(freqs[i]); print('  %d..%d period %8.1f d  amplitude %.2f"' % (a, b, 1 / freqs[i], 2 * math.sqrt(P[i])))
        if len(seen) >= 4: break
