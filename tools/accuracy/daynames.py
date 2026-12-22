#!/usr/bin/env python3
"""mdcPhaseUsno and mdcDayPhase against the USNO Astronomical Applications API.

Usage: daynames.py DATA LIBRARY
  DATA     the input directory (fetch.py almanacs): usno/daynames_*.json and usno/phases_*.json
  LIBRARY  OUT/bin/usno.so, the library built as a shared object (build.sh)

Each USNO answer names one civil day at a UTC offset: curphase and fracillum, the lit percent
of the disc at local noon, rounded. The library is asked for the same instant, noon of that day
minus the offset, and its percent and name are compared with the printed ones. The days are
those of tests/gen_usno_goldens.py: every day of 2026 at UTC, February to May 2027 at UTC-5,
and every 121st day of 1700-2100 at UTC, UTC-5 and UTC+9 in turn.

mdcDayPhase is asked for every UT day of 1700-2100. In its astronomical system a day on which USNO
lists a phase must have the name of that phase, and any other day the crescent or gibbous that follows
the last listed phase.

Prints, one row each:
  Differs DAY OFFSET USNOPERCENT LIBRARYPERCENT UNROUNDED USNONAME LIBRARYNAME
                  every day on which the percent or the name differs (names as numbers 0-7)
  Names FIRST-LAST N SAMEPERCENT SAMENAME WORSTPERCENT   per era of years
  Days OFFSET KIND EVENTS NONE ONE TWO MORE   from the library alone: how many days, within three
                  days of each principal phase 1950-2050, have the lit percent that names the
                  phase (0 new, 50 quarter, 100 full), at UTC and UTC-5
  Listed DAYS PHASEDAYS SAMEDAYS SAMEPHASEDAYS   mdcDayPhase against the listed phases
  Unlisted DAY EXPECTED LIBRARY   every day on which that name differs
  Systems OFFSET DAYS PHASEDAYS DIFFER DIFFERONPHASEDAYS STARTS NOONASTRONOMICAL NOONASTROLOGICAL
                  from the library alone, over the civil days of 1950-2050 at UTC and UTC-5: days
                  with a principal phase, days that the two systems of mdcDayPhase name differently,
                  days in which a 45-degree sector begins, and days on which mdcPhaseOctant at
                  local noon differs from the astronomical and from the astrological name
  Sectors N SHORTEST LONGEST   the complete 45-degree sectors in the supported times, hours
"""
import ctypes as C
import datetime as dt
import json
import math
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from usno import D, I, P, Phase, parse  # noqa: E402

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
    lib.mdcDayPhase.argtypes = [D, D, I, C.POINTER(I)]
    lib.mdcPhaseOctant.argtypes = [D, C.POINTER(I)]
    lib.mdcNextOctantAfter.argtypes = [D, C.POINTER(D), C.POINTER(I)]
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


def midnight(day, offset=0):
    """The start of a civil day in engine seconds."""
    return (day.toordinal() - UNIX_EPOCH_ORDINAL) * DAY - offset * 3600 - UNIX_AT_ENGINE_ZERO


def day_phase(lib, start, system):
    name = I()
    assert lib.mdcDayPhase(start, start + DAY, system, C.byref(name)) == 0
    return name.value


def listed(lib, root):
    phases = {}
    for year in range(1700, 2101):
        for e in json.loads((root / "usno" / f"phases_{year}.json").read_bytes())["phasedata"]:
            day = parse(e).date()
            assert day.year == year and day not in phases
            phases[day] = P.index(e["phase"])
    current = (2 * phases[min(phases)] + 7) % 8
    n = same = same_phase = 0
    for ordinal in range(dt.date(1700, 1, 1).toordinal(), dt.date(2101, 1, 1).toordinal()):
        day = dt.date.fromordinal(ordinal)
        kind = phases.get(day)
        expected = current if kind is None else 2 * kind
        if kind is not None:
            current = 2 * kind + 1
        name = day_phase(lib, midnight(day), 0)
        n += 1
        same += name == expected
        same_phase += kind is not None and name == expected
        if name != expected:
            print("Unlisted", day, expected, name)
    print("Listed", n, len(phases), same, same_phase)


def systems(lib):
    for offset in (0, -5):
        n = phase_days = differ = differ_phase = starts = noon_astronomical = noon_astrological = 0
        for ordinal in range(dt.date(1950, 1, 1).toordinal(), dt.date(2051, 1, 1).toordinal()):
            start = midnight(dt.date.fromordinal(ordinal), offset)
            astronomical, astrological = day_phase(lib, start, 0), day_phase(lib, start, 1)
            when, entered, octant = D(), I(), I()
            assert lib.mdcNextOctantAfter(start, C.byref(when), C.byref(entered)) == 0
            assert lib.mdcPhaseOctant(start + DAY // 2, C.byref(octant)) == 0
            has_phase = astronomical % 2 == 0
            n += 1
            phase_days += has_phase
            differ += astronomical != astrological
            differ_phase += has_phase and astronomical != astrological
            starts += when.value < start + DAY
            noon_astronomical += octant.value != astronomical
            noon_astrological += octant.value != astrological
        print("Systems", offset, n, phase_days, differ, differ_phase, starts, noon_astronomical, noon_astrological)


def sectors(lib):
    century = 36525 * DAY
    when, entered = D(-40 * century), I()
    last, spans = None, []
    while when.value + 60 <= 10 * century:
        assert lib.mdcNextOctantAfter(when.value + (60 if last else 0), C.byref(when), C.byref(entered)) == 0
        if last:
            spans.append(when.value - last)
        last = when.value
    print("Sectors", len(spans), f"{min(spans) / 3600:.3f} {max(spans) / 3600:.3f}")


if __name__ == "__main__":
    lib = library(sys.argv[2])
    names(lib, Path(sys.argv[1]))
    days(lib)
    listed(lib, Path(sys.argv[1]))
    systems(lib)
    sectors(lib)
