"""Run from repository root with the B scratch directory as argument."""
import datetime as dt
import http.client
import json
from pathlib import Path
import sys
import time

HOST = "aa.usno.navy.mil"
BASE = "https://" + HOST
CACHE = Path("tests/.usno_cache")
PLACES = {
    "Greenwich": (51.48, 0.0), "Minsk": (53.9006, 27.559),
    "Sydney": (-33.8688, 151.2093), "Quito": (-0.1807, -78.4678),
    "Tromso": (69.6496, 18.956), "60N": (60.0, 0.0), "65N": (65.0, 0.0),
}
# Adjacent days requested only to verify midnight date assignment, never scored.
CHECKS = [("Minsk", "1848-04-27"), ("Minsk", "1871-08-27")]


def dates():
    for i in range(40):
        for j in range(2):
            k = 2*i+j
            year = 1700 + 10*i + 5*j + ((i*3+j) % 5)
            yield dt.date(year, 1 + (5*k + i) % 12, 1 + (11*k+i) % 28)
    yield dt.date(2100, 12, 31)


def requests():
    for year in range(1700, 2101):
        yield f"phases_{year}.json", f"/api/moon/phases/year?year={year}"
    for year in range(1700, 2101):
        yield f"seasons_{year}.json", f"/api/seasons?year={year}"
    for date in dates():
        for name, (lat, lon) in PLACES.items():
            yield (f"{name.lower()}_{date}.json",
                   f"/api/rstt/oneday?date={date}&coords={lat},{lon}&tz=0")
    for name, date in CHECKS:
        lat, lon = PLACES[name]
        yield (f"{name.lower()}_{date}.json",
               f"/api/rstt/oneday?date={date}&coords={lat},{lon}&tz=0")


def cached(root, name):
    if (root / name).exists():
        return root / name
    if (CACHE / name).exists():
        return CACHE / name
    return root / name


def fetch(root, jobs):
    root.mkdir(exist_ok=True, parents=True)
    conn = http.client.HTTPSConnection(HOST, timeout=40)
    last = -float("inf")
    count = 0
    for name, path in jobs:
        if cached(root, name).exists():
            continue
        time.sleep(max(0, last + 1.06 - time.monotonic()))
        last = time.monotonic()
        count += 1
        assert count <= 3000
        print(dt.datetime.now(dt.timezone.utc).isoformat(), count, path, flush=True)
        conn.request("GET", path, headers={"Accept": "*/*", "User-Agent": "MDC-precision-study/1.0"})
        resp = conn.getresponse()
        data = resp.read()
        (root / name).write_bytes(data)
        if resp.status != 200:
            raise RuntimeError((name, resp.status, resp.reason))
        if name.endswith(".json"):
            d = json.loads(data)
            assert not d.get("error"), d
    conn.close()


if __name__ == "__main__":
    fetch(Path(sys.argv[1]), requests())
