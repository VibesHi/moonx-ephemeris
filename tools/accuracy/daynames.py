#!/usr/bin/env python3
"""mdcPhaseUsno against the day names of the USNO Astronomical Applications API.

Usage: daynames.py DATA LIBRARY
  DATA     the input directory (fetch.py almanacs): usno/daynames_*.json
  LIBRARY  OUT/bin/usno.so, the library built as a shared object (build.sh)

Each USNO answer names one civil day at a UTC offset: curphase and fracillum, the lit percent
of the disc at local noon, rounded. The library is asked for the same instant, noon of that day
minus the offset, and its percent and name are compared with the printed ones. The days are
those of tests/gen_usno_goldens.py: every day of 2026 at UTC, February to May 2027 at UTC-5,
and every 121st day of 1700-2100 at UTC, UTC-5 and UTC+9 in turn.

Prints, one row each:
  Differs DAY OFFSET USNOPERCENT LIBRARYPERCENT UNROUNDED USNONAME LIBRARYNAME
                  every day on which the percent or the name differs (names as numbers 0-7)
  Names FIRST-LAST N SAMEPERCENT SAMENAME WORSTPERCENT   per era of years
  Days OFFSET KIND EVENTS NONE ONE TWO MORE   from the library alone: how many days, within three
                  days of each principal phase 1950-2050, have the lit percent that names the
                  phase (0 new, 50 quarter, 100 full), at UTC and UTC-5
"""
import ctypes as C
import datetime as dt
import json
import math
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from usno import D, I, Phase  # noqa: E402

NAMES = {"New Moon": 0, "Waxing Crescent": 1, "First Quarter": 2, "Waxing Gibbous": 3,
         "Full Moon": 4, "Waning Gibbous": 5, "Third Quarter": 6, "Last Quarter": 6,
         "Waning Crescent": 7}
ERAS = [(1700, 1899), (1900, 2025), (2026, 2027), (2028, 2100)]
UNIX_AT_ENGINE_ZERO = 946727936   # 2000-01-01T11:58:56Z
UNIX_EPOCH_ORDINAL = dt.date(1970, 1, 1).toordinal()
DAY = 86400


def library(path):
    lib = C.CDLL(str(Path(path).resolve()))
    lib.mdcPhaseUsno.argtypes = [D, C.POINTER(I), C.POINTER(I)]
    lib.mdcPhaseInfo.argtypes = [D, C.POINTER(D), C.POINTER(D)]
    lib.mdcPhasesInRange.argtypes = [D, D, C.POINTER(Phase), I, C.POINTER(I)]
    return lib


def usno(lib, noon_unix, offset):
    """The library's (percent, name) at an instant given as Unix seconds."""
    name, percent = I(), I()
    assert lib.mdcPhaseUsno(noon_unix - UNIX_AT_ENGINE_ZERO, C.byref(name), C.byref(percent)) == 0
    return percent.value, name.value


def names(lib, root):
    files = sorted((root / "usno").glob("daynames_*.json"))
    assert files, "no daynames_*.json in " + str(root / "usno")
    stats = {era: [0, 0, 0, 0] for era in ERAS}   # N, same percent, same name, worst percent difference
    for path in files:
        data = json.loads(path.read_bytes())["properties"]["data"]
        day, offset = dt.date(data["year"], data["month"], data["day"]), int(data["tz"])
        assert path.stem == f"daynames_{day}_{offset}" and data["tz"] == offset and not data["isdst"]
        printed = int(data["fracillum"].removesuffix("%"))
        noon = (day.toordinal() - UNIX_EPOCH_ORDINAL) * DAY + DAY // 2 - offset * 3600
        percent, name = usno(lib, noon, offset)
        era = next(e for e in ERAS if e[0] <= day.year <= e[1])
        s = stats[era]
        s[0] += 1
        s[1] += percent == printed
        s[2] += name == NAMES[data["curphase"]]
        s[3] = max(s[3], abs(percent - printed))
        if percent != printed or name != NAMES[data["curphase"]]:
            fraction, lit = D(), D()
            assert lib.mdcPhaseInfo(noon - UNIX_AT_ENGINE_ZERO, C.byref(fraction), C.byref(lit)) == 0
            print("Differs", day, f"UTC{offset:+d}", printed, percent, f"{100 * lit.value:.4f}",
                  NAMES[data["curphase"]], name)
    for (first, last), s in stats.items():
        print("Names", f"{first}-{last}", *s)


def days(lib):
    first = (dt.date(1950, 1, 1).toordinal() - UNIX_EPOCH_ORDINAL) * DAY - UNIX_AT_ENGINE_ZERO
    last = (dt.date(2051, 1, 1).toordinal() - UNIX_EPOCH_ORDINAL) * DAY - UNIX_AT_ENGINE_ZERO
    count = I()
    events = (Phase * 6000)()
    assert lib.mdcPhasesInRange(first, last, events, len(events), C.byref(count)) == 0 and count.value < len(events)
    for offset in (0, -5):
        hist = {kind: [0] * 5 for kind in range(4)}
        for e in events[:count.value]:
            # Civil days are cut in Unix time, since the engine's zero is not a midnight.
            local = e.when + UNIX_AT_ENGINE_ZERO + offset * 3600
            midnight = math.floor(local / DAY) * DAY
            want = (0, 50, 100, 50)[e.kind]
            n = sum(usno(lib, midnight + k * DAY + DAY // 2 - offset * 3600, offset)[0] == want for k in range(-3, 4))
            hist[e.kind][min(n, 4)] += 1
        for kind, row in hist.items():
            print("Days", offset, ("New", "First", "Full", "Last")[kind], sum(row), row[0], row[1], row[2], sum(row[3:]))


if __name__ == "__main__":
    lib = library(sys.argv[2])
    names(lib, Path(sys.argv[1]))
    days(lib)
