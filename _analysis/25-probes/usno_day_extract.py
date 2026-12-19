#!/usr/bin/env python3
"""Flatten the cached USNO one-day answers (tests/.usno_cache/<site>_<date>.json, written by
tests/gen_usno_goldens.py, times in UTC: tz 0) into one line per event for usno_day_events.cpp:

    site lat lon YYYY-MM-DD body phen HH:MM

body is sun or moon; phen has its spaces replaced by underscores. A site/date with no event of a kind
still gets a line `... none` per body so the probe can count presence.

Run from the repo root:  python3 -I _analysis/25-probes/usno_day_extract.py > $TMPDIR/usno_day.txt
"""
import json
import pathlib
import sys

cache = pathlib.Path("tests/.usno_cache")
for path in sorted(cache.glob("*_20??-??-??.json")):
    site, date = path.stem.rsplit("_", 1)
    if site in ("phases", "seasons"):
        continue
    doc = json.loads(path.read_text())
    lon, lat = doc["geometry"]["coordinates"]
    data = doc["properties"]["data"]
    if data.get("tz", 0.0) != 0.0:
        sys.exit(f"{path}: expected UTC (tz 0)")
    for body in ("sun", "moon"):
        events = data.get(f"{body}data", [])
        if not events:
            print(site, lat, lon, date, body, "none", "-")
        for ev in events:
            print(site, lat, lon, date, body, ev["phen"].replace(" ", "_"), ev["time"])
