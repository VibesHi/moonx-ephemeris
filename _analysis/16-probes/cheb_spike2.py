# Spike (_analysis/16 §A, Pluto/outer-planet option P3): how large must a Chebyshev representation of
# DE441 heliocentric positions be to reach a given geocentric angular accuracy over the whole library
# domain (JD 990600.5..2817600.5, ~5000 yr)? Fit on even 10-day samples, test on odd (out-of-sample).
# Angular bound = max |dr| / (minimum geocentric distance in the domain), arcsec — conservative.
import sys, os, math
import numpy as np
from numpy.polynomial import chebyshev as C
S = sys.argv[1]; D = os.path.join(S, 'hzvec'); PFX = sys.argv[2]; BODIES = [int(b) for b in sys.argv[3].split(',')]
MIN_GEO_AU = {5: 3.9, 6: 7.9, 7: 17.2, 8: 28.7, 9: 28.5}     # conservative perigee distances
NAME = {5:'Jupiter',6:'Saturn',7:'Uranus',8:'Neptune',9:'Pluto'}
def load(body):
    rows = []
    for i in range(3):
        on = False
        for line in open(os.path.join(D, PFX + '_%d_%d.txt' % (body, i))):
            if line.startswith('$$SOE'): on = True; continue
            if line.startswith('$$EOE'): break
            if on:
                f = [x.strip() for x in line.split(',')]
                rows.append((float(f[0]), float(f[2]), float(f[3]), float(f[4])))
    a = np.array(sorted(set(rows)))
    return a[:,0], a[:,1:]
for body in BODIES:
    jd, xyz = load(body)
    t0, t1 = jd[0], jd[-1]
    print('%s: %d samples, JD %.1f..%.1f' % (NAME[body], len(jd), t0, t1))
    best = {}
    for L in (1600, 3200, 6400, 12800, 25600, 51200):
        nseg = int(math.ceil((t1 - t0) / L))
        for N in (5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 18):
            worst = 0.0
            for s in range(nseg):
                a, b = t0 + s * L, min(t0 + (s + 1) * L, t1)
                m = (jd >= a) & (jd <= b); x = (jd[m] - (a + b) / 2) / ((b - a) / 2); y = xyz[m]
                if len(x) < 2 * (N + 2): worst = float('inf'); break
                fit, test = slice(0, None, 2), slice(1, None, 2)
                for k in range(3):
                    c = C.chebfit(x[fit], y[fit, k], N)
                    worst = max(worst, np.max(np.abs(C.chebval(x[test], c) - y[test, k])))
            if not math.isfinite(worst): continue
            arc = worst * math.sqrt(3) / MIN_GEO_AU[body] * 206264.806
            kb = nseg * 3 * (N + 1) * 8 / 1024
            for tgt in (1.0, 0.5, 0.1, 0.02):
                if arc <= tgt and (tgt not in best or kb < best[tgt][0]): best[tgt] = (kb, L, N, arc)
    for tgt in (1.0, 0.5, 0.1, 0.02):
        if tgt in best:
            kb, L, N, arc = best[tgt]
            print('   <= %4.2f"  : %7.1f KB as doubles (%5.1f KB as float32 coeffs)  segment %5d d, degree %2d, measured bound %.3f"' % (tgt, kb, kb/2, L, N, arc))
