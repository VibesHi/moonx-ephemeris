# tools/planets — the planets module's data from JPL DE441 and Horizons

Nothing in this folder is compiled into the library. `gen_planets.py` builds the two tables
compiled into the planets module. It uses `de441.py`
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
header and re-integrates when JPL updates the orbit solution, so a fresh download never
matches the JPL#171 digests below. `src/planets/chiron_data.cpp` records the solution and the
five vector digests; `tests/goldens/horizons_chiron.h` records all ten.

After a fresh download, compare the output without its digest lines:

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

To reproduce the checkout byte for byte, set `CHIRON_DIR` to a directory of saved JPL#171
copies instead of fetching, and check them against the manifest first:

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
b74796a360d497f8e82f26f19066d8d04f07eab7abd3deb5fae36cdd9779ebea  q1.txt
158c1138c6933b2dcae5a6127f863a1e2d2379dc91020c7b9bd6b69941d99385  q31.txt
aab3425fbc864386fe3469612ed600d5936258773dacef800c4e9e8cb2d55cad  q31h_1600.txt
df8b3e9899d465a2255fce560a5445dc48d06da8933bb4f273dda046ea896b96  q31h_2019.txt
e9d4d7bf34307a9fc3158819a0447a7ea01a94eca3767bc2e9d9b8c28f3eaa57  q31h_2492.txt
SHA256
) || exit 1
python3 -I -B tools/planets/gen_planets.py chiron "$CHIRON_DIR" "$CHIRON_DIR/chiron_data.cpp"
set +e
cmp "$CHIRON_DIR/chiron_data.cpp" src/planets/chiron_data.cpp
```

See the [test guide](../../tests/README.md#planet-and-chiron-tables-from-horizons) for the
observer inputs and the Horizons goldens for planet positions, stations, Chiron and sign
changes. For `horizons_chiron.h`, use the same `CHIRON_DIR` and skip the download in the test
guide.

## Review and test

If `cmp` reports a difference, run `diff -u` on the same pair of files. Copy only intended
changes into `src/planets/` or `tests/goldens/`. The Horizons golden generators write directly
to the checkout. Review `git diff -- src/planets tests/goldens` and run the module tests
before accepting any changes.

```bash
tests/run_tests.sh "[planets]"
```
