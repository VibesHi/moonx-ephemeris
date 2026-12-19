#!/usr/bin/env python3
"""Download JPL Horizons geometric vectors and independent observer tables for asteroids 1-4."""
from pathlib import Path
import subprocess
import sys
import time
from urllib.parse import urlencode


def query(number, start, stop, step, vectors):
    params = dict(format="text", COMMAND=f"'{number};'", CSV_FORMAT="YES", CAL_FORMAT="JD",
                  START_TIME=f"'JD {start}'", STOP_TIME=f"'JD {stop}'", STEP_SIZE=f"'{step}'")
    if vectors:
        params.update(EPHEM_TYPE="VECTORS", CENTER="'500@0'", REF_PLANE="FRAME", REF_SYSTEM="ICRF",
                      OUT_UNITS="AU-D", VEC_TABLE="1", VEC_CORR="NONE", TIME_TYPE="TDB")
    else:
        params.update(EPHEM_TYPE="OBSERVER", CENTER="'500@399'", TIME_TYPE="TT",
                      QUANTITIES="'31,20'", ANG_FORMAT="DEG", EXTRA_PREC="YES")
    return "https://ssd.jpl.nasa.gov/api/horizons.api?" + urlencode(params)


def fetch(path, url):
    if path.exists():
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    time.sleep(1)
    print(path, flush=True)
    data = subprocess.check_output(["curl", "-fsS", "--max-time", "300", url])
    if b"$$EOE" not in data:
        raise ValueError(data[:1200])
    path.write_bytes(data)


def observers(number):
    # Six-hour spacing, repeating the boundary row between adjacent tables.
    for i in range(20):
        a = 2305448.5 + 16436*i
        yield f"obs_{i+1}.txt", query(number, a, min(2634165.5, a+16436), "6 h", False)


def main(root):
    for number in range(1, 5):
        for i in range(5):
            a = 2305447.5 + 65744*i
            fetch(root/str(number)/f"vec_{i+1}.txt", query(number, a, min(2634166.5, a+65744), "1 d", True))
        for name, url in observers(number):
            fetch(root/str(number)/name, url)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
