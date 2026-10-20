# VSOP87A (IMCCE, Bretagnon & Francou 1988) against JPL DE441, the whole library domain.
# For amplitude cuts eps (au): keep a term of series T^alpha when A * Tmax^alpha >= eps, Tmax = 4
# Julian millennia (|T| at year -2000). Rotate VSOP87A (dynamical ecliptic J2000) to FK5 with the
# matrix published in vsop87.doc, then compare GEOCENTRIC directions (planet - Earth, both truncated
# at the same eps) with DE441's (Horizons heliocentric ICRF vectors). FK5 vs ICRF differs by ~0.02",
# below every figure reported here. Geometric directions (no light-time) on both sides.
# usage: python3 -I vsop87_truncation.py <dir with VSOP87A.*> <dir with helio_*.txt> [step]
import sys, os, math
import numpy as np
VS, HZ = sys.argv[1], sys.argv[2]; STEP = int(sys.argv[3]) if len(sys.argv) > 3 else 10   # every STEP-th 10-day row
ROT = np.array([[1.0, 0.000000440360, -0.000000190919],
                [-0.000000479966, 0.917482137087, -0.397776982902],
                [0.0, 0.397776982902, 0.917482137087]])
PL = {'mer': 1, 'ven': 2, 'mar': 4, 'jup': 5, 'sat': 6, 'ura': 7, 'nep': 8}
def load_vsop(fn):
    ser = {}   # (var, alpha) -> (A, B, C)
    cur = None
    for line in open(fn, encoding='latin-1'):
        if 'VSOP87' in line and 'VARIABLE' in line:
            var = int(line.split('VARIABLE')[1].split()[0]); alpha = int(line.split('*T**')[1].split()[0])
            cur = (var, alpha); ser[cur] = []; continue
        t = line.split()
        if cur and len(t) >= 3: ser[cur].append((float(t[-3]), float(t[-2]), float(t[-1])))
    return {k: np.array(v) for k, v in ser.items()}
def eval_vsop(ser, T, eps):
    xyz = np.zeros((3, len(T))); n = 0
    for (var, alpha), arr in ser.items():
        keep = arr[:, 0] * 4.0 ** alpha >= eps; a = arr[keep]; n += len(a)
        if len(a) == 0: continue
        s = np.zeros(len(T))
        for c in range(0, len(a), 4000):
            blk = a[c:c + 4000]
            s += (blk[:, 0:1] * np.cos(blk[:, 1:2] + blk[:, 2:3] * T[None, :])).sum(axis=0)
        xyz[var - 1] += s * T ** alpha
    return ROT @ xyz, n
def load_hz(body):
    rows = []
    for i in range(3):
        on = False
        for line in open(os.path.join(HZ, 'helio_%s_%d.txt' % (body, i))):
            if line.startswith('$$SOE'): on = True; continue
            if line.startswith('$$EOE'): break
            if on: f = [x.strip() for x in line.split(',')]; rows.append((float(f[0]), float(f[2]), float(f[3]), float(f[4])))
    a = np.array(sorted(set(rows)))[::STEP]
    return a[:, 0], a[:, 1:].T
jd, earth_de = load_hz(399); T = (jd - 2451545.0) / 365250.0; year = 2000 + (jd - 2451545.0) / 365.25
earth = load_vsop(os.path.join(VS, 'VSOP87A.ear'))
CUTS = [1e-6, 1e-7, 1e-8, 1e-9, 0.0]
BINS = [(-2000, -1000), (-1000, 0), (0, 1000), (1000, 1500), (1500, 2500), (2500, 3000)]
E = {c: eval_vsop(earth, T, c) for c in CUTS}
print('VSOP87A vs DE441, geocentric direction error, arcsec (RMS/worst per era); %d epochs' % len(jd))
print('Earth terms per cut:', {c: E[c][1] for c in CUTS})
for p, code in PL.items():
    ser = load_vsop(os.path.join(VS, 'VSOP87A.' + p))
    jd2, pde = load_hz(code); assert np.allclose(jd2, jd)
    gde = pde - earth_de
    print('\n%s' % p.upper())
    for c in CUTS:
        pv, n = eval_vsop(ser, T, c); gv = pv - E[c][0]
        cosang = (gv * gde).sum(0) / np.linalg.norm(gv, axis=0) / np.linalg.norm(gde, axis=0)
        ang = np.degrees(np.arccos(np.clip(cosang, -1, 1))) * 3600
        cells = []
        for a, b in BINS:
            m = (year >= a) & (year < b); cells.append('%8.2f/%-8.2f' % (math.sqrt(np.mean(ang[m] ** 2)), ang[m].max()))
        print('  cut %-6g terms %6d (+Earth %5d) %6.0f KB | ' % (c, n, E[c][1], (n + E[c][1]) * 24 / 1024) + ' '.join(cells))
print('\neras:', BINS)
