# The library's Earth (truncated VSOP87, src/sun/solar_series.cpp) vs DE441 heliocentric Earth (399),
# ICRF equatorial, every 10 d over the domain. Reports |dr| and its transverse part (what moves a
# planet's geocentric direction), km, RMS per 500-yr bin; and the implied worst geocentric angle on
# Venus at inferior conjunction (0.26 au) — the most Earth-sensitive case.
import math, subprocess, sys, os
import numpy as np
W = sys.argv[1]; D = os.path.join(W, 'hzvec'); PROBE = os.path.join(W, 'probe', 'earth_probe')
rows = []
for i in range(3):
    on = False
    for line in open(os.path.join(D, 'earth_helio_%d.txt' % i)):
        if line.startswith('$$SOE'): on = True; continue
        if line.startswith('$$EOE'): break
        if on:
            f = [x.strip() for x in line.split(',')]; rows.append((float(f[0]), float(f[2]), float(f[3]), float(f[4])))
a = np.array(sorted(set(rows))); jd = a[:, 0]; hz = a[:, 1:]
p = subprocess.run([PROBE], input='\n'.join('%.6f' % j for j in jd), capture_output=True, text=True)
ours = np.array([[float(v) for v in l.split()[1:]] for l in p.stdout.strip().split('\n')])
AU = 149597870.7
d = (ours - hz) * AU
r = hz / np.linalg.norm(hz, axis=1)[:, None]
radial = np.sum(d * r, axis=1); trans = np.linalg.norm(d - radial[:, None] * r, axis=1)
yr = 2000 + (jd - 2451545.0) / 365.25
print('%-12s %8s %10s %10s %10s %14s' % ('bin', 'n', '|dr| RMS', 'radial RMS', 'transv RMS', 'Venus@0.26au"'))
for b in range(-2000, 3000, 500):
    m = (yr >= b) & (yr < b + 500)
    if not m.any(): continue
    tot = np.linalg.norm(d[m], axis=1)
    print('%-12s %8d %10.1f %10.1f %10.1f %14.2f' % ('%d..%d' % (b, b + 500), m.sum(), math.sqrt(np.mean(tot**2)),
          math.sqrt(np.mean(radial[m]**2)), math.sqrt(np.mean(trans[m]**2)), np.max(tot) / (0.26 * AU) * 206264.806))
m = (yr >= 2020) & (yr < 2030)
tot = np.linalg.norm(d[m], axis=1)
print('2020..2030   %8d %10.1f %10.1f %10.1f %14.2f' % (m.sum(), math.sqrt(np.mean(tot**2)), math.sqrt(np.mean(radial[m]**2)),
      math.sqrt(np.mean(trans[m]**2)), np.max(tot) / (0.26 * AU) * 206264.806))
