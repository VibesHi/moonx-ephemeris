"""Compare public local solar results, including the review's path-edge searches.

Run from the root with two native shared libraries (3.5.0, 3.6.0) and the
verified eclipses/local directory. See the accompanying release notes.
"""
import contextlib
import ctypes as c
import io
import math
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/accuracy"))
import solar


class Local(c.Structure):
    _fields_ = [(k, c.c_double) for k in ("c1", "c2", "maximum", "c3", "c4", "magnitude", "obscuration")]
    _fields_ += [("alt", c.c_double * 5), ("az", c.c_double * 5), ("mask", c.c_int)]


def local(lib, peak, lat, lon):
    x = Local()
    rc = lib.mdcSolarEclipseLocal(c.c_double(peak), c.c_double(math.radians(lon)), c.c_double(math.radians(lat)),
                                  c.byref(x))
    return rc, x


def same(x, y):
    return x == y or (math.isnan(x) and math.isnan(y))


def compare(label, sites):
    moved = []
    failures = 0
    for date, lat, lon, peak in sites:
        rc, x = local(old, peak, lat, lon)
        status, y = local(new, peak, lat, lon)
        assert rc == status
        if status:
            failures += 1
            continue
        for field in ("c1", "c2", "c3", "c4"):
            assert same(getattr(x, field), getattr(y, field))
        for i in [0, 1, 3, 4]:
            assert same(x.alt[i], y.alt[i]) and same(x.az[i], y.az[i])
        if math.isfinite(y.maximum):
            assert y.c1 <= y.maximum <= y.c4
            if math.isfinite(y.c2):
                assert y.c2 <= y.maximum <= y.c3
        if same(x.maximum, y.maximum):
            assert (x.magnitude, x.obscuration, x.mask) == (y.magnitude, y.obscuration, y.mask)
            assert same(x.alt[2], y.alt[2]) and same(x.az[2], y.az[2])
            continue
        delta = (y.maximum-x.maximum, y.magnitude-x.magnitude, y.obscuration-x.obscuration,
                 y.alt[2]-x.alt[2], math.remainder(y.az[2]-x.az[2], math.tau), int(x.mask != y.mask))
        print(label, date, format(lat, ".17g"), lon, *("%.12g" % d for d in delta))
        moved.append(delta)
    print(label, "requests", len(sites), "status5", failures, "changed", len(moved))
    if moved:
        for field, column in zip(("time", "magnitude", "obscuration", "alt", "az", "mask"), zip(*moved)):
            print(label, field, "RMS / max absolute over changes",
                  "%.12g" % math.sqrt(sum(x*x for x in column)/len(column)), "%.12g" % max(map(abs, column)))


def grazes():
    inner, outer = [], []
    for date, lat, lon in [("2024-04-08", 32.78, -96.8), ("2023-10-14", 35.1, -106.6),
                           ("2017-08-21", 36.6, -87.5), ("1999-08-11", 48.1, 11.6)]:
        peak, kind = c.c_double(), c.c_int()
        start = c.c_double(solar.midnight(*map(int, date.split("-")))-86400)
        assert old.mdcNextSolarEclipse(start, c.byref(peak), c.byref(kind)) == 0
        def point(u):
            if abs(u) <= 90:
                return u, lon
            return math.copysign(180, u)-u, math.remainder(lon+180, 360)

        def inside(u, field):
            rc, s = local(old, peak.value, *point(u))
            assert not rc
            return math.isfinite(getattr(s, field))

        for direction in [-1, 1]:
            for field, steps, far in [("c2", 38, lat+direction*6), ("c1", 36, direction*89)]:
                near = lat
                if field == "c1" and inside(far, field):
                    # The partial phase can span a pole. Continue on the opposite meridian.
                    near, far = direction*90, direction*270
                assert inside(near, field) and not inside(far, field)
                for _ in range(steps):
                    mid = (near+far)/2
                    if inside(mid, field):
                        near = mid
                    else:
                        far = mid
                assert inside(near, field) and not inside(far, field)
                if field == "c2":
                    inner.append((date, near, lon, peak.value))
                else:
                    for d in (1e-6, 1e-5, 1e-4, 1e-3):
                        u = near-direction*d
                        assert inside(u, field)
                        outer.append((date, *point(u), peak.value))
    return inner, outer


if __name__ == "__main__":
    old, new = map(c.CDLL, sys.argv[1:3])
    for library, minor in [(old, 5), (new, 6)]:
        a, b, d = c.c_int(), c.c_int(), c.c_int()
        assert library.mdcVersion(c.byref(a), c.byref(b), c.byref(d)) == 0
        assert (a.value, b.value, d.value) == (3, minor, 0)
    with contextlib.redirect_stdout(io.StringIO()):
        events, data, _ = solar.inputs(Path(sys.argv[3]))
    for label, keys in [("USNO", [k for k in data if k[-1] == 0]),
                        ("NASA", solar.greatest(events)), ("dark/miss", solar.additional_sites())]:
        compare(label, [(date, lat, lon, events[date]["peak"]) for date, lat, lon, _ in keys])
    print("changed sites: date, latitude, longitude, new - old in seconds, magnitude, fraction,",
          "alt and az in radians, mask changed")
    inner, outer = grazes()
    compare("inner", inner)
    compare("outer", outer)
    compare("threshold", [(date, lat, lon, events[date]["peak"]) for date, lat, lon in [
        ("1999-02-16", -13.2764748, 40), ("1999-08-11", 16.74810351, -20),
        ("2023-10-14", -11.735159675715192, -106.6), ("2023-10-14", 34.02978806, -106.6)]])
