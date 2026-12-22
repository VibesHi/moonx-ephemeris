"""Size of the change of the mean lunar apogee from Simon et al. (1994) section 3.4(b.2) to (b.3).

usage: python3 -I mean_apogee.py V350 NEW     two shared libraries with the C API (all three modules)
Every fifth day over the supported interval, and its 1900-2100 part. Arcseconds, arcseconds per day.
"""
from ctypes import CDLL, POINTER, c_double, c_int
from math import remainder, sqrt, tau
import sys

SEC = 206264.80624709636
CENTURY = 3155760000.0


def call(lib, t, kind):
    a, b = c_double(), c_double()
    assert lib.mdcMoonApogee(t, kind, a, b) == 0
    return a.value, b.value


libs = [CDLL(p) for p in sys.argv[1:3]]
for lib in libs:
    lib.mdcMoonApogee.argtypes = [c_double, c_int, POINTER(c_double), POINTER(c_double)]
stats = {}
moved_osculating = 0
steps = 5 * 86400.0
n = int(50 * CENTURY / steps)
for i in range(n + 1):
    t = -40 * CENTURY + i * steps
    (a, ra), (b, rb) = (call(lib, t, 0) for lib in libs)
    d, r = remainder(b - a, tau) * SEC, (rb - ra) * SEC
    for era in ["full"] + (["1900-2100"] if -CENTURY <= t <= CENTURY else []):
        s = stats.setdefault(era, [0, 0.0, 0.0, 0.0, 0.0])
        s[0] += 1
        s[1] += d * d
        s[2] = max(s[2], abs(d))
        s[3] += r * r
        s[4] = max(s[4], abs(r))
    if i % 100 == 0:
        moved_osculating += call(libs[0], t, 1) != call(libs[1], t, 1)
for era, (k, d2, dw, r2, rw) in stats.items():
    print(f"{era}: N {k}, longitude {sqrt(d2 / k):.4f} / {dw:.4f}, rate {sqrt(r2 / k):.3e} / {rw:.3e}")
print("osculating results changed on every hundredth date:", moved_osculating)
