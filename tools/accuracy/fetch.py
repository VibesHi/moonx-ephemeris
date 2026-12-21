#!/usr/bin/env python3
"""Download and verify the inputs of the accuracy sweeps.

Every input is pinned by SHA-256. A file already present is verified and never fetched again.
JPL Horizons prints the time of the request in its header, so a Horizons file is pinned by the
digest of its data rows: the lines between $$SOE and $$EOE, each ending in a newline.

Usage:
  fetch.py DATA GROUP            download what GROUP needs into DATA, then verify it
  fetch.py --verify DATA GROUP   verify only; fail if anything is missing or differs
GROUP is reference, houses, eclipses, almanacs or tests.
"""
import argparse
import hashlib
from pathlib import Path
import sys
import time
import urllib.request

HORIZONS = "https://ssd.jpl.nasa.gov/api/horizons.api?format=text&"
AGENT = "MoonDataCalculator accuracy sweeps"


def horizons(center, command, start, step, quantities, site=None):
    query = (f"COMMAND=%27{command}%27&EPHEM_TYPE=OBSERVER&CENTER=%27{center}%27&TIME_TYPE=%27TT%27"
             f"&REF_SYSTEM=ICRF&START_TIME=%27JD{start}%27&STOP_TIME=%27JD2816794.9%27"
             f"&STEP_SIZE=%27{step}%20h%27&QUANTITIES=%27{quantities}%27&APPARENT=AIRLESS"
             "&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES")
    if site:
        query += f"&COORD_TYPE=GEODETIC&SITE_COORD=%27{site}%27"
    return HORIZONS + query


# Airless apparent places at five sea-level sites (geodetic longitude, latitude) and at the
# geocentre, on two grids that span the supported interval: every 3675 h and every 755 h.
SITES = {"north": "30%2C50%2C0", "south": "151%2C-34%2C0", "tropic": "-78%2C-0.2%2C0",
         "cancer": "76%2C20%2C0", "capricorn": "-48%2C-20%2C0"}
SKY = {
    # name: (center, command, start JD, step in hours, quantities, site), data-row SHA-256
    "geo301": (("500%40399", "301", "990545.75", 3675, "2%2C10%2C13%2C23%2C31", None),
               "abc1fe145b5504ea49304b95f60850a489d3a29a183cbdcd457a91e375d60d89"),
    "geo10": (("500%40399", "10", "990545.75", 3675, "13%2C31", None),
              "68b4b0c7bd3206d323ebb642f36846856a9da4f4d3c9cbd822d2d2de4ce5d08e"),
    "rev": (("500%40301", "399", "990545.75", 3675, "10", None),
            "457192b09f469badcef4a3d56628e0652cfcc95971966b3c9b67c7bc78aded62"),
    "north301": (("coord%40399", "301", "990545.75", 3675, "4%2C30%2C49", SITES["north"]),
                 "35f1525c1759ed1cb0ebc7cad0687dfd15c3d969c58e2a1badfbb0e40deda9e9"),
    "north10": (("coord%40399", "10", "990545.75", 3675, "4%2C30%2C49", SITES["north"]),
                "ebaa86268daf885b103a9744f58f10d8170cb7ae77102fe281f4de1b87ba32dc"),
    "south301": (("coord%40399", "301", "990545.75", 3675, "4%2C30%2C49", SITES["south"]),
                 "3caa735b3113a6ef692f9a9df89cdc0600d74f386c71ae29301fafd42414c06a"),
    "south10": (("coord%40399", "10", "990545.75", 3675, "4%2C30%2C49", SITES["south"]),
                "2755e38121603d64e63ea64e2583056b42f26e0d8b30e16b4b2794d17b02beed"),
    "tropic301": (("coord%40399", "301", "990545.75", 3675, "4%2C30%2C49", SITES["tropic"]),
                  "5a1bd95738b2dfe1523a9f7cda126056bed45aac691bc6e597311e2e3f9141b4"),
    "tropic10": (("coord%40399", "10", "990545.75", 3675, "4%2C30%2C49", SITES["tropic"]),
                 "811cc9342ee63af692222d946cc4f5a7c3ad1454aa3d43ddc9601521f452c7b0"),
    "bgeo301": (("500%40399", "301", "990546.125", 755, "2%2C10%2C13%2C23%2C31", None),
                "0292a755fa37658d6b66ae48404e345d41d1943b977be3af01c61162c1433659"),
    "bgeo10": (("500%40399", "10", "990546.125", 755, "13%2C31", None),
               "22e9b1ac384013ebf5f689731dddf1027a81245c29d67adcbf7707a838db6d82"),
    "brev": (("500%40301", "399", "990546.125", 755, "10", None),
             "d82938820de9623089069e5e18814d7e94bce7e7f8a7cb08bb0217d5af0f0875"),
    "bcancer301": (("coord%40399", "301", "990546.125", 755, "4%2C30%2C49", SITES["cancer"]),
                   "86d2e11a593cd14e3a959b91d4925f3d60e4e74fb77e0c2c40e224432d8cf714"),
    "bcancer10": (("coord%40399", "10", "990546.125", 755, "4%2C30%2C49", SITES["cancer"]),
                  "0b219885be6802de1917d6f6d058f53f78aa9ccbd11e6eed56e5081ff2e414de"),
    "bcapricorn301": (("coord%40399", "301", "990546.125", 755, "4%2C30%2C49", SITES["capricorn"]),
                      "b2d7adb0c84e9450a0b41894feeeb4c9a2784c793788da8e05523fbc5949d521"),
    "bcapricorn10": (("coord%40399", "10", "990546.125", 755, "4%2C30%2C49", SITES["capricorn"]),
                     "f4fbd3aed6e9f31d048dc172bd6229c6dc60e029a13aca08c4e2ff67ffa24d73"),
}

# path in DATA: (URL, SHA-256, bytes or None, kind). kind "file" pins the whole file,
# "horizons" the data rows.
REFERENCE = {
    "de441_rec125225_182977.bin": (
        "https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441",
        "e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b", 470340432, "file"),
    "sofa_c-20231011.zip": (
        "https://www.iausofa.org/s/sofa_c-20231011.zip",
        "375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538", 3686708, "file"),
    "cds/data.dat": (
        "https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/data.dat",
        "daf9e2b39ec57446d862a445276ae2ea50490ee455540972906098f5f9187957", 10710, "file"),
    "cds/bound_18.dat": (
        "https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_18.dat",
        "3f563d0e3002a410afbc551791db6297cbfc3d291a20deb18f1fd7b4df60d7b8", 40690, "file"),
    "cds/bound_20.dat.gz": (
        "https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_20.dat.gz",
        "879cd6e7a1c908f1e19a5f5fe8cc75fb1d1077564e3890f9152a3680affe9aac", 121254, "file"),
    # Chiron (JPL solution of 2026-06-05) every 5 days within its integration span: astrometric
    # ICRF direction, range and light time, quantities 1, 20 and 45.
    "horizons/chiron.txt": (
        HORIZONS + "COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27"
        "&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2305448.5%27&STOP_TIME=%27JD2634166.5%27"
        "&STEP_SIZE=%275%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD"
        "&ANG_FORMAT=DEG&EXTRA_PREC=YES",
        "9a39cb83201432b3d43ab9cb6e89cb5967ac82c67cf64795ee76ba87268ca8f8", None, "horizons"),
}
for _name, (_args, _digest) in SKY.items():
    REFERENCE[f"horizons/sky/{_name}.txt"] = (horizons(*_args), _digest, None, "horizons")

# The DE441 slice is records 125225 through 182977 of the full file (two header records first,
# 8144 bytes per record): bytes 1019848688-1490189119 inclusive.
RANGES = {"de441_rec125225_182977.bin": (1019848688, 1490189119)}
# At most one request per second to these services.
POLITE = ("ssd.jpl.nasa.gov/api", "eco.mtk.nao.ac.jp", "aa.usno.navy.mil", "opale.imcce.fr")


def manifest(name):
    """Inputs listed in inputs/<name>.tsv: path, bytes, SHA-256 and URL of each file."""
    entries = {}
    lines = (Path(__file__).parent / "inputs" / f"{name}.tsv").read_text().splitlines()
    for line in lines[1:]:
        path, size, sha, url = line.split("\t")
        entries[path] = (url, sha, int(size), "file")
    return entries


for line in (Path(__file__).parent / "inputs/observer.tsv").read_text().splitlines()[1:]:
    path, sha, url = line.split("\t")
    REFERENCE[path] = (url, sha, None, "horizons")

for line in (Path(__file__).parent / "inputs/asteroids.tsv").read_text().splitlines()[1:]:
    path, sha, url = line.split("\t")
    REFERENCE[path] = (url, sha, None, "horizons")

DE441 = {"de441_rec125225_182977.bin": REFERENCE["de441_rec125225_182977.bin"]}
GROUPS = {"reference": REFERENCE, "houses": {},
          "eclipses": {**DE441, **manifest("eclipses"), **manifest("solar")},
          "almanacs": {**DE441, **manifest("almanacs")}}
GROUPS["tests"] = {**GROUPS["eclipses"], "cds/bound_20.dat.gz": REFERENCE["cds/bound_20.dat.gz"]}


def rows(data):
    """The Horizons data rows between $$SOE and $$EOE, each ending in a newline."""
    lines = data.decode("utf-8").splitlines()
    try:
        first, last = lines.index("$$SOE"), lines.index("$$EOE")
    except ValueError:
        raise SystemExit("Horizons response without $$SOE/$$EOE")
    return "".join(line + "\n" for line in lines[first + 1:last]).encode()


def digest(path, kind):
    data = path.read_bytes()
    return hashlib.sha256(rows(data) if kind == "horizons" else data).hexdigest()


_last = 0.0


def download(url, span=None):
    global _last
    if any(host in url for host in POLITE):
        time.sleep(max(0.0, _last + 1.0 - time.monotonic()))
    request = urllib.request.Request(url, headers={"User-Agent": AGENT})
    if span:
        request.add_header("Range", f"bytes={span[0]}-{span[1]}")
    with urllib.request.urlopen(request, timeout=600) as response:
        data = response.read()
    _last = time.monotonic()
    return data


def fetch(data_dir, name, entry):
    url, expected, size, kind = entry
    path = data_dir / name
    if path.exists():
        return
    print(f"fetch {name}", flush=True)
    data = download(url, RANGES.get(name))
    check = hashlib.sha256(rows(data) if kind == "horizons" else data).hexdigest()
    if check != expected or (size is not None and len(data) != size):
        raise SystemExit(f"{name}: download has SHA-256 {check}, {len(data)} bytes; expected {expected}")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.with_suffix(path.suffix + ".part").write_bytes(data)
    path.with_suffix(path.suffix + ".part").rename(path)


def verify(data_dir, name, entry):
    url, expected, size, kind = entry
    path = data_dir / name
    if not path.exists():
        return f"{name}: missing (run fetch.py without --verify)"
    actual = digest(path, kind)
    if actual != expected:
        return f"{name}: SHA-256 {actual}, expected {expected}"
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--verify", action="store_true", help="check only, never download")
    parser.add_argument("data", type=Path)
    parser.add_argument("group", choices=sorted(GROUPS))
    args = parser.parse_args()
    entries = GROUPS[args.group]
    if not args.verify:
        for name, entry in entries.items():
            fetch(args.data, name, entry)
    problems = [p for p in (verify(args.data, n, e) for n, e in entries.items()) if p]
    if not problems and args.group in ("eclipses", "tests"):
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        import solar_inputs
        try:
            solar_inputs.load(args.data / "eclipses/local", solar_inputs.pins())
        except ValueError as exc:
            problems.append(str(exc))
    for problem in problems:
        print(problem, file=sys.stderr)
    if problems:
        sys.exit(1)
    print(f"fetch.py: {len(entries)} {args.group} inputs verified in {args.data}")


if __name__ == "__main__":
    main()
