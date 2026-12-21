"""Check both legacy apogee and node options for a parent and candidate shared object."""
from ctypes import CDLL, POINTER, c_double, c_int
from struct import pack
import sys


def fields(lib, t):
    for name in ('mdcMoonApogee', 'mdcMoonNode'):
        f = getattr(lib, name)
        for k in (0, 1):
            a, b = c_double(), c_double()
            assert f(t, k, a, b) == 0
            yield pack('d', a.value)
            yield pack('d', b.value)


parent, new = map(CDLL, sys.argv[1:])
for lib in (parent, new):
    for name in ('mdcMoonApogee', 'mdcMoonNode'):
        getattr(lib, name).argtypes = [c_double, c_int, POINTER(c_double), POINTER(c_double)]
seen = moved = 0
for i in range(50001):
    t = (i-40000) * 3155760.
    for a, b in zip(fields(parent, t), fields(new, t)):
        seen += 1
        moved += a != b
print(seen, 'previous node and apogee fields, changes', moved)
assert not moved
