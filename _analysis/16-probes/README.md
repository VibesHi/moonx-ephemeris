# Probes behind `_analysis/16-astrology-extension.md`

Every number in note 16's Phase-0/1 record comes from one of these files, run on 2026-10-19
(Apple clang 17, arm64 M4 Max; emscripten 6.0.3; numpy). They are **measurement rigs, not
gates** — nothing here is built by `run_tests.sh`, and the shipped library is untouched. They are
committed because the last time figures were quoted from a scratch harness that was later
deleted, the numbers outlived their reproducibility (docs/performance.md, opening paragraph).

Most probes use the test-only copy of astronomy-engine v2.1.19 under
`tests/third_party/astronomy/` for comparison.

Build each probe against the commit its section of note 16 names. Later commits removed functions
that some probes call, such as `mdc::Nutation2000B` and `SolarSeries::vecAu`.

## Layout and commands

The scripts take one work directory `W` holding `W/probe` (binaries), `W/hz` and `W/hzvec`
(Horizons downloads, not committed — several MB, re-fetchable).

```bash
W=$TMPDIR/p16; mkdir -p $W/probe; cp _analysis/16-probes/* $W/probe/
AE=tests/third_party/astronomy
clang -std=c99 -O2 -c $AE/astronomy.c -o $W/probe/astro.o
clang++ -std=c++17 -O2 -I$AE $W/probe/planets_ae.cpp $W/probe/astro.o -o $W/probe/planets_ae
bash -c ". tests/sources.sh; for p in frame_probe charts_probe; do clang++ -std=c++17 -O2 -I. -I$AE \
    $W/probe/\$p.cpp \$MDC_SRCS $W/probe/astro.o -o $W/probe/\$p; done"
for p in bench_ae bench_ecl; do clang++ -std=c++17 -O2 -I$AE $W/probe/$p.cpp $W/probe/astro.o -o $W/probe/$p; done

# Horizons: ssd.jpl.nasa.gov is TLS-intercepted inside the agent sandbox — run unsandboxed.
$W/probe/fetch_planets.sh $W/hz        # 8 barycentres: narrow q31 daily 2020-2030, wide q1 every 100 d
$W/probe/fetch_vectors.sh $W/hzvec     # heliocentric ecliptic-J2000 vectors, 10 d, Jupiter..Pluto
$W/probe/fetch_bvectors.sh $W/hzvec    # barycentric vectors, 10 d, Uranus..Pluto

python3 $W/probe/compare_planets.py $W     # §1.1  AE planets vs DE441
python3 $W/probe/stations.py $W            # §1.2  station instants, AE vs DE441
$W/probe/frame_probe                       # §0.4  frame check
$W/probe/charts_probe                      # §0.5  Sun and Moon longitudes, ascendant and midheaven
$W/probe/bench_ae; $W/probe/bench_ecl      # §1.3  cost proxies
python3 $W/probe/cheb_spike.py  $W         # §1.5  heliocentric Chebyshev fit sizes
python3 $W/probe/cheb_spike2.py $W bvec 7,8,9   # §1.5  barycentric
```

For the §1.4 size benchmark, compile C and C++ with `-Oz` and disable C++ exceptions and RTTI.
Keep the Emscripten module and environment settings fixed. Vary `PX_LEVEL` and the corresponding
exports from `size_proxy.cpp`.

```bash
emcc -std=c99 -Oz -c $AE/astronomy.c -o astro_oz.o
for L in 0 1 2; do em++ -std=c++17 -Oz -fno-exceptions -fno-rtti -DPX_LEVEL=$L -I$AE \
  _analysis/16-probes/size_proxy.cpp astro_oz.o -o px$L.js -s MODULARIZE=1 -s WASM=1 \
  -s EXPORT_NAME=Px -s 'ENVIRONMENT=web,node' -s "EXPORTED_FUNCTIONS=[...]"; done   # list per level in the file
```

For comparison, the baseline build of `$MDC_SRCS` with the same compiler flags and the core
exports produced a WASM module of 39 620 bytes.

## Known limits of these rigs (also in note 16 §8)

- `stations.py` samples both ephemerides daily and refines each station with the same degree-4
  fit, so the *difference* isolates the ephemeris; the absolute instants carry the method's own
  error on both sides.
- The Chebyshev spike measures the fit of DE441 **vectors**, converted to an angle by dividing by
  a conservative minimum geocentric distance. It does not include the geocentric conversion,
  light-time or aberration of a real implementation.
- The size proxy compiles astronomy-engine's code, not ours; it over-counts what a transcription
  would add wherever the engine duplicates machinery this library already has.

## Revision 2 additions (2026-10-20) — measured against authorities only

| probe | measures | § of note 16 |
|---|---|---|
| `authority_frames.cpp` | mdcGmst + a library-native GAST vs USNO's sidereal-time API (8 dates 1800–2050, values embedded); nutation, EqE, obliquity, GMST vs IAU SOFA validation values (from ERFA's `t_erfa_c.c`) | §0.4 |
| `earth_probe.cpp` + `compare_earth.py` | the library's heliocentric Earth vs DE441 (399 from 500@10, ICRF), whole domain | §0.5 |
| `sun_latitude_check.cpp` | the same error split into direction / latitude / longitude at four epochs | §0.5 |
| `precession_frames.cpp` | IAU 2006 vs IAU 1976 mean ecliptic of date (why whole-domain comparisons use ICRF) | §0.6 |
| `fetch_inner.sh` + `cheb_spike3.py` | DE441 barycentric vectors 1750–2250 (1 d) and the Chebyshev sizes for Mercury, Venus, EMB, Mars, Sun | §2.1 |

```bash
$W/probe/fetch_inner.sh $W/hzvec                       # unsandboxed (Horizons)
clang++ -std=c++17 -O2 -I. _analysis/16-probes/earth_probe.cpp src/sun/solar_series.cpp \
    src/math/frames.cpp src/math/nutation.cpp src/math/deltat.cpp src/math/utils.cpp -o $W/probe/earth_probe
python3 _analysis/16-probes/compare_earth.py $W
python3 _analysis/16-probes/cheb_spike3.py $W inner 1,2,3,4,10 2>/dev/null | grep -E '^[A-Z]|<='
```

The revision-1 probes that compare against astronomy-engine (`planets_ae.cpp`, `frame_probe.cpp`,
`charts_probe.cpp`, `bench_*.cpp`, `size_proxy.cpp`, `compare_planets.py`, `stations.py`) remain
as a record of the original comparisons and benchmarks. Under the owner's 2026-10-20 rule
they are not evidence for any design decision.

## Revision 2.1 additions (2026-10-20) — the approved downloads (note 16 §9)

Downloads: see `DOWNLOADS.sha256` (sources and checksums). Put each in its own empty directory,
read them as data only, and run Python with `-I`.

| probe | measures | §9 |
|---|---|---|
| `sofa_frames.cpp` | the library's GMST/GAST/nutation/obliquity/mean ecliptic vs IAU SOFA 2023-10-11 (built test-side; `t_sofa_c` passes), and IAU 2006 vs SOFA's long-term precession, whole domain | 9.1 |
| `eclipse_probe.cpp` + `compare_eclipses.py` (+ `eclipse_bias_by_halfcentury.py`) | NASA's eclipse definitions on the library's Sun/Moon vs both Five Millennium Canons, in TD | 9.2 |
| `fetch_helio.sh` + `vsop87_truncation.py` | VSOP87A truncation curve vs DE441 (geocentric directions) | 9.3 |
| `vsop2013_truncation.py` (+ `vsop2013_outer_by_century.py`) | VSOP2013 evaluator transcribed from IMCCE's `VSOP2013.f`, validated against `VSOP2013.ctl` (≤ 5e-11 au), then its truncation curve vs DE441 | 9.4 |
| `tests/gen_iae_pdfpages.swift`, `tests/gen_iae_parse_table.py`, `iae_ayanamsa.cpp` | IAE 2026 true Lahiri ayanamsa table vs the IAE definition with two nutation models (SOFA's `iauNut06a` and the library's IAU 2000B) | 9.6 |

```bash
# SOFA, built outside its extracted tree
for f in $SOFA/src/*.c; do n=$(basename $f .c); [ $n = t_sofa_c ] || clang -std=c99 -O2 -c $f -I$SOFA/src -o $B/$n.o; done
ar rcs $B/libsofa_c.a $B/*.o
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. -I$SOFA/src _analysis/16-probes/sofa_frames.cpp \$MDC_SRCS $B/libsofa_c.a -o sofa_frames"
python3 -I _analysis/16-probes/vsop87_truncation.py $DL/vsop87 $W/hzvec 10
python3 -I _analysis/16-probes/vsop2013_truncation.py $DL/vsop2013 $W/hzvec 100 1e-7,1e-8,1e-9,1e-10,0
python3 -I _analysis/16-probes/compare_eclipses.py $DL/nasa ./eclipse_probe
swiftc -O tests/gen_iae_pdfpages.swift -o pdfpages && ./pdfpages "IAE 2026.pdf" 0 481 > iae.txt
python3 -I tests/gen_iae_parse_table.py iae.txt | ./iae_ayanamsa
```

## §10 additions (2026-10-20) — JPL-only representation

| probe | measures |
|---|---|
| `fetch_windows.sh`, `fetch_windows_6h.sh` | DE441 heliocentric ICRF vectors in ten 50-year windows across the domain: Mercury/Venus at 6 h, EMB/Mars at 1 d |
| `jpl_compress.py` (`--kepler`) | size of a rounded, bit-packed Chebyshev representation per body at given geocentric targets; `--kepler` stores DE441 minus JPL's approximate orbit (Standish Table 2a) for the inner planets |
| `jpl_compress_endtoend.py` | the 1" configuration end to end: Venus seen from the EMB, reconstructed from rounded coefficients, vs DE441 |

```bash
$W/probe/fetch_windows.sh $W/hzwin; $W/probe/fetch_windows_6h.sh $W/hzwin          # unsandboxed
python3 -I _analysis/16-probes/jpl_compress.py $W/hzwin $W/hzvec 0.1,1,3,6 --kepler
python3 -I _analysis/16-probes/jpl_compress_endtoend.py $W/hzwin $W/hzvec _analysis/16-probes/jpl_compress.py
```

## §13 additions (2026-10-20) — Phase 2, step 1 (astro nutation and sidereal time)

| probe | measures |
|---|---|
| `astro_sidereal_vs_sofa.cpp` | the astro module's IAU 2000B, EO and GAST vs SOFA's `Nut00b`, `Nut06a`, `Eo06a`, `Gst06a`, every 30 days over the domain, per 500-year era; plus SOFA's own `Gst06a` validation case |

```bash
# $B/libsofa_c.a as built above
clang++ -std=c++17 -O2 -I. -I$SOFA/src _analysis/16-probes/astro_sidereal_vs_sofa.cpp \
  src/math/nutation2000b.cpp src/astro/sidereal.cpp src/math/nutation.cpp src/math/utils.cpp \
  src/math/transform.cpp src/math/deltat.cpp $B/libsofa_c.a -o astro_sidereal_vs_sofa
```

## §15 additions (2026-10-20) — Phase 2, step 3 (ayanamsa, lunar nodes)

| probe | measures |
|---|---|
| `node_vs_de441.cpp` | the true (osculating) node from the core's Moon vs JPL DE441's, per 500-year era, for half-steps 600–7 200 s; and the mean node's distance from the osculating one. Input: the `*.node` lists `tests/gen_de441_node.sh` leaves in the Horizons directory |

```bash
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/16-probes/node_vs_de441.cpp \$MDC_SRCS -o node_vs_de441"
for s in modern wide domain; do ./node_vs_de441 < $HZ/$s.node; done
```

## §18 additions (2026-10-20) — Phase 2, step 6 (eclipses)

| probe | measures |
|---|---|
| `eclipses_enumerate.cpp` + `compare_eclipse_search.py` | every lunar and solar eclipse the API finds over the domain, against both of NASA's Five Millennium Canons: Δt of greatest eclipse (TD) per era, the type confusion matrix, missing and extra eclipses per era |

```bash
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/16-probes/eclipses_enumerate.cpp \$MDC_SRCS -o eclipses_enumerate"
./eclipses_enumerate | python3 -I _analysis/16-probes/compare_eclipse_search.py $DL/nasa
```


## §19 additions (2026-10-20) — Phase 2, step 7 (the core Sun-latitude fix)

| probe | measures |
|---|---|
| `earth_latitude_study.py` | the truncated Earth's latitude against DE441 per era; what an annual-only fit leaves and its periodogram; the chosen seven rows with each removed in turn. Input: the Horizons files of `tests/gen_de441_earth.py` |
| `earth_longitude_study.py` (§20) | the same for the longitude: residual per era, candidate sets, the chosen four rows with each removed, the periodogram of the remainder. Run from the repo root (reads the truncation from the source) |
| `sun_longitude_grid.cpp` | the published apparent Sun longitude on a 7.3-day grid; built before and after the fix and differenced per era, it gives §19.4's published-number table |
| `sun_latitude_of_date_frame.cpp` | DE441's own Earth and the core's through the same frames near −2000: the 7.3″ of latitude of date that is the frame's |
| `eclipses_enumerate.cpp` + `compare_eclipse_search.py` (§18) | rerun before and after the fix for §19.4's whole-canon table |

```bash
python3 -I _analysis/16-probes/earth_latitude_study.py $HZVEC
python3 -I _analysis/16-probes/earth_longitude_study.py $HZVEC
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/16-probes/sun_longitude_grid.cpp \$MDC_CORE_SRCS -o sun_longitude_grid"
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/16-probes/sun_latitude_of_date_frame.cpp \$MDC_CORE_SRCS -o sun_lat_frame"
```

## §21 additions (2026-10-20) — Phase 2, step 9 (the core Moon's drift)

| probe | measures |
|---|---|
| `moon_position_grid.cpp` | the published Moon longitude and latitude on a 1.37-day grid; built before and after the correction and differenced per era (§21.5) |
| `eclipse_de441_check.cpp` | the greatest eclipse straight from DE441 (1-minute Horizons vectors; queries and checksums in the file) against ours and NASA's, for two −1990s lunar eclipses (§21.4) |
| `tests/horizons/horizons_compare.py` (Sun and Moon positions) | rerun against re-fetched Horizons tables for §21.3's per-century table |

## §22 additions (2026-10-20) — Phase 2, step 10 (the planets module)

| probe | measures |
|---|---|
| `fetch_horizons_planets.sh` | Horizons, eight barycentres: quantity 31 (apparent ecliptic of date) 1962–2026 every 5 d, quantity 1 (astrometric ICRF) −1999…+2999 every 97 d. The input of `tests/gen_horizons_planets.py` too |
| `planets_horizons_rows.py` + `planets_horizons_check.cpp` | the module against every row of those tables: per body, and per millennium for quantity 1 (§22.4) |
| `planets_q31_terms.py` | the quantity-31 residual split into equinox, obliquity, the part every body shares (what remains between the two frames of date) and the per-body rest (§22.4) |
| `planets_station_compare.py` | stations and cycles on the packed data against exact DE441: the two outputs of `tools/planets/gen_stations.cpp` |

```bash
$W/probe/fetch_horizons_planets.sh $HZ                          # unsandboxed (Horizons)
python3 -I _analysis/16-probes/planets_horizons_rows.py $HZ > rows.txt
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/16-probes/planets_horizons_check.cpp \
    \$MDC_CORE_SRCS \$MDC_PLANETS_SRCS -o planets_horizons_check"
./planets_horizons_check rows.txt
./planets_horizons_check rows.txt --q31-rows > q31.txt && python3 -I _analysis/16-probes/planets_q31_terms.py q31.txt
# stations: the windows of tests/goldens/de441_stations.h, raw and packed
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -DRAW_BACKEND -I. \$MDC_CORE_SRCS src/planets/apparent.cpp \
    src/planets/stations.cpp tools/planets/ephemeris_raw.cpp tools/planets/gen_stations.cpp -o gen_stations_raw; \
    clang++ -std=c++17 -O2 -I. \$MDC_CORE_SRCS src/planets/apparent.cpp src/planets/stations.cpp \
    src/planets/ephemeris.cpp src/planets/planet_data.cpp src/planets/chiron_data.cpp \
    tools/planets/gen_stations.cpp -o gen_stations_packed"
./gen_stations_raw $DE441 $WINDOWS > raw.txt; ./gen_stations_packed $WINDOWS > packed.txt
python3 -I _analysis/16-probes/planets_station_compare.py raw.txt packed.txt
```

`$DE441` is the range download of `tools/planets/README.md`; `$WINDOWS` the eleven JD pairs in
`tests/goldens/de441_stations.h`'s header.

## §22.7 and §23 additions (2026-10-21) — the planets' frame of date, Chiron

| file | measures |
|---|---|
| `tests/gen_horizons_stations.py` (a test generator) | stations timed from Horizons' hourly apparent longitudes, 2019–2026: the external check that found the frame-rate error of §22.7 |
| `fetch_horizons_chiron.sh` | Horizons, 2060 Chiron (JPL#171): daily vectors 1600–2500, astrometric and apparent tables, hourly windows 1600, 2019, 2492. Input of `tools/planets/gen_planets.py chiron` and `tests/gen_horizons_chiron.py` |

§22.7's before/after rows come from building `planets_tests.cpp`'s Horizons-stations case against
`git show f59b84a:src/planets/apparent.cpp`. §23.4's compression figure comes from emitting Chiron with
`CHIRON_SCALE = 0.001` and `CHIRON_PLAN = (1387, 15)` and comparing stations on the two data files.
