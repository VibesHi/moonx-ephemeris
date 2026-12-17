"""Compare Dalton's printed sidereal times with the chart.cpp probe. Standard library only."""
import csv
import math
import subprocess
import sys
from pathlib import Path
from statistics import mean

SIGNS = "Ar Ta Ge Cn Le Vi Li Sc Sg Cp Aq Pi".split()
HOUSES = (10, 11, 12, 1, 2, 3)
LATS = (22, 31, 41, 51, 56)
UNITS = {10: 60, 11: 6, 12: 6, 1: 1, 2: 6, 3: 6}  # arcminutes
EPS = math.radians(23 + 27/60 + 15/3600)


def implied_meridian(degrees, latitude, house):
    """Forward check in degrees from seasonal hours (Casulleras & Hogendijk, p. 55)."""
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
        seconds = h * 3600 + m * 60 + s
        # Sensitivity run only. Restore the RA of the exact MC grid, Dalton p. v.
        exact = (implied_meridian(int(mc), lat, 10) * 240) % 86400
        yield page, column, time, lat, [mc] + fields, seconds, exact


def describe(label, group):
    errors = [r["arcmin"] for r in group]
    units = [abs(r["units"]) for r in group]
    worst = max(group, key=lambda r: abs(r["arcmin"]))
    print(label, len(group), f'{mean(errors):+.6f}', f'{math.sqrt(mean(e*e for e in errors)):.6f}',
          f'{worst["arcmin"]:+.6f}', worst["time"], worst["lat"], worst["house"],
          f'{max(units):.6f}', sum(u <= .5 for u in units), sum(u > 1 for u in units))


def main():
    rows = list(read_table())
    assert len(set(r[2] for r in rows)) == len(set(r[:3] for r in rows)) == 24
    inputs = "".join(f"{t} {lat}\n" for _, _, _, lat, _, seconds, exact in rows
                     for t in (seconds, exact))
    lines = subprocess.run([sys.argv[1]], input=inputs, capture_output=True,
                           check=True, text=True).stdout.splitlines()
    assert len(lines) == 2 * len(rows)
    results = []
    for i, (page, col, time, lat, fields, seconds, exact) in enumerate(rows):
        a, b = [list(map(float, s.split())) for s in lines[2*i:2*i+2]]
        assert len(a) == len(b) == 6
        for h, field, value, control in zip(HOUSES, fields, a, b):
            if h == 10 and int(lat) != LATS[0]:
                continue  # one column heading, shared across the five latitudes
            ref = longitude(field, h)
            error = math.remainder(value - ref, 360) * 60
            adjusted = math.remainder(control - ref, 360) * 60
            # Does the printed longitude +/- one unit bracket the requested meridian?
            def forward(x):
                return math.remainder(implied_meridian(x, lat, h) - seconds/240, 360)
            unit = UNITS[h] / 60
            inside = forward(ref - unit) <= 0 <= forward(ref + unit)
            assert inside == (abs(error) <= UNITS[h])
            assert abs(forward(value)) < 1e-9
            results.append(dict(page=page, column=col, time=time, lat="-" if h == 10 else lat,
                                house=h, printed=field, deg=value, arcmin=error,
                                units=error / UNITS[h], exact_mc_arcmin=adjusted,
                                shift_arcmin=error - adjusted, time_diff_s=seconds - exact,
                                forward_arcsec=forward(value)*3600))
    if len(sys.argv) > 2:
        with open(sys.argv[2], "w", newline="") as out:
            writer = csv.DictWriter(out, fieldnames=results[0])
            writer.writeheader()
            writer.writerows(results)
    print("group N mean(') rms(') worst(') LST lat H max_abs_units within_half over_one")
    for h in HOUSES:
        describe(f"H{h}", [r for r in results if r["house"] == h])
    body = [r for r in results if r["house"] != 10]
    describe("intermediate", [r for r in body if r["house"] != 1])
    describe("body", body)
    print("Over one unit after rounding to the printed grid",
          sum(abs(round(r["units"])) > 1 for r in body))
    for lat in LATS:
        describe(lat, [r for r in body if r["lat"] == str(lat)])
    for name in ("time_diff_s", "shift_arcmin", "forward_arcsec"):
        print("largest", name, max(results, key=lambda r: abs(r[name])))
    for label, field in (("printed ST", "arcmin"), ("exact MC", "exact_mc_arcmin")):
        print(label, "within half unit", sum(abs(r[field]) <= UNITS[r["house"]] / 2 for r in body))
        print(label, "over one unit", sum(abs(r[field]) > UNITS[r["house"]] for r in results))
    print("Different over-one classifications with exact MC",
          sum((abs(r["units"]) > 1) != (abs(r["exact_mc_arcmin"]) > UNITS[r["house"]])
              for r in results))
    for r in results:
        if abs(r["units"]) > 1:
            print(f'| {r["page"]} | {r["time"]} | {r["lat"]} | {r["house"]} | {r["printed"]} '
                  f'| {r["deg"]:.5f} | {r["arcmin"]:+.3f} | {r["units"]:+.3f} |')


if __name__ == "__main__":
    main()
