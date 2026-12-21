"""Astronomical Moon stays on real civil days. Run with the candidate shared object."""
from ctypes import CDLL, POINTER, c_double, c_int
from datetime import datetime, timedelta
from math import isfinite
import sys
from zoneinfo import ZoneInfo


def stays(a, b):
    result = []
    t = a
    while t < b:
        k, x, y = c_int(), c_double(), c_double()
        assert bounds(t, 2, 0, k, x, y) == 0
        assert isfinite(x.value) and isfinite(y.value) and x.value <= t < y.value
        if result:
            assert x.value == t and (result[-1][0]+1) % 13 == k.value
        result.append((k.value, x.value, y.value))
        t = y.value
    return result


bounds = CDLL(sys.argv[1]).mdcMoonSignBounds
bounds.argtypes = [c_double, c_int, c_int, POINTER(c_int), POINTER(c_double), POINTER(c_double)]
for name in ['UTC', 'Europe/Oslo', 'Arctic/Longyearbyen', 'Australia/Lord_Howe',
             'Pacific/Kiritimati', 'Pacific/Pago_Pago', 'Pacific/Apia']:
    first = datetime(2000, 1, 1, tzinfo=ZoneInfo(name))
    last = first.replace(year=2050)
    counts = [0]*4
    short = long = 0
    while first < last:
        stop = first+timedelta(days=1)
        a, b = first.timestamp()-946727936, stop.timestamp()-946727936
        if a == b:
            counts[0] += 1
        else:
            assert a < b
            short += b-a < 86400
            long += b-a > 86400
            full = stays(a,b)
            left, right = stays(a,(a+b)/2), stays((a+b)/2,b)
            if left[-1] == right[0]:
                right = right[1:]
            assert left+right == full
            counts[len(full)] += 1
            if name == 'UTC' and first.date().isoformat() == '2000-01-30':
                print('example',full)
        first = stop
    print(name, counts, 'short', short, 'long', long)
