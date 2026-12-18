"""Run from repo root. A single serial client. Cache metadata even on HTTP errors."""
import datetime, hashlib, json, os, time, re
from pathlib import Path
import requests

W = Path(os.environ['TMPDIR']) / 'p23' / 'W3'
W.mkdir(parents=True, exist_ok=True)
db = 'https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsedb_en.cgi'
gsfc = 'https://eclipse.gsfc.nasa.gov/'
session = requests.Session()


def get(name, url):
    body, meta = W / name, W / (name + '.json')
    stamp = W / 'last-request'
    if not meta.exists():
        assert not body.exists()
        assert all(json.loads(p.read_text())['url'] != url for p in W.glob('*.json'))
        if stamp.exists():
            time.sleep(max(0, stamp.stat().st_mtime + 1.15 - time.time()))
        stamp.touch()
        # NAOJ closes long-lived keep-alive connections. No response was
        # returned for the first attempt at list-1900_26.
        r = session.get(url, timeout=100, allow_redirects=False, headers={'Connection':'close'})
        stamp.touch()
        body.write_bytes(r.content)
        meta.write_text(json.dumps(dict(url=url, status=r.status_code,
            date=datetime.datetime.now(datetime.timezone.utc).isoformat(),
            size=len(r.content), location=r.headers.get('Location'),
            sha256=hashlib.sha256(r.content).hexdigest())) + '\n')
        print(name, r.status_code, len(r.content), flush=True)
    spec = json.loads(meta.read_text())
    assert spec['url'] == url and spec['sha256'] == hashlib.sha256(body.read_bytes()).hexdigest()
    assert spec['status'] == 200, spec
    return body


def pages():
    for start, end in [(-2000,-1901), (-1900,2999), (-2001,-2001)]:
        page = 0
        url = db + f'?year0={start}&year1={end}&lst=0&phenom=0&phenom=10&vis=0&ctime=2'
        while True:
            name = 'first' if (start, page) == (-2000,0) else f'list{start}_{page}'
            path = get(name+'.html', url + (f'&page={page-1}&next=%3E' if page else ''))
            content = path.read_text('latin1')
            m=re.search(r'(\d+) results. \((\d+)-(\d+)\)',content)
            if not m and start==-2001:
                assert 2<=content.count('<tr><td')<=8
                yield path
                break
            n, lo, hi = map(int,m.groups())
            if not page:
                total = n
            assert n == total and lo == 1+page*100 and hi == min(n,lo+99)
            assert 'value="0" selected="selected">+00h.' in content or 'selected="selected" value="0">+00h.' in content
            yield path
            if hi == n:
                break
            page += 1


if __name__ == '__main__':
    get('form.html', db)
    for key in ['solar','lunar']:
        get(key+'.html', 'https://eco.mtk.nao.ac.jp/koyomi/faq/'+key+'_eclipse.html.en')
    for key in ['5MCSE','5MKLE']:
        get(key+'.html',gsfc+'SEpubs/'+key+'.html')
    for key,path in [('5MCSEcatalog.txt','5MCSE/'),('5MKLEcatalog.txt','5MCLE/'),('eclipse_besselian_from_mysqldump2.csv','')]:
        get(key,gsfc+path+key)
    for key,num in [('l','-20001'),('s','20241')]:
        get(key+num+'.html',db.replace('eclipsedb', 'eclipsey_'+key)+'?eclid='+num)
    list(pages())
