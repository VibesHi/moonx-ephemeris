# tools/planets — the planets module's data, from JPL DE441

Tool-only: nothing here is compiled into the library. `gen_planets.py` writes
`src/planets/planet_data.cpp` (JPL DE441) and `src/planets/chiron_data.cpp` (JPL Horizons); the rest
regenerate the module's test goldens. Design and measurements:
[_analysis/16](../../_analysis/16-astrology-extension.md) §10, §22 and §23.

| file | does |
|---|---|
| `de441.py` | reads JPL's DE441 binary (whole 32-day records; a range download is fine); `check()` compares with JPL's `testpo.441` |
| `kepler.py` | Standish's Keplerian orbits (Table 2a), the same computation as `src/planets/ephemeris.cpp`'s `KeplerIcrf` |
| `gen_planets.py` | `study` (segment length and degree per body), `emit` (the data file), `golden` (`tests/goldens/de441_planets.h`); `chiron-study`, `chiron` (Chiron's data file) |
| `ephemeris_raw.cpp` + `gen_stations.cpp` | the module's own solvers on exact DE441; `--header` writes `tests/goldens/de441_stations.h` |
| `gen_ingresses.cpp` | every sign change in windows, packed or exact DE441 (`-DRAW_BACKEND`); `--header` writes `tests/goldens/de441_ingress.h` |

## Regenerate

From the repo root, in bash (`$W` must word-split).

```bash
# 1. DE441, data records 125225..182977 of JPL's file (JD 979984.5 .. 2828080.5): 470 340 432 bytes.
#    A file record is 8144 bytes and the file starts with two header records. Own empty directory.
d=$(mktemp -d "$TMPDIR/de441.XXXXXX") || exit 1
curl --fail -r 1019848688-1490189119 -o $d/de441_rec125225_182977.bin \
  https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441
shasum -a 256 $d/de441_rec125225_182977.bin   # e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b
# optional: JPL's test values (testpo.441 from the same directory)
python3 -I -c "import sys; sys.path.insert(0, 'tools/planets'); import de441; \
  print(de441.check(de441.De441('$d/de441_rec125225_182977.bin'), '$d/testpo.441'))"   # (52135, ~3e-14)

# 2. The data (coverage = the domain +- 2000 days) and the raw-position golden.
python3 -I tools/planets/gen_planets.py emit $d/de441_rec125225_182977.bin src/planets/planet_data.cpp 988545.5 2818795.5
python3 -I tools/planets/gen_planets.py golden $d/de441_rec125225_182977.bin tests/goldens/de441_planets.h 990545.5 2816795.0

# 3. The station golden: exact DE441 through the module's solvers, eleven windows (TT JD).
W="990910.25 994562.75 1173170.00 1176822.50 1355795.00 1359447.50 1538420.00 1542072.50 1721045.00 1724697.50
   1903670.00 1907322.50 2086295.00 2089947.50 2268920.00 2272572.50 2451545.00 2458850.00 2634170.00 2637822.50
   2812777.25 2816429.75"
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -DRAW_BACKEND -I. \$MDC_CORE_SRCS src/planets/apparent.cpp \
  src/planets/stations.cpp tools/planets/ephemeris_raw.cpp tools/planets/gen_stations.cpp -o $d/gen_stations_raw"
$d/gen_stations_raw $d/de441_rec125225_182977.bin $W --header "Source: de441_rec125225_182977.bin (SHA-256 e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b).
// Windows (TT): 10 years from -1999, -1500, -1000, -500, 0, 500, 1000, 1500, 2500 and 2989, 20 from 2000." \
  > tests/goldens/de441_stations.h

# 4. The sign-change golden: the same windows plus 80 days around the two stations nearest a boundary.
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -DRAW_BACKEND -I. \$MDC_CORE_SRCS src/planets/apparent.cpp \
  src/planets/stations.cpp tools/planets/ephemeris_raw.cpp tools/planets/gen_ingresses.cpp -o $d/gen_ingresses_raw"
bash -c "$d/gen_ingresses_raw $d/de441_rec125225_182977.bin $W 2387204.5 2387284.5 2782208.5 2782288.5 --header \
  'Source: de441_rec125225_182977.bin (SHA-256 e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b). Windows: the eleven of de441_stations.h, and 80 days around the two stations nearest a boundary in the domain (Pluto 1823-12-15, 0.85 arcsec; Saturn 2905-06-09, 0.26 arcsec).'" \
  > tests/goldens/de441_ingress.h
```

The Horizons golden (`tests/goldens/horizons_planets.h`) comes from `tests/gen_horizons_planets.py`,
fed by `_analysis/16-probes/fetch_horizons_planets.sh`; the sign-change one
(`tests/goldens/horizons_ingress.h`) from `tests/gen_horizons_ingress.py`, fed by
`_analysis/17-probes/fetch_horizons_ingress.sh`. Horizons and `ssd.jpl.nasa.gov` are
TLS-intercepted inside the development sandbox: fetch unsandboxed.

## Chiron

```bash
# JPL Horizons, 2060 Chiron (solution JPL#171), 1600-2500: daily vectors plus the test tables. Unsandboxed.
d=$(mktemp -d "$TMPDIR/chiron.XXXXXX") || exit 1
bash _analysis/16-probes/fetch_horizons_chiron.sh $d
python3 -I -B tools/planets/gen_planets.py chiron $d src/planets/chiron_data.cpp
python3 -I -B tests/gen_horizons_chiron.py $d                  # tests/goldens/horizons_chiron.h
```

Horizons re-integrates when JPL updates the orbit solution. A newer solution than JPL#171 gives
different numbers: the data file and the golden record the solution and each file's SHA-256.
