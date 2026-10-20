#!/usr/bin/env python3
"""Stations and retrograde cycles on the packed data against the same solver on exact DE441: the two
outputs of tools/planets/gen_stations.cpp (built with and without -DRAW_BACKEND, same windows), per
body: station instants, shadow ends (start and end together) and station longitudes (_analysis/16 §22.4).
usage: python3 -I planets_station_compare.py raw.txt packed.txt"""
import collections, math, sys

raw = [l.split() for l in open(sys.argv[1])]
pk = [l.split() for l in open(sys.argv[2])]
assert len(raw) == len(pk), 'different station or cycle counts'
st = collections.defaultdict(list)
cy = collections.defaultdict(lambda: [[] for _ in range(6)])
for a, b in zip(raw, pk):
    assert a[0] == b[0] and a[1] == b[1], (a, b)
    s = int(a[1])
    if a[0] == 'S':
        assert a[3] == b[3], ('kind differs', a, b)
        st[s].append((float(b[2]) - float(a[2])) * 86400)
    else:
        for k in range(4):
            cy[s][k].append((float(b[2 + k]) - float(a[2 + k])) * 86400)
        for k in range(2):
            cy[s][4 + k].append(math.remainder(float(b[6 + k]) - float(a[6 + k]), 2 * math.pi) * 206264.8)
for s in sorted(st):
    d = st[s]
    c = cy[s]
    sh = c[0] + c[3]
    print('series %d: %4d stations RMS %5.1f s worst %5.1f s | %3d cycles: shadows RMS %5.1f s worst %6.1f s, '
          'station longitude worst %.3f"' % (s, len(d), math.sqrt(sum(x * x for x in d) / len(d)), max(map(abs, d)),
                                            len(c[0]), math.sqrt(sum(x * x for x in sh) / len(sh)), max(map(abs, sh)),
                                            max(max(map(abs, c[4])), max(map(abs, c[5])))))
