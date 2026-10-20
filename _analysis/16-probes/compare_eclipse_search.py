# The astro module's eclipse search (eclipses_enumerate output, stdin) vs NASA's Five Millennium Canons,
# in TD. usage: ./eclipses_enumerate | python3 -I compare_eclipse_search.py <dir with 5MCSEcatalog.txt, 5MKLEcatalog.txt>
import sys, math, bisect
from collections import defaultdict, Counter
cat = sys.argv[1]
MON = {m: i + 1 for i, m in enumerate('Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec'.split())}
def jd(y, mo, d, h, mi, s):            # Meeus 7.1; Julian calendar before 1582-10-15 (as the canons use)
    Y, M = (y - 1, mo + 12) if mo <= 2 else (y, mo)
    greg = (y, mo, d) >= (1582, 10, 15)
    A = math.floor(Y / 100); B = 2 - A + math.floor(A / 4) if greg else 0
    return math.floor(365.25 * (Y + 4716)) + math.floor(30.6001 * (M + 1)) + d + B - 1524.5 + (h + mi / 60 + s / 3600) / 24
CODE = {'S': {'P': 2, 'A': 3, 'T': 4, 'H': 5}, 'L': {'N': 1, 'P': 2, 'T': 4}}
nasa = {'S': [], 'L': []}
for kind, fn, iy, it in (('S', '5MCSEcatalog.txt', 2, 9), ('L', '5MKLEcatalog.txt', 1, 8)):
    for line in open(f'{cat}/{fn}', encoding='latin-1'):
        f = line.split()
        if len(f) < 12 or not f[0].isdigit(): continue
        try:
            y, mo, d = int(f[iy]), MON[f[iy + 1]], int(f[iy + 2]); h, mi, s = map(int, f[iy + 3].split(':'))
        except (ValueError, KeyError): continue
        nasa[kind].append((jd(y, mo, d, h, mi, s), CODE[kind][f[it][0]], y, f[it]))
    nasa[kind].sort()
ours = {'S': [], 'L': []}
for line in sys.stdin:
    k, j, c = line.split(); ours[k].append((float(j), int(c)))
NAME = {1: 'pen', 2: 'par', 3: 'ann', 4: 'tot', 5: 'hyb'}
for kind, name in (('S', 'SOLAR'), ('L', 'LUNAR')):
    n = nasa[kind]; times = [x[0] for x in n]; used = set(); bins = defaultdict(list); conf = Counter(); extra = []
    for (j, c) in ours[kind]:
        i = bisect.bisect_left(times, j); best = min((x for x in (i - 1, i) if 0 <= x < len(n)), key=lambda x: abs(times[x] - j))
        if abs(times[best] - j) > 2: extra.append((j, c)); continue
        used.add(best); y = n[best][2]; b = (y + 2000) // 500 * 500 - 2000
        bins[b].append((j - times[best]) * 86400); conf[(NAME[n[best][1]], NAME[c])] += 1
    missing = [n[i] for i in range(len(n)) if i not in used]
    print('\n%s: NASA %d, ours %d, matched %d, missing %d, extra %d' % (name, len(n), len(ours[kind]), len(used), len(missing), len(extra)))
    for b in sorted(bins):
        v = bins[b]; print('  %5d..%-5d n=%5d  dt RMS %8.1f s  mean %+8.1f  worst %+9.1f' % (b, b + 500, len(v), math.sqrt(sum(x * x for x in v) / len(v)), sum(v) / len(v), max(v, key=abs)))
    agree = sum(v for (a, o), v in conf.items() if a == o); print('  type agreement %.2f %% (%d / %d)' % (100.0 * agree / sum(conf.values()), agree, sum(conf.values())))
    print('  NASA -> ours:', ', '.join('%s->%s %d' % (a, o, v) for (a, o), v in sorted(conf.items()) if a != o))
    if missing: print('  missing (first 8):', [(round(m[0], 3), m[2], m[3]) for m in missing[:8]], 'by type', Counter(m[3][0] for m in missing))
    if extra: print('  extra (first 8):', [(round(e[0], 3), NAME[e[1]]) for e in extra[:8]])
# per era: missing / extra / type mismatches, inside the span both lists cover
for kind in ('S', 'L'):
    n = nasa[kind]; lo, hi = n[0][0] - 1, n[-1][0] + 1; times = [x[0] for x in n]
    era = lambda j: int((j - 2451545.0) / 365.25 // 500 * 500 + 2000)
    miss, ext, mism = Counter(), Counter(), Counter()
    matched = set()
    for (j, c) in ours[kind]:
        if not lo <= j <= hi: continue
        i = bisect.bisect_left(times, j); best = min((x for x in (i - 1, i) if 0 <= x < len(n)), key=lambda x: abs(times[x] - j))
        if abs(times[best] - j) > 2: ext[era(j)] += 1; continue
        matched.add(best)
        if n[best][1] != c: mism[era(j)] += 1
    for i, x in enumerate(n):
        if i not in matched: miss[era(x[0])] += 1
    print('%s per era (start): missing %s | extra %s | type mismatches %s' % (kind, dict(sorted(miss.items())), dict(sorted(ext.items())), dict(sorted(mism.items()))))
