# Phase-0 measurement (_analysis/16 §A): astronomy-engine v2.1.19 planets vs JPL Horizons DE441.
# narrow: apparent ecliptic-of-date lon/lat (quantity 31, IAU76/80 frame) daily 2020-2030
# wide:   astrometric ICRF RA/Dec (quantity 1, no precession model) every 100 d, JD 990600.5..2816700.5
import math, subprocess, sys, os
S = sys.argv[1]
HZ = os.path.join(S, 'hz'); PROBE = os.path.join(S, 'probe', 'planets_ae')
BODIES = [(1,'Mercury'),(2,'Venus'),(4,'Mars'),(5,'Jupiter'),(6,'Saturn'),(7,'Uranus'),(8,'Neptune'),(9,'Pluto')]
def rows(path):
    out, on = [], False
    for line in open(path):
        if line.startswith('$$SOE'): on = True; continue
        if line.startswith('$$EOE'): break
        if on:
            f = [x.strip() for x in line.split(',')]
            out.append((float(f[0]), float(f[3]), float(f[4]), float(f[5])))
    return out
def ae(mode, name, jds):
    p = subprocess.run([PROBE, mode, name], input='\n'.join('%.6f' % j for j in jds), capture_output=True, text=True)
    return [tuple(map(float, l.split()[1:])) for l in p.stdout.strip().split('\n')]
def sep(a1, d1, a2, d2):  # great-circle separation, arcsec
    a1, d1, a2, d2 = map(math.radians, (a1, d1, a2, d2))
    s = math.sin((d2-d1)/2)**2 + math.cos(d1)*math.cos(d2)*math.sin((a2-a1)/2)**2
    return math.degrees(2*math.asin(math.sqrt(s)))*3600
def wrap(x): return (x + 180) % 360 - 180
def rms(v): return math.sqrt(sum(x*x for x in v)/len(v)) if v else float('nan')
def year(jd): return 2000 + (jd - 2451545.0)/365.25
print('NARROW 2020-2030 daily, apparent ecliptic of date (q31): dLon*3600 (AE - JPL), arcsec')
print('%-8s %6s %9s %9s %9s %9s %10s' % ('body','n','meanLon','rmsLon','worstLon','rmsLat','rmsDist_km'))
for code, name in BODIES:
    h = rows(os.path.join(HZ, 'narrow_%d.txt' % code)); a = ae('apparent', name, [r[0] for r in h])
    dl = [wrap(x[0]-r[1])*3600 for x, r in zip(a, h)]; db = [(x[1]-r[2])*3600 for x, r in zip(a, h)]
    dd = [(x[2]-r[3])*149597870.7 for x, r in zip(a, h)]
    w = max(dl, key=abs)
    print('%-8s %6d %+9.3f %9.3f %+9.3f %9.3f %10.1f' % (name, len(h), sum(dl)/len(dl), rms(dl), w, rms(db), rms(dd)))
print()
print('WIDE whole domain, astrometric ICRF (q1) vs AE EQJ no-aberration: great-circle sep, arcsec, RMS per 500-yr bin (max in brackets)')
bins = list(range(-2000, 3001, 500))
print('%-8s ' % 'body' + ' '.join('%13s' % ('%d..' % b) for b in bins[:-1]))
for code, name in BODIES:
    h = rows(os.path.join(HZ, 'wide_%d.txt' % code)); a = ae('astrometric', name, [r[0] for r in h])
    per = {b: [] for b in bins[:-1]}
    for x, r in zip(a, h):
        y = year(r[0]); b = bins[min(len(bins)-2, max(0, int((y + 2000)//500)))]
        per[b].append(sep(x[0], x[1], r[1], r[2]))
    print('%-8s ' % name + ' '.join('%6.1f[%5.0f]' % (rms(per[b]), max(per[b])) for b in bins[:-1]))
