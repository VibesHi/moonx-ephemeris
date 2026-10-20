# Where in time do VSOP2013's Uranus and TOP2013's Pluto (VSOP2013p9) depart from DE441? Per-25-year
# bins over 1800-2200, every 10 days, complete-to-1e-10 series; reuses vsop2013_truncation.py's
# evaluator (its validation against VSOP2013.ctl runs first).
import sys, math, numpy as np
src = open(sys.argv[3]).read().split('# ---- 2. truncation curve')[0]
sys.argv = [sys.argv[0], sys.argv[1], sys.argv[2]]; g = {}; exec(src, g)
load_hz = None
import os
HZ = sys.argv[2]
def hz(body):
    rows = []
    for i in range(3):
        on = False
        for line in open(os.path.join(HZ, 'helio_%s_%d.txt' % (body, i))):
            if line.startswith('$$SOE'): on = True; continue
            if line.startswith('$$EOE'): break
            if on: f = [x.strip() for x in line.split(',')]; rows.append((float(f[0]), float(f[2]), float(f[3]), float(f[4])))
    a = np.array(sorted(set(rows))); m = (a[:, 0] >= 2378496.5) & (a[:, 0] < 2524593.5); a = a[m]; return a[:, 0], a[:, 1:].T
jd, e_de = hz(399); _, emb_de = hz(3); T = (jd - 2451545.0) / 365250.0; yr = 2000 + (jd - 2451545.0) / 365.25
emb, _ = g['icrs'](3, g['SER'][3], T, 1e-10); e_v = emb - (emb_de - e_de)
for ip, name in [(7, 'Uranus'), (8, 'Neptune'), (9, 'Pluto')]:
    _, p_de = hz(ip); pv, _ = g['icrs'](ip, g['SER'][ip], T, 1e-10); gv, gd = pv - e_v, p_de - e_de
    ang = np.degrees(np.arccos(np.clip((gv * gd).sum(0) / np.linalg.norm(gv, axis=0) / np.linalg.norm(gd, axis=0), -1, 1))) * 3600
    helio = np.linalg.norm(pv - p_de, axis=0) * 149597870.7
    print(name + ':  ' + '  '.join('%d %.2f"/%.0fkm' % (b, math.sqrt(np.mean(ang[(yr >= b) & (yr < b + 25)] ** 2)),
          np.sqrt(np.mean(helio[(yr >= b) & (yr < b + 25)] ** 2))) for b in range(1800, 2200, 25)))
