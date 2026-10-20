# How small can JPL DE441 positions be stored, at a stated geocentric accuracy, over -2000..+3000?
# Representation (what JPL's own DE files use): Chebyshev polynomials per fixed-length time segment, per
# coordinate. Compression: every coefficient is ROUNDED to a quantum q and packed in a fixed bit width
# per coefficient order (width = enough bits for that order's largest magnitude across all segments).
# Fit on even samples, measure on odd ones (out of sample), AFTER rounding. Error = |position error|.
# Budget: geocentric angle eps (arcsec) split half to the body, half to the Earth; a body's allowed
# position error = 0.5 * eps * (its minimum geocentric distance); the Earth-Moon barycentre's uses 0.26 au
# (Venus at inferior conjunction, the most Earth-sensitive case).
# Data: Mercury/Venus at 6-hour steps and EMB/Mars at 1-day steps in ten 50-year windows over the domain
# (fetch_windows_6h.sh, fetch_windows.sh) — their sizes scale x10 to 5000 years; Jupiter..Pluto
# barycentric at 10-day steps over the whole domain (fetch_bvectors.sh).
# usage: python3 -I jpl_compress.py <hzwin dir> <hzvec dir> eps1,eps2,...
import sys, os, math, glob
import numpy as np
from numpy.polynomial import chebyshev as C
WIN, VEC = sys.argv[1], sys.argv[2]; EPS = [float(e) for e in sys.argv[3].split(',')]  # optional 4th arg --kepler: store DE441 minus JPL's approximate orbit (inner planets)
AS = 1 / 206264.80624709636
DMIN = {1: 0.55, 2: 0.26, 3: 0.26, 4: 0.37, 5: 3.9, 6: 7.9, 7: 17.2, 8: 28.7, 9: 28.5}
NAME = {1: 'Mercury', 2: 'Venus', 3: 'Earth-Moon bary', 4: 'Mars', 5: 'Jupiter', 6: 'Saturn', 7: 'Uranus', 8: 'Neptune', 9: 'Pluto'}
# body -> (file prefix, samples per day, candidate segment lengths in days)
INNER = {1: ('win6h', 4, [4, 8, 16, 32, 64, 128]), 2: ('win6h', 4, [8, 16, 32, 64, 128, 256]),
         3: ('win', 1, [16, 32, 64, 128, 256, 512]), 4: ('win', 1, [16, 32, 64, 128, 256, 512])}
BODY_NOW = 0
OUTER_L = [80, 160, 320, 640, 1280, 2560, 5120]          # samples of 10 days
KEPLER = '--kepler' in sys.argv
# JPL "Keplerian Elements for Approximate Positions of the Major Planets" (E. M. Standish), Table 2a,
# 3000 BC - 3000 AD, mean ecliptic and equinox of J2000: a, e, I, L, long.peri, long.node and rates/Cy.
T2A = {1: [0.38709843, 0.20563661, 7.00559432, 252.25166724, 77.45771895, 48.33961819,
           0.00000000, 0.00002123, -0.00590158, 149472.67486623, 0.15940013, -0.12214182],
       2: [0.72332102, 0.00676399, 3.39777545, 181.97970850, 131.76755713, 76.67261496,
           -0.00000026, -0.00005107, 0.00043494, 58517.81560260, 0.05679648, -0.27274174],
       3: [1.00000018, 0.01673163, -0.00054346, 100.46691572, 102.93005885, -5.11260389,
           -0.00000003, -0.00003661, -0.01337178, 35999.37306329, 0.31795260, -0.24123856],
       4: [1.52371243, 0.09336511, 1.85181869, -4.56813164, -23.91744784, 49.71320984,
           0.00000097, 0.00009149, -0.00724757, 19140.29934243, 0.45223625, -0.26852431]}
def kepler_icrf(body, jd):          # JPL's procedure from that page, then ecliptic J2000 -> ICRF (eps 23.43928 deg)
    el = T2A[body]; T = (jd - 2451545.0) / 36525.0
    a, e, I, L, w, O = [el[i] + el[i + 6] * T for i in range(6)]
    I, O = np.radians(I), np.radians(O); om = np.radians(w) - O
    M = np.radians(np.mod(L - w + 180.0, 360.0) - 180.0); E = M + e * np.sin(M)
    for _ in range(30): E = E - (E - e * np.sin(E) - M) / (1 - e * np.cos(E))
    xp, yp = a * (np.cos(E) - e), a * np.sqrt(1 - e * e) * np.sin(E)
    co, so, cO, sO, cI, sI = np.cos(om), np.sin(om), np.cos(O), np.sin(O), np.cos(I), np.sin(I)
    x = (co * cO - so * sO * cI) * xp + (-so * cO - co * sO * cI) * yp
    y = (co * sO + so * cO * cI) * xp + (-so * sO + co * cO * cI) * yp
    z = (so * sI) * xp + (co * sI) * yp
    ep = np.radians(23.43928)
    return np.stack([x, np.cos(ep) * y - np.sin(ep) * z, np.sin(ep) * y + np.cos(ep) * z], axis=1)
DOMAIN_YEARS = 5000.0

def rows(path):
    out, on = [], False
    for line in open(path):
        if line.startswith('$$SOE'): on = True; continue
        if line.startswith('$$EOE'): break
        if on:
            f = [x.strip() for x in line.split(',')]
            out.append([float(f[0]), float(f[2]), float(f[3]), float(f[4])])
    a = np.array(out)
    return a[:, 1:] - kepler_icrf(BODY_NOW, a[:, 0]) if (KEPLER and BODY_NOW in T2A) else a[:, 1:]

def segments(series, L):
    return np.concatenate([a[:(len(a) // L) * L].reshape(-1, L, 3) for a in series])

def evaluate(segs, N, tol):
    nseg, L, _ = segs.shape
    x = (np.arange(L) - (L - 1) / 2) / ((L - 1) / 2)
    fi, ti = np.arange(0, L, 2), np.arange(1, L, 2)
    if len(fi) < N + 2 or len(ti) == 0:
        return None
    P = np.linalg.pinv(C.chebvander(x[fi], N)); Vt = C.chebvander(x[ti], N)
    coef = np.einsum('kf,sfc->skc', P, segs[:, fi, :])               # (nseg, N+1, 3)
    q = 0.25 * tol / (N + 1)                                          # rounding adds <= 0.125*tol per coordinate
    cq = np.round(coef / q) * q
    err = np.linalg.norm(np.einsum('tk,skc->stc', Vt, cq) - segs[:, ti, :], axis=2).max()
    if err > tol:
        return None
    bits = [int(math.ceil(math.log2(np.abs(coef[:, k, :]).max() / q + 1))) + 1 for k in range(N + 1)]
    return err, nseg * 3 * sum(bits) / 8

def best(series, years, tol, Ls, Ns):
    top = None
    for L in Ls:
        segs = segments(series, L)
        for N in Ns:
            r = evaluate(segs, N, tol)
            if r and (top is None or r[1] / years < top[1]):
                top = (L, r[1] / years, N, r[0])
    return top

for eps in EPS:
    print('\n=== target: geocentric direction error <= %.3g" (body %.3g" + Earth %.3g") ===' % (eps, eps / 2, eps / 2))
    total = 0.0
    for body in (1, 2, 3, 4):
        BODY_NOW = body
        pat, spd, Ldays = INNER[body]
        series = [rows(f) for f in sorted(glob.glob(os.path.join(WIN, '%s_%d_*.txt' % (pat, body))))]
        years = sum(len(a) for a in series) / spd / 365.25
        tol = 0.5 * eps * AS * DMIN[body]
        r = best(series, years, tol, [d * spd for d in Ldays], range(4, 22))
        if r is None:
            print('  %-16s no tested segment/degree met %.2e au' % (NAME[body], tol)); continue
        L, perYear, N, err = r
        kb = perYear * DOMAIN_YEARS / 1024; total += kb
        print('  %-16s %7.1f KB  segment %4d d, degree %2d, worst %.2e au = %.3f" at %.2f au   [windows, scaled x%.0f]'
              % (NAME[body], kb, L // spd, N, err, err / AS / DMIN[body], DMIN[body], DOMAIN_YEARS / years))
    for body in (5, 6, 7, 8, 9):
        BODY_NOW = body
        a = np.concatenate([rows(f) for f in sorted(glob.glob(os.path.join(VEC, 'bvec_%d_*.txt' % body)))])
        a = a[np.r_[True, np.any(np.diff(a, axis=0) != 0, axis=1)]]   # drop the duplicated span-boundary rows
        tol = 0.5 * eps * AS * DMIN[body]
        r = best([a], len(a) * 10 / 365.25, tol, OUTER_L, range(4, 22))
        if r is None:
            print('  %-16s no tested segment/degree met %.2e au' % (NAME[body], tol)); continue
        L, perYear, N, err = r
        kb = perYear * DOMAIN_YEARS / 1024; total += kb
        print('  %-16s %7.1f KB  segment %4d d, degree %2d, worst %.2e au = %.3f" at %.1f au   [whole domain, barycentric]'
              % (NAME[body], kb, L * 10, N, err, err / AS / DMIN[body], DMIN[body]))
    print('  TOTAL %.0f KB' % total)
