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

From the repository root, start `bash` and paste the blocks into it. The blocks use `set -e`
and `exit`, so a failure ends that `bash` and returns to your shell. You need `mktemp`, `curl`,
`grep`, `shasum`, `cmp`, `diff` and Git. The raw event generators need a little-endian host
and `clang++` with C++17 support. The [tests](../../tests/README.md) also need `clang` for C99.

Use Python 3 with NumPy available in isolated mode. Check that
`python3 -I -c 'from numpy.random import default_rng'` succeeds before downloading the data.
Downloads need HTTPS access to `ssd.jpl.nasa.gov` for the DE441 files and the Horizons API.

The recipes stop on errors during generation and write to temporary directories. Each `cmp`
checks the new file against the checkout and is silent on a byte-for-byte match.

```bash
set -e
# 1. DE441, data records 125225..182977 of JPL's file (JD 979984.5 .. 2828080.5): 470 340 432 bytes.
#    A file record is 8144 bytes and the file starts with two header records.
d=$(mktemp -d "${TMPDIR:-/tmp}/de441.XXXXXX") || exit 1
base=https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441
bin="$d/de441_rec125225_182977.bin"
sha=e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b
curl --fail -r 1019848688-1490189119 -o "$bin" "$base/linux_m13000p17000.441"
printf '%s  %s\n' "$sha" "$bin" | shasum -a 256 -c - || exit 1
source_note="Source: ${bin##*/} (SHA-256 $sha)."

# 2. The data (coverage = the domain +- 2000 days) and the raw-position golden.
python3 -I -B tools/planets/gen_planets.py emit "$bin" "$d/planet_data.cpp" 988545.5 2818795.5
python3 -I -B tools/planets/gen_planets.py golden "$bin" "$d/de441_planets.h" 990545.5 2816795.0

. tests/sources.sh
read -r -a core <<< "$MDC_CORE_SRCS"
for tool in gen_stations gen_ingresses; do
  clang++ -std=c++17 -O2 -DRAW_BACKEND -I. "${core[@]}" src/planets/apparent.cpp \
    src/planets/stations.cpp tools/planets/ephemeris_raw.cpp "tools/planets/$tool.cpp" \
    -o "$d/${tool}_raw"
done

# 3. The station golden: exact DE441 through the module's solvers, eleven windows (TT JD).
W=(990910.25 994562.75 1173170.00 1176822.50 1355795.00 1359447.50 1538420.00 1542072.50 1721045.00 1724697.50
   1903670.00 1907322.50 2086295.00 2089947.50 2268920.00 2272572.50 2451545.00 2458850.00 2634170.00 2637822.50
   2812777.25 2816429.75)
"$d/gen_stations_raw" "$bin" "${W[@]}" --header "$source_note
// Windows (TT): 10 years from -1999, -1500, -1000, -500, 0, 500, 1000, 1500, 2500 and 2989, 20 from 2000." \
  > "$d/de441_stations.h"

# 4. The sign-change golden: the same windows plus 80 days around each of two near-boundary stations.
"$d/gen_ingresses_raw" "$bin" "${W[@]}" 2387204.5 2387284.5 2782208.5 2782288.5 \
  --header "$source_note Windows: the eleven of de441_stations.h and 80 days around each of two \
near-boundary stations (Pluto 1823-12-15, 0.85 arcsec and Saturn 2905-06-09, 0.27 arcsec)." \
  > "$d/de441_ingress.h"

set +e  # Report all differences.
cmp "$d/planet_data.cpp" src/planets/planet_data.cpp
for f in de441_planets.h de441_stations.h de441_ingress.h; do
  cmp "$d/$f" "tests/goldens/$f"
done

# 5. Record the sources behind the four files (tests/fingerprints.py). Each record is refused
#    until its files match the checkout, so copy reviewed changes in first and run it again.
python3 -I tests/fingerprints.py record planets_data --same "$d/planet_data.cpp" src/planets/planet_data.cpp \
  --same "$d/de441_planets.h" tests/goldens/de441_planets.h
python3 -I tests/fingerprints.py record planets_events --same "$d/de441_stations.h" tests/goldens/de441_stations.h \
  --same "$d/de441_ingress.h" tests/goldens/de441_ingress.h
```

### Optional DE441 reader check

In the same shell, compare the reader with JPL's `testpo.441`. The result gives the number of
components checked and the largest absolute difference across positions (au) and velocities
(au/day). This checks the raw reader only. On the records above it prints `(52135, w)` with
`w` near 3e-14.

```bash
curl --fail -o "$d/testpo.441" "$base/testpo.441" || exit 1
python3 -I -B - "$bin" "$d/testpo.441" <<'PY'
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
