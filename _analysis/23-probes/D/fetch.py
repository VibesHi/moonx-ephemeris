"""One serial NAOJ client. Run from the repository root. Cache even error responses."""
from datetime import datetime, timezone
from hashlib import sha256
from pathlib import Path
import json
import os
import time
import requests

D = Path(os.environ['TMPDIR']) / 'p23' / 'D'
HOST = 'https://eco.mtk.nao.ac.jp'
CGI = HOST + '/cgi-bin/koyomi/cande/phenomena_'
YEARS = sorted(set(range(1900, 2101)) | set(range(-2000, 2951, 50)))
PLUTO_YEARS = range(2009, 2028)
session = requests.Session()


def table_url(year, mode):
    phenomena = ''.join(f'&phenom={k}' for k in [0, 1, 2, 3, 4, 5, 6, 10, 11, 12, 13])
    settings = {'tt': '99&dt=0', 'ut': '0'}[mode]
    return CGI + f'fy_en.cgi?year={year}&lst=0&coord=1&dtm=' + settings + phenomena


def fetch(key, url):
    body = D / (key + '.html')
    meta = body.with_suffix('.json')
    if not meta.exists():
        assert not body.exists()
        assert all(json.loads(p.read_text())['url'] != url for p in D.glob('*.json'))
        stamp = D / 'last-request'
        if stamp.exists():
            time.sleep(max(0, stamp.stat().st_mtime + 1.05 - time.time()))
        stamp.touch()
        r = session.get(url, timeout=60, allow_redirects=False)
        body.write_bytes(r.content)
        meta.write_text(json.dumps(dict(url=url, status=r.status_code,
            date=datetime.now(timezone.utc).isoformat(), size=len(r.content),
            sha256=sha256(r.content).hexdigest())) + '\n')
        print(key, r.status_code, len(r.content), flush=True)
    spec = json.loads(meta.read_text())
    assert spec['url'] == url and spec['sha256'] == sha256(body.read_bytes()).hexdigest()
    assert spec['status'] == 200, spec
    return body


if __name__ == '__main__':
    D.mkdir(parents=True, exist_ok=True)
    fetch('glossary', HOST + '/koyomi/faq/phenomena.html.en')
    fetch('fy2026', CGI + 'fy_en.cgi?year=2026')
    fetch('py2026', CGI + 'py_en.cgi?year=2026')
    fetch('moon', HOST + '/koyomi/faq/moon.html.en')
    for mode in ('tt', 'ut'):
        for year in YEARS:
            page = fetch(f'{mode}{year}', table_url(year, mode)).read_bytes()
            assert page.count(b'<tr') > 60 and b'Stationary' in page, year
    fetch('time', HOST + '/koyomi/faq/time.html.en')
    fetch('phenomena-ja', HOST + '/koyomi/faq/phenomena.html')
    fetch('standard', CGI + 'f_en.cgi?year=2026')
    for year in PLUTO_YEARS:
        page = fetch(f'pluto{year}', CGI + f'f_en.cgi?year={year}&lst=0&coord=1&body=15&phenom=0&phenom=2')
        assert b'Pluto' in page.read_bytes() and page.read_bytes().count(b'<tr') >= 2
