"""Run from repo root. Keep raw replies and exact URLs in scratch only."""
from pathlib import Path
import datetime as dt
import sys
import time
from urllib.parse import urlencode, quote
import requests

out = Path(sys.argv[1])
session = requests.Session()
im = 'https://opale.imcce.fr/api/v1/phenomena/moonphases'
na = 'https://eclipse.gsfc.nasa.gov/phase/'
ho = 'https://ssd.jpl.nasa.gov/api/horizons.api'


def fetch(key, url):
    f = out / (key + '.raw')
    meta = f.with_suffix('.url')
    if not f.exists():
        t = dt.datetime.now(dt.timezone.utc)
        r = session.get(url, timeout=180)
        f.write_bytes(r.content)
        meta.write_text(f'{url}\n{t.isoformat()}\n{r.status_code}\n')
        print(key, len(r.content), r.status_code, flush=True)
        r.raise_for_status()
    u, _, status = meta.read_text().splitlines()
    assert u == url and status == '200', key
    return f.read_text(errors='replace')


def horizons(key, body, site, q, step='3675 h', start='990545.75', stop='2816794.9'):
    p = dict(format="text", COMMAND=f"'{body}'", EPHEM_TYPE="OBSERVER",
             CENTER="'500@399'", TIME_TYPE="'TT'", REF_SYSTEM="ICRF",
             START_TIME=f"'JD{start}'", STOP_TIME=f"'JD{stop}'",
             STEP_SIZE=f"'{step}'", QUANTITIES=f"'{q}'", APPARENT="AIRLESS",
             CSV_FORMAT="YES", CAL_FORMAT="JD", ANG_FORMAT="DEG", EXTRA_PREC="YES")
    if site == 'moon':
        p.update(CENTER="'500@301'")
    elif site:
        p.update(CENTER="'coord@399'", COORD_TYPE="GEODETIC", SITE_COORD=f"'{site},0'")
    if not (out / (key+'.raw')).exists():
        time.sleep(1.3)
    s = fetch(key, ho+'?'+urlencode(p, quote_via=quote))
    if '$$EOE' not in s:
        sys.exit(s[-900:])


if sys.argv[2] == 'info':
    fetch('imcap', im+'/capability')
    fetch('im2000', im+'?year=2000&calendar=gregorian&timescale=UTC')
    fetch('index', na+'phasecat.html')
if sys.argv[2] == 'im':
    for k in range(4102):
        y = -2001 + (k*103 % 4102)
        cached = (out/f'im{y}.raw').exists()
        t = time.monotonic()
        fetch(f'im{y}', im+f'?year={y}&calendar=gregorian&timescale=UTC')
        if not cached:
            time.sleep(max(0, .24 - (time.monotonic()-t)))
if sys.argv[2] == 'na':
    for y in range(-1999,3000,100):
        s = ('-' if y<0 else '')+f'{abs(y):04d}'
        if not (out/('na'+s+'.raw')).exists():
            time.sleep(.5)
        fetch('na'+s, na+'phases'+s+'.html')
if sys.argv[2] == 'jpl':
    horizons('north301',301,'30,50','4,30,49')
    horizons('geo301',301,None,'2,10,13,23,31')
    horizons('geo10',10,None,'13,31')
    horizons('rev',399,'moon','10')
    for name, pos in [('north','30,50'),('south','151,-34'),('tropic','-78,-0.2')]:
        for b in (301,10):
            horizons(name+str(b),b,pos,'4,30,49')
if sys.argv[2] == 'belt':
    def belt(name, body, site, q):
        horizons('b'+name,body,site,q,'755 h','990546.125')
    belt('geo301',301,None,'2,10,13,23,31')
    belt('geo10',10,None,'13,31')
    belt('rev',399,'moon','10')
    for name,pos in [('cancer','76,20'),('capricorn','-48,-20')]:
        for b in (301,10):
            belt(name+str(b),b,pos,'4,30,49')
