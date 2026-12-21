"""Check the legacy cycle, illumination and events against a parent shared library.
Run with parent and candidate shared objects, in that order. All times are engine seconds.
"""
from ctypes import CDLL, POINTER, c_double, c_int
from math import degrees
from struct import pack
import sys

D, I = c_double, c_int
P = POINTER(D)


def old_fields(lib, t):
    turn, lit, earth, when = D(), D(), D(), D()
    octant, kind = I(), I()
    assert lib.mdcPhaseInfo(t, turn, lit) == 0
    assert lib.mdcEarthshine(t, earth) == 0
    assert lib.mdcPhaseOctant(t, octant) == 0
    assert lib.mdcNextPhaseAfter(t, when, kind) == 0
    return (pack('d', turn.value), pack('d', lit.value), pack('d', earth.value),
            octant.value, pack('d', when.value), kind.value)


parent, new = map(CDLL, sys.argv[1:])
for lib in (parent, new):
    lib.mdcPhaseInfo.argtypes = [D, P, P]
    lib.mdcEarthshine.argtypes = [D, P]
    lib.mdcPhaseOctant.argtypes = [D, POINTER(I)]
    lib.mdcNextPhaseAfter.argtypes = [D, P, POINTER(I)]
new.mdcMoonPhaseAngle.argtypes = [D, P]
moved = total = 0
for i in range(50000):
    t = (i-40000) * 3155760.
    before, after = old_fields(parent, t), old_fields(new, t)
    moved += sum(x != y for x, y in zip(before, after))
    total += len(before)
print(total, 'legacy fields, changed', moved)
assert not moved

# Longitude events need not be alignments of the physical rays.
cursor = 0.
for kind in range(4):
    when, phi, index = D(), D(), I()
    assert new.mdcNextPhaseAfter(cursor, when, index) == 0
    assert index.value == kind
    assert new.mdcMoonPhaseAngle(when, phi) == 0
    print(kind, when.value, degrees(phi.value))
    cursor = when.value+60
