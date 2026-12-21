"""Previous Sun longitude against all USNO season rows. Argument: candidate shared library."""
from ctypes import CDLL, POINTER, c_double
from math import floor, pi, sqrt
from pathlib import Path
import re
import sys

lib = CDLL(sys.argv[1])
fn = lib.mdcMostRecentSunLongitude
fn.argtypes = [c_double, c_double, POINTER(c_double)]
rows = (Path(__file__).resolve().parents[2]/'tests/goldens/usno_seasons.h').read_text()
errors = []
exact = 0
for jd, kind in re.findall(r'\{([0-9.]+), ([0-3]), "', rows):
    printed = (float(jd)-2451545.)*86400+64
    w = c_double()
    assert fn(printed+864000, int(kind)*pi/2, w) == 0
    errors.append(w.value-printed)
    exact += floor((w.value-64)/60+.5) == floor((printed-64)/60+.5)
n = len(errors)
assert n == 4*401
print(n, 'RAW mean RMS worst in seconds', sum(errors)/n, sqrt(sum(x*x for x in errors)/n),
      max(map(abs, errors)), 'rounded minute matches', exact)
