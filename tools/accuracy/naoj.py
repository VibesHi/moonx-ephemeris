#!/usr/bin/env python3
"""Read the NAOJ calendar pages (eco.mtk.nao.ac.jp, Koyomi phenomena tables).

Usage: naoj.py years             the years.txt rows for naoj_events
       naoj.py stations DATA     the printed TT stations, rows "<body> <TT seconds>", for
                                 right_ascension
DATA holds naoj/terms/term<year>.html (the 24 solar terms at TT, -2001..2999) and
naoj/annual/{tt,ut,pluto}<year>.html (the annual phenomena tables at TT, in the default UT
edition with NAOJ's Delta T, and the Pluto standard edition). Times are integer seconds from
2000-01-01 12:00 on the printed clock; NAOJ's calendar is Julian before 1582-10-15 and uses
astronomical year numbers.
"""
import html as entities
import re
import sys
from pathlib import Path

from lxml import html

DAY = 86400
YEARS = sorted(set(range(1900, 2101)) | set(range(-2000, 2951, 50)))
PLUTO_YEARS = range(2009, 2028)
BODIES = {0: 'Moon', 1: 'Mercury', 2: 'Venus', 4: 'Mars', 5: 'Jupiter',
          6: 'Saturn', 7: 'Uranus', 8: 'Neptune'}
KINDS = {0: 'Conjunction', 1: 'Eastern Quadrature', 2: 'Opposition',
         3: 'Western Quadrature', 4: 'Inferior Conjunction', 5: 'Superior Conjunction',
         6: 'Stationary', 10: 'New Moon', 11: 'First Quarter', 12: 'Full Moon', 13: 'Last Quarter'}
BODY = {name: k for k, name in BODIES.items()}
BODY['Pluto'] = 9
KIND = {name: k for k, name in KINDS.items()}


def seconds(y, m=1, d=1, h=0, minute=0):
    """Integer seconds from J2000 noon. NAOJ's calendar switches in 1582."""
    a = (14 - m)//12
    yr, mo = y + 4800 - a, m + 12*a - 3
    jdn = d + (153*mo+2)//5 + 365*yr + yr//4
    if (y, m, d) >= (1582, 10, 15):
        jdn += yr//400 - yr//100 - 32045
    else:
        jdn -= 32083
    return (jdn - 2451545)*DAY - DAY//2 + h*3600 + minute*60


assert seconds(2000, 1, 1, 12) == 0
assert seconds(1582, 10, 15) - seconds(1582, 10, 4) == DAY
assert seconds(1) - seconds(0) == 366*DAY


def terms(data):
    """Rows (year, TT seconds, angle, label) of every printed solar term, -2001..2999."""
    for y in range(-2001, 3000):
        s = (data/'naoj/terms'/f'term{y}.html').read_text()
        assert re.search(fr'Celestial Phenomena in\s+{y}</h3>', s)
        assert 'LST:UT+0<sup>h</sup>' in s and '&Delta;T = 0.0<sup>s</sup> (Input)' in s
        for name, val in [('coord', 1), ('dtm', 99), ('jg', 2)]:
            options = s.split(f'name="{name}"')[1].split('</select>')[0]
            assert f'selected="selected" value="{val}"' in options
        for row in s.split('<tr><td>')[1:]:
            cells = [entities.unescape(v).strip() for v in re.findall(r'<td>(.*?)</td>', '<td>'+row)]
            date, time, body, event, ref, note = cells
            assert body == 'Sun' and event == '24 Solar Terms' and not ref
            angle = int(re.search(r'λ =\s*(\d+)°', note)[1])
            year, month, day = map(int, date.rsplit('-', 2))
            h, m = map(int, time.split(':'))
            assert year == y and (0 <= h < 24 or (h, m) == (24, 0))
            yield y, seconds(y, month, day, h, m), angle, f'{date} {time} {angle}°'


def annual(data, y, mode):
    """Printed Delta T label and events (year, body, kind, date, time, stamp) of one page;
    mode tt, ut or pluto."""
    path = data/'naoj/annual'/f'{mode}{y}.html'
    doc = html.parse(str(path)).getroot()
    summary = ' '.join(doc.text_content().split())
    header = re.search(r'Celestial Phenomena in (-?\d+) LST:UT\+0h ΔT = (.*?)(?:Days after| Date Time)', summary)
    assert header and int(header[1]) == y, path
    assert (header[2] == '0.0s (Input)') == (mode == 'tt'), (path, header[2])
    if mode != 'pluto':
        assert doc.xpath('//select[@name="dtm"]/option[@selected]/@value') == ['99' if mode == 'tt' else '0']
        assert doc.xpath('//select[@name="jg"]/option[@selected]/@value') == ['2']
    assert doc.xpath('//select[@name="coord"]/option[@selected]/@value') == ['1']
    events = []
    for row in doc.xpath('//table[@id="phenom"]/tr[td]'):
        date, time, body, kind, ref, note = (td.text_content().strip() for td in row)
        b, k = BODY[body], KIND[kind]
        if k != 6:
            angle = 90 * (k-10 if b == 0 else k if k < 4 else 0)
            assert ref == 'Sun' and int(re.match(r'Δλ =\s*(\d+)°', note)[1]) == angle
        yr, m, d = map(int, date.rsplit('-', 2))
        h, minute = map(int, time.split(':'))
        stamp = seconds(yr, m, d, h, minute)
        assert yr == y and (0 <= h < 24 and 0 <= minute < 60 or (h, minute) == (24, 0)), (date, time)
        events.append((y, b, k, date, time, stamp))
    assert len(events) == len(set(events))
    if mode == 'pluto':
        assert events and all(e[1] == 9 and e[2] in (0, 2) for e in events)
        return header[2] + ' (Standard)', events
    assert {e[1] for e in events} == set(BODIES) and 48 <= sum(e[1] == 0 for e in events) <= 51
    return header[2], events


def delta(label):
    """The Delta T in seconds stated in a page header."""
    m = re.fullmatch(r'(-?\d+(?:\.\d+)?)s \((\w+)\)', label)
    assert m, label
    return float(m[1])


if __name__ == '__main__':
    if sys.argv[1] == 'years':
        for y in YEARS:
            print(y, seconds(y), seconds(y+1))
    elif sys.argv[1] == 'stations':
        for y in YEARS:
            for e in annual(Path(sys.argv[2]), y, 'tt')[1]:
                if e[2] == 6:
                    print(e[1], e[5])
