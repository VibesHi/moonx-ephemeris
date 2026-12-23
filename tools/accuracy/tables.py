#!/usr/bin/env python3
"""Print the docs/accuracy.md tables of one sweep group from its raw outputs.

Usage: tables.py GROUP RAW [--compare docs/accuracy.md]
RAW is OUT/GROUP from run.sh. Tables are printed as Markdown in the published form: the same rows,
columns and decimals. Figures quoted in the page's prose follow each table as "Text:" lines.
--compare lists the printed table rows that do not appear verbatim in the given page, so a
contributor sees at once which published figures moved, and the figures of the "Text:" lines that
the page does not quote. When all match, it records the sources the outputs were built from in
tests/fingerprints.tsv (refused if they have changed since).
"""
import argparse
import ast
from collections import defaultdict
import math
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
SUPERSCRIPT = str.maketrans("-0123456789", "⁻⁰¹²³⁴⁵⁶⁷⁸⁹")
FIGURE = re.compile(r"(?<![\w.,])(?:\d{1,3}(?:,\d{3})+|\d+)(?:\.\d+)?")


class Stat:
    """N, mean, RMS and the signed value of largest magnitude."""

    def __init__(self, n=0, total=0.0, square=0.0, peak=0.0, when=""):
        self.n, self.total, self.square, self.peak, self.when = n, total, square, peak, when

    @classmethod
    def from_rms(cls, n, mean, rms, peak, when=""):
        return cls(n, mean * n, rms * rms * n, peak, when)

    def merge(self, other):
        if not self.n or abs(other.peak) > abs(self.peak):
            self.peak, self.when = other.peak, other.when
        self.n += other.n
        self.total += other.total
        self.square += other.square
        return self

    def add(self, x, when=""):
        return self.merge(Stat(1, x, x * x, x, when))

    @property
    def rms(self):
        return math.sqrt(self.square / self.n)

    @property
    def mean(self):
        return self.total / self.n

    @property
    def worst(self):
        return abs(self.peak)


def number(x, digits):
    """Fixed decimals with thousands separators; digits "e" gives three significant figures."""
    if digits == "e":
        if x == 0:
            return "0"
        mantissa, exponent = f"{x:.2e}".split("e")
        return f"{mantissa}×10{str(int(exponent)).translate(SUPERSCRIPT)}"
    text = f"{abs(x):,.{digits}f}"
    return ("−" if x < 0 and float(text.replace(",", "")) != 0 else "") + text


def signed(x, digits):
    return ("+" if x >= 0 else "") + number(x, digits)


def pair(s, a, b=None):
    """RMS / worst; b defaults to a."""
    if s.n and s.square == 0 and s.peak == 0:
        return "0 / 0"
    return f"{number(s.rms, a)} / {number(s.worst, a if b is None else b)}"


def count(n):
    return f"{n:,}"


def cell(s, a, b=None):
    """N · RMS / worst."""
    return f"{count(s.n)} · {pair(s, a, b)}"


class Page:
    def __init__(self):
        self.lines = []
        self.rows = []
        self.pins = []  # (test file, text it must contain): the tests group's pinned values

    def table(self, title, header, rows, align=None):
        self.lines += ["", f"### {title}", ""]
        self.lines.append("| " + " | ".join(header) + " |")
        self.lines.append("|" + "|".join(align or ["---"] + ["---:"] * (len(header) - 1)) + "|")
        for row in rows:
            line = "| " + " | ".join(row) + " |"
            self.lines.append(line)
            self.rows.append(line)

    def text(self, line):
        self.lines.append("Text: " + line)


# Readers for the raw formats ---------------------------------------------------------------

def read_report(path):
    """Rows of common.h report(): "label item era N mean RMS peak date JD"; era "*" kept."""
    out = {}
    for line in Path(path).read_text().splitlines():
        label, item, era, n, mean, rms, peak, date, jd = line.split()
        if era == "*":
            out[label, item] = Stat.from_rms(int(n), float(mean), float(rms), float(peak), date)
    return out


def read_book(path):
    """book.h rows "era key N sum squares peak JD site aux", pooled over eras; also by era."""
    pooled, by_era = defaultdict(Stat), defaultdict(Stat)
    for line in Path(path).read_text().splitlines():
        era, key, n, total, square, peak, jd, *_ = line.split()
        s = Stat(int(n), float(total), float(square), float(peak), jd)
        pooled[key].merge(Stat(s.n, s.total, s.square, s.peak, jd))
        by_era[int(era), key].merge(s)
    return pooled, by_era


def read_positions(path):
    """positions.txt rows "century field N sum squares extreme JD", pooled by field."""
    out = defaultdict(Stat)
    for line in Path(path).read_text().splitlines():
        century, field, n, total, square, peak, jd = line.split()
        out[int(field)].merge(Stat(int(n), float(total), float(square), float(peak), jd))
    return out


def read_local(path):
    """local.txt rows "<key words> N mean RMS worst JD"."""
    out = {}
    for line in Path(path).read_text().splitlines():
        *key, n, mean, rms, worst, jd = line.split()
        out[" ".join(key)] = Stat.from_rms(int(n), float(mean), float(rms), float(worst), jd)
    return out


def read_sofa(path):
    """clocks rows "era label N mean RMS worst UT lon lat"; era 10 is the whole interval."""
    out = {}
    for line in Path(path).read_text().splitlines():
        era, label, n, mean, rms, worst, when, *_ = line.split()
        if era == "10":
            out[label] = Stat.from_rms(int(n), float(mean), float(rms), float(worst), when)
    return out


def read_ranges(path):
    out = {}
    for line in Path(path).read_text().splitlines():
        label, n, mean, rms, low, high, *_ = line.split()
        out[label] = (int(n), float(low), float(high))
    return out


def read_counter(path):
    last = Path(path).read_text().splitlines()[-1]
    return ast.literal_eval(re.fullmatch(r"Counter\((.*)\)", last).group(1))


def read_apsides(path):
    """moon_apsides rows: library minus DE441 by kind, "s" in seconds and "km", the library's times and its
    distances by kind."""
    out, times, distances = defaultdict(Stat), [], defaultdict(list)
    for line in Path(path).read_text().splitlines():
        kind, t, ref, km, ref_km = line.split()
        out[int(kind), "s"].add((float(t) - float(ref)) * 86400)
        out[int(kind), "km"].add(float(km) - float(ref_km))
        times.append(float(t))
        distances[int(kind)].append(float(km))
    return out, times, distances


def read_walks(raw):
    """crossings rows, by family: all events; Sun 30 deg with k % 3 == 0 as family 6 (seasons)."""
    out = defaultdict(Stat)
    for i in range(10):
        with (raw / f"walk{i}.txt").open() as stream:
            for line in stream:
                field = line.split()
                family, k, error = int(field[0]), int(field[1]), float(field[5])
                out[family].add(error)
                if family in (1, 3):
                    out[family, "back"].add(float(field[14]))
                    out[family, "delta"].add(float(field[15]))
                if family == 1 and k % 3 == 0:
                    out[6].add(error)
    return out


# The reference group -----------------------------------------------------------------------

BODIES = [("Mercury", 1), ("Venus", 2), ("Mars", 4), ("Jupiter", 5), ("Saturn", 6), ("Uranus", 7),
          ("Neptune", 8), ("Pluto", 9)]


def reference(raw, page):
    pos = read_positions(raw / "positions.txt")
    chiron = read_report(raw / "chiron.txt")
    # (label, longitude, latitude, distance fields), decimals (RMS, worst) per column
    rows = [("Sun", (13, 14, 15), (5, 5), (5, 5), (2, 2)),
            ("Moon", (5, 6, 2), (4, 4), (4, 4), (3, 3))]
    lat = {"Mercury": (5, 4), "Venus": (5, 4), "Mars": (5, 4), "Jupiter": (5, 4), "Saturn": (5, 4),
           "Uranus": (5, 4), "Neptune": (5, 4), "Pluto": (5, 4)}
    for name, body in BODIES:
        f = 10 * (body + 1)
        rows.append((name, (f, f + 1, f + 2), (5, 4) if body < 9 else (5, 4), lat[name], (1, 1)))
    table = []
    for name, (l, b, r), dl, db, dr in rows:
        table.append([name, count(pos[l].n), pair(pos[l], *dl), pair(pos[b], *db), pair(pos[r], *dr)])
    c = [chiron["Chiron", k] for k in ("lon", "lat", "km")]
    table.append(["Chiron", count(c[0].n), pair(c[0], 5, 5), pair(c[1], 5, 5), pair(c[2], 1, 1)])
    page.table("Positions", ["Body", "N per coordinate", "Longitude ″", "Latitude ″", "Distance km"],
               table)
    page.text(f"Moon right ascension {pair(pos[8], 3)}″, declination {pair(pos[9], 3)}″ "
              f"(N = {count(pos[8].n)} each)")

    calendar = {}
    for line in (raw / "calendar.txt").read_text().splitlines():
        name, n, *v = line.split()
        calendar[name] = Stat.from_rms(int(n), *map(float, v)) if v else int(n)
    page.table("Solar equatorial coordinates", ["Coordinate", "N", "DE441 and SOFA", "Horizons"], [
        [label, count(calendar[tag].n), pair(calendar[tag+"De"], 4), pair(calendar[tag], 4)] for tag, label in
        [("ra", "Right ascension ″"), ("dec", "Declination ″"), ("km", "Range km")]])
    page.table("Most recent Moon crossings", ["Boundary", "N", "Round trip s", "Horizons longitude ″"], [
        [label, count(calendar[tag].n), pair(calendar[tag+"Time"], 9), pair(calendar[tag], 4)]
        for tag, label in [("tropical", "Tropical"), ("lahiri", "Lahiri"),
                           ("fagan", "Fagan–Bradley"), ("kp", "Krishnamurti"),
                           ("raman", "Raman"), ("constellation", "Constellation")]])
    page.table("Civil windows and lunar days", ["Check", "N", "RMS / worst s"], [
        [label, count(calendar[tag].n), pair(calendar[tag], digits)]
        for tag, label, digits in [("usno", "24 h vs USNO", 2), ("dst", "23 and 25 h vs daily calls", 6),
                                   ("start", "Day start vs walk", 6), ("end", "Day end vs walk", 12),
                                   ("complete", "Complete day end vs walk", 12)]])
    page.text(f"Both sources report {calendar['absent']} absent events")
    page.text(f"The 30-hour limit leaves {count(calendar['missing'])} ends unavailable")
    page.table("Meridian passages", ["Moon transits", "N", "RMS / worst s"], [
        [label, count(calendar[tag].n), pair(calendar[tag], digits)]
        for tag, label, digits in [("upper", "Upper vs DE441", 6), ("lower", "Lower vs DE441", 6),
                                   ("transitDaily", "Window vs daily call", 9)]])

    ranges = read_ranges(raw / "ranges.txt")

    def span(key, digits, joiner="–"):
        n, low, high = ranges[key]
        if joiner == " to ":
            return f"{signed(low, digits)} to {signed(high, digits)}"
        return f"{number(low, digits)}–{number(high, digits)}"
    page.table("Output ranges", ["Library output", "Moon", "Sun"], [
        ["Range, km", span("moonKm", 0), span("sunKm", 0)],
        ["Latitude, degrees", span("moonLat", 3, " to "), span("sunLat", 6, " to ")],
        ["Geocentric semidiameter, ″", span("moonSD", 2), span("sunSD", 2)],
        ["Hourly motion, degrees per day", span("moonDegDay", 3), span("sunDegDay", 4)]])
    page.text(f"{count(ranges['moonKm'][0])} hourly samples, "
              f"{count(ranges['moonDegDay'][0])} consecutive longitude differences")
    page.text(f"Hour angle of the Moon, {count(ranges['moonHourAngle'][0])} changes in one hour, "
              f"{span('moonHourAngle', 6)} degrees")

    r, _ = read_book(raw / "r.stats")
    h, h_era = read_book(raw / "h.stats")
    sky = [("Moon altitude ″", "DE full", r["R.M.y"], 3), ("Moon azimuth ″", "DE full", r["R.M.x"], (3, 1)),
           ("Moon sky separation ″", "DE full", r["R.M.sep"], 3),
           ("Sun altitude ″", "DE full", r["R.S.y"], (5, 4)), ("Sun azimuth ″", "DE full", r["R.S.x"], (4, 2)),
           ("Sun sky separation ″", "DE full", r["R.S.sep"], (4, 4)),
           ("Moon sky separation ″", "Horizons Q4 full", h["H.M.sep"], 2),
           ("Sun sky separation ″", "Horizons Q4 full", h["H.S.sep"], 2),
           ("Moon sky separation ″", "Q4, 1900–2100 subset", h_era[5, "H.M.sep"], 3),
           ("Sun sky separation ″", "Q4, 1900–2100 subset", h_era[5, "H.S.sep"], 3),
           ("Lunar elongation in longitude ″", "DE full", r["R.lon"], 3),
           ("Phase fraction, turns", "DE full", r["R.cycle"], "e"),
           ("Directed angular separation ″", "DE full", r["R.prec"], 3),
           ("Moon illuminated fraction, pp", "DE phase triangle, full", r["R.lit"], 6),
           ("Moon illuminated fraction, pp", "Horizons Q10 full", h["H.lit"], 5),
           ("Earth illuminated fraction, pp", "Horizons Q10 from Moon, full", h["H.reverse"], 4),
           ("Moon semidiameter ″", "DE reception range, full", r["R.moon"], (6, 5)),
           ("Sun semidiameter ″", "DE retarded range, full", r["R.sun"], 6),
           ("Moon semidiameter ″", "Horizons Q13 / 2, full", h["H.moon"], 4),
           ("Sun semidiameter ″", "Horizons Q13 / 2, full", h["H.sun"], 6),
           ("Bright limb angle °", "DE pre-parallax tangent, full", r["R.geo"], (6, 3)),
           ("Bright limb angle °", "DE topocentric tangent, full", r["R.pa"], 2)]
    page.table("Local pointing and appearance", ["Quantity", "Reference and era", "N", "RMS / worst"],
               [[q, ref, count(s.n), pair(s, *(d if isinstance(d, tuple) else (d,)))] for q, ref, s, d in sky],
               ["---", "---", "---:", "---:"])
    page.text(f"Control, DE station calculation vs Horizons Q4: Moon {pair(h['H.checkM.sep'], 2)}″, "
              f"Sun {pair(h['H.checkS.sep'], 2)}″ (N = {count(h['H.checkM.sep'].n)})")
    page.table("Parallactic angle and geographic subpoints", ["Comparison", "N", "RMS / worst ″"], [
        [label, count(s.n), pair(s, digits)] for label, s, digits in [
            ("Parallactic angle, DE441", r["R.q"], 4),
            ("Within 2° of zenith", r["R.q.Z"], 4),
            ("Within 2° of nadir", r["R.q.D"], 4),
            ("Outside both caps", r["R.q.other"], 4),
            ("Parallactic angle, Horizons Q4", h["H.q"], 3),
            ("Q4 within 2° of zenith", h["H.q.Z"], 3),
            ("Q4 within 2° of nadir", h["H.q.D"], 3),
            ("Q4 outside both caps", h["H.q.other"], 3),
            ("Q4, 1900–2100 subset", h_era[5, "H.q"], 3),
            ("Sublunar longitude", r["R.subM.x"], 4),
            ("Sublunar latitude", r["R.subM.y"], 4),
            ("Sublunar normal separation", r["R.subM.sep"], 4),
            ("Subsolar longitude", r["R.subS.x"], 4),
            ("Subsolar latitude", r["R.subS.y"], 4),
            ("Subsolar normal separation", r["R.subS.sep"], 4),
            ("Moon at returned point vs zenith", r["R.subM.zenith"], "e"),
            ("Sun at returned point vs zenith", r["R.subS.zenith"], "e")]])
    page.text(f"Undefined parallactic angles: {round(r['R.q.singular'].square)} of {count(r['R.q.singular'].n)} "
              f"DE441 and {round(h['H.q.singular'].square)} of {count(h['H.q.singular'].n)} Horizons samples")

    ph = read_report(raw / "phase_angle.txt")
    page.table("Physical lunar phase angle", ["Comparison", "N", "Mean ″", "RMS / worst ″"], [
        [label, count(s.n), signed(s.mean, 5), pair(s, 5)] for label, s in [
            ("DE441 calculation vs Q43", ph["ref", "all"]),
            ("Two uncorrected rays vs Q43", ph["raw", "all"]),
            ("Physical angle vs Q43", ph["angle", "all"]),
            ("Broad grid vs Q43", ph["angle", "wide"]),
            ("2024–2030 daily vs Q43", ph["angle", "daily"]),
            ("2024 solar eclipse vs Q43", ph["angle", "solar"]),
            ("2025 lunar eclipse vs Q43", ph["angle", "lunar"]),
            ("Physical angle vs Q24", ph["sto", "all"]),
            ("Q24 minus Q43", ph["columns", "all"]),
            ("Inverted lit fraction vs Q43", ph["lit", "all"]),
            ("Apparent triangle with both latitudes vs Q43", ph["triangle", "all"]),
            ("Physical angle vs DE441 daily", ph["grid", "all"]),
            ("Within 1° of 0 or π", ph["alignment", "all"]),
            ("Within 1° of π/2", ph["right", "all"]),
            ("Range under 360,000 km", ph["near", "all"]),
            ("Range over 405,000 km", ph["far", "all"]),
            ("Both supported limits", ph["ends", "all"])]])
    page.text(f"Lit fraction vs Q10 at {count(ph['q10', 'all'].n)} instants: {pair(ph['q10', 'all'], 6)} pp")
    page.table("Velocity sampling", ["TT half-step", "N", "RMS / worst ″ vs 0.01 d"], [
        [f"{h:g} d", count(s.n), pair(s, 'e')]
        for h in (.001, .005, .02) for s in [ph["step", f"{h:.6f}"]]])
    sign_stats = read_report(raw / "sign-intervals.txt")
    systems = [("tropical","Tropical"), ("lahiri","Lahiri"), ("fagan","Fagan–Bradley"), ("kp","Krishnamurti"),
               ("raman","Raman"), ("sky","Astronomical")]
    page.table("Zodiac position", ["System", "N", "Different signs", "Offset ″", "Width ″"], [
        [label, count(sign_stats[key, "wrong"].n), count(round(sign_stats[key, "wrong"].total)),
         pair(sign_stats[key, "offset"], 6), pair(sign_stats[key, "width"], "e")]
        for key,label in systems])
    page.table("Complete sign intervals", ["System", "Moon exits", "Moon s", "Sun exits", "Sun s"], [
        [label, count(m.n), pair(m, 4), count(s.n), pair(s, 4)]
        for key,label in systems for m,s in [(sign_stats["moon-"+key,"time"], sign_stats["sun-"+key,"time"])]])
    for key,label in [("moon-sky","Moon"),("sun-sky","Sun")]:
        misses = sign_stats[key,"estimate"]
        page.text(f"{label} constellation estimates on the prior side: {count(round(misses.total))} "
                  f"of {count(misses.n)}, time difference {pair(sign_stats[key, 'delta'], 7)} s")
    walks = read_walks(raw)
    octants = read_report(raw / "definitions.txt")
    n, _ = read_book(raw / "n.stats")
    sidereal = read_report(raw / "sidereal.txt")
    angles = read_report(raw / "moon_sun_angle.txt")
    page.table("Previous Sun crossings", ["Boundary", "N", "Previous vs DE441 s", "Previous vs next s"], [
        [label, count(ref.n), pair(ref, 4), pair(delta, 7)] for label, ref, delta in [
            ("Tropical", walks[1,"back"], walks[1,"delta"]),
            ("Lahiri", sidereal["previous","sun"], sidereal["direction","sun"]),
            ("Fagan–Bradley", sidereal["backAnnual","1"], sidereal["directionsAnnual","1"]),
            ("Krishnamurti", sidereal["backAnnual","2"], sidereal["directionsAnnual","2"]),
            ("Raman", sidereal["backAnnual","3"], sidereal["directionsAnnual","3"]),
            ("Constellation", walks[3,"back"], walks[3,"delta"])]])
    page.table("Fagan–Bradley Moon crossings", ["Direction", "N", "RMS / worst s"], [
        [label,count(r.n),pair(r,n)] for label,key,n in [
            ("Next vs DE441","forwardAnnual",4),("Previous vs DE441","backAnnual",4),
            ("Previous vs next","directionsAnnual",7)] for r in [sidereal[key,"faganMoon"]]])
    for model, name in (("1","Fagan–Bradley"),("2","Krishnamurti"),("3","Raman")):
        page.text(f"{name} forward solar roots vs DE441: {pair(sidereal['forwardAnnual', model], 4)} s")
    events = [("New, first quarter, full and last quarter", walks[0], 3),
              ("All eight octant boundaries", octants["octant", "all"], 3),
              ("Intermediate 45° + 90° k boundaries", octants["octant", "odd"], 3),
              ("Moon–Sun angles, every multiple of 0.1°", angles["next", "all"], 3),
              ("Most recent new moon, queried one day later", n["D.new"], 3),
              ("Age in elapsed seconds at that query", n["D.age"], 3),
              ("Equinoxes and solstices", walks[6], (2, 3)),
              ("Tropical Sun sign changes", walks[1], (2, 3)),
              ("Tropical Moon sign changes", walks[2], (2, 3)),
              ("Sidereal Sun sign changes", sidereal["sidereal", "10"], 3),
              ("Sidereal Moon sign changes", sidereal["sidereal", "301"], 3),
              ("Sun, 13 constellation signs", walks[3], (2, 3)),
              ("Moon, 13 constellation signs", walks[4], (2, 3))]
    table = []
    for name, s, d in events:
        a, b = d if isinstance(d, tuple) else (d, d)
        table.append([name, count(s.n), number(s.rms, a), number(s.worst, b)])
    page.table("Phase and longitude events", ["Event", "N", "RMS", "Worst"], table)
    apsides, times, distances = read_apsides(raw / "moon_apsides.txt")
    page.table("Perigee and apogee", ["Event", "N", "Time s", "Distance km"], [
        [label, count(apsides[kind, "s"].n), pair(apsides[kind, "s"], 2), pair(apsides[kind, "km"], 3)]
        for kind, label in [(0, "Perigee"), (1, "Apogee")]])
    gaps = [b - a for a, b in zip(times, times[1:])]
    page.text(f"The previous search agrees in {count(2 * len(times))} checks. Events are {number(min(gaps), 2)} to "
              f"{number(max(gaps), 2)} days apart. Perigees lie at {min(distances[0]):,.0f} to {max(distances[0]):,.0f} km, "
              f"apogees at {min(distances[1]):,.0f} to {max(distances[1]):,.0f} km")
    o = r["R.oct"]
    page.text(f"Instantaneous octant labels: {round(o.total):,} of {count(o.n)} differ "
              f"(0/1 RMS {number(o.rms, 5)}, worst {number(o.worst, 0)})")
    page.text(f"Previous Moon–Sun angle searches: N = {count(angles['back', 'all'].n)}, "
              f"{pair(angles['back', 'all'], 0)} s from the next search")
    page.text(f"Inclusive backward lookup at returned new moons: N = {count(n['D.self'].n)}, "
              f"{pair(n['D.self'], 0)} s")

    local = read_local(raw / "local.txt")
    bands = [("low", "0°, ±35°, ±55°"), ("mid", "±60°, ±64°"), ("circle", "±66°, ±68°"),
             ("high", "±70°, ±78°, ±85°")]
    digits = {"sunrise": {"low": (5, 4), "mid": (5, 4), "circle": (5, 3), "high": (5, 3)},
              "moonrise": {"low": (4, 3), "mid": (4, 3), "circle": (4, 3), "high": (4, 3)}}
    digits["sunset"], digits["moonset"] = digits["sunrise"], digits["moonrise"]
    page.table("Local events and lunar days", ["Latitudes sampled", "Sunrise", "Sunset", "Moonrise", "Moonset"],
               [[label] + [cell(local[f"{band} {k}"], *digits[k][band])
                           for k in ("sunrise", "sunset", "moonrise", "moonset")] for band, label in bands])
    presence = Stat()
    for band, _ in bands:
        for k in ("sunrise", "sunset", "moonrise", "moonset"):
            presence.merge(local[f"{band} {k} presence"])
    page.text(f"Presence decisions: N = {count(presence.n)}, 0/1 {pair(presence, 0)}")
    search = {"next": {"low": (4, 3), "mid": (4, 3), "circle": (4, 3), "high": (4, 3)},
              "start": {"low": (4, 3), "mid": (4, 3), "circle": (4, 3), "high": (4, 3)}}
    page.table("Search at the same sites", ["Search at the same sites, full era",
                                            "Next moonrise, N · RMS / worst s", "Next lunar day, N · RMS / worst s"],
               [[label] + [cell(local[f"{band} {k}"], *search[k][band]) for k in ("next", "start")]
                for band, label in bands])
    day = Stat()
    for band, _ in bands:
        day.merge(local[f"{band} day"])
    page.text(f"Day numbers: {round(day.square):,} of {count(day.n)} differ "
              f"(RMS {number(day.rms, 5)} day, worst {number(day.worst, 0)} day)")
    page.table("Complete local days", ["Complete day vs DE441", "N", "RMS / worst"], [
        [label, count(local[key].n), pair(local[key], digits)]
        for key, label, digits in [("interval day", "Number, days", 5),
                                   ("interval start", "Start, s", 5), ("interval end", "End, s", 5)]])

    stress = read_counter(raw / "stress.txt")
    numbers = {k[1]: v for k, v in stress.items() if k[0] == "number"}
    total = sum(numbers.values())
    wrong = sum(v for k, v in numbers.items() if k)
    square = sum(v * k * k for k, v in numbers.items())
    rise = stress.get(("rise", 0), 0) + stress.get(("rise", 1), 0)
    start = stress.get(("start", 0), 0) + stress.get(("start", 1), 0)
    page.text(f"Stress test: {wrong:,} of {total:,} day numbers differ "
              f"({number(math.sqrt(square / total), 5)} / {max((abs(k) for k in numbers if k), default=0)} day); "
              f"next rise wrong {stress.get(('rise', 1), 0):,} of {rise:,}, next start wrong "
              f"{stress.get(('start', 1), 0):,} of {start:,} (0/1 RMS "
              f"{number(math.sqrt(stress.get(('rise', 1), 0) / rise), 5)}); resets found "
              f"{stress.get(('reset', 0), 0):,} of {stress.get(('reset', 0), 0) + stress.get(('reset', 1), 0):,}")

    s45 = read_report(raw / "site_45n.txt")
    page.table("Full interval at 45° N", ["Full interval at 45° N", "N", "RMS s", "Worst s"], [
        [name, count(s.n), number(s.rms, a), number(s.worst, b)] for name, s, a, b in [
            ("Sunrise", s45["sun", "rise"], 6, 5), ("Sunset", s45["sun", "set"], 6, 5),
            ("Moonrise", s45["moon", "rise"], 5, 4), ("Moonset", s45["moon", "set"], 5, 4),
            ("Lunar-day start, rise or reset", s45["start", "all"], 5, 3),
            ("Complete day boundary", s45["interval", "boundary"], 5, 3)]])
    misses, extras, labels = (s45["interval", k] for k in ("missed", "extra", "number"))
    page.text(f"Complete day walk: {round(misses.square)} missed of {count(misses.n)}, "
              f"{round(extras.square)} extra of {count(extras.n)}, day number RMS / worst "
              f"{pair(labels, 5)} over {count(labels.n)} matches")

    rates = read_report(raw / "rates.txt")
    stations = read_report(raw / "stations.txt")
    ingresses = read_report(raw / "ingresses.txt")
    rate_digits = {1: (3, 2), 2: (4, 2), 4: (5, 2), 5: (4, 2), 6: (4, 2), 7: (4, 2), 8: (5, 2), 9: (5, 2),
                   2002060: (5, 3)}
    table = []
    for name, body in BODIES + [("Chiron", 2002060)]:
        key = str(body)
        table.append([name, cell(rates["rate", key], *rate_digits[body]), cell(stations["station", key], 2),
                      cell(ingresses["ingress", key], 2)])
    page.table("Planets, stations and cycles", ["Body", "Rate, N · RMS / worst ″ per day",
                                                "Station, N · RMS / worst s", "Sign change, N · RMS / worst s"],
               table)
    page.text(f"Stations {count(stations['station', 'all'].n)}, {pair(stations['station', 'all'], 2)} s; "
              f"sign changes {count(ingresses['ingress', 'all'].n)}, {pair(ingresses['ingress', 'all'], 2)} s")
    page.text(f"At least 3° from the Sun: {pair(rates['clear', 'all'], 5, 3)}″ per day "
              f"(N = {count(rates['clear', 'all'].n)})")
    venus = re.search(r"Venus (\S+) arcsec, (\S+) arcsec/day", (raw / "frame.log").read_text())
    page.text(f"Worst sign change {ingresses['ingress', 'all'].when} TT: {number(abs(float(venus[1])), 3)}″ "
              f"at {number(abs(float(venus[2])), 1)}″ per day")
    page.table("Retrograde cycles", ["Full interval, DE or Horizons for Chiron", "N", "RMS s", "Worst s"], [
        [name, count(stations[k, "all"].n), number(stations[k, "all"].rms, 2), number(stations[k, "all"].worst, 2)]
        for name, k in [("Pre-shadow begins", "pre"), ("Retrograde station returned in cycle", "retro"),
                        ("Direct station returned in cycle", "direct"), ("Post-shadow ends", "post")]])

    passed = read_report(raw / "planet_longitudes.txt")
    kinds = [("", BODIES + [("Chiron", 2002060)]),
             ("asteroid-", [("Ceres", 2000001), ("Pallas", 2000002), ("Juno", 2000003), ("Vesta", 2000004)])]
    page.table("Planet longitudes", ["Body", "Away from stations, N · RMS / worst s",
                                     "Within ten days of a station, N · RMS / worst s"], [
        [name] + [cell(passed[kind + where, str(body)], 2) for where in ("away", "near")]
        for kind, group in kinds for name, body in group])
    for kind, name in ("", "Planets and Chiron"), ("asteroid-", "Asteroids"):
        away, near = passed[kind + "away", "all"], passed[kind + "near", "all"]
        page.text(f"{name}: {count(away.n + near.n)} passages; {pair(away, 2)} s away from stations and "
                  f"{pair(near, 2)} s within ten days of one")
    page.text(f"Against the sign-change search: {count(passed['sign', 'all'].n)}, {pair(passed['sign', 'all'], 2)} s")

    rocks = read_report(raw / "asteroids.txt")
    bodies = [("Ceres", "1"), ("Pallas", "2"), ("Juno", "3"), ("Vesta", "4")]
    page.table("Asteroid positions", ["Body", "N", "Longitude ″", "Latitude ″", "Longitude ″, same axes",
                                      "Latitude ″, same axes", "Range km"], [
        [name, count(rocks["lon", i].n)] + [pair(rocks[key, i], 3) for key in ("lon", "lat", "sameLon", "sameLat")] +
        [pair(rocks["km", i], 2)] for name, i in bodies])
    page.table("Asteroid events", ["Body", "Stations", "Time s", "Sign changes", "Time s"], [
        [name, count(rocks["station", i].n), pair(rocks["station", i], 2), count(rocks["ingress", i].n),
         pair(rocks["ingress", i], 2)] for name, i in bodies])
    page.text(f"All four: {count(rocks['lon', 'all'].n)} longitudes {pair(rocks['lon', 'all'], 3)}″, on the same axes "
              f"{pair(rocks['sameLon', 'all'], 3)}″; {count(rocks['station', 'all'].n)} stations "
              f"{pair(rocks['station', 'all'], 2)} s; {count(rocks['ingress', 'all'].n)} sign changes "
              f"{pair(rocks['ingress', 'all'], 2)} s")

    aspects = defaultdict(Stat)
    for line in (raw / "moon_aspects.txt").read_text().splitlines():
        body, angle, jd, forward, backward = line.split()
        group = "2026–2027" if 2461041.5 <= float(jd) < 2461771.5 else "January samples"
        for key in (group, "All"):
            aspects[key, "next"].add(float(forward))
            aspects[key, "previous"].add(float(backward))
        aspects["Chiron" if body == "2002060" else "others", "next"].add(float(forward))
    page.table("Exact Moon aspects", ["Horizons TT", "N", "Next, s", "Previous, s"], [
        [key, count(aspects[key, "next"].n), pair(aspects[key, "next"], 3), pair(aspects[key, "previous"], 3)]
        for key in ("2026–2027", "January samples", "All")])
    page.text(f"Aspects to Chiron: {count(aspects['Chiron', 'next'].n)}, {pair(aspects['Chiron', 'next'], 3)} s; "
              f"to the other bodies: {count(aspects['others', 'next'].n)}, {pair(aspects['others', 'next'], 3)} s")

    void = read_report(raw / "void.txt")
    page.table("Void-of-course intervals", ["System", "N", "Empty", "Reference empty", "Presence differences",
               "Last contact differences", "Start s", "End s", "Duration s", "Matched start s"], [
        [label, count(void[key, "start"].n)] +
        [count(round(void[key, item].total)) for item in ("emptyLib", "empty", "presence", "different")] +
        [pair(void[key, item], 3) for item in ("start", "end", "duration", "matched")]
        for key,label in systems])
    direct = void["contacts","time"]
    page.text(f"Bounded signed roots: {count(direct.n)}, {pair(direct, 3)} s RMS / worst")

    offsets = defaultdict(Stat)
    primer = {}
    for line in (raw / "annual_offsets.txt").read_text().splitlines():
        model, year, kind, value = line.split()
        offsets[model, kind].add(float(value))
        if kind == "table" and int(year) < 2000:
            offsets[model, "to1999"].add(float(value))
        if kind in ("table", "step", "example"):
            primer[kind, int(year)] = float(value)
    page.table("Annual ayanamsas", ["Model", "Rows", "Print ″", "Resolved ″"], [
        [name, count(offsets[model, "annual"].n), pair(offsets[model, "printed"], 3),
         pair(offsets[model, "annual"], 6)] for model, name in [("2", "Krishnamurti"), ("3", "Raman")]])
    page.table("Sidereal search residuals", ["Model", "Searches each", "Sun ″", "Moon ″"], [
        [name, count(offsets[model, "sun"].n), pair(offsets[model, "sun"], 7), pair(offsets[model, "moon"], 7)]
        for model, name in [("1", "Fagan–Bradley"), ("2", "Krishnamurti"), ("3", "Raman")]])
    page.table("Fagan–Bradley offsets", ["Comparison", "N", "RMS / worst ″"], [
        ["Table III minus the library, 1800–1999", count(offsets["1", "to1999"].n), pair(offsets["1", "to1999"], 3)],
        ["Table III minus the library, all rows", count(offsets["1", "table"].n), pair(offsets["1", "table"], 3)],
        ["Mean offset minus SOFA", count(offsets["1", "mean"].n), pair(offsets["1", "mean"], "e")],
        ["Offset with nutation minus SOFA", count(offsets["1", "true"].n), pair(offsets["1", "true"], "e")]])
    page.text("Table III minus the library: " + ", ".join(
        f"{signed(primer['table', year], 3)}″ in {year}" for year in (1800, 1900, 1950, 1999, 2000)))
    page.text("Steps in Table III: " + ", ".join(
        f"{number(primer['step', year], 1)}″ into {year}" for year in range(1801, 2001)
        if not 50.15 < primer["step", year] < 50.35))
    page.text(f"Worked example for 1963-01-01, library minus the book: {signed(primer['example', 1963], 3)}″")

    sofa = read_sofa(raw / "sofa.dat")
    frame = read_report(raw / "frame.txt")
    page.table("Lot of Fortune", ["Comparison", "N", "RMS / worst"], [
        [label,count(s.n),pair(s,digits)] for label,key,digits in [
            ("Same inputs, independent rotation rad","sameInputs","e"),
            ("All DE441 and SOFA longitudes ″","allError",5),
            ("Matching day flags ″","matched",5),
            ("Both day ″","sunUp",5),("Both night ″","sunDown",5),
            ("Always using the daytime arc °","oneArc",5)]
        for s in [frame["lot",key]]])
    page.table("Lot classifications", ["Comparison", "N", "Count"], [
        [label,count(s.n),count(round(s.total))] for label,key in [
            ("Daytime samples","day"),("Day flags different from DE441","wrong"),
            ("Different tropical signs on matching flags","sign"),
            ("Sign changes with daytime arc only","oneSign"),
            ("Day flags different from rise and set convention","rise"),
            ("Day flags different from solar half-circle test","halfCircle")]
        for s in [frame["lot",key]]])
    page.table("Clocks", ["Output and reference", "N", "RMS / worst"], [
        [name, count(s.n), pair(s, *d)] for name, s, d in [
            ("GMST vs `iauGmst82`, s", sofa["GM82"], (8, 7)), ("LMST vs same + longitude, s", sofa["LM82"], (8, 7)),
            ("GAST vs 2000B `iauGst06`, s", sofa["GA06B"], (8, 7)),
            ("LAST vs same + longitude, s", sofa["LA06B"], (8, 7)),
            ("GMST vs `iauGmst06`, s", sofa["GM06"], (3, 3)), ("GAST vs `iauGst06a`, s", sofa["GA06A"], (5, 5)),
            ("Mean tilt vs `iauObl06`, ″", sofa["mean"], ("e", "e")),
            ("True tilt vs mean + 2000B Δε, ″", sofa["true"], ("e", "e")),
            ("`mdcNutation` Δψ vs 2000B, ″", frame["clock", "psi"], ("e", "e")),
            ("`mdcNutation` Δε vs 2000B, ″", frame["clock", "eps"], ("e", "e")),
            ("Position Δψ vs 06A, ″", frame["position", "psi"], (6, 5)),
            ("Position Δε vs 06A, ″", frame["position", "eps"], (6, 5))]])

    nodes = read_report(raw / "nodes.txt")
    apogee = read_report(raw / "apogee.txt")
    page.table("Lunar apogee", ["Elements and reference", "N", "Longitude ″", "Rate ″/day"], [
        [label, count(apogee[key, "lon"].n), pair(apogee[key, "lon"], digits), pair(apogee[key, "rate"], digits)]
        for key, label, digits in [("mean", "Mean, SOFA full interval", 6), ("osc", "Osculating, DE441 full interval", 3),
                                    ("meanSample", "Mean, SOFA 1600–2500", 6), ("elements", "Osculating, Horizons 1600–2500", 3)]])
    page.table("Projected apogee directions", ["Direction and reference", "N", "Longitude ″",
               "Latitude ″", "Separation ″", "Rate ″/day", "Opposite rate signs"], [
        [label, count(apogee[key, "lon"].n)] +
        [pair(apogee[key, col], digits) for col in ("lon", "lat", "sep", "rate")] +
        [count(round(apogee[key, "sign"].total))] for key, label, digits in [
            ("meanSky", "Mean, SOFA full interval", 7), ("oscSky", "Osculating, DE441 full interval", 4),
            ("meanSkySample", "Mean, SOFA 1600–2500", 7), ("oscSkySample", "Osculating, Horizons 1600–2500", 4)]])
    page.table("Projected rates and element differences", ["Kind", "N", "Element difference ″",
               "Rate difference ″/day", "Smaller step ″/day", "Step sign changes", "Sampled sign changes",
               "Reference changes"], [
        [label, count(apogee[key, "lon"].n)] +
        [pair(apogee[key, col], 6) for col in ("element", "elementRate", "step")] +
        [count(round(apogee[key, col].total)) for col in ("stepSign", "turns", "referenceTurns")]
        for key, label in [("meanSky", "Mean"), ("oscSky", "Osculating")]])
    near = apogee["oscSky", "near"]
    page.text(f"Osculating near stations: {count(round(near.total))} rate-sign differences in {count(near.n)} "
              f"samples, {pair(apogee['oscSky', 'nearError'], 4)}″/day RMS / worst")
    page.table("Chart angles", ["Full interval", "N", "RMS / worst ″"], [
        [name, count(s.n), pair(s, *d)] for name, s, d in [
            ("Meridian right ascension vs 06A, five-day grid at Greenwich", frame["RAMC", "06A"], (6, 5)),
            ("Meridian right ascension vs SOFA 2000B local apparent angle", sofa["RAMC"], (3, 3)),
            ("Midheaven vs 06A", sofa["MC-A"], (6, 5)),
            ("Ascendant at −55°, −34°, 0°, 27°, 51°, 55° vs 06A", sofa["Asc-A"], (6, 5)),
            ("Ascendant at ±66.56°, ±70°, ±89.9° vs 06A", sofa["polar-A"], (5, 3)),
            ("True Lahiri vs 23°51′25.53″ + SOFA `iauP06e` pA + 06A Δψ", frame["Lahiri", "true"], (6, 5)),
            ("Mean node vs `iauFaom03` + 06A Δψ", nodes["mean", "lon"], (6, 5)),
            ("Osculating node vs DE instantaneous orbital plane", nodes["true", "lon"], (3, 3)),
            ("Mean node rate, ″/day vs reference derivative", nodes["mean", "rate"], (6, 5)),
            ("Osculating node rate, ″/day vs reference derivative", nodes["true", "rate"], (3, 3)),
            ("Constellation sign starts vs CDS boundaries and SOFA rotation", frame["starts", "all"], (6, 5)),
            ("Sun–Moon shorter longitude arc vs DE", frame["separation", "sunmoon"], (3, 3))]])
    width = re.search(r"width (\S+) (\S+)", (raw / "frame.log").read_text())
    page.text(f"Node rate sign differs at {count(nodes['flip', 'node'].n)} of {count(nodes['true', 'rate'].n)}; "
              f"sign widths {number(float(width[1]), 3)}° to {number(float(width[2]), 3)}°; membership "
              f"N = {count(frame['catalog', 'wrong'].n)}, 0/1 {pair(frame['catalog', 'wrong'], 0)}")

    page.table("Definition checks", ["Definition, full interval", "N", "RMS / worst"], [
        [name, count(s.n), pair(s, d)] for name, s, d in [
            ("Placidus meridian residual ″", octants["Placidus", "meridian"], "e"),
            ("Porphyry intermediate cusps ″", octants["Porphyry", "cusp"], "e"),
            ("Whole Sign cusps with Lahiri origin ″", octants["Whole", "cusp"], "e"),
            ("Incorrect polar fallback, 0/1", octants["fallback", "wrong"], 0),
            ("Incorrect default aspect decision, 0/1", frame["aspects", "wrong"], 0),
            ("Signed orb among matches ″", frame["aspects", "orb"], "e")]])
    page.text(f"USNO rise and set sample (tests/goldens/usno_riseset.h): N = "
              f"{count(octants['USNO', 'golden'].n)}, {pair(octants['USNO', 'golden'], 2)} s")

    seasons = []
    for line in (raw / "seasons.dat").read_text().splitlines():
        _, ut, delta, _ = line.split()
        seasons.append((float(ut) / (86400 * 365.2425) + 2000, float(delta)))
    eras = [("Start through −1001", -2001, -1000, 0), ("−1000…−1", -1000, 0, 0), ("0–999", 0, 1000, 0),
            ("1000–1699", 1000, 1700, 0), ("1700–1899", 1700, 1900, 2), ("1900–1999", 1900, 2000, 2),
            ("2000–2055", 2000, 2056, 2), ("2056–2100", 2056, 2101, 2), ("2101–2499", 2101, 2500, 0),
            ("2500 through end", 2500, 3001, 0)]
    table = []
    for name, a, b, d in eras:
        s = Stat()
        for y, delta in seasons:
            if a <= y < b:
                s.add(delta)
        table.append([name, count(s.n), number(s.rms, d), number(s.worst, d)])
    page.table("ΔT sizes by era", ["Era", "N", "RMS", "Largest magnitude"], table)


def houses(raw, page):
    results = []
    for line in (Path(raw) / "partition.txt").read_text().splitlines():
        group, kind, *data = map(int, line.split())
        results.append([["Rotating", "Polar"][group], ["Placidus", "Porphyry", "Whole Sign"][kind],
                        *map(count, data)])
    page.table("House by longitude", ["Sites", "Requested", "Charts", "Fallback", "Rejected",
               "Assignments", "Wrong"], results)
    n, mean, rms, worst = (Path(raw) / "houses.txt").read_text().splitlines()[-1].split()
    page.text(f"Dalton's 1900 table: {number(float(rms), 3)}′ RMS and {number(abs(float(worst)), 3)}′ worst "
              f"for {int(n):,} latitude-dependent cusps")


def solar_counts(page, global_pairs, flags):
    total, absent, local, misses, inner = global_pairs
    n, missing, extra = flags
    # Keep even zero and one with their labels and denominators in the checked rows.
    page.table("Local solar contact checks", ["Check", "Sample", "Differences"], [
        ["USNO visible instants missed", count(n), count(missing)],
        ["Additional visible instants", count(n), count(extra)],
        ["Unmatched global eclipses", count(total), count(absent)],
        ["Different local overlap", count(total - absent), count(misses)],
        ["Different inner contact presence", count(local), count(inner)],
    ])


def eclipses(raw, page):
    kinds, timing = {}, {}
    for line in (Path(raw) / "eclipses.txt").read_text().splitlines():
        f = line.split()
        if f[0] == "kinds":
            kinds[f[1] + f[2]] = f[3:]
        elif f[0] == "visibility":
            visible = list(map(int, f[1:]))
        else:
            timing[f[0]] = Stat.from_rms(int(f[1]), float(f[2]), float(f[3]), float(f[4]), f[5])
    rows = []
    for ref, name, scale, d in [("d", "DE", "TT", 3), ("n", "NASA", "TT", 2), ("j", "NAOJ", "UT", 2)]:
        for body, word in [("S", "solar"), ("L", "lunar")]:
            rows.append([f"{name} {word} {scale}"] + [count(int(v)) for v in kinds[body + ref]]
                        + [pair(timing[f"{body}{ref}Trueall"], d)])
    page.table("Eclipses", ["Reference", "Paired N", "Missed", "Extra", "Different kind", "Peak RMS / worst s"],
               rows)
    t = timing
    page.text(f"DE minus NASA gives {pair(t['SnFalseall'], 2)} s solar and {pair(t['LnFalseall'], 2)} s lunar")
    page.text(f"In the 1900–2100 subset the library differs from NASA by {pair(t['SnTruemodern'], 3)} s solar "
              f"(N = {count(t['SnTruemodern'].n)}) and {pair(t['LnTruemodern'], 3)} s lunar "
              f"(N = {count(t['LnTruemodern'].n)})")
    page.text(f"DE on the library clock gives {pair(t['SjFalseall'], 2)} s solar and {pair(t['LjFalseall'], 2)} s "
              "lunar on the paired NAOJ rows")
    rows = []
    for tag, label, digits in [("gamma", "Gamma", 5), ("pen", "Penumbral magnitude", 5),
                               ("umb", "Umbral magnitude", 5), ("P", "P4 − P1, s", 2),
                               ("U", "U4 − U1, s", 2), ("T", "U3 − U2, s", 2)]:
        row = [label]
        for band in ("full", "modern"):
            s = t["lunar" + band + tag]
            row.extend([count(s.n), pair(s, digits)])
        rows.append(row)
    page.table("Lunar eclipse details", ["Quantity", "Full N", "RMS / worst", "1900–2100 N", "RMS / worst"], rows)
    page.text(f"All {count(visible[1])} visibility checks matched over {count(visible[0])} lunar eclipses")

    values = {}
    heights = []
    for line in (Path(raw) / "solar.txt").read_text().splitlines():
        key, *f = line.split()
        if key.startswith("site"):
            heights.append([key[4:], count(int(f[0])), f[1], number(float(f[2]), 3), number(float(f[3]), 3)])
        elif key.startswith("pairs") or key == "flags":
            values[key] = list(map(int, f))
        else:
            values[key] = Stat.from_rms(int(f[0]), float(f[1]), float(f[2]), float(f[3]))
    rows = []
    for prefix, label in [("validation", "Elements − USNO"), ("height", "Elevated − sea level"),
                          ("usno", "Library − USNO"), ("global", "Library − elements"),
                          ("modern", "Library − elements, 1900–2100"), ("night", "Below horizon")]:
        r = [label, count(values[prefix+"time"].n), pair(values[prefix+"time"], 3),
             count(values[prefix+"mag"].n), pair(values[prefix+"mag"], 6), pair(values[prefix+"area"], 6)]
        rows.append(r)
    page.table("Local solar eclipses", ["Comparison", "Times", "RMS / worst s", "Sites", "Magnitude",
                                       "Obscuration"], rows)
    for tag, label in [("validation", "Elements"), ("usno", "Library")]:
        page.text(f"{label} minus USNO altitude {pair(values[tag+'alt'], 3)}° and azimuth "
                  f"{pair(values[tag+'az'], 3)}°")
    solar_counts(page, values["pairsglobal"], values["flags"])
    page.table("Effect of site height", ["Date", "Height, m", "Times", "RMS s", "Worst s"], heights)

    edges = {f[0]: Stat.from_rms(int(f[1]), 0, float(f[2]), float(f[3])) for f in
             (line.split() for line in (Path(raw) / "edges.txt").read_text().splitlines())}
    page.table("Solar maximum at the edge of a path", ["Move", "N", "RMS / worst s"], [
        [label, count(edges[key].n), pair(edges[key], 3)] for label, key in [
            ("Partial edge, first 0.25 m", "outerFirst"), ("Partial edge, each later 0.25 m", "outerLater"),
            ("Across the edge of the central path", "innerCrossing"),
            ("Central edge, first 0.25 m", "innerFirst"), ("Central edge, each later 0.25 m", "innerLater")]])
    page.text(f"{count(edges['eclipses'].n)} solar eclipses of 2010–2029 on twelve meridians")


def almanacs(raw, page):
    lines = (Path(raw) / "almanacs.txt").read_text().splitlines()

    def get(key):
        """The almanacs.py row "<key> N mean RMS worst date"."""
        for line in lines:
            rest = line[len(key) + 1:].split() if line.startswith(key + " ") else []
            if rest and rest[0].isdigit():
                return Stat.from_rms(int(rest[0]), float(rest[1]), float(rest[2]), float(rest[3]), " ".join(rest[4:]))
        raise KeyError(key)

    def same(tag):
        n, k = next(line.split()[-2:] for line in lines if line.startswith(f"USNO same minute {tag} "))
        return count(int(k)), count(int(n))

    usno = [("Quarter phases", "phase", 2), ("New moons alone", "new", 2), ("Equinoxes and solstices", "season", 2)]
    rows = [[name, count(get(f"USNO {tag} 1700-2100 1").n), pair(get(f"USNO {tag} 1700-2100 1"), d),
             pair(get(f"USNO {tag} 1700-2100 2"), d)] for name, tag, d in usno]
    rows.append(["Rise and set", count(get("USNO rise/set 1700-2100 1").n), pair(get("USNO rise/set 1700-2100 1"), 2),
                 pair(get("USNO rise/set DE"), 2)])
    page.table("USNO 1700–2100", ["USNO 1700–2100", "N", "Library / print, s", "DE / print, s"], rows)
    phases, seasons = same("phase"), same("season")
    page.text(f"Rounding the library time to the nearest UT minute gives the same printed minute for "
              f"{phases[0]} of {phases[1]} phases and {seasons[0]} of {seasons[1]} seasons")
    page.text(f"TT tests against DE give {pair(get('USNO TT phase'), 2, 3)} s for the {count(get('USNO TT phase').n)} "
              f"phases and {pair(get('USNO TT season'), 2, 3)} s for the {count(get('USNO TT season').n)} seasons")

    errors = defaultdict(list)
    for line in (Path(raw) / "twilight.txt").read_text().splitlines():
        year, lat, level, direction, minute, error = line.split()
        errors[level].append(float(error))
    for line in (Path(raw) / "usno.txt").read_text().splitlines():
        if line.startswith("Transit "):
            errors["Moon"].append(float(line.split()[-1]))
        elif line.startswith("WindowTransit "):
            errors["Window"].append(float(line.split()[-1]))
    rows = []
    for key, name in [("-6", "Civil"), ("-12", "Nautical"), ("-18", "Astronomical"), ("Moon", "Moon upper transit"),
                      ("Window", "Upper transit, window and next")]:
        stat = Stat()
        for error in errors[key]:
            stat.add(error)
        rows.append([name, count(stat.n), pair(stat, 2), count(sum(-30 <= e < 30 for e in errors[key]))])
    page.table("USNO twilight and transit", ["Event", "N", "Library / print, s", "Same minute"], rows)

    daynames = [line.split() for line in (Path(raw) / "daynames.txt").read_text().splitlines()]
    eras = [row[1:] for row in daynames if row[0] == "Names"]
    sums = [sum(int(era[i]) for era in eras) for i in (1, 2, 3)]
    page.table("USNO day names", ["USNO day names", "N", "Same percent", "Same name"],
               [[era.replace("-", "–"), count(int(n)), count(int(percent)), count(int(name))]
                for era, n, percent, name, _ in eras] + [["All days", *map(count, sums)]])
    for _, day, offset, printed, percent, unrounded, _, _ in (row for row in daynames if row[0] == "Differs"):
        page.text(f"The percent differs on {day} at {offset}: USNO prints {printed}, the library's unrounded value is "
                  f"{unrounded} and rounds to {percent}")
    page.text(f"Days with a different name: {sum(row[0] == 'Differs' and row[6] != row[7] for row in daynames)}")
    days = {(int(row[1]), row[2]): [int(v) for v in row[3:]] for row in daynames if row[0] == "Days"}
    rows = []
    for kind, label in [("New", "New moon"), ("First", "First quarter"), ("Full", "Full moon"), ("Last", "Last quarter")]:
        events = days[0, kind][0]
        assert days[-5, kind][0] == events and days[0, kind][4] == days[-5, kind][4] == 0
        rows.append([f"{label} ({count(events)} events)"]
                    + [" / ".join(count(v) for v in days[offset, kind][1:4]) for offset in (0, -5)])
    page.table("Days named for each phase", ["Days named for the phase, 1950–2050", "UTC: none / one / two",
                                             "UTC−5: none / one / two"], rows)
    n, phase_days, same, same_phase = map(int, next(row[1:] for row in daynames if row[0] == "Listed"))
    page.text(f"The astronomical name of mdcDayPhase follows USNO's list on {count(same)} of {count(n)} UT days, "
              f"with {count(same_phase)} of {count(phase_days)} phases on the listed day")
    systems = {int(row[1]): [int(v) for v in row[2:]] for row in daynames if row[0] == "Systems"}
    labels = ["All days", "Days with a principal phase", "Named differently by the two systems",
              "Named differently, with a principal phase", "A 45° sector begins",
              "Octant at local noon differs from the astronomical name",
              "Octant at local noon differs from the astrological name"]
    page.table("Two systems of day names", ["Names of days, 1950–2050", "UTC", "UTC−5"],
               [[label, *(count(systems[offset][i]) for offset in (0, -5))] for i, label in enumerate(labels)])
    n, shortest, longest = next(row[1:] for row in daynames if row[0] == "Sectors")
    page.text(f"The {count(int(n))} complete 45° sectors in the supported times last {float(shortest):.2f} to "
              f"{float(longest):.2f} hours")

    gm, ga = get("GMST"), get("GAST")
    assert (gm.n, gm.rms, gm.worst) == (get("LMST").n, get("LMST").rms, get("LMST").worst)
    page.table("Sidereal time, 1800–2050", ["Sidereal time, 1800–2050", "USNO readings (N)", "RMS s", "Worst s"],
               [["GMST and LMST, each", count(gm.n), number(gm.rms, 5), number(gm.worst, 5)],
                ["GAST and LAST, each", count(ga.n), number(ga.rms, 7), number(ga.worst, 6)]])

    nasa, nasa_era = read_book(Path(raw) / "n.stats")
    imcce, imcce_era = read_book(Path(raw) / "i.stats")
    stations = read_report(Path(raw) / "ra.txt")
    relative = Stat()
    with (Path(raw) / "relative-de.txt").open() as stream:
        for line in stream:
            relative.add(float(line.split()[5]))
    table = [("NAOJ solar terms, −2001…2999 TT", get("terms"), get("terms-de"), 2),
             ("NAOJ phases, sampled years TT", get("NAOJ moon 0"), get("NAOJ moon 1"), 2),
             ("NAOJ right-ascension stations, sampled years TT", stations["lib", "all"], stations["DE", "all"], 2),
             ("NAOJ Sun–planet angles, sampled years TT", get("NAOJ planet 0"), get("NAOJ planet 1"), 2),
             ("NAOJ phases, sampled years UT", get("NAOJ moon UT 0"), get("NAOJ moon UT 1"), 2),
             ("NAOJ Sun–planet angles, sampled years UT", get("NAOJ planet UT 0"), get("NAOJ planet UT 1"), 2),
             ("NAOJ Pluto conjunctions and oppositions, 2009–2027, UT + printed ΔT", get("NAOJ pluto 0"),
              get("NAOJ pluto 1"), 2),
             ("IMCCE phases, supported start through 2100, UTC converted to TT", imcce["I.edge"], imcce["I.list"], 2),
             ("IMCCE phases, 1900–2100 subset", imcce_era[5, "I.edge"], imcce_era[5, "I.list"], 3),
             ("NASA Goddard phases, −1999 through supported end, reconstructed TT", nasa["G.edge"], nasa["G.list"], 2),
             ("NASA phases, 1900–2100 subset, reconstructed TT", nasa_era[5, "G.edge"], nasa_era[5, "G.list"], 2),
             ("NASA phases, 1900–2100 subset, UT minutes as printed", nasa_era[5, "G.ut"], nasa_era[5, "G.utlist"], 2)]
    page.table("NAOJ, IMCCE and NASA phases", ["Publication and clock", "N", "Library / print, s", "DE / print, s"],
               [[name, count(a.n), pair(a, d), pair(b, d)] for name, a, b, d in table])
    page.text(f"The full interval yields {count(relative.n)} relative-angle crossings with {pair(relative, 3)} s "
              "against DE")
    page.text(f"Against the {count(nasa['G.ut'].n)} UT minutes directly the phase boundaries differ by "
              f"{pair(nasa['G.ut'], 2)} s")
    minute = nasa_era[5, "G.minute"]
    page.text(f"{count(minute.n - round(minute.total))} of the {count(minute.n)} fall in the printed minute")
    rows = []
    for name, key in [("1900–1999", "1900"), ("2000–2055", "2000"), ("2056–2100", "2056")]:
        n, same, one, two, mean = next(line.split()[3:] for line in lines if line.startswith(f"NASA USNO {key} "))
        rows.append([name, count(int(n)), count(int(same)), count(int(one)), count(int(two)), signed(float(mean), 2)])
    page.table("NASA's phases against USNO's", ["NASA minus USNO, printed minutes", "N", "Same", "1 min apart",
                                                "2 min apart", "Mean, min"], rows)

    rows = []
    for source, name in [("OPALE", "IMCCE OPALE, 1600–2199"), ("OPALE early", "IMCCE OPALE, 1000–1599"),
                         ("NAOJ", "NAOJ, sampled years, to the minute")]:
        for kind in ("perigee", "apogee"):
            km = ["—", "—"] if source == "NAOJ" else [pair(get(f"{source} {kind}{s} km"), 3) for s in ("", " DE")]
            rows.append([f"{name}, {kind}", count(get(f"{source} {kind}").n),
                         *(pair(get(f"{source} {kind}{s}"), 2) for s in ("", " DE")), *km])
    page.table("IMCCE and NAOJ perigees and apogees", ["Publication and event", "N", "Library / print, s",
               "DE / print, s", "Library / print, km", "DE / print, km"], rows)

    moon_all, moon_screened = get("IAE moon readable"), get("IAE moon api screened")
    page.table("Sidereal sign entries", ["Sidereal sign entries", "N", "Library / print, s", "DE / print, s"],
               [["Sun", count(get("IAE sun readable").n), pair(get("IAE sun readable"), 2),
                 pair(get("IAE sun readable DE"), 2)],
                ["Moon, all timed rows", count(moon_all.n), pair(moon_all, 0), pair(get("IAE moon readable DE"), 0)],
                ["Moon, within one minute of DE", count(moon_screened.n), pair(moon_screened, 2),
                 pair(get("IAE moon DE screened"), 2)]])
    page.text(f"Moon rows: {count(get('IAE moon api').n)} printed, {count(moon_all.n)} with an hour, "
              f"{count(moon_screened.n)} within one minute of DE")
    page.text(f"Against DE at equal TT the same {count(get('IAE sun TT screened').n)} Sun and "
              f"{count(get('IAE moon TT screened').n)} screened Moon crossings give {pair(get('IAE sun TT screened'), 3)} s "
              f"and {pair(get('IAE moon TT screened'), 3)} s")
    true, screened = get("IAE true"), get("IAE true screened")
    page.text(f"True Lahiri table: all {count(true.n)} entries {pair(true, 3)}″; excluding the 2026 issue's last "
              f"{true.n - screened.n} entries, {count(screened.n)} entries {pair(screened, 4)}″")

    tithi, off = get("IAE tithi"), get("IAE tithi other")
    by_year = ", ".join(number(get(f"IAE tithi {y}").mean, 2) for y in range(2024, 2028))
    page.text(f"Tithi ends in the day tables (each issue's own year, the second end of a day not counted): "
              f"{count(tithi.n + off.n)} printed. {count(tithi.n)} give {number(tithi.mean, 2)} s mean and "
              f"{pair(tithi, 2)} s RMS / worst, library minus print. The mean by issue is {by_year} s for "
              f"2024 to 2027. {count(off.n)} print names a tithi that the library ends {number(-off.mean, 1)} s earlier, "
              f"consistent with a printing error")
    rows = []
    for name, label in [("archive", "2018–2022, all printed ends"), ("screened", "Excluding 2019-10-21 K 8"),
                        ("second", "2024–2027, second ends"), ("panchang", "Panchang, March 22–25, 2022")]:
        full = get(f"IAE extra {name}")
        model, obs = (get(f"IAE extra {name} {s}") for s in ("model", "observed"))
        rows.append([label, count(full.n), number(full.mean, 3), pair(full, 3),
                     count(obs.n), number(model.mean, 3), number(obs.mean, 3), pair(obs, 3)])
    page.table("Additional tithi comparisons", ["Source", "N", "Mean s", "RMS / worst s",
               "C04 N", "Model mean s", "Observed mean s", "Observed RMS / worst s"], rows)
    rows = []
    for year, label in [("2024", "2024"), ("2025", "2025"), ("2026", "2026 through Nov 15"), ("all", "Together")]:
        model, obs = (get(f"IAE clock {s} {year}") for s in ("model", "observed"))
        rows.append([label, count(obs.n), number(model.mean, 3), pair(model, 3), number(obs.mean, 3), pair(obs, 3)])
    page.table("Tithi ends on the observed clock",
               ["Issue", "N", "Model mean s", "RMS / worst s", "Observed mean s", "RMS / worst s"], rows)
    unobserved = next(int(s.split()[-1]) for s in lines if s.startswith("IAE uncovered "))
    page.text(f"The outlier remains {number(-get('IAE clock other').mean, 3)} s early. "
              f"The other {unobserved} ends fall beyond C04")

    eras = [("1962–1971", "1962", 4, 3), ("1972–1999", "1972", 4, 3), ("2000–2019", "2000", 3, 3),
            (f"2020 through {next(line.split()[2] for line in lines if line.startswith('C04 end '))}", "2020", 3, 3)]
    page.table("Model minus observed ΔT", ["Model minus observed ΔT", "N", "RMS s", "Worst s"],
               [[name, count(get(f"C04 {key}").n), number(get(f"C04 {key}").rms, a), number(get(f"C04 {key}").worst, b)]
                for name, key, a, b in eras])
    eras = [(1972, 2004), (2005, 2019), (2020, 2026), (2027, 2035), (2036, 2055), (2056, 2100)]
    stats = [(f"{lo}–{hi}", get(f"IMCCE UTC {lo}")) for lo, hi in eras]
    page.table("Library minus IMCCE, phases in UTC",
               ["Library minus IMCCE, phases in UTC", "N", "Mean s", "RMS s", "Worst s"],
               [[name, count(s.n), signed(s.mean, 2), number(s.rms, 2), number(s.worst, 2)] for name, s in stats])
    early, late, late_de = get("USNO phase 2000-2055 1"), get("USNO phase 2056-2100 1"), get("USNO phase 2056-2100 2")
    page.text(f"Phase differences against USNO in 2000–2055 are {pair(early, 2)} s (N = {count(early.n)}), rising to "
              f"{pair(late, 2)} s in 2056–2100 (N = {count(late.n)}, mean {number(late.mean, 2)} s). Replacing the "
              f"sky with DE on the same clock gives {pair(late_de, 2)} s in the latter era")


def tests(raw, page):
    # Each printout, and the forms in which its test pins the values (checked by --compare).
    for name, title, forms in [
            ("eclipses.txt", "tests/astro_eclipses_tests.cpp",
             [(r"^(mdcNext\w+) (\S+) (\d+) ", "check({}, {}, {});"), (r"^miss (\S+) ", "miss = {};")]),
            ("lunar_day.txt", "tests/moonday_zodiac_tests.cpp", [(r"lunar day (\d+) at", "== {});")]),
            ("constellations.txt", "tests/astro_constellations_tests.cpp", [(r"^[A-Z]{3}\s+VI/49 (\S+)", "{}")])]:
        text = (Path(raw) / name).read_text()
        page.lines += ["", f"### {title}", ""] + text.splitlines()
        page.pins += [(title, form.format(*m.groups())) for pattern, form in forms
                      for m in re.finditer(pattern, text, re.M)]


GROUPS = {"reference": reference, "houses": houses, "eclipses": eclipses, "almanacs": almanacs, "tests": tests}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("group", choices=sorted(GROUPS))
    parser.add_argument("raw", type=Path)
    parser.add_argument("--compare", type=Path, help="report printed table rows missing from this page")
    args = parser.parse_args()
    page = Page()
    GROUPS[args.group](args.raw, page)
    print("\n".join(page.lines).lstrip("\n"))
    if args.compare:
        text = args.compare.read_text(encoding="utf-8")
        published = set(text.splitlines())
        moved = [row for row in page.rows if row not in published]
        # Each figure quoted in a "Text:" line (three or more digits, or a decimal) must appear in
        # the page as a whole number, since the prose words it differently.
        quoted = [(figure, line) for line in page.lines if line.startswith("Text: ")
                  for figure in FIGURE.findall(line) if "." in figure or len(figure.replace(",", "")) >= 3]
        unquoted = [(f, line) for f, line in quoted if not re.search(rf"(?<![\d.,]){re.escape(f)}(?!\d)", text)]
        # The tests group's values are pinned in the test files it names, not in the page.
        unpinned = [(file, pin) for file, pin in page.pins if pin not in (ROOT / file).read_text(encoding="utf-8")]
        print(f"\n{len(page.rows) - len(moved)} of {len(page.rows)} table rows and "
              f"{len(quoted) - len(unquoted)} of {len(quoted)} quoted figures match {args.compare}"
              + (f"; {len(page.pins) - len(unpinned)} of {len(page.pins)} values are pinned in the tests"
                 if page.pins else ""))
        for row in moved:
            print("differs: " + row)
        for figure, line in unquoted:
            print(f"not in the page: {figure} ({line})")
        for file, pin in unpinned:
            print(f"not in {file}: {pin}")
        if moved or unquoted or unpinned:
            sys.exit(1)
        # Everything matches: record the sources these outputs were built from (run.sh copies the
        # build's snapshot into the group's folder), which tests/fingerprints.py then checks.
        # The lines and figures to keep: tests/fingerprints.py fails if one is edited later.
        page_path = args.compare.resolve().relative_to(ROOT).as_posix()
        expect = args.raw / "expect.tsv"
        expect.write_text("".join(f"{page_path}\t{line}\n" for line in page.rows)
                          + "".join(f"{page_path}\t{figure}\n" for figure, _ in quoted)
                          + "".join(f"{file}\t{pin}\n" for file, pin in page.pins), encoding="utf-8")
        record = [sys.executable, "-I", str(ROOT / "tests" / "fingerprints.py"), "record", f"accuracy_{args.group}",
                  "--built", str(args.raw / "sources.tsv"), "--expect", str(expect)]
        sys.exit(subprocess.run(record).returncode)


if __name__ == "__main__":
    main()
