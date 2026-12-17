"""Cached, serial observer queries. Run from the repository root, passing W1 scratch."""
from datetime import datetime, timezone
from pathlib import Path
from urllib.parse import urlencode, quote
from hashlib import sha256
import subprocess
import sys
import time

root = Path(sys.argv[1])
api = 'https://ssd.jpl.nasa.gov/api/horizons.api'


def fetch(body, lat, start, days):
    params = dict(format="text", COMMAND=f"'{body}'", EPHEM_TYPE="OBSERVER",
                  CENTER="'coord@399'", COORD_TYPE="GEODETIC", SITE_COORD=f"'0,{lat},0'",
                  TIME_TYPE="'TT'", START_TIME=f"'JD{start}'", STOP_TIME=f"'JD{start+days}'",
                  STEP_SIZE="'1 m GEO'", R_T_S_ONLY="YES", QUANTITIES="'4,13,30,49'",
                  APPARENT="AIRLESS", CSV_FORMAT="YES", CAL_FORMAT="JD", EXTRA_PREC="YES")
    url = api + '?' + urlencode(params, quote_via=quote)
    name = root / f'h_{body}_{lat}_{start}_{days}.txt'
    meta = name.with_suffix('.url')
    if not name.exists():
        time.sleep(1.15)
        print(name.name, flush=True)
        status = subprocess.run(['curl', '-sS', '--max-time', '180', '--fail-with-body',
                                 '-o', str(name), url])
        if name.exists():
            meta.write_text(url + '\n' + datetime.now(timezone.utc).isoformat() + '\n')
        status.check_returncode()
    assert meta.read_text().splitlines()[0] == url
    data = name.read_bytes()
    print(name.name, len(data), sha256(data).hexdigest(), flush=True)
    if b'$$EOE' not in data:
        raise SystemExit(data[-900:])


starts = [2460674.5, 990607.5, 2816726.5, 1355876.5, 1721668.5, 2086636.5]
lats = [68, -68, 0] + [s*a for a in (35, 55, 60, 64, 66, 70, 78) for s in (1, -1)]
if __name__ == '__main__':
    for lat in lats:
        for start in starts:
            for body in (301, 10):
                fetch(body, lat, start, 40)
