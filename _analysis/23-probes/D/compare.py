"""Parse NAOJ, run the independent public-API sweep and join by event."""
from collections import defaultdict
from dataclasses import dataclass
import re
import subprocess
from lxml import html
from fetch import D, YEARS

BODIES = {0: 'Moon', 1: 'Mercury', 2: 'Venus', 4: 'Mars', 5: 'Jupiter',
          6: 'Saturn', 7: 'Uranus', 8: 'Neptune'}
KINDS = {0: 'Conjunction', 1: 'Eastern Quadrature', 2: 'Opposition',
         3: 'Western Quadrature', 4: 'Inferior Conjunction', 5: 'Superior Conjunction',
         6: 'Stationary', 10: 'New Moon', 11: 'First Quarter', 12: 'Full Moon', 13: 'Last Quarter'}
BODY = {name: k for k, name in BODIES.items()}
BODY['Pluto'] = 9
KIND = {name: k for k, name in KINDS.items()}
DAY = 86400


def seconds(y, m=1, d=1, h=0, minute=0):
    """Integer seconds from J2000 noon. NAOJ's default calendar switches in 1582."""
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


@dataclass(frozen=True)
class Event:
    y: int
    b: int
    k: int
    date: str
    time: str
    stamp: int

    @property
    def key(self):
        return self.y, self.b, self.k


def read(y, mode):
    path = D/f'{mode}{y}.html'
    doc = html.parse(str(path)).getroot()
    summary = ' '.join(doc.text_content().split())
    header = re.search(r'Celestial Phenomena in (-?\d+) LST:UT\+0h ΔT = (.*?)(?:Days after| Date Time)', summary)
    assert header and int(header[1]) == y, (path, summary[1100:2000])
    assert (header[2] == '0.0s (Input)') == (mode == 'tt'), (path, header[2])
    if mode != 'pluto':
        assert doc.xpath('//select[@name="dtm"]/option[@selected]/@value') == ['99' if mode=='tt' else '0']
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
        events.append(Event(y, b, k, date, time, stamp))
    assert len(events) == len(set(events))
    if mode == 'pluto':
        assert events and all(e.b == 9 and e.k in (0, 2) for e in events)
        return header[2] + ' (Standard)', events
    assert {e.b for e in events} == set(BODIES) and 48 <= sum(e.b == 0 for e in events) <= 51
    return header[2], events


def enumerate_events():
    with (D/'years.txt').open('w') as f:
        for y in YEARS:
            print(y, seconds(y), seconds(y+1), file=f)
    with (D/'years.txt').open() as src, (D/'ours.txt').open('w') as dst:
        subprocess.run([D/'events'], stdin=src, stdout=dst, check=True)


@dataclass(frozen=True)
class Pair:
    ref: Event
    ut: float
    dt: float

    @property
    def err(self):
        return (self.ut - self.ref.stamp) + self.dt


def match(years, mode='tt'):
    pairs, stations, ours = [], [], defaultdict(list)
    headers = {}
    for line in (D/'ours.txt').read_text().splitlines():
        y, b, k, ut, dt = line.split()
        if (int(b) == 9) != (mode == 'pluto'):
            continue
        ours[int(y), int(b), int(k)].append((float(ut), float(dt)))
    for y in years:
        h, events = read(y, mode)
        m = re.fullmatch(r'(-?\d+(?:\.\d+)?)s \((\w+)\)', h)
        assert m, (y, h)
        headers[y] = float(m[1]), m[2]
        for e in events:
            if e.k == 6:
                stations.append(e)
                continue
            candidates = [(ut, dt) for ut, dt in ours[e.key]
                          if abs((ut-e.stamp) + dt - headers[y][0]) < DAY]
            assert len(candidates) == 1, (e, candidates, ours[e.key])
            ut, dt = candidates[0]
            pairs.append(Pair(e, ut, dt))
            ours[e.key].remove((ut, dt))
    unmatched = [(y, b, k, ut+dt-seconds(y)) for (y, b, k), times in ours.items() if y in years
                 for ut, dt in times if seconds(y) <= ut + dt - headers[y][0] < seconds(y+1)]
    assert not unmatched, unmatched
    return pairs, stations, headers


def check_longitudes(pairs):
    planets = [p for p in pairs if p.ref.b]
    query = ''.join(f'{p.ref.b} {p.ref.k} {p.ref.stamp}\n' for p in planets)
    lines = subprocess.check_output([D/'events', 'check'], input=query, text=True).splitlines()
    diagnostics = {}
    for p, line in zip(planets, lines, strict=True):
        angle, rate, offset, lat = map(float, line.split())
        assert abs(offset - p.err) < 0.001, (p, offset, p.err)
        diagnostics[p] = (angle, rate, lat)
    return diagnostics


def check_japan(ut):
    """Compare the two 2026 default pages with the combined UT output."""
    for key in ('fy2026', 'py2026'):
        doc = html.parse(str(D/(key + '.html'))).getroot()
        assert 'LST:UT+9h ΔT = 69s' in doc.text_content()
        default = []
        for row in doc.xpath('//table[@id="phenom"]/tr[td]'):
            date, time, body, kind, *_ = [cell.text_content().strip() for cell in row]
            if kind not in KIND or KIND[kind] == 6:
                continue
            stamp = seconds(*map(int, date.split('-')), *map(int, time.split(':')))
            default.append((stamp - 9*3600, BODY[body], KIND[kind]))
        combined = [(p.ref.stamp, p.ref.b, p.ref.k) for p in ut
                    if p.ref.y == 2026 and (p.ref.b == 0) == (key == 'py2026')]
        assert sorted(default) == sorted(combined)
        print(key, len(combined), 'matches after removing 9 h')


if __name__ == '__main__':
    enumerate_events()
