# Station instants 2020-2030 from JPL Horizons daily apparent longitudes vs astronomy-engine sampled
# identically: a station = local extremum of apparent ecliptic longitude; refined by a degree-4
# least-squares polynomial over +-4 days and its derivative's root. Same method on both sides, so the
# difference is the ephemeris (plus a common method error that cancels).
import math, subprocess, sys, os
import numpy as np
S = sys.argv[1]; HZ = os.path.join(S,'hz'); PROBE = os.path.join(S,'probe','planets_ae')
BODIES = [(1,'Mercury'),(2,'Venus'),(4,'Mars'),(5,'Jupiter'),(6,'Saturn'),(7,'Uranus'),(8,'Neptune'),(9,'Pluto')]
def rows(path):
    out, on = [], False
    for line in open(path):
        if line.startswith('$$SOE'): on = True; continue
        if line.startswith('$$EOE'): break
        if on: f=[x.strip() for x in line.split(',')]; out.append((float(f[0]), float(f[3])))
    return out
def stations(jd, lon):
    lon = np.degrees(np.unwrap(np.radians(lon))); d = np.diff(lon); out = []
    for i in range(1, len(d)):
        if d[i-1] * d[i] < 0:
            lo, hi = max(0, i-4), min(len(jd), i+5); x = jd[lo:hi] - jd[i]; p = np.polyfit(x, lon[lo:hi], 4)
            r = [z.real for z in np.roots(np.polyder(p)) if abs(z.imag) < 1e-9 and -1.5 < z.real < 1.5]
            if r: out.append((jd[i] + min(r, key=abs), 'R' if d[i-1] > 0 else 'D', np.polyval(p, min(r, key=abs))))
    return out
print('%-8s %3s %10s %10s %10s   (AE - JPL station instant, minutes; dLon at station, arcsec)' % ('body','n','mean','rms','worst'))
for code, name in BODIES:
    h = rows(os.path.join(HZ,'narrow_%d.txt'%code)); jd = np.array([r[0] for r in h]); lj = np.array([r[1] for r in h])
    p = subprocess.run([PROBE,'apparent',name], input='\n'.join('%.6f'%j for j in jd), capture_output=True, text=True)
    la = np.array([float(l.split()[1]) for l in p.stdout.strip().split('\n')])
    sj, sa = stations(jd, lj), stations(jd, la)
    pairs = [(a, min(sj, key=lambda s: abs(s[0]-a[0]))) for a in sa]
    dt = [(a[0]-j[0])*1440 for a, j in pairs if abs(a[0]-j[0]) < 5 and a[1]==j[1]]
    worst = max(dt, key=abs)
    print('%-8s %3d %+10.1f %10.1f %+10.1f   (%d JPL stations)' % (name, len(dt), np.mean(dt), math.sqrt(np.mean(np.square(dt))), worst, len(sj)))
