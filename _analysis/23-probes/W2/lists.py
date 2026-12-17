"""Convert GSFC UT and OPALE UTC calendars to JD. No clock correction here."""
import json
from pathlib import Path
import re
import sys

out = Path(sys.argv[1])
months = 'Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec'.split()


def jd(y, m, d, h, minute, s=0, mixed=False):
    a = (14-m)//12
    yy, mm = y+4800-a, m+12*a-3
    shift = -32083 if mixed and (y,m,d)<(1582,10,15) else -32045-(yy//100)+yy//400
    return d+(153*mm+2)//5+365*yy+yy//4+shift-.5+(3600*h+minute*60+s)/86400


def nasa():
    for path in sorted(out.glob('na*.raw'), key=lambda p:int(p.stem[2:])):
        years = []
        for line in path.read_text().splitlines():
            heading = re.match(r'^ *-?\d+ ',line) and ':' in line
            if heading:
                year = int(line[:5])
                years.append(year)
                h,m = map(int,re.fullmatch(r' +(\d+)h(\d+)m *',line[78:]).groups())
                delta = h*3600+m*60
            for match in re.finditer(r'([A-Z][a-z]{2}) +(\d+) +(\d\d):(\d\d)',line):
                month, day, hour, minute = match.groups()
                k = [8,26,44,62].index(match.start())
                # The year heading follows dynamical time. Some first UT cells still say Dec 31.
                y = year-1 if heading and month=='Dec' else year
                yield jd(y,months.index(month)+1,int(day),int(hour),
                         int(minute),mixed=True),2*k,delta
        assert years==list(range(int(path.stem[2:]),int(path.stem[2:])+100))


def imcce():
    kinds = ['NewMoon','FirstQuarter','FullMoon','LastQuarter']
    for year in range(-2001,2101):
        a = json.loads((out/f'im{year}.raw').read_text())['response']
        assert a['calendar']=='gregorian' and a['timescale']=='UTC'
        for row in a['data']:
            y,m,d,h,minute,s = map(int,re.fullmatch(
                r'(-?\d+)-(\d+)-(\d+)T(\d+):(\d+):(\d+)',row['date']).groups())
            assert y==year
            yield jd(y,m,d,h,minute,s),2*kinds.index(row['moonPhase']),0


assert jd(2000,1,1,12,0)==2451545 and jd(1582,10,4,0,0,mixed=True)==2299159.5
for name,source in (('NASA',nasa),('IMCCE',imcce)):
    if name not in sys.argv[2:]:
        continue
    prev = None
    with (out/(name+'.txt')).open('w') as f:
        for date,k,delta in source():
            if prev and not (5<date-prev[0]<10 and (k-prev[1])%8==2):
                raise ValueError((name,'discontinuity',prev,(date,k)))
            prev=(date,k)
            print(f'{date:.12f}',k,delta,file=f)
