#!/usr/bin/env python3
"""The library against the USNO Astronomical Applications API, at the printed UT minute.

Usage: usno.py DATA LIBRARY CSV
  DATA     the input directory (fetch.py almanacs): usno/*.json
  LIBRARY  OUT/bin/usno.so, the library built as a shared object (build.sh)
  CSV      the event rows written here

Every USNO phase and season in 1700-2100 is paired in order with the library's sequence; rises and
sets at seven sites on 81 dates spread over that span are paired by direction, including second
events and events that round through midnight, found by shifted search windows. Each CSV row
holds the event, site, printed UT minute, library time (seconds from 2000-01-01 11:58:56, the
engine epoch), library minus print in seconds, the library's Delta T, whether the difference is
within 30 s, whether the library rounds to the printed minute, and for rises and sets the
sensitivity to sampling positions 90 s earlier at the same rotation angle.
Prints presence counts and matched counts.
"""
import csv
import ctypes as C
import datetime as dt
import json
import math
from pathlib import Path
import sys
from collections import Counter

PLACES = {
    "Greenwich": (51.48, 0.0), "New_York": (40.7128, -74.006),
    "Sydney": (-33.8688, 151.2093), "Quito": (-0.1807, -78.4678),
    "Tromso": (69.6496, 18.956), "60N": (60.0, 0.0), "65N": (65.0, 0.0),
}
# Adjacent days requested only to verify midnight date assignment, never scored.
CHECKS = [("New_York", "2021-05-08"), ("New_York", "2048-08-09")]
P = ("New Moon", "First Quarter", "Full Moon", "Last Quarter")
S = ("March equinox", "June solstice", "September equinox", "December solstice")
R = ("Sunrise", "Sunset", "Moonrise", "Moonset")
EPOCH = dt.datetime(2000, 1, 1, 11, 58, 56)
D, I = C.c_double, C.c_int


def dates():
    for i in range(40):
        for j in range(2):
            k = 2*i+j
            year = 1700 + 10*i + 5*j + ((i*3+j) % 5)
            yield dt.date(year, 1 + (5*k + i) % 12, 1 + (11*k+i) % 28)
    yield dt.date(2100, 12, 31)


def requests():
    """File names and API paths of every response used."""
    for year in range(1700, 2101):
        yield f"phases_{year}.json", f"/api/moon/phases/year?year={year}"
    for year in range(1700, 2101):
        yield f"seasons_{year}.json", f"/api/seasons?year={year}"
    for date in dates():
        for name, (lat, lon) in PLACES.items():
            yield (f"{name.lower()}_{date}.json",
                   f"/api/rstt/oneday?date={date}&coords={lat},{lon}&tz=0")
    for name, date in CHECKS:
        lat, lon = PLACES[name]
        yield (f"{name.lower()}_{date}.json",
               f"/api/rstt/oneday?date={date}&coords={lat},{lon}&tz=0")


class Phase(C.Structure):
    _fields_ = [("when", D), ("kind", I)]


class Transit(C.Structure):
    _fields_ = [("when", D), ("kind", I)]


def library(path):
    lib = C.CDLL(str(Path(path).resolve()))
    lib.mdcPhasesInRange.argtypes = [D, D, C.POINTER(Phase), I, C.POINTER(I)]
    lib.mdcNextSunLongitude.argtypes = [D, D, C.POINTER(D)]
    lib.mdcGmst.argtypes = [D, C.POINTER(D)]
    lib.mdcMoonSemidiameter.argtypes = [D, C.POINTER(D)]
    lib.mdcNextMoonTransit.argtypes = [D, D, D, I, C.POINTER(D)]
    lib.mdcMoonTransitsWindow.argtypes = [D, D, D, D, C.POINTER(Transit), I, C.POINTER(I)]
    for fn in (lib.mdcMoonRiseSet, lib.mdcSunRiseSet, lib.mdcMoonTransit, lib.mdcMoonHorizontal):
        fn.argtypes = [D, D, D, C.POINTER(D), C.POINTER(D)]
    lib.modelDeltaT.argtypes = [D]
    lib.modelDeltaT.restype = D
    return lib


def seconds(t):
    return int((t - EPOCH).total_seconds())


def parse(ev, day=None):
    if day is None:
        day = dt.date(ev["year"], ev["month"], ev["day"])
    h, m = map(int, ev["time"].split(":"))
    return dt.datetime.combine(day, dt.time()) + dt.timedelta(hours=h, minutes=m)


def inputs(root):
    data = {}
    checks = {f"{s.lower()}_{d}.json" for s, d in CHECKS}
    for name, _ in requests():
        obj = data[name] = json.loads((root / name).read_bytes())
        if name in checks:
            print(name, [(e["phen"], e["time"]) for k in ("sundata", "moondata") for e in obj["properties"]["data"][k]])
    return data


def measure(root, lib, output):
    data = inputs(root)
    rows, presence = [], []

    def record(label, usno, ours, site="", sensitivity=""):
        t = seconds(usno)
        r = ours - t
        assert math.isfinite(ours) and abs(r) < 86400
        assert (t - 64) % 60 == 0
        rows.append(dict(event=label, site=site, usno=usno.isoformat(" ", "minutes"),
                         ours=ours, residual=r, model=lib.modelDeltaT(ours),
                         window=int(abs(r) <= 30),
                         same=int(math.floor((ours-64+30)/60) == (t-64)//60),
                         shift90=sensitivity))

    # Pad the initial search. Compare two independent sequences in order, never
    # discarding an event merely because its difference is large.
    n = I()
    events = (Phase * 21000)()
    assert lib.mdcPhasesInRange(seconds(dt.datetime(1699, 12, 1)),
                                seconds(dt.datetime(2101, 2, 1)),
                                events, len(events), n) == 0 and n.value < len(events)
    ours = [e for e in events[:n.value] if seconds(dt.datetime(1700, 1, 1))
            <= e.when < seconds(dt.datetime(2101, 1, 1))]
    theirs = []
    for y in range(1700, 2101):
        p = data[f"phases_{y}.json"]
        assert p["year"] == y and len(p["phasedata"]) == p["numphases"]
        for e in p["phasedata"]:
            assert e["year"] == y
            theirs.append((parse(e), P.index(e["phase"])))
        s = data[f"seasons_{y}.json"]
        assert s["year"] == y and s["tz"] == 0 and not s["dst"]
        seq = [e for e in s["data"] if e["phenom"] in ("Solstice", "Equinox")]
        assert [e["month"] for e in seq] == [3, 6, 9, 12]
        for k, e in enumerate(seq):
            assert e["year"] == y and e["phenom"].lower() in S[k]
            t = parse(e)
            when = D()
            assert lib.mdcNextSunLongitude(seconds(t)-10*86400, k*math.pi/2, C.byref(when)) == 0
            record(S[k], t, when.value)
    for e, (usno, k) in zip(ours, theirs, strict=True):
        assert e.kind == k
        record(P[k], usno, e.when)

    for day in dates():
        start = seconds(dt.datetime.combine(day, dt.time()))
        for site, (lat, lon) in PLACES.items():
            obj = data[f"{site.lower()}_{day}.json"]
            assert obj["geometry"]["coordinates"] == [lon, lat]
            d = obj["properties"]["data"]
            assert dt.date(d["year"], d["month"], d["day"]) == day
            assert d["tz"] == 0 and not d["isdst"]

            # Compare upper transit with the one-day listing. Shift the search by
            # half a minute so that the rounded UT date determines membership.
            upper, lower, alt, az, radius = D(), D(), D(), D(), D()
            place = math.radians(lon), math.radians(lat)
            assert lib.mdcMoonTransit(start-30, *place, upper, lower) == 0
            events, count = (Transit * 4)(), I()
            assert lib.mdcMoonTransitsWindow(start-30, start+86400-30, *place, events, 4, count) == 0
            assert count.value <= 4
            for event in events[:count.value]:
                nxt = D()
                assert lib.mdcNextMoonTransit(start-30, *place, event.kind, nxt) == 0
                assert nxt.value == event.when
            uppers = [e.when for e in events[:count.value] if e.kind == 0]
            assert len(uppers) == int(math.isfinite(upper.value))
            listed = [e for e in d["moondata"] if e["phen"] == "Upper Transit"]
            if math.isfinite(upper.value):
                assert lib.mdcMoonHorizontal(upper, *place, alt, az) == 0
                assert lib.mdcMoonSemidiameter(upper, radius) == 0
            visible = math.isfinite(upper.value) and alt.value + radius.value + math.radians(34/60) > 0
            assert len(listed) == int(visible), (site, day, listed, upper.value-start, alt.value)
            if listed:
                print("Transit", site, day, upper.value-seconds(parse(listed[0], day)))
                print("WindowTransit", site, day, uppers[0]-seconds(parse(listed[0], day)))

            # Sensitivity only. Sample positions 90 s earlier while keeping
            # the rotation angle at the original UT. Check at each event.
            def gmst(t):
                result = D()
                assert lib.mdcGmst(t, C.byref(result)) == 0
                return result.value

            def rotation(t):
                return math.remainder(gmst(t) - gmst(t-90), 86400)

            for i, fn in enumerate([lib.mdcSunRiseSet, lib.mdcMoonRiseSet]):
                def scan(t, spin=0):
                    rise, setting = D(), D()
                    assert fn(t, math.radians(lon)+spin*math.tau/86400, math.radians(lat),
                              C.byref(rise), C.byref(setting)) == 0
                    return rise.value, setting.value

                # The public API returns at most one event of each kind per call.
                # Keep the regular midnight result first, then look for another
                # crossing and for adjacent-day events rounding through midnight.
                windows = [(t, scan(t)) for t in (start, start-43200, start+43200)]
                body = ("sundata", "moondata")[i]
                for j, name in enumerate(["Rise", "Set"]):
                    label = R[2*i+j]
                    times = sorted(parse(e, day) for e in d[body] if e["phen"] == name)
                    found = []
                    for origin, pair in windows:
                        value = pair[j]
                        if math.isfinite(value) and all(abs(value-v) > 1 for v, _ in found):
                            assert origin <= value < origin+86400
                            found.append((value, origin))
                    raw = [v for v, _ in found if start <= v < start+86400]
                    printed = sorted((v, o) for v, o in found if start-30 <= v < start+86370)
                    single = int(math.isfinite(windows[0][1][j]))
                    presence.append((label, site, day, len(times), single, len(raw), len(printed)))
                    if len(times) != len(raw) or len(raw) != single:
                        print("Check", label, site, day, times, [v-start for v, _ in found])
                    assert len(times) == len(printed), (label, site, day, times, printed)
                    for when, (value, origin) in zip(times, printed, strict=True):
                        spin = rotation(origin)
                        shifted = scan(origin-90, spin)[j]+90
                        assert abs(shifted-value) < 300 and abs(rotation(shifted)-spin) < 0.001
                        assert abs(lib.modelDeltaT(shifted)-lib.modelDeltaT(shifted-90)) < 0.001
                        record(label, when, value, site, shifted-value)

    rows.sort(key=lambda e: (e["usno"], e["event"], e["site"]))
    with output.open("w") as out:
        w = csv.DictWriter(out, fieldnames=rows[0])
        w.writeheader()
        w.writerows(rows)
    print("Presence", Counter((label, a, b, c, d) for label, site, day, a, b, c, d in presence))
    print("Matched", Counter(r["event"] for r in rows))


if __name__ == "__main__":
    measure(Path(sys.argv[1]) / "usno", library(sys.argv[2]), Path(sys.argv[3]))
