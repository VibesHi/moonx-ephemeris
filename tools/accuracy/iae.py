#!/usr/bin/env python3
"""Read the Indian Astronomical Ephemeris (Positional Astronomy Centre, India Meteorological
Department) issues 2024-2027 with PyMuPDF.

Usage: iae.py DATA > iae.tsv
Reads DATA/iae/IAE<year>.zip and prints tab-separated rows:
  ayanamsa <year> <IST date and time> <arcseconds>   the "TRUE AYANAMSA FOR 5h 29m" table, a
      date repeated within an issue counted once;
  sun|moon <year> <page> <IST date and time> <sign longitude, degrees> <printed hour>   the
      sidereal sign entries in the monthly page footers, repeats kept.
PDF page indices are zero-based. Three printed cells are read as corrected below: one missing
separator, one whole-minute value, and one Moon entry without an hour, kept with hour code 99.
"""
import datetime as dt
import calendar
import re
import sys
import zipfile
from pathlib import Path

import pymupdf

signs = 'mesha vrisha mithuna karkata simha kanya tula vrischika dhanus makara kumbha mina'.split()
aliases = {'kartaka': 'karkata', 'kumba': 'kumbha', 'sdhanus': 'dhanus'}
number = {k: 30*i for i, k in enumerate(signs)}
angle = r'(\d{1,2}) 24 (\d\d) (\d\d\.\d)'
event = r'([a-z]+)(\d+),(\d+)h(\d+)m?\.(\d)m?'


def extract(data):
    ay, events = [], []
    for year, page, start, skip in [(2024, 423, 385, 6), (2025, 420, 382, 5),
                                    (2026, 424, 386, 5), (2027, 429, 391, 6)]:
        z = zipfile.ZipFile(Path(data)/'iae'/f'IAE{year}.zip')
        assert len(z.namelist()) == 1
        doc = pymupdf.open(stream=z.read(z.namelist()[0]), filetype='pdf')
        s = ' '.join(doc[page].get_text().split())
        a = re.findall(angle, s)
        assert len(a) == 164
        obs = {}
        for i, (day, m, sec) in enumerate(a):
            date = dt.datetime(year, 1, 1, 5, 29)+dt.timedelta(days=3*(i//4+40*(i % 4)))
            assert date.day == int(day)
            v = 24*3600+int(m)*60+float(sec)
            assert obs.setdefault(date, v) == v
        assert len(obs) == 161
        ay.extend((year, date, v) for date, v in sorted(obs.items()))
        for j in range(15):
            i = start+2*j
            p = doc[i]
            # First Gregorian date from facing calendar (July 2027 also printed at right).
            mon = (j-1) % 12+1
            r = calendar.month_abbr[mon]+r'\D{0,7}(\d{2})'
            header = doc[i-1].get_text() if (year, j) != (2027, 7) else p.get_text()
            day = int(re.search(r, ' '.join(header.split()))[1])
            date = dt.datetime(year+(j-1)//12, mon, day)
            if j:
                assert (date-previous).days in (30, 31)
            previous = date
            foot = ''.join(p.get_text(clip=(0, p.rect.height*.8, p.rect.width, p.rect.height)).lower().split())
            moon = foot.split('moonenters')[-1].split('sunenter')[0]
            # One missing separator, one whole-minute value and one missing hour.
            moon = moon.replace('dhanus1122h', 'dhanus11,22h').replace('mesha27,33h8m', 'mesha27,33h8.0m')
            moon = moon.replace('makara19,41m.3', 'makara19,99h41m.3')
            sun = re.findall('sunenters[:-]*nir(?:ayana|\\.)?'+event, foot)
            assert len(sun) == 1, (year, i, sun)
            lunar = re.findall(event, moon)
            assert len(lunar) in (13, 14), (year, i, moon)
            assert len(lunar) == moon.count('h0')+sum(moon.count('h'+v) for v in '123456789')
            for body, rows in [('sun', sun), ('moon', lunar)]:
                for s, n, h, m, tenth in rows:
                    sign = number[aliases.get(s, s)]
                    assert int(m) < 60 and (int(h) < 34 or h == '99')
                    stamp = date+dt.timedelta(days=int(n)-1, hours=int(h) % 99, minutes=int(m), seconds=6*int(tenth))
                    events.append((year, body, i-skip, stamp, sign, int(h)))
    return ay, events


if __name__ == '__main__':
    ay, events = extract(sys.argv[1])
    for year, date, v in ay:
        print('ayanamsa', year, date, repr(v), sep='\t')
    for row in events:
        print(*row[1:2], *row[:1], *row[2:], sep='\t')
