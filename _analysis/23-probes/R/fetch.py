"""Run once, from the repository root. Store each Horizons response verbatim."""
from datetime import datetime, timezone
from hashlib import sha256
from pathlib import Path
import subprocess
import sys
import time
from urllib.parse import urlencode, quote

out = Path(sys.argv[1])
api = 'https://ssd.jpl.nasa.gov/api/horizons.api'


def fetch(label, body, start, stop, step):
    params = dict(format="text", COMMAND=f"'{body}'", EPHEM_TYPE="OBSERVER",
                  CENTER="'500@399'", TIME_TYPE="'TT'", REF_SYSTEM="ICRF",
                  START_TIME=f"'JD{start}'", STOP_TIME=f"'JD{stop}'",
                  STEP_SIZE=f"'{step} d'", QUANTITIES="'1,20,45'",
                  CSV_FORMAT="YES", CAL_FORMAT="JD", ANG_FORMAT="DEG", EXTRA_PREC="YES")
    url = api + '?' + urlencode(params, quote_via=quote)
    file = out / (label + '.txt')
    meta = file.with_suffix('.url')
    if not file.exists():
        time.sleep(1.2)
        print(label, flush=True)
        status = subprocess.run(['curl', '-sS', '--max-time', '180', '--fail-with-body',
                                 '-o', str(file), url])
        if file.exists():
            meta.write_text(url + '\n' + datetime.now(timezone.utc).isoformat() + '\n')
        status.check_returncode()
    assert meta.read_text().splitlines()[0] == url
    data = file.read_bytes()
    print(label, len(data), sha256(data).hexdigest(), flush=True)
    if b'$$EOE' not in data:
        raise SystemExit(data[-900:])


for body in (301, 10, 4, 5, 1, 2, 6, 7, 8, 9):
    fetch(f'modern{body}', body, 2415020.5, 2488434.5, 10)
    fetch(f'wide{body}', body, 979985.5, 2828079.5, 157)
fetch('chiron', '2060;', 2305448.5, 2634166.5, 5)
# Two short windows to include the first and last civil days. Light time
# requires the emission instant to fall within the integration as well.
fetch('first', '2060;', 2305447.75, 2305448.0, 1)
fetch('last', '2060;', 2634164.5, 2634166.5, 1)
