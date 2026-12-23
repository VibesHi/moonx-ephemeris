# tools/planets — the planets module's data from JPL DE441 and Horizons

Nothing in this folder is compiled into the library. `gen_asteroids.py` builds the four
asteroid series. `gen_planets.py` builds the planet and Chiron tables. It uses `de441.py`
and `kepler.py` for the DE441 fit in `src/planets/planet_data.cpp`. The Chiron fit in
`src/planets/chiron_data.cpp` uses JPL Horizons vectors. The C++ tools generate test goldens
for stations, retrograde cycles and sign changes.
See the [sources](../../docs/references.md) and [measurements](../../docs/accuracy.md).

| file | does |
|---|---|
| `de441.py` | reads JPL's DE441 binary (whole 32-day records; a range download is fine); `check()` compares with JPL's `testpo.441` |
| `kepler.py` | Standish's Keplerian orbits (Table 2a), the same computation as `src/planets/ephemeris.cpp`'s `KeplerIcrf` |
| `gen_planets.py` | `study` (segment length and degree per body), `emit` (the data file), `golden` (`tests/goldens/de441_planets.h`); `chiron-study`, `chiron` (Chiron's data file) |
| `ephemeris_raw.cpp` | reads raw DE441 records for both event generators built with `-DRAW_BACKEND` |
| `gen_stations.cpp` | finds stations and retrograde cycles with the module's solvers |
| `gen_ingresses.cpp` | finds sign changes in the requested windows |

Both event generators can use the packed data or raw DE441. With `--header SOURCE_NOTE`,
each prints a C++ header to standard output. The shell redirects it to a file with `>`.

## Four asteroids

The [download](fetch_asteroids.py) needs Python 3 and curl. Give it a new directory
to fetch fresh tables. Existing files in the cache are reused. The [generator](gen_asteroids.py)
uses NumPy and the packing routines of `gen_planets.py`.

```bash
python3 -I -B tools/planets/fetch_asteroids.py build/accuracy/data/asteroids
python3 -I -B tools/planets/gen_asteroids.py build/accuracy/data/asteroids
```

The five vector chunks per body supply daily barycentric ICRF positions from
1600-01-01 to 2500-01-01 TDB. The fit requires one solution per body, one daily
sequence and a maximum Euclidean error after rounding of 0.05″ at 0.95 au.
The [packed data](../../src/planets/asteroid_data.cpp) list each response digest,
degree, interval, size and worst error. The same run derives the [observer checks](../../tests/goldens/horizons_asteroids.h)
and the [accuracy input list](../accuracy/inputs/asteroids.tsv) from separate
geocentric tables. Review any change in orbit solution before accepting new data.

## Regenerate

[The script](gen_tables.sh) rebuilds the packed planet data and its three goldens in a temporary
folder, compares each with the checkout byte for byte and, when all four match, records their sources
in [tests/fingerprints.tsv](../../tests/fingerprints.py). It overwrites nothing: where a file
differs, it prints the command that copies the new one in. Review the change, copy it and run the
script again.

```bash
tools/planets/gen_tables.sh                                                    # downloads 470 MB from JPL
tools/planets/gen_tables.sh build/accuracy/data/de441_rec125225_182977.bin     # or uses a copy you have
```

You need `curl`, `shasum`, a little-endian host, `clang++` with C++17 support and Python 3 with NumPy
available in isolated mode (`python3 -I -c 'import numpy'`). The copy is the DE441 file that
[the accuracy sweeps](../accuracy/README.md#inputs) download, checked against the same SHA-256.

### Optional DE441 reader check

Compare the reader with JPL's `testpo.441`. The result gives the number of
components checked and the largest absolute difference across positions (au) and velocities
(au/day). This checks the raw reader only. On the records above it prints `(52135, w)` with
`w` near 3e-14.

```bash
DATA=build/accuracy/data
curl --fail -o "$DATA/testpo.441" https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/testpo.441
python3 -I -B - "$DATA/de441_rec125225_182977.bin" "$DATA/testpo.441" <<'PY'
import sys
sys.path.insert(0, 'tools/planets')
import de441
print(de441.check(de441.De441(sys.argv[1]), sys.argv[2]))
PY
```

## Chiron

The fetch script downloads daily barycentric ICRF vectors for 2060 Chiron (1600–2500 TDB)
and the observer tables for the golden. Horizons writes the request time into each file's
header, so a fresh download never matches the digests below. The numbers can change as well:
Horizons re-integrates when JPL updates the orbit solution, and even for the same solution,
JPL#171, the 2026-12-18 download differs from the vectors behind `src/planets/chiron_data.cpp`
by up to 1.27 km before 2100 and not at all after 2200 (on the golden's 400 sampled days).
`src/planets/chiron_data.cpp` records the solution and its five vector digests.
`tests/goldens/horizons_chiron.h` comes from the later download and records its own ten.

After a fresh download, compare the output without its digest lines. A difference means that
Horizons has moved. Refitting the 2026-12-18 download changes some packed coefficients but not
the fit's worst error (8.258e-08 au).

```bash
set -e
CHIRON_DIR=$(mktemp -d "${TMPDIR:-/tmp}/chiron.XXXXXX") || exit 1
bash tools/planets/fetch_horizons_chiron.sh "$CHIRON_DIR"
python3 -I -B tools/planets/gen_planets.py chiron "$CHIRON_DIR" "$CHIRON_DIR/chiron_data.cpp"
set +e
grep -v '^//   vec_' "$CHIRON_DIR/chiron_data.cpp" > "$CHIRON_DIR/new.txt"
grep -v '^//   vec_' src/planets/chiron_data.cpp > "$CHIRON_DIR/checkout.txt"
cmp "$CHIRON_DIR/new.txt" "$CHIRON_DIR/checkout.txt"
```

To reproduce the checkout byte for byte, set `CHIRON_DIR` to saved copies of the five vector
files behind it (they are not distributed) instead of fetching, and check them first:

```bash
set -e
(
  cd "$CHIRON_DIR" || exit 1
  shasum -a 256 -c - <<'SHA256'
025f86f2eac7e22522df747096bf04492f3b9dafa5a6165dccee9a4eb0255810  vec_1.txt
896537fe8ae8ff05ec297555dee4659a5f592a9964ff1ee84d131d4dfd6828d0  vec_2.txt
e1450b57975f04867b61993b7d232a7c3ca547ded7defb82d3b9e95334402991  vec_3.txt
32b9a15ca326c5cc49dd1201b24da8c7392e317137f5506dda4c3bbeeb8fa876  vec_4.txt
1344be5c0ccb0c2eeef5bb0be960f69a246250a700acc8de6f776bec079814dd  vec_5.txt
SHA256
) || exit 1
python3 -I -B tools/planets/gen_planets.py chiron "$CHIRON_DIR" "$CHIRON_DIR/chiron_data.cpp"
set +e
cmp "$CHIRON_DIR/chiron_data.cpp" src/planets/chiron_data.cpp
python3 -I tests/fingerprints.py record chiron_data --same "$CHIRON_DIR/chiron_data.cpp" src/planets/chiron_data.cpp
```

`tests/fingerprints.py` fails the test run when `gen_planets.py`, or a module it imports, changes
after `chiron_data.cpp` was recorded. Without the saved vectors, the only way to clear it is to
accept a refit of a fresh download: copy it to `src/planets/chiron_data.cpp`, review the change
in the Chiron tests and the snapshot, and record it with the same command.

See the [test guide](../../tests/README.md#planet-and-chiron-tables-from-horizons) for the
observer inputs and the Horizons goldens for planet positions, stations, Chiron and sign
changes. To rebuild `horizons_chiron.h` from a download, follow the test guide; check the
inputs against the digests in its header.

## Review and test

If `cmp` reports a difference, run `diff -u` on the same pair of files. Copy only intended
changes into `src/planets/` or `tests/goldens/`. The Horizons golden generators write directly
to the checkout. Review `git diff -- src/planets tests/goldens` and run the module tests
before accepting any changes.

```bash
tests/run_tests.sh "[planets]"
```
