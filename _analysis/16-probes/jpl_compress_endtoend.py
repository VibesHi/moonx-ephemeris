# End-to-end check of the compressed JPL representation (jpl_compress.py --kepler, 1" configuration):
# Venus as seen from the Earth-Moon barycentre, both reconstructed from their ROUNDED Chebyshev
# coefficients (DE441 minus JPL's approximate orbit), vs DE441's own geocentric direction, every day of a
# modern (2000-2050) and an ancient (-2000..-1950) window. Venus at inferior conjunction (0.26 au) is the
# most demanding geocentric case. Configurations as selected at 1": Venus 256 d / degree 12, EMB 512 d / 17.
import sys, glob, os
import numpy as np
from numpy.polynomial import chebyshev as C
src = open(sys.argv[3]).read().split('\nfor eps in EPS:')[0]
sys.argv = [sys.argv[0], sys.argv[1], sys.argv[2], '1', '--kepler']; g = {}; exec(src, g)
AS = g['AS']
def fit_eval(a, L, N, tol, t_eval):        # a: residual samples (n,3) uniform; returns reconstruction at t_eval (sample indices)
    n = (len(a) // L) * L; segs = a[:n].reshape(-1, L, 3)
    x = (np.arange(L) - (L - 1) / 2) / ((L - 1) / 2); fi = np.arange(0, L, 2)
    coef = np.einsum('kf,sfc->skc', np.linalg.pinv(C.chebvander(x[fi], N)), segs[:, fi, :])
    q = 0.25 * tol / (N + 1); cq = np.round(coef / q) * q
    s = (t_eval // L).astype(int); xe = ((t_eval - s * L) - (L - 1) / 2) / ((L - 1) / 2)
    return np.einsum('tk,tkc->tc', C.chebvander(xe, N), cq[s]), n
for w in (8, 0):
    out = {}
    for body, pat, spd, Ld, N in ((2, 'win6h', 4, 256, 12), (3, 'win', 1, 512, 17)):
        f = os.path.join(sys.argv[1], '%s_%d_%d.txt' % (pat, body, w))
        g['BODY_NOW'] = body; resid = g['rows'](f)
        raw = []
        for line in open(f):
            if line.startswith('$$EOE'): break
            p = [x.strip() for x in line.split(',')]
            if len(p) > 4 and p[0].replace('.', '').isdigit(): raw.append([float(p[0]), float(p[2]), float(p[3]), float(p[4])])
        raw = np.array(raw); tol = 0.5 * 1.0 * AS * g['DMIN'][body]
        days = np.arange(1, 18000, 2)                                  # odd days: out of sample for the EMB
        L = Ld * spd; n = (len(resid) // L) * L
        idx = days * spd; idx = idx[idx < n]
        rec, _ = fit_eval(resid, L, N, tol, idx)
        jd = raw[idx, 0]
        out[body] = (jd, rec + g['kepler_icrf'](body, jd), raw[idx, 1:])
    m = min(len(out[2][0]), len(out[3][0])); assert np.allclose(out[2][0][:m], out[3][0][:m])
    gv = out[2][1][:m] - out[3][1][:m]; gd = out[2][2][:m] - out[3][2][:m]
    ang = np.degrees(np.arccos(np.clip((gv * gd).sum(1) / np.linalg.norm(gv, axis=1) / np.linalg.norm(gd, axis=1), -1, 1))) * 3600
    dist = np.linalg.norm(gd, axis=1)
    print('window %d (from JD %.0f): Venus geocentric direction error vs DE441: RMS %.3f"  worst %.3f" (at %.2f au); n=%d'
          % (w, out[2][0][0], np.sqrt(np.mean(ang ** 2)), ang.max(), dist[ang.argmax()], m))
