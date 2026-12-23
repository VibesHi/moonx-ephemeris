"""Read the published perigees and apogees of the Moon, all on TT.

opale(data)  IMCCE's OPALE service, imcce/distances<year>.json: every event of 1000-2199, printed to
             0.1 s with the distance in kilometres. The dates are proleptic Gregorian.
naoj(data)   NAOJ's long-term tables, naoj/apsides/<year>.html: every fiftieth year of -1950..2950,
             printed to the minute. Their relative distances have three decimals and are not read.
Both give rows (kind, TT seconds from 2000-01-01 12:00, distance or None, printed time), kind 0 for a
perigee and 1 for an apogee, in time order. DATA is filled by fetch.py almanacs.
"""
import datetime
import json
import re

from lxml import html

from naoj import seconds

NAOJ_YEARS = range(-1950, 2951, 50)


def alternate(rows):
    assert all(a[0] != b[0] and a[1] < b[1] for a, b in zip(rows, rows[1:]))
    return rows


def opale(data):
    rows = []
    for year in range(1000, 2101, 100):
        answer = json.loads((data/'imcce'/f'distances{year}.json').read_text())
        request = answer['request']
        assert (request['timescale'], request['bodies'], request['calendar'], request['date'], request['nbd']) == (
            'TT', [399, 301], 'gregorian', f'{year}-01-01T00:00:00', 36525)
        assert answer['response']['unit'] == {'date': 'Gregorian', 'distance': 'Km'}
        for row in answer['response']['data']:
            date, clock = row['date'].split('T')
            h, m, s = clock.split(':')
            days = datetime.date.fromisoformat(date).toordinal()-datetime.date(2000, 1, 1).toordinal()
            rows.append((('MinimalDistance', 'MaximalDistance').index(row['phenomena']),
                         days*86400-43200+int(h)*3600+int(m)*60+float(s), row['distance'], row['date']))
    return alternate(rows)


def naoj(data):
    rows = []
    for year in NAOJ_YEARS:
        path = data/'naoj/apsides'/f'{year}.html'
        page = path.read_text()
        assert re.search(fr'Celestial Phenomena in\s+{year}</h3>', page)
        assert 'LST:UT+0<sup>h</sup>' in page and '&Delta;T = 0.0<sup>s</sup> (Input)' in page
        listed = []
        for row in html.parse(str(path)).xpath('//table[@id="phenom"]/tr[td]'):
            date, time, body, event, ref, note = (td.text_content().strip() for td in row)
            assert body == 'Moon' and ref == 'Earth' and note.startswith('distance =')
            y, m, d = map(int, date.rsplit('-', 2))
            assert y == year
            listed.append((('Perigee', 'Apogee').index(event), seconds(y, m, d, *map(int, time.split(':'))),
                           None, f'{date} {time}'))
        assert 25 <= len(listed) <= 28
        rows += alternate(listed)
    return rows
