# The diagnosis and ablation behind the core Sun-latitude fix (_analysis/16 section 19.2-19.3): the
# truncated Earth's latitude residual against DE441 per era; what an annual-only fit leaves, with its
# periodogram (-2000...-1500); and the fitted set with each row removed in turn.
# usage: python3 -I earth_latitude_study.py <dir with earth_helio_0..2.txt> (the inputs of tests/gen_de441_earth.py)
import math, sys
import numpy as np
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
series = t * (0.00227777722 * np.cos(3.41376620530 + 6283.07584999140 * t) + 0.00003805678 * np.cos(3.37063423795 + 12566.15169998280 * t))
dB = (np.arcsin(e[:, 2] / np.linalg.norm(e, axis=1)) - series) * 206264.806
N1 = 6283.07584999140; N2 = 2 * N1; F = 1739527262.8478 * 10 / 206264.80624709636
ERAS = [(-2000, -1500), (0, 500), (1500, 2500), (2020, 2030), (-2000, 3003)]

def fit(spec):
    cols = []
    for s, c in spec:
        cols += [t**s] if c == 0 else [t**s * np.cos(c * t), t**s * np.sin(c * t)]
    A = np.column_stack(cols)
    return dB - A @ np.linalg.lstsq(A, dB, rcond=None)[0]

def show(label, r):
    print('%-22s' % label + ' | '.join('%d..%d %.3f/%.3f' % (a, b, math.sqrt(np.mean(r[(yr >= a) & (yr < b)]**2)),
          np.max(np.abs(r[(yr >= a) & (yr < b)]))) for a, b in ERAS))

show('truncation alone', dB)
r = fit([(s, N1) for s in range(5)] + [(0, F)])
show('annual t^0..4 + F', r)
m = (yr >= -2000) & (yr < -1500); tt = t[m] * 365250.0; rr = r[m]
print('  its mean over -2000..-1500: %.2f"' % rr.mean())
rr = rr - rr.mean()
for period in (182.63, 121.75, 365.26, 27.21):
    w = 2 * math.pi * tt / period
    print('  periodogram at %7.2f d: %.2f"' % (period, 2 * math.hypot(np.mean(rr * np.cos(w)), np.mean(rr * np.sin(w)))))
CHOSEN = [(0, F), (1, 0), (2, N1), (2, 0), (2, N2), (3, N1), (3, 0)]
NAMES = ['F t^0', 'const t^1', 'yr t^2', 'const t^2', '2n t^2', 'yr t^3', 'const t^3']
show('chosen 7 rows', fit(CHOSEN))
for k, name in enumerate(NAMES):
    show('without ' + name, fit(CHOSEN[:k] + CHOSEN[k + 1:]))
show('with yr t^4, const t^4', fit(CHOSEN + [(4, N1), (4, 0)]))
