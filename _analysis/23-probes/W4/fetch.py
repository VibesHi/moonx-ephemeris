"""Run from repository root with -B. Each server has one serial queue."""
import datetime as dt
import hashlib
import json
import os
from pathlib import Path
import re
import sys
import time
from urllib.parse import urljoin, urlsplit

import requests

P = Path(os.environ['TMPDIR']) / 'p23'
W = P/'W4'
session = requests.Session()
session.headers.update({'User-Agent':'MDC-precision-study/1.0'})
def fetch(name, url):
    f = W/name
    meta = W/(name+'.meta')
    if not meta.exists():
        assert not f.exists()
        stamp = W/urlsplit(url).hostname
        if stamp.exists():
            time.sleep(max(0, stamp.stat().st_mtime+1.03-time.time()))
        stamp.touch()
        r = session.get(url, timeout=100, allow_redirects=False)
        f.write_bytes(r.content)
        meta.write_text(json.dumps(dict(url=url, status=r.status_code,
            date=dt.datetime.now(dt.timezone.utc).isoformat(), size=len(r.content),
            sha256=hashlib.sha256(r.content).hexdigest()))+'\n')
        print(name, r.status_code, len(r.content), flush=True)
    spec = json.loads(meta.read_text())
    assert spec['url']==url and spec['sha256']==hashlib.sha256(f.read_bytes()).hexdigest()
    assert spec['status']==200, spec
    return f

def naoj():
    seen={json.loads(m.read_text())['url']:m.with_suffix('.html') for m in (P/'D').glob('*.json')}
    # Put all eras early in the queue, then fill every intervening year.
    years=dict.fromkeys([2026, -2000, 2999, 0, 1582, *range(-2000,3000,50),
                         *range(1900,2101), *range(-2000,3000,10), *range(-2000,3000),-2001])
    for y in years:
        url=f'https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year={y}&lst=0&coord=1&dtm=99&dt=0&phenom=50'
        f=seen.get(url) or fetch(f'term{y}.html',url)
        assert f.read_bytes().count(b'<tr')>=24, y

def usno():
    for site,lon,t in [('east',151.2093,'00:00:00'), ('west',-78.4678,'23:59:59')]:
        day=dt.date(1800,1,1)
        end=dt.date(2051,1,1)
        while day<end:
            n=min(8766,(end-day).days)
            yield site+str(day.year),day,t,lon,n,1,'days'
            day+=dt.timedelta(days=n)
    for y in [1800,1850,1900,1950,2000,2050]:
        yield 'hour'+str(y),dt.date(y,1,1),'00:00:00',-179.9999,(dt.date(y+1,1,1)-dt.date(y,1,1)).days*24,1,'hours'

if __name__=='__main__':
    if sys.argv[1]=='naoj':
        naoj()
    elif sys.argv[1]=='iae':
        base='https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php'
        page=fetch('iae.html',base).read_text()
        for u in re.findall(r'href=["\x27]([^"\x27]*?\.zip)["\x27]',page, re.I):
            print(u)
            y=re.search(r'202[4567]',u)
            if y and 'iae' in u.lower():
                fetch(y[0]+'.zip',urljoin(base,u))
    elif sys.argv[1]=='iers':
        fetch('iers.html','https://datacenter.iers.org/eop.php')
        fetch('c04.txt','https://datacenter.iers.org/data/latestVersion/EOP_20u24_C04_one_file_1962-now.txt')
    elif sys.argv[1]=='usno':
        for key,d,t,lon,n,m,u in usno():
            url=f'https://aa.usno.navy.mil/api/siderealtime?date={d}&time={t}&coords=0,{lon}&reps={n}&intv_mag={m}&intv_unit={u}'
            data=json.loads(fetch(key+'.json',url).read_bytes())
            assert len(data['properties']['data'])==n
