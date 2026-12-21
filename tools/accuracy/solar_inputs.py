"""Verify the same USNO observations for the solar golden and the full sweep."""
import csv
import hashlib
import json
from pathlib import Path


def pins():
    entries = {}
    with Path(__file__).with_name("inputs").joinpath("solar.tsv").open() as source:
        for row in csv.DictReader(source, delimiter="\t"):
            name = Path(row["path"]).name
            if name in entries:
                raise ValueError(f"duplicate solar input: {name}")
            entries[name] = (int(row["bytes"]), row["sha256"])
    return entries


def verified(path, pin):
    raw = path.read_bytes()
    if (len(raw), hashlib.sha256(raw).hexdigest()) != pin:
        raise ValueError(f"{path}: size or SHA-256 differs from solar.tsv")
    return raw


def load(folder, entries):
    names = {name for name in entries if name.endswith(".json")}
    mismatch = names ^ {path.name for path in folder.glob("*.json")}
    if mismatch:
        raise ValueError(f"solar observations differ from solar.tsv: {', '.join(sorted(mismatch))}")
    data = {}
    for name in sorted(names):
        obj = json.loads(verified(folder / name, entries[name]))
        lon, lat = obj["geometry"]["coordinates"]
        height = int(obj["geometry"]["height"][:-1])
        # A local event may begin on the day before the global peak.
        key = (name.split("_")[0], lat, lon, height)
        if key in data:
            raise ValueError(f"{name}: duplicate solar observation for {key}")
        data[key] = obj["properties"]
    return data
