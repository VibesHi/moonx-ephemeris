"""Measure each entry against a published UT1 minute. Run with python3 -B."""
import csv
import ctypes as C
import datetime as dt
import hashlib
import json
import math
from pathlib import Path
import sys
from collections import Counter
from fetch import BASE, CHECKS, PLACES, cached, dates, requests

P = ("New Moon", "First Quarter", "Full Moon", "Last Quarter")
S = ("March equinox", "June solstice", "September equinox", "December solstice")
R = ("Sunrise", "Sunset", "Moonrise", "Moonset")
EPOCH = dt.datetime(2000, 1, 1, 11, 58, 56)
D, I = C.c_double, C.c_int


class Phase(C.Structure):
    _fields_ = [("when", D), ("kind", I)]


def library(root):
    lib = C.CDLL(str((root / "mdc.so").resolve()))
    lib.mdcPhasesInRange.argtypes = [D, D, C.POINTER(Phase), I, C.POINTER(I)]
    lib.mdcNextSunLongitude.argtypes = [D, D, C.POINTER(D)]
    lib.mdcGmst.argtypes = [D, C.POINTER(D)]
    for fn in (lib.mdcMoonRiseSet, lib.mdcSunRiseSet):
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


def inputs(root, partial=False):
    data = {}
    groups = {}
    with (root / "manifest.tsv").open("w") as out:
        print("name", "fetched_utc", "bytes", "sha256", "version", "url", sep="\t", file=out)
        for name, path in requests():
            f = cached(root, name)
            if partial and not f.exists():
                continue
            b = f.read_bytes()
            obj = data[name] = json.loads(b)
            stamp = dt.datetime.fromtimestamp(f.stat().st_mtime, dt.timezone.utc).date()
            print(name, stamp, len(b), hashlib.sha256(b).hexdigest(),
                  obj["apiversion"], BASE + path, file=out, sep="\t")
            g = path.split("?")[0]
            if name in {f"{s.lower()}_{d}.json" for s, d in CHECKS}:
                g = "adjacent day checks"
                print(name, [(e["phen"], e["time"]) for e in obj["properties"]["data"]["moondata"]])
            if g not in groups:
                groups[g] = (Counter(), hashlib.sha256(), hashlib.sha256())
            counts, raw, canon = groups[g]
            counts["files"] += 1
            counts["bytes"] += len(b)
            counts[str(stamp)] += 1
            counts[obj["apiversion"]] += 1
            raw.update(b)
            canon.update(json.dumps(obj, sort_keys=True).encode())
    for name, (counts, raw, canon) in groups.items():
        print(name, counts, raw.hexdigest(), "canonical", canon.hexdigest())
    return data


def measure(root, partial=False):
    lib = library(root)
    data = inputs(root, partial)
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
        p = data.get(f"phases_{y}.json")
        if p:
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
    if partial:
        years = {t.year for t, k in theirs}
        ours = [e for e in ours if (EPOCH + dt.timedelta(seconds=e.when)).year in years]
    for e, (usno, k) in zip(ours, theirs, strict=True):
        assert e.kind == k
        record(P[k], usno, e.when)

    for day in dates():
        start = seconds(dt.datetime.combine(day, dt.time()))
        for site, (lat, lon) in PLACES.items():
            obj = data.get(f"{site.lower()}_{day}.json")
            if obj is None and partial:
                continue
            assert obj["geometry"]["coordinates"] == [lon, lat]
            d = obj["properties"]["data"]
            assert dt.date(d["year"], d["month"], d["day"]) == day
            assert d["tz"] == 0 and not d["isdst"]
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
                        if math.isfinite(value) and all(abs(value-v)>1 for v, _ in found):
                            assert origin <= value < origin+86400
                            found.append((value, origin))
                    raw = [v for v, _ in found if start <= v < start+86400]
                    printed = sorted((v,o) for v,o in found if start-30 <= v < start+86370)
                    single = int(math.isfinite(windows[0][1][j]))
                    presence.append((label, site, day, len(times), single, len(raw), len(printed)))
                    if len(times) != len(raw) or len(raw) != single:
                        print("Check", label, site, day, times, [v-start for v,_ in found])
                    assert len(times) == len(printed), (label, site, day, times, printed)
                    for when, (value, origin) in zip(times, printed, strict=True):
                        spin = rotation(origin)
                        shifted = scan(origin-90, spin)[j]+90
                        assert abs(shifted-value) < 300 and abs(rotation(shifted)-spin) < 0.001
                        assert abs(lib.modelDeltaT(shifted)-lib.modelDeltaT(shifted-90)) < 0.001
                        record(label, when, value, site, shifted-value)

    rows.sort(key=lambda e: (e["usno"], e["event"], e["site"]))
    with (root / "events.csv").open("w") as out:
        w = csv.DictWriter(out, fieldnames=rows[0])
        w.writeheader()
        w.writerows(rows)
    with (root / "presence.csv").open("w") as out:
        w = csv.writer(out)
        w.writerow(["event", "site", "date", "usno", "single", "ours", "printed"])
        w.writerows(presence)
    print("Presence", Counter((label, a, b, c, d) for label, site, day, a, b, c, d in presence))
    print("Matched", Counter(r["event"] for r in rows))


if __name__ == "__main__":
    measure(Path(sys.argv[1]), "--partial" in sys.argv)
