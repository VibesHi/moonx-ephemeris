"""Produce the report tables and cross-checks from the cached measurements."""
import csv
import math
import sys
import datetime as dt
from pathlib import Path
from statistics import fmean
from measure import P, S, R, PLACES, seconds

ERAS = [(1700, 2100), (1700, 1799), (1800, 1899), (1900, 1999), (2000, 2099), (2100, 2100)]
GROUPS = (("Phases", P), ("Seasons", S))
TABLE = """| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|"""


def datespan(a, b):
    return str(a) if a == b else f"{a}–{b}"


def select(rows, names, a=1700, b=2100):
    return [r for r in rows if r["event"] in names and a <= int(r["usno"][:4]) <= b]


def stats(rows, field):
    values = [float(r[field]) for r in rows]
    worst = max(rows, key=lambda r: abs(float(r[field])))
    return fmean(values), math.sqrt(fmean(v*v for v in values)), float(worst[field]), worst


def row(label, rows):
    n = len(rows)
    mean, rms, worst, w = stats(rows, "residual")
    win, same = (sum(int(r[key]) for r in rows) for key in ("window", "same"))
    what = (w["site"] or w["event"]).replace("Tromso", "Tromsø")
    if what == label:
        what = ""
    print(f'| {label} | {n} | {mean:+.2f} | {rms:.2f} | {worst:+.2f} | {win} ({win/n:.2%}) '
          f'| {same/n:.2%} | {w["usno"]} {what} |'.replace("  |", " |"))


def tables(rows):
    for a, b in ERAS:
        print(f"\n### {datespan(a,b)}\n")
        print(TABLE)
        for label, names in GROUPS:
            row(f"**{label}**", select(rows, names, a, b))
            for name in names:
                row(name, select(rows, [name], a, b))
        for name in R:
            subset = select(rows, [name], a, b)
            if subset:
                row(name, subset)
        if (a,b) == ERAS[0] and select(rows, R):
            samples = select(rows, R)
            row("All rises and sets", [dict(r, site=r["site"]+" "+r["event"]) for r in samples])
    print("\n### Windows\n")
    print(TABLE)
    for a, b in [(1700,2055), (2020,2030), (2056,2100), (2091,2100)]:
        for label, names in GROUPS:
            row(f"{label} {datespan(a,b)}", select(rows, names, a, b))
    if select(rows, R):
        print("\n### Sites\n")
        print(TABLE)
        for site in PLACES:
            for body, names in (("Sun", R[:2]), ("Moon", R[2:])):
                subset = [dict(r, site="") for r in select(rows, names) if r["site"] == site]
                if subset:
                    row(f"{site.replace('Tromso', 'Tromsø')} {body}", subset)
        print("\n### Sensitivity\n")
        print("| Event | N | Mean s | RMS s | Worst s | USNO time and site |")
        print("|---|---:|---:|---:|---:|---|")
        for name in R:
            subset = select(rows, [name])
            mean, rms, worst, w = stats(subset, "shift90")
            print(f'| {name} | {len(subset)} | {mean:+.2f} | {rms:.2f} | {worst:+.2f} | '
                  f'{w["usno"]} {w["site"].replace("Tromso", "Tromsø")} |')


def clocks(rows):
    print("\n### Clock terms\n")
    print("| Events | Years | N | Model s | Implied s | Difference s | TT mean s | TT RMS s | TT worst s | USNO date of TT worst |")
    print("|---|---|---:|---:|---:|---:|---:|---:|---:|---|")
    for label, names in GROUPS:
        for a,b in ERAS + [(1700,2055), (2056,2100)]:
            subset = select(rows, names, a, b)
            model, implied = (fmean(float(r[key]) for r in subset) for key in ("model", "effective"))
            mean, rms, worst, w = stats(subset, "tt_diff")
            assert abs(stats(subset, "residual")[0] - (mean + implied - model)) < 1e-8
            print(f'| {label} | {datespan(a,b)} | {len(subset)} | {model:.2f} | {implied:.2f} | '
                  f'{implied-model:+.2f} | {mean:+.2f} | {rms:.2f} | {worst:+.2f} | {w["usno"]} {w["event"]} |')
    print("\n### Rounding check\n")
    import numpy as np
    # NASA GSFC, SEcat5/deltat.html, Table 2. Interpolate between observation epochs.
    knots = [seconds(dt.datetime(y, 1, 1)) for y in range(1955, 2006, 5)]
    values = [31.1, 33.2, 35.7, 40.2, 45.5, 50.5, 54.3, 56.9, 60.8, 63.8, 64.7]
    for label, names in GROUPS:
        subset = select(rows, names, 1955, 2004)
        ut = [seconds(dt.datetime.fromisoformat(r["usno"])) for r in subset]
        delta = np.array([float(r["effective"]) for r in subset]) - np.interp(ut, knots, values)
        print(label, len(delta), "negative", (delta < 0).sum(), "mean", delta.mean(),
              "RMS nearest", np.sqrt((delta**2).mean()), "RMS truncation", np.sqrt(((delta-30)**2).mean()))


if __name__ == "__main__":
    root = Path(sys.argv[1])
    with (root/"events.csv").open() as f:
        events = list(csv.DictReader(f))
    assert all(r["same"] == r["window"] and abs(float(r["residual"])) != 30 for r in events)
    tables(events)
    horizon = select(events, R)
    if horizon:
        print("Rises and sets centred on :30, RMS", math.sqrt(fmean(
            (float(r["residual"])-30)**2 for r in horizon)))
    with (root/"clock.csv").open() as f:
        anchors = list(csv.DictReader(f))
    assert [r["ours"] for r in anchors] == [r["ours"] for r in events if not r["site"]]
    clocks(anchors)
