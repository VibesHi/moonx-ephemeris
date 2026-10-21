"""Packed vs exact-DE441 sign changes (gen_ingresses output): count, sign and direction must agree
one to one; time differences per body, and the same difference as longitude (dt x rate)."""
import sys, collections, math
NAMES = {0: 'Mercury', 1: 'Venus', 3: 'Mars', 4: 'Jupiter', 5: 'Saturn', 6: 'Uranus', 7: 'Neptune', 8: 'Pluto', 9: 'Chiron'}
def load(p):
    r = collections.defaultdict(list)
    for l in open(p):
        _, s, jd, g, rr, rate = l.split()
        r[int(s)].append((float(jd), int(g), int(rr), float(rate)))
    return r
A, B = load(sys.argv[1]), load(sys.argv[2])
for s in sorted(B):
    a, b = A.get(s, []), B[s]
    if len(a) != len(b) or any((x[1], x[2]) != (y[1], y[2]) for x, y in zip(a, b)):
        print('%-8s MISMATCH counts %d vs %d' % (NAMES[s], len(a), len(b))); continue
    dt = [(x[0] - y[0]) * 86400 for x, y in zip(a, b)]
    dl = [abs(d * y[3] / 86400) for d, y in zip(dt, b)]
    rms = math.sqrt(sum(d * d for d in dt) / len(dt))
    w = max(range(len(dt)), key=lambda i: abs(dt[i]))
    rmax = max(abs(z[3]) for z in b)
    fast = [abs(d) for d, y in zip(dt, b) if abs(y[3]) > 0.25 * rmax]
    print('%-8s %6d crossings  dt RMS %7.2f s  worst %8.1f s (rate %.1f"/d)  worst at > 1/4 max rate %6.2f s  |dt x rate| worst %.4f"'
          % (NAMES[s], len(dt), rms, dt[w], b[w][3], max(fast), max(dl)))
