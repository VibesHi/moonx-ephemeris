#!/usr/bin/env python3
"""Placidus cusps against J. G. Dalton's printed table of houses (1900 edition).

Usage: houses.py OUT   (OUT holds the houses program from build.sh)
Inputs, in this directory: dalton.csv, transcribed from the printed pages: 24 columns (sidereal
times) at latitudes 22, 31, 41, 51 and 56 deg N, and below the full second column of p. 51
(LST 18:04:22) at every latitude from 22 to 56 deg N. The table uses fixed obliquity 23 deg 27 min
15 sec. Prints each residual as "page column LST latitude house printed computed arcmin", then
"N mean RMS worst" in arcminutes over the latitude-dependent cusps (11, 12, 1, 2, 3).
"""
import csv
import math
from pathlib import Path
import subprocess
import sys

SIGNS = "Ar Ta Ge Cn Le Vi Li Sc Sg Cp Aq Pi".split()
HOUSES = (10, 11, 12, 1, 2, 3)
LATS = (22, 31, 41, 51, 56)
UNITS = {10: 60, 11: 6, 12: 6, 1: 1, 2: 6, 3: 6}  # printed resolution, arcminutes
EPS = math.radians(23 + 27/60 + 15/3600)

# Dalton p. 51, second column, LST 18:04:22, latitudes 22..56 deg N: houses 11, 12, 1, 2, 3 in
# printed units, tenths of a degree within Capricorn, Aquarius, Taurus and Gemini, and minutes
# within Aries for house 1. Repeated printed prefixes are expanded.
P51 = [(261, 252, 87, 73, 60), (260, 250, 87, 75, 62), (258, 248, 88, 78, 63), (257, 245, 89, 80, 65),
       (255, 243, 91, 82, 66), (253, 241, 92, 85, 68), (252, 238, 93, 87, 70), (250, 236, 94, 90, 71),
       (249, 233, 95, 93, 73), (247, 231, 97, 95, 75), (245, 228, 98, 98, 76), (243, 225, 99, 101, 78),
       (241, 222, 101, 104, 80), (239, 219, 102, 108, 82), (237, 216, 104, 111, 84), (235, 212, 106, 115, 87),
       (233, 209, 108, 119, 89), (231, 205, 110, 123, 91), (228, 201, 112, 127, 94), (226, 197, 114, 131, 96),
       (223, 192, 117, 136, 98), (220, 188, 120, 140, 101), (218, 183, 123, 145, 104), (215, 178, 126, 151, 107),
       (212, 173, 129, 156, 110), (209, 168, 133, 161, 113), (206, 162, 138, 167, 117), (203, 156, 142, 174, 120),
       (199, 149, 147, 181, 124), (195, 142, 153, 188, 128), (191, 134, 160, 196, 132), (187, 125, 168, 205, 136),
       (182, 116, 177, 215, 141), (177, 106, 187, 226, 146), (171, 95, 200, 238, 152)]


def implied_meridian(degrees, latitude, house):
    """Meridian right ascension in degrees implied by a Placidus cusp, from seasonal hours
    (Casulleras and Hogendijk, p. 55); an independent check of each computed cusp."""
    lam = math.radians(degrees)
    ra = math.atan2(math.cos(EPS) * math.sin(lam), math.cos(lam))
    k = math.tan(math.radians(float(latitude))) * math.tan(EPS)
    difference = math.degrees(math.asin(k * math.sin(ra)))
    # Seasonal hours before upper transit, negative for hours after lower transit.
    hours = {10: 0, 11: 2, 12: 4, 1: 6, 2: -4, 3: -2}[house]
    return math.degrees(ra) - (180 if hours < 0 else 0) - hours*15 - abs(hours)*difference/6


def longitude(field, house):
    if house == 10:
        return int(field)
    origin = 30 * SIGNS.index(field[:2])
    if house == 1:
        d, m = map(int, field[2:].split(":"))
        assert 0 <= m < 60
        offset = d + m / 60
    else:
        offset = float(field[2:])
        assert len(field.split(".")[1]) == 1
    assert 0 <= offset < 30
    return origin + offset


def read_table():
    with Path(__file__).with_name("dalton.csv").open() as stream:
        rows = list(csv.reader(stream))[1:]
    assert len(rows) == 24 * len(LATS)
    for i, (page, column, mc, time, lat, *fields) in enumerate(rows):
        assert int(mc) == 15 * (i // len(LATS)) and int(lat) == LATS[i % len(LATS)]
        assert int(mc) == ((int(page) - 2) // 2) * 11 + int(page) % 2 * 6 + int(column) - 1
        assert len(fields) == 5 and 1 <= int(column) <= 6
        h, m, s = map(int, time.split(":"))
        assert 0 <= h < 24 and 0 <= m < 60 and 0 <= s < 60
        yield page, column, time, int(lat), [mc] + fields, h * 3600 + m * 60 + s


def cusps(program, queries):
    inputs = "".join(f"{seconds} {lat}\n" for seconds, lat in queries)
    lines = subprocess.run([program], input=inputs, capture_output=True, check=True, text=True).stdout.splitlines()
    assert len(lines) == len(queries)
    return [list(map(float, line.split())) for line in lines]


def main():
    program = Path(sys.argv[1]) / "bin" / "houses"
    rows = list(read_table())
    residuals = []
    for (page, column, time, lat, fields, seconds), values in zip(rows, cusps(program, [(r[5], r[3]) for r in rows])):
        for h, field, value in zip(HOUSES, fields, values):
            if h == 10:
                continue  # the meridian column does not depend on latitude
            ref = longitude(field, h)
            error = math.remainder(value - ref, 360) * 60

            def forward(x):
                return math.remainder(implied_meridian(x, lat, h) - seconds / 240, 360)
            unit = UNITS[h] / 60
            assert (forward(ref - unit) <= 0 <= forward(ref + unit)) == (abs(error) <= UNITS[h])
            assert abs(forward(value)) < 1e-9
            residuals.append(error)
            print(page, column, time, lat, h, field, f"{value:.6f}", f"{error:+.6f}")
    seconds = 18 * 3600 + 262
    for lat, values, printed in zip(range(22, 57), cusps(program, [(seconds, y) for y in range(22, 57)]), P51,
                                    strict=True):
        for h, value, units, origin in zip([11, 12, 1, 2, 3], values[1:], printed, [270, 300, 0, 30, 60]):
            expected = origin + units / (60 if h == 1 else 10)
            assert abs(math.remainder(implied_meridian(value, lat, h) - seconds / 240, 360)) < 1e-8
            residuals.append(60 * (value - expected))
            print(51, 2, "18:04:22", lat, h, units, f"{value:.6f}", f"{60 * (value - expected):+.6f}")
    n = len(residuals)
    print(n, sum(residuals) / n, math.sqrt(sum(x * x for x in residuals) / n), max(residuals, key=abs))


if __name__ == "__main__":
    main()
