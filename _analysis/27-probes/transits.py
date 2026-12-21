"""Compare old daily results, fixed 24-hour windows and actual civil dates.

Run with Python 3 and the parent and new shared library paths, in that order.
The date conversion uses the host's zone data. Native regression tests use
fixed instants and do not depend on these data.
"""
import ctypes as c
from datetime import date, datetime, time, timedelta
from math import isfinite, isnan, radians
import sys
from zoneinfo import ZoneInfo


D, I = c.c_double, c.c_int


class Passage(c.Structure):
    _fields_ = [('when', D), ('kind', I)]


def daily(lib, start, x, y):
    a, b = D(), D()
    assert lib.mdcMoonTransit(start, x, y, a, b) == 0
    return a.value, b.value


def window(start, stop, x, y):
    out, n = (Passage * 6)(), I()
    assert new.mdcMoonTransitsWindow(start, stop, x, y, out, 6, n) == 0
    assert 0 <= n.value <= 6
    events = [(v.when, v.kind) for v in out[:n.value]]
    assert all(start <= t < stop for t, _ in events)
    return events


old, new = (c.CDLL(p) for p in sys.argv[1:])
for lib in (old, new):
    lib.mdcMoonTransit.argtypes = [D, D, D, c.POINTER(D), c.POINTER(D)]
new.mdcMoonTransitsWindow.argtypes = [D, D, D, D, c.POINTER(Passage), I, c.POINTER(I)]
seen = moved = 0
for i in range(5000):
    t = -126230400000.0 + 86400 * (int(365.25*i+(i*137)%355) + 3.5)
    lon = radians((i*73)%360-180)
    for start in (t,t+86400):
        a, b = daily(old, start, lon, 0), daily(new, start, lon, 0)
        seen += len(a)
        moved += sum(u != v and not (isnan(u) and isnan(v)) for u, v in zip(a,b))
print('Daily fields',seen,'changed',moved)
assert moved == 0

for name, x, y in [('America/New_York',-74,40.71), ('Europe/London',0,51.48),
                   ('Australia/Sydney',151.21,-33.87), ('America/Los_Angeles',-118.24,34.05),
                   ('Europe/Paris',2.3522,48.8566)]:
    zone = ZoneInfo(name)
    lon, lat = radians(x), radians(y)
    def stamp(day):
        return datetime.combine(day, time(), zone).timestamp() - 946727936
    day = date(2000,1,1)
    short = long = spill = two = total = 0
    while day.year < 2050:
        t = stamp(day)
        day += timedelta(days=1)
        end = stamp(day)
        if end-t == 86400:
            continue
        events = window(t,end,lon,lat)
        split = t+43200
        assert events == window(t,split,lon,lat) + window(split,end,lon,lat)
        total += len(events)
        if end-t < 86400:
            short += 1
            u, _ = daily(old,t,lon,lat)
            spill += isfinite(u) and u >= end
        else:
            long += 1
            two += sum(k==0 for _,k in events) == 2
    print(name,'short',short,'long',long,'spill',spill,'two upper',two,'passages',total)
