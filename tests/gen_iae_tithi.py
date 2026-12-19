#!/usr/bin/env python3
"""Regenerate tests/goldens/iae_tithi.h from the Indian Astronomical Ephemeris 2024-2027.

Usage: tests/gen_iae_tithi.py IAE2024.zip IAE2025.zip IAE2026.zip IAE2027.zip

The issues are the Positional Astronomy Centre's (India Meteorological Department,
packolkata.imd.gov.in); each ZIP is checked against the SHA-256 pinned below. Needs PyMuPDF.

The "Indian Calendar" day tables give, for each day, one line:

    <Saka date> <weekday> [<month>.] <day> <sunrise h m> <noon h m> <sunset h m> [S|K] <tithi> <end h m> ...

The tithi cell is the tithi that ends during the sunrise-to-sunrise day, with its end in IST (the
hours can pass 24), or dashes when none ends. S is the waxing half (S 1..S 15), K the waning half
(K 1..K 14, then K 30 for the new moon); the letter is printed on some rows only. A second tithi
ending the same day is printed on its own line in parentheses and is not read here. The words of
each page are grouped into lines by their height on the page, which keeps a row together where the
text order of the PDF does not.

The golden has one row for each day of each issue's own calendar year that has an end, with tithi
1..30 (S n is n, K n is 15 + n, K 30 is 30). The printed letter, the weekday of every date and the
succession of the tithis (each follows the one before, allowing for ends printed in parentheses or
on days with none, which are skipped) are checked, and a day printed twice must agree.
"""
import calendar
import datetime as dt
import hashlib
import re
import subprocess
import sys
import zipfile
from pathlib import Path

import pymupdf

ISSUES = {
    2024: "752996de7af2260436b0cd705e4ebc5c64eab34947fd8fa622be14983c56f9c0",
    2025: "b63b94e2138e8efca945bf0eaf2d8d06ef6cc619b2f092d360a51da49d6c6733",
    2026: "57b4561153771ec93786cda4fc730cdc2d5b215338a5bd6accae77de778a310b",
    2027: "ee16e7f23bb04c958df7be75824711ef5a075ba331305dea3230a5614f7a4d6c",
}
MONTHS = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec".split()
WEEKDAYS = "mon tue wed thu fri sat sun".split()
# A tithi cell: the half's letter (on some rows only; one issue prints it twice, as "S S1"), the
# tithi, and the end as hours and minutes (two digits and a tenth, which the PDF sometimes joins
# to the hours), or as dashes when none ends.
CELL = re.compile(r"^(?:([SK]) )?(?:[SK])?(\d+) (?:(-+) -+|(\d+) ?(\d\d\.\d))$")
HERE = Path(__file__).resolve().parent


def tables(document):
    """Yield ("year", y) for each year heading and ("day", weekday, month name or None, day,
    sunrise minutes, tithi cell or None) for each day row of the Indian Calendar day tables, in order.

    A row is found by its weekday word, with the Saka date to its left. Its tithi cell is the text
    in the tithi columns (between the first and second "No." of the header) at the height nearest to
    the row: a cell is sometimes printed a few points above or below its row, where a second end of
    the same day makes it share the row's height with a parenthesised one.
    """
    def same_line(a, b):
        return abs(a[1] - b[1]) < 3   # the month and day of a month's first row sit about 2 points off

    columns = None   # the latest header's tithi columns and sunrise column: some month pages have no header
    for number in range(360, min(len(document), 470)):
        words = document[number].get_text("words")
        header = sorted(w for w in words if w[4] == "No.")
        if len(header) >= 3 and max(w[1] for w in header) - min(w[1] for w in header) <= 3:
            columns = (header[0][0] - 8, header[1][0] - 3, min(w[0] for w in words if w[4] == "Sunrise") - 5)
        if columns is None:
            continue
        left, right, sunrise_x = columns
        events, anchors = [], []
        for w in words:
            if w[4].lower() in WEEKDAYS and w[0] < left - 150:
                row = sorted((v for v in words if same_line(v, w)), key=lambda v: v[0])
                if len(row) > 6 and row[0][4].isdigit() and row[1] == w:
                    # Between the weekday and the sunrise is the Gregorian date: a month name on
                    # the first row of a month, and the day of the month. The PDF text lacks one or
                    # both of them on a few rows, so they are checked where present, not relied on.
                    date = [v[4] for v in row[2:] if v[0] < sunrise_x]
                    month = date.pop(0) if date and not date[0].isdigit() else None
                    day = int(date[0]) if date else None
                    hour, minutes = [v[4] for v in row if v[0] >= sunrise_x][:2]
                    anchors.append((w[1], w[4], month, day, int(hour) * 60 + float(minutes)))
            if re.fullmatch(r"\d{4}A\.D\.", w[4]) or (
                    re.fullmatch(r"\d{4}", w[4]) and any(same_line(v, w) and v[4] == "A.D." for v in words)):
                events.append((w[1], "year", int(w[4][:4])))
        if len(anchors) < 20:
            continue   # not a month's table (a month has 29 to 32 days)
        first, last = min(a[0] for a in anchors), max(a[0] for a in anchors)
        cells, letters, wraps = {}, {}, {}
        clusters = []
        for w in sorted((v for v in words if left <= v[0] < right and first - 12 < v[1] < last + 12),
                        key=lambda v: (v[1], v[0])):
            if clusters and abs(clusters[-1][0] - w[1]) < 1.5:
                clusters[-1][1].append(w)
            else:
                clusters.append([w[1], [w]])
        for y, cluster in clusters:
            text = " ".join(v[4] for v in sorted(cluster, key=lambda v: v[0]))
            if text.startswith("(") or text.endswith(")"):
                continue   # a second end of the same day (its opening bracket can sit left of the column)
            nearest = min(anchors, key=lambda a: abs(a[0] - y))
            if not CELL.match(text) and text not in ("S", "K") and not text.isdigit() and abs(nearest[0] - y) > 8:
                continue   # a note printed in the columns, not a cell
            # The letter of a cell that is printed off its row stays at the row's height, alone. A
            # tithi number of two digits can wrap in the print ("S1" over "0"), and then the last
            # digit is a line of its own below the cell.
            part = letters if text in ("S", "K") else wraps if text.isdigit() else cells
            assert nearest[0] not in part, (number, nearest, text, part[nearest[0]])
            part[nearest[0]] = text
        for anchor in anchors:
            cell = cells.get(anchor[0])
            if anchor[0] in letters:
                assert cell and not cell[0] in "SK", (number, anchor, cell, letters[anchor[0]])
                cell = letters[anchor[0]] + " " + cell
            if anchor[0] in wraps:
                assert cell and len(wraps[anchor[0]]) == 1, (number, anchor, cell, wraps[anchor[0]])
                cell = re.sub(r"^((?:[SK] ){0,2}[SK]?\d+) ", r"\g<1>" + wraps[anchor[0]] + " ", cell, count=1)
            events.append((anchor[0], "day", anchor[1:], cell))
        for _, kind, *rest in sorted(events, key=lambda e: e[0]):
            if kind == "year":
                yield ("year", rest[0])
            else:
                weekday, month, day, sunrise = rest[0]
                yield ("day", weekday, month, day, sunrise, rest[1])


def candidates(letter, n):
    """The tithi numbers 1..30 that a printed (letter, number) can mean; the letter may be absent."""
    options = []
    if letter in (None, "S") and 1 <= n <= 15:
        options.append(n)
    if letter in (None, "K") and 1 <= n <= 14:
        options.append(15 + n)
    if letter in (None, "K") and n == 30:
        options.append(30)
    assert options, (letter, n)
    return options


def read(path, year):
    """Rows (date, tithi, hours, minute tenths) of the issue's calendar year."""
    printed, calendar_year, date, heading = {}, None, None, None
    document = pymupdf.open(stream=zipfile.ZipFile(path).read(zipfile.ZipFile(path).namelist()[0]), filetype="pdf")
    for event in tables(document):
        if event[0] == "year":
            calendar_year = heading = event[1]
            continue
        _, weekday, month_name, day, sunrise, cell = event
        assert calendar_year is not None, event
        if date is None:
            # The first row of the run: its printed date, in the year of the heading above it.
            date = dt.date(calendar_year, MONTHS.index(month_name.strip(".")[:3]) + 1, day)
        else:
            date += dt.timedelta(days=1)   # every day of the run is printed, in order
        # The print has June and Sept. as well as Jun. and Sep. The printed day of the month is not
        # checked: the PDF text loses a digit of it on a few rows (29 reads as 2).
        assert month_name is None or MONTHS.index(month_name.strip(".")[:3]) + 1 == date.month, (date, event)
        assert weekday.lower() == WEEKDAYS[date.weekday()], (date, event)
        assert heading is None or date.year == heading, (date, heading)
        heading = None
        m = CELL.match(cell) if cell else None
        assert m, (date, cell)
        letter, tithi, dashes, hours, minutes = m.groups()
        if dashes:
            continue
        # The tithi ends between this day's sunrise and the next, to within the change of a day's sunrise.
        end = int(hours) * 60 + float(minutes)
        assert sunrise <= end < sunrise + 1440 + 3, (date, cell, sunrise)
        entry = (letter, int(tithi), int(hours), minutes)
        assert printed.setdefault(date, entry) == entry, (date, printed[date], entry)

    rows, slips, previous = [], [], None
    for date in sorted(printed):
        letter, n, hours, minutes = printed[date]
        options = candidates(letter, n)
        if previous is not None and (date - previous[0]).days < 3:
            # The succession decides, so a printed letter that contradicts it is a misprint.
            options = [c for c in candidates(None, n) if (c - previous[1]) % 30 in (1, 2, 3)]
        else:
            assert letter is not None, (date, "the first end of a run has no letter")
        assert len(options) == 1, (date, printed[date], previous)
        if letter and options[0] not in candidates(letter, n) and date.year == year:
            slips.append((date, f"{letter} {n}", options[0]))
        previous = (date, options[0])
        if date.year == year:
            rows.append((date, options[0], hours, int(minutes.replace(".", ""))))
    return rows, slips


def main(paths):
    assert len(paths) == len(ISSUES), __doc__
    rows, slips = [], []
    for year, path in zip(ISSUES, paths):
        digest = hashlib.sha256(Path(path).read_bytes()).hexdigest()
        assert digest == ISSUES[year], f"{path}: SHA-256 {digest}"
        issue_rows, issue_slips = read(path, year)
        rows += issue_rows
        slips += issue_slips
    out = [
        "// GENERATED by tests/gen_iae_tithi.py from the Indian Astronomical Ephemeris 2024-2027 (Positional",
        "// Astronomy Centre, India Meteorological Department; IAE2024.zip to IAE2027.zip, SHA-256 of each:",
        *(f"// {year}: {digest}" for year, digest in ISSUES.items()),
        "// Do not edit. One row for each day of each issue's own calendar year on which a tithi ends, from",
        "// the \"Indian Calendar\" day tables: the day, the tithi that ends (1..30: S n is n, K n is 15 + n,",
        "// K 30 is 30), and its end in IST, the hour (past 24 when the end falls after midnight) and the",
        "// minute in tenths. A second end on the same day, printed in parentheses, is not included.",
        *(f"// Printed letter and number {printed} on {d} contradict the succession of the tithis; read as {n}."
          for d, printed, n in slips),
        "#pragma once",
        "",
        "namespace iae_tithi",
        "{",
        "struct Row { int year, month, day, tithi, hour, minuteTenths; };",
        "// clang-format off",
        "constexpr Row kRows[] = {",
        *(f"    {{{d.year}, {d.month}, {d.day}, {n}, {h}, {t}}}," for d, n, h, t in rows),
        "};",
        "// clang-format on",
        "constexpr int kCount = sizeof(kRows) / sizeof(kRows[0]);",
        "} // namespace iae_tithi",
        "",
    ]
    (HERE / "goldens" / "iae_tithi.h").write_text("\n".join(out))
    print(f"goldens/iae_tithi.h: {len(rows)} rows")
    subprocess.run([sys.executable, "-I", str(HERE / "fingerprints.py"), "record", "iae_tithi"], check=True)


if __name__ == "__main__":
    main(sys.argv[1:])
