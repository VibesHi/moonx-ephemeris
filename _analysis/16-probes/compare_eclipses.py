# NASA Five Millennium Canons (TD) vs NASA's definitions evaluated on the library's Sun/Moon.
# usage: python3 -I compare_eclipses.py <dir with 5MCSEcatalog.txt, 5MKLEcatalog.txt> <eclipse_probe binary>
import sys, math, subprocess
from collections import defaultdict, Counter
cat, probe = sys.argv[1], sys.argv[2]
MON = {m: i + 1 for i, m in enumerate('Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec'.split())}
def jd(y, mo, d, h, mi, s):            # Meeus 7.1; Julian calendar before 1582-10-15 (as the canons use)
    Y, M = (y - 1, mo + 12) if mo <= 2 else (y, mo)
    greg = (y, mo, d) >= (1582, 10, 15)
    A = math.floor(Y / 100); B = 2 - A + math.floor(A / 4) if greg else 0
    return math.floor(365.25 * (Y + 4716)) + math.floor(30.6001 * (M + 1)) + d + B - 1524.5 + (h + mi / 60 + s / 3600) / 24
rows = []
for kind, fn, iy, it, ig in (('S', '5MCSEcatalog.txt', 2, 9, 10), ('L', '5MKLEcatalog.txt', 1, 8, 10)):
    for line in open(f'{cat}/{fn}', encoding='latin-1'):
        f = line.split()
        if len(f) < 12 or not f[0].isdigit(): continue
        try:
            y, mo, d = int(f[iy]), MON[f[iy + 1]], int(f[iy + 2]); h, mi, s = map(int, f[iy + 3].split(':'))
        except (ValueError, KeyError): continue
        if kind == 'S': typ, gam, extra = f[it][0], float(f[ig]), float(f[ig + 1])
        else: typ, gam, extra = f[it][0], float(f[ig]), (float(f[ig + 1]), float(f[ig + 2]))
        rows.append((kind, jd(y, mo, d, h, mi, s), y, typ, gam, extra))
inp = '\n'.join('%s %.6f' % (r[0], r[1]) for r in rows)
out = subprocess.run([probe], input=inp, capture_output=True, text=True).stdout.strip().split('\n')
print('parsed: %d solar, %d lunar' % (sum(r[0] == 'S' for r in rows), sum(r[0] == 'L' for r in rows)))
bins = defaultdict(lambda: defaultdict(list)); conf = {'S': Counter(), 'L': Counter()}
for r, o in zip(rows, out):
    f = o.split(); kind = r[0]; b = (r[2] + 2000) // 500 * 500 - 2000
    dt = (float(f[2]) - float(f[1])) * 86400; dg = float(f[3]) - r[4]
    bins[(kind, b)]['dt'].append(dt); bins[(kind, b)]['dg'].append(dg)
    if kind == 'S':
        ta = int(f[4]); ours = {1: 'T', 2: 'A'}.get(ta, 'P/noncentral')
        if r[3] in 'TAH' and abs(r[4]) < 0.997: conf['S'][(r[3], ours)] += 1
    else:
        pm, um = float(f[4]), float(f[5]); ours = 'T' if um >= 1 else 'P' if um > 0 else 'N' if pm > 0 else 'none'
        conf['L'][(r[3], ours)] += 1; bins[(kind, b)]['dum'].append(um - r[5][1])
def st(v): return 'RMS %8.1f  worst %+9.1f' % (math.sqrt(sum(x * x for x in v) / len(v)), max(v, key=abs))
for kind, name in (('S', 'SOLAR'), ('L', 'LUNAR')):
    print('\n%s: greatest eclipse, ours - NASA (TD), seconds | gamma, ours - NASA%s' % (name, ' | umbral mag, ours - NASA' if kind == 'L' else ''))
    for b in range(-2000, 3000, 500):
        d = bins[(kind, b)]
        if not d['dt']: continue
        extra = ('  | dmag RMS %.4f worst %+.4f' % (math.sqrt(sum(x * x for x in d['dum']) / len(d['dum'])), max(d['dum'], key=abs))) if kind == 'L' else ''
        print('  %5d..%-5d n=%5d  dt %s  | dgamma RMS %.4f worst %+.4f%s' % (b, b + 500, len(d['dt']), st(d['dt']),
              math.sqrt(sum(x * x for x in d['dg']) / len(d['dg'])), max(d['dg'], key=abs), extra))
print('\nSOLAR central eclipses (NASA |gamma|<0.997), NASA type -> ours:', dict(conf['S']))
print('LUNAR, NASA type -> ours:', dict(conf['L']))
