"""How many bytes would Ceres, Pallas, Juno and Vesta cost in the planets module's own packed Chebyshev format?

Reads daily barycentric ICRF vectors (JPL Horizons, 1900-01-01 .. 2100-01-01 TDB, the same request
tools/planets/fetch_horizons_chiron.sh makes for Chiron), fits each body with the Chebyshev
least-squares and rounding of tools/planets/gen_planets.py (fit_chiron) and prints the cheapest
(segment length, degree) that meets the module's tolerance rule 0.5 * 1" * d_min * scale (the rule the
inner planets use, scale 1, and the tighter scale Chiron uses for stations and sign changes).
Bytes for 1600-2500 are the 1900-2100 figure times 328 719 / 73 049 days (the orbits repeat; not a fit).
Run from the repository root's tools/planets directory on sys.path:  python3 -I asteroid_fit_study.py DIR
"""
import math, os, sys
import numpy as np
from numpy.polynomial import chebyshev as cheb
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(here, '..', '..', 'tools', 'planets'))
import gen_planets as g

def read(path):
    rows = {}
    for line in open(path, 'rb').read().decode('ascii').split('$$SOE')[1].split('$$EOE')[0].strip().splitlines():
        f = [x.strip() for x in line.split(',')]
        rows[float(f[0])] = (float(f[2]), float(f[3]), float(f[4]))
    jd = np.array(sorted(rows))
    assert np.all(np.diff(jd) == 1.0)
    return jd, np.array([rows[j] for j in jd])

def fit(jd, pos, length, degree, tol):
    nseg = int(math.ceil((jd[-1] - jd[0]) / length))
    quantum = 0.25 * tol / (degree + 1)
    ints = np.empty((nseg, 3, degree + 1), dtype=np.int64)
    worst = 0.0
    for s in range(nseg):
        a = jd[0] + s * length
        m = (jd >= a) & (jd <= a + length)
        v = cheb.chebvander(2.0 * (jd[m] - a) / length - 1.0, degree)
        c = np.linalg.lstsq(v, pos[m], rcond=None)[0]
        q = np.round(c / quantum).astype(np.int64)
        ints[s] = q.T
        worst = max(worst, float(np.linalg.norm(v @ (q * quantum) - pos[m], axis=1).max()))
    return ints, worst

DMIN = 0.95  # au, below every body's closest approach to Earth (Juno's is about 1): conservative
names = {1: 'Ceres', 2: 'Pallas', 3: 'Juno', 4: 'Vesta'}
d = sys.argv[1]
span = 73049.0
full = 328719.0
print("tolerance = 0.5 * 1 arcsec * %.2f au * scale" % DMIN)
total = {1.0: 0, 0.1: 0}
for k in sorted(names):
    jd, pos = read(os.path.join(d, 'vec_%d.txt' % k))
    for scale in (1.0, 0.1):
        tol = 0.5 * g.EPS_ARCSEC * g.ARCSEC * DMIN * scale
        best = None
        for length in (32, 48, 64, 96, 128, 192, 256, 384, 512):
            for degree in range(6, 17):
                ints, worst = fit(jd, pos, length, degree, tol)
                if worst <= tol:
                    nbytes = ints.shape[0] * 3 * sum(g.widths(ints)) // 8
                    if best is None or nbytes < best[0]:
                        best = (nbytes, length, degree, worst)
                    break
        nbytes, length, degree, worst = best
        est = nbytes * full / span
        total[scale] += est
        print("%-6s scale %.1f: segment %3d d degree %2d  %7d bytes for 1900-2100  -> about %7d bytes for 1600-2500   worst %.2e au (%.4f arcsec at %.2f au)"
              % (names[k], scale, length, degree, nbytes, est, worst, worst / DMIN / g.ARCSEC, DMIN))
print("four bodies, 1600-2500: scale 1 about %d bytes, scale 0.1 about %d bytes; Chiron today 19968 bytes" % (total[1.0], total[0.1]))
