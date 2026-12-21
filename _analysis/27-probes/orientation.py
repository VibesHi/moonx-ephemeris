"""Check map geometry and local compatibility. Arguments: parent and candidate shared objects."""
from ctypes import CDLL, POINTER, c_double
from math import asin, atan2, cos, isfinite, pi, remainder, sin, sqrt
from struct import pack
import sys


class Stat:
    def __init__(self):
        self.n = 0
        self.squares = self.peak = 0.

    def add(self, delta):
        assert isfinite(delta)
        self.n += 1
        self.squares += delta * delta
        self.peak = max(self.peak, abs(delta))

    def show(self, label):
        print(f'{label} N {self.n} RMS {sqrt(self.squares / self.n):.10g} worst {self.peak:.10g} rad')


def call(lib, name, args, size):
    fn = getattr(lib, 'mdc'+name)
    fn.argtypes = [c_double] * len(args) + [POINTER(c_double)] * size
    fields = [c_double() for _ in range(size)]
    assert fn(*args, *fields) == 0
    return tuple(v.value for v in fields)


parent, new = map(CDLL, sys.argv[1:])
q, sun, moon = Stat(), Stat(), Stat()
total = changed = 0
for i in range(50001):
    t = (-40 + i / 1000.) * 36525 * 86400
    lon = remainder(i * 137.5, 360) * (pi / 180)
    lat = asin(2 * ((i * 181) % 50001) / 50000 - 1)
    args = t, lon, lat
    for name, n in [('MoonHorizontal', 2), ('SunHorizontal', 2), ('MoonBrightLimbAngle', 1)]:
        before = call(parent, name, args, n)
        after = call(new, name, args, n)
        for a, b in zip(before, after):
            total += 1
            changed += pack('d', a) != pack('d', b)
    _, s_lat, _, m_lat = call(new, 'SunMoonSubpoints', (t,), 4)
    for name, phi, stats in [('Moon', m_lat, moon), ('Sun', s_lat, sun)]:
        _, dec, _ = call(new, name+'Equatorial', (t,), 3)
        stats.add(phi-dec)
    h, az = call(new, 'MoonHorizontal', args, 2)
    if abs(lat) < pi/2:
        # Recover topocentric hour angle and declination independently.
        dec = asin(sin(lat)*sin(h) + cos(lat)*cos(h)*cos(az))
        H = atan2(-sin(az)*cos(h), cos(lat)*sin(h)-sin(lat)*cos(h)*cos(az))
        expect = atan2(cos(lat)*sin(H), sin(lat)*cos(dec)-cos(lat)*sin(dec)*cos(H))
        angle, = call(new, 'MoonParallacticAngle', args, 1)
        q.add(remainder(angle-expect, 2*pi))
print('Existing output doubles', total, 'changed', changed)
moon.show('Sublunar latitude minus declination')
sun.show('Subsolar latitude minus declination')
q.show('Parallactic angle minus independent rotation of the same horizontal direction')
assert changed == 0
