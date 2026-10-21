"""Self-consistency of an ingress list: every crossing leaves the sign the previous one entered;
triples (three crossings of one boundary between two direct ingresses); closest pairs."""
import sys, collections
NAMES = {0: 'Mercury', 1: 'Venus', 3: 'Mars', 4: 'Jupiter', 5: 'Saturn', 6: 'Uranus', 7: 'Neptune', 8: 'Pluto', 9: 'Chiron'}
rows = collections.defaultdict(list)
for l in open(sys.argv[1]):
    _, s, jd, sign, retro = l.split()[:5]
    rows[int(s)].append((float(jd), int(sign), int(retro)))
for s, r in sorted(rows.items()):
    bad = 0
    for (j0, g0, r0), (j1, g1, r1) in zip(r, r[1:]):
        left = (g1 - 1) % 12 if not r1 else (g1 + 1) % 12
        if left != g0: bad += 1
    # boundary crossed: direct into g -> boundary g; retro into g -> boundary g+1
    b = [(g if not rr else (g + 1) % 12) for _, g, rr in r]
    triples = sum(1 for i in range(len(r) - 2) if b[i] == b[i+1] == b[i+2] and r[i][2] == 0 and r[i+1][2] == 1 and r[i+2][2] == 0)
    gaps = [(r[i+1][0] - r[i][0], r[i][0]) for i in range(len(r) - 1) if b[i] == b[i+1]]
    g = min(gaps) if gaps else (float('nan'), 0)
    print('%-8s %5d crossings, %3d retrograde, %3d triples, inconsistent %d, closest same-boundary pair %.2f d (at JD %.1f)'
          % (NAMES[s], len(r), sum(x[2] for x in r), triples, bad, g[0], g[1]))
