"""Compare ordered aspect_walk outputs. Each row has next, previous, body and angle index."""
from math import sqrt
from pathlib import Path
import sys


def load(path):
    return [(float(a), float(b), int(body), int(index))
            for a, b, body, index in (s.split() for s in Path(path).read_text().splitlines())]


def report(label, seconds):
    moved = [abs(x) for x in seconds if x]
    n = len(seconds)
    rms = sqrt(sum(x*x for x in seconds) / n)
    print(f"{label} {len(moved)}/{n} differ, RMS {rms:.12g} s, worst {max(moved, default=0):.12g} s")


before, after = map(load, sys.argv[1:])
assert len(before) == len(after)
for a, b in zip(before, after):
    assert a[2:] == b[2:] and abs(a[0] - b[0]) < 1
for label, walk in [('before', before), ('after', after)]:
    report(label, [a-b for a, b, _, _ in walk])
for j, label in enumerate(['next', 'previous']):
    report(label, [b[j]-a[j] for a, b in zip(before, after)])
assert all(a == b for a, b, _, _ in after)
