#!/usr/bin/env python3
"""Regenerate tests/goldens/iae_tithi.h from the Indian Astronomical Ephemeris.

Usage: tests/gen_iae_tithi.py IAE{2018..2022}.pdf IAE{2024..2027}.zip

The issues are the Positional Astronomy Centre's (India Meteorological Department,
packolkata.imd.gov.in) and its archived issues. Each file is pinned below. Needs PyMuPDF.

The "Indian Calendar" day tables give, for each day, one line:

    <Saka date> <weekday> [<month>.] <day> <sunrise h m> <noon h m> <sunset h m> [S|K] <tithi> <end h m> ...

The tithi cell is the tithi that ends during the sunrise-to-sunrise day, with its end in IST (the
hours can pass 24), or dashes when none ends. S is the waxing half (S 1..S 15), K the waning half
(K 1..K 14, then K 30 for the new moon); the letter is printed on some rows only. A second tithi
ending the same day is printed on its own line in parentheses. The words of
each page are grouped into lines by their height on the page, which keeps a row together where the
text order of the PDF does not.

The golden separates the first ends in the 2024-2027 tables from their second ends and the
archived issues. The printed letter, weekday and succession are checked independently of the library.
"""
import calendar
import datetime as dt
import hashlib
import re
import subprocess
import sys
import zipfile
from pathlib import Path

ISSUES = {
    2018: "35ef1132c899ba3dbd8deacb00c33077093d9048ea78eb8d5ef4cf601ff537c7",
    2019: "dbe3548f2c85ac84c9ed48a8403981161f3dcb31aca24a39d54578cb18d8bb06",
    2020: "bbb86cd1518f01fa15327b8516b9b5dc3fe140b49f8e9d247751292885a5414f",
    2021: "999ff6010aab78f350a4290bd2e7824e8e321ed6f8c771ecdf001c84ba87e38f",
    2022: "9cf7c4b3822c2900d45f574f1d1dca3d4e8a632c243d2e219e775c6003e61bdf",
    2024: "752996de7af2260436b0cd705e4ebc5c64eab34947fd8fa622be14983c56f9c0",
    2025: "b63b94e2138e8efca945bf0eaf2d8d06ef6cc619b2f092d360a51da49d6c6733",
    2026: "57b4561153771ec93786cda4fc730cdc2d5b215338a5bd6accae77de778a310b",
    2027: "ee16e7f23bb04c958df7be75824711ef5a075ba331305dea3230a5614f7a4d6c",
}
MONTHS = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec".split()
WEEKDAYS = "mon tue wed thu fri sat sun".split()
# These labels contradict the dated sequence in the named issue. Keep checking
# the actual printed labels so a different extraction cannot pass unnoticed.
WEEKDAY_SLIPS = {"2019-06-18": "Mon", "2021-10-17": "Wed", "2021-10-22": "Wed", "2022-10-11": "Thu"}
HEADING_SLIPS = {"2020-07-23", "2020-08-23", "2020-11-22"}
# A tithi cell: the half's letter (on some rows only; one issue prints it twice, as "S S1"), the
# tithi, and the end as hours and minutes (two digits and a tenth, which the PDF sometimes joins
# to the hours), or as dashes when none ends.
CELL = re.compile(r"^(?:([SK])(?: \1)? ?)?(\d+) (?:(-+) -+|(\d+) ?(\d\d\.\d))$")
HERE = Path(__file__).resolve().parent


def tables(document):
    """Yield ("year", y) for each year heading and ("day", weekday, month name or None, day,
    sunrise minutes, main cell, second cell or None) for each day of the Indian Calendar, in order.

    A row is found by its weekday word, with the Saka date to its left. Its tithi cell is the text
    in the tithi columns (between the first and second "No." of the header) at the height nearest to
    the row: a cell is sometimes printed a few points above or below its row, where a second end of
    the same day makes it share the row's height with a parenthesised one.
    """
    def same_line(a, b):
        return abs(a[1] - b[1]) < 3   # the month and day of a month's first row sit about 2 points off

    columns = None   # the latest header's tithi columns and sunrise column: some month pages have no header
    for number in range(360, min(len(document), 470)):
        words = []
        for w in document[number].get_text("words"):
            # A Saka day and weekday can share a PDF word (2022, p. 400, "20Wed").
            if w[4][:-3].isdigit() and w[4][-3:].lower() in WEEKDAYS:
                words.append((*w[:4], w[4][:-3]))
                w = (*w[:4], w[4][-3:])
            words.append(w)
        header = sorted(w for w in words if w[4] == "No.")
        if len(header) >= 3 and max(w[1] for w in header) - min(w[1] for w in header) <= 3:
            if not any(w[4] == "Sunrise" for w in words):
                continue  # another calendar without the sunrise columns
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
        cells, letters, wraps, seconds = {}, {}, {}, {}
        clusters = []
        for w in sorted((v for v in words if left <= v[0] < right and first - 12 < v[1] < last + 20),
                        key=lambda v: (v[1], v[0])):
            if clusters and abs(clusters[-1][0] - w[1]) < 1.5:
                clusters[-1][1].append(w)
            else:
                clusters.append([w[1], [w]])
        for y, cluster in clusters:
            text = " ".join(v[4] for v in sorted(cluster, key=lambda v: v[0]))
            if ")" in text:
                # The second end follows the main cell, sometimes closer to the next day.
                # A bracket from the adjacent Nakshatra column may follow the closing one.
                above = max(cells)
                assert above not in seconds and y - above < 20, (number, text)
                second = text.split(")")[0].replace("(", "").strip()
                seconds[above] = re.sub(r" (\d\.\d)$", r" 0\1", second)
                continue
            if text.startswith("("):
                continue  # left edge of an adjacent column
            if text.endswith(" -") and CELL.fullmatch(text[:-2]):
                text = text[:-2]  # neighbouring dash on 2022-02-17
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
            events.append((anchor[0], "day", anchor[1:], cell, seconds.get(anchor[0])))
        for _, kind, *rest in sorted(events, key=lambda e: e[0]):
            if kind == "year":
                yield ("year", rest[0])
            else:
                weekday, month, day, sunrise = rest[0]
                yield ("day", weekday, month, day, sunrise, rest[1], rest[2])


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
    """Return (date, tithi, hours, minute tenths, second-end flag) rows and print slips."""
    import pymupdf

    printed, calendar_year, date, heading = {}, None, None, None
    days = 0
    if year < 2024:
        document = pymupdf.open(path)
    else:
        with zipfile.ZipFile(path) as archive:
            document = pymupdf.open(stream=archive.read(archive.namelist()[0]), filetype="pdf")
    for event in tables(document):
        if event[0] == "year":
            calendar_year = heading = event[1]
            continue
        _, weekday, month_name, day, sunrise, cell, second = event
        assert calendar_year is not None, event
        if date is None:
            # The first row of the run: its printed date, in the year of the heading above it.
            date = dt.date(calendar_year, MONTHS.index(month_name.strip(".")[:3]) + 1, day)
        else:
            date += dt.timedelta(days=1)   # every day of the run is printed, in order
        if date.year > year:
            break
        if date.year == year:
            days += 1
        # The print has June and Sept. as well as Jun. and Sep. The printed day of the month is not
        # checked: the PDF text loses a digit of it on a few rows (29 reads as 2).
        assert month_name is None or MONTHS.index(month_name.strip(".")[:3]) + 1 == date.month, (date, event)
        expected = WEEKDAY_SLIPS.get(str(date), WEEKDAYS[date.weekday()])
        assert weekday.lower() == expected.lower(), (date, event)
        if heading is not None:
            assert heading == (2019 if str(date) in HEADING_SLIPS else date.year), (date, heading)
        heading = None
        if date == dt.date(2018, 12, 11):
            assert sunrise == 66 * 60 + 31.2
            sunrise = 6 * 60 + 31.2  # duplicated 6 on p. 402
        previous_end = None
        for extra, value in enumerate([cell, second] if second else [cell]):
            m = CELL.fullmatch(value) if value else None
            assert m, (date, value)
            letter, tithi, dashes, hours, minutes = m.groups()
            if dashes:
                assert not second
                continue
            end = int(hours) * 60 + float(minutes)
            assert float(minutes) < 60 and (not extra or previous_end < end), (date, value)
            assert sunrise <= end < sunrise + 1440 + 3, (date, value, sunrise)
            previous_end = end
            key = date, extra
            entry = (letter, int(tithi), int(hours), minutes)
            assert key not in printed, (key, printed[key], entry)
            printed[key] = entry

    document.close()
    assert days == 365 + calendar.isleap(year), (year, days)
    rows, slips, previous = [], [], None
    for key in sorted(printed):
        date, extra = key
        letter, n, hours, minutes = printed[key]
        options = candidates(letter, n)
        if previous is not None and (date - previous[0]).days < 3:
            # The succession decides, so a printed letter that contradicts it is a misprint.
            # The 2018 and 2019 issues both go straight from K 5 to K 7 here.
            advance = 2 if date == dt.date(2018, 12, 28) else 1
            options = [c for c in candidates(None, n) if (c - previous[1]) % 30 == advance]
        else:
            assert letter is not None, (date, "the first end of a run has no letter")
        assert len(options) == 1, (date, printed[key], previous)
        if letter and options[0] not in candidates(letter, n) and date.year == year:
            slips.append((date, f"{letter} {n}", options[0]))
        previous = (date, options[0])
        if date.year == year:
            rows.append((date, options[0], hours, int(minutes.replace(".", "")), extra))
    return rows, slips


def main(paths):
    if not __debug__:
        raise SystemExit("Run without -O so the input and calendar checks are active.")
    assert len(paths) == len(ISSUES), __doc__
    primary, archive, seconds, slips = [], [], [], []
    for year, path in zip(ISSUES, paths):
        digest = hashlib.sha256(Path(path).read_bytes()).hexdigest()
        assert digest == ISSUES[year], f"{path}: SHA-256 {digest}"
        issue_rows, issue_slips = read(path, year)
        for date, n, h, t, extra in issue_rows:
            group = archive if year < 2024 else seconds if extra else primary
            group.append((date, n, h, t))
        slips += issue_slips
    # Rashtriya Panchang, English, Saka 1944, p. 2, Chaitra 1–4, Krishna.
    # Preserve the minutes as printed, including the second end on March 22.
    panchang = [(dt.date(2022, 3, day), n, h, m * 10) for day, n, h, m in
                [(22, 19, 6, 25), (22, 20, 28, 22), (23, 21, 26, 17), (24, 22, 24, 10), (25, 23, 22, 5)]]
    out = [
        "// GENERATED by tests/gen_iae_tithi.py. Do not edit.",
        "// Indian Astronomical Ephemeris (Positional Astronomy Centre, India Meteorological Department).",
        "// SHA-256 of the 2018–2022 PDFs and 2024–2027 ZIPs:",
        *(f"// {year}: {digest}" for year, digest in ISSUES.items()),
        "// Indian Calendar day tables, issue year only. S n is n, K n is 15 + n, K 30 is 30.",
        "// IST hours can pass 24. Minutes in tenths. The first ends in 2024–2027, the archived",
        "// years (both ends) and the second ends in 2024–2027 are scored separately.",
        "// Misprints outside the tithi column: 2018-12-11 sunrise hour 66 read as 6. The 2020",
        "// headings starting July 23, August 23 and November 22 say 2019. Dates follow the rows",
        "// despite weekday misprints on " + ", ".join(WEEKDAY_SLIPS) + ".",
        "// No K 6 printed between K 5 and K 7 on 2018-12-27/28. No end inferred.",
        "// The suspect times on 2019-10-21 (K 8) and 2024-07-04 (K 13) are kept as printed.",
        *(f"// Printed letter and number {printed} on {d} contradict the succession of the tithis; read as {n}."
          for d, printed, n in slips),
        "#pragma once",
        "",
        "namespace iae_tithi",
        "{",
        "struct Row { int year, month, day, tithi, hour, minuteTenths; };",
        "// clang-format off",
    ]
    for name, rows in (("kRows", primary), ("kArchive", archive), ("kSecond", seconds), ("kPanchang", panchang)):
        if name == "kPanchang":
            out += ["// Rashtriya Panchang, English, Saka 1944, p. 2 (March 22–25, 2022), whole minutes.",
                    "// Image SHA-256 8a95eeb6a1259216fd015d48e4e665954a94899b3bb00a576dadb6bbbde02082"]
        out.append(f"constexpr Row {name}[] = {{")
        out.extend(f"    {{{d.year}, {d.month}, {d.day}, {n}, {h}, {t}}}," for d, n, h, t in rows)
        out.append("};")
        print(f"{name}: {len(rows)} rows")
    out += [
        "// clang-format on",
        "constexpr int kCount = sizeof(kRows) / sizeof(kRows[0]);",
        "} // namespace iae_tithi",
        "",
    ]
    (HERE / "goldens" / "iae_tithi.h").write_text("\n".join(out))
    subprocess.run([sys.executable, "-I", str(HERE / "fingerprints.py"), "record", "iae_tithi"], check=True)


if __name__ == "__main__":
    main(sys.argv[1:])
