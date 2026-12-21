"""Compare parent and replay TSVs, concatenating the default and offset runs on each side."""
import math
import sys
from collections import Counter, defaultdict

fields = ("number", "bounds.number", "bounds.start", "bounds.end", "nextDay", "nextRise",
          "rise", "set", "window.rise", "window.set")
groups = {"number": (0,), "bounds": (1, 2, 3), "nextDay": (4,), "nextRise": (5,),
          "daily": (6, 7), "window": (8, 9)}
sizes = Counter()
changed = Counter()
stats = defaultdict(Counter)
examples = {}
with open(sys.argv[1]) as old, open(sys.argv[2]) as new:
    for left, right in zip(old, new, strict=True):
        l, r = left.split(), right.split()
        assert l[:4] == r[:4] and len(l) == len(r) == 14
        group = "grid" if int(l[0]) in (0, 3) else "boundary"
        sizes[group] += 1
        for key, indices in groups.items():
            changed[group, key] += any(l[4+i] != r[4+i] for i in indices)
        for key, a, b in zip(fields, map(float, l[4:]), map(float, r[4:]), strict=True):
            c = stats[group, key]
            if math.isfinite(a) and math.isfinite(b):
                d = abs(b-a)
                c['paired'] += 1
                if d:
                    c['moved'] += 1
                    c['sq'] += d*d
                    if d > c['worst']:
                        c['worst'] = d
                        examples[group, key] = (l[1:4], a, b)
                    if key.endswith("number") or d >= 1:
                        c['other'] += 1
                    else:
                        c['subsec'] += 1
                        c['maxsub'] = max(c['maxsub'], d)
            elif math.isfinite(a):
                c['lost'] += 1
            elif math.isfinite(b):
                c['gained'] += 1
for g, n in sorted(sizes.items()):
    print('group', g, n, 'changed calls', {k: changed[g,k] for k in groups})
    for key in fields:
        c = stats[g,key]
        rms = math.sqrt(c['sq']/c['paired']) if c['paired'] else 0
        print(key, f"n={c['paired']} moved={c['moved']} RMS={rms:.10g} worst={c['worst']:.10g}",
              f"lost={c['lost']} gained={c['gained']} subsec={c['subsec']} maxsub={c['maxsub']:.10g}",
              examples.get((g,key),''))
