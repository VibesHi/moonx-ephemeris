# Test suite

The native Catch2 suite checks the C API, the math behind it and agreement with published
reference data. It also compares results with a snapshot of the library's own output.

Run these commands in **Bash from the repository root**. You need `clang` for C99 and
`clang++` for C++17. The repository includes [Catch2](third_party/catch2/README.md),
the test-only [Astronomy Engine](third_party/astronomy/README.md) and the reference
headers. The suite runs offline. Coverage also needs `llvm-profdata` and `llvm-cov` of the
compiler's version. The script looks them up with `xcrun`, then on `PATH`, then in the macOS
Command Line Tools directory.

```bash
tests/run_tests.sh                   # build and run the full native Catch2 suite
tests/run_tests.sh --list-tests      # discover current cases and their count
tests/run_tests.sh --list-tags       # list tags and case counts
tests/run_tests.sh "[phase]"         # select by tag
tests/run_tests.sh "phase_*"         # select by name
tests/run_tests.sh --reporter junit  # JUnit XML
```

[The runner](run_tests.sh) forwards arguments to Catch2 and keeps its binary and cached
third-party objects in `tests/.build/`. Use the run summary for the current result.
It also runs [offline Python tests](tool_tests.py) of the fingerprint checks,
ephemeris labels, solar input validation, failed builds, interrupted sweeps
and published comparison rows. Run these separately
with `python3 -I -B tests/tool_tests.py`. They use only the standard library.
Assertion counts can vary with the platform's math library because some sweeps make
additional checks only for inputs that meet a calculated condition.
The [benchmarks](bench/README.md), [Horizons comparison rig](horizons/README.md) and
[thread driver](thread_safety_check.cpp) run separately.

For other tasks, see [coverage](#coverage-and-other-checks),
[WebAssembly and Android](#webassembly-and-android), [reference data](#goldens) and
[the regression snapshot](#characterization).

## What the suite checks

| Tag | Test file | Checks |
|---|---|---|
| `[utils]` | [utils_tests.cpp](utils_tests.cpp) | Angle units, signs and a sweep just below multiples of 2π to check that wrapped angles stay in `[0, 2π)` |
| `[transform]` | [transform_tests.cpp](transform_tests.cpp) | GMST at J2000, local sidereal time, coordinate rotation, declination at both poles, parallactic angle from an equatorial station vector and its singularity at the nadir |
| `[position]` | [position_tests.cpp](position_tests.cpp) | Solar longitude at the four USNO season starts in 2026, lunar elongation at USNO new moons in 2020, 2023, 2026 and 2030, airless altitude and azimuth against JPL Horizons quantity 4 at matched TT, geographic subpoints and the lunar zenith singularity |
| `[phase]` | [phase_tests.cpp](phase_tests.cpp) | Physical lunar phase angle against Horizons, phase order, first event in a window, empty ranges, USNO comparisons, USNO's day names, the phase of a day against USNO's list, printed tithi ends, Moon–Sun angles against Horizons and the phase calls in both directions, exact boundary reuse, adjacent doubles and domain limits |
| `[moon-apsis]` | [moon_apsis_tests.cpp](moon_apsis_tests.cpp) | Perigees and apogees against IMCCE and NAOJ, one time from every start in both directions, the distance at and around each event, the perigee and apogee nearest to a full moon, both limits and bad arguments |
| `[newmoon]` | [newmoon_tests.cpp](newmoon_tests.cpp) | Most recent new moon, inclusive reset, repeatability and agreement with phase enumeration |
| `[riseset]` | [riseset_tests.cpp](riseset_tests.cpp) | First rise and set, missing events, short polar intervals, twilight, daily and next transits, clock changes, transit windows and buffer limits |
| `[moonday]`, `[zodiac]` | [moonday_zodiac_tests.cpp](moonday_zodiac_tests.cpp) | Lunar day counts, exact joins, complete intervals across polar gaps, short appearances, sign interval ownership, zodiac ingress order and multiple entries in a civil day |
| `[api]` | [api_tests.cpp](api_tests.cpp) | C API status codes, output pointers, time and location ranges, variable windows, solar equatorial coordinates, lunar day bounds, previous crossings, earthshine, bright limb, octants and semidiameters |
| `[astro]` | [astro_tests.cpp](astro_tests.cpp) | Nutation and sidereal time against SOFA, Greenwich apparent sidereal time against USNO |
| `[astro]` | [astro_points_tests.cpp](astro_points_tests.cpp) | Lahiri against the Indian Astronomical Ephemeris, Fagan–Bradley, Krishnamurti and Raman against annual tables, nodes and apogees against SOFA, DE441 and Horizons |
| `[astro]` | [astro_chart_tests.cpp](astro_chart_tests.cpp), [astro_aspects_tests.cpp](astro_aspects_tests.cpp) | Chart angles and house cusps from their geometry, polar fallback, house membership at and around cusps, the Lot of Fortune at the solar horizon and in the example of Paulus, and aspect orbs |
| `[astro]` | [astro_crossings_tests.cpp](astro_crossings_tests.cpp), [astro_eclipses_tests.cpp](astro_eclipses_tests.cpp) | USNO seasons, forward and backward longitude crossings, sign stays against the crossing searches and the USNO seasons, NASA eclipse lists, DE441 grazing cases, lunar durations, USNO and Besselian solar contacts and visibility |
| `[astro]` | [astro_constellations_tests.cpp](astro_constellations_tests.cpp) | [CDS VI/42](../tools/constellations/README.md#inputs) worked examples, J2000 zodiac starts against CDS VI/49, adjacent longitude ownership and previous and next changes against a scan |
| `[moon][jpl]` | [moon_jpl_tests.cpp](moon_jpl_tests.cpp) | Lunar longitude and latitude against DE441 |
| `[planets][jpl]` | [sun_jpl_tests.cpp](sun_jpl_tests.cpp) | Direction and distance of the Sun used for light deflection against DE441 |
| `[planets]` | [planets_tests.cpp](planets_tests.cpp) | Packed data, places, stations, cycles, sign changes and exact Moon aspects against DE441 and Horizons, bidirectional aspect continuation, the last of all contacts before a void-of-course interval, the end of the small bodies' data, Mercury's right ascension stations against NAOJ's UT minutes, and Chiron's domain edges |
| `[planet-longitude]` | [planet_longitude_tests.cpp](planet_longitude_tests.cpp) | When a body reaches a longitude of a list: against Horizons longitudes and exact DE441 sign changes, a separate scan of the positions, one result from every start in both directions, stations, close and equal targets, joins of the data, ΔT steps, first and last dates and the longest wait |
| `[oracle]` | [oracle_tests.cpp](oracle_tests.cpp) | Compatibility with Astronomy Engine at matched TT and nutation |
| `[char]` | [characterization_tests.cpp](characterization_tests.cpp) | [Regression snapshot](#characterization) across all three modules |

Use `[jpl]` alone for both Sun and Moon comparisons. To isolate the constellation
boundaries or the next-change search, select `astro_zodiac_constellation_starts_j2000_against_vi49`
or `astro_zodiac_constellation_searches_match_a_scan` by name.

The chart sweeps check worst errors and violation counts as well as individual fallback
cases. The aspect sweep counts expected matches and mismatches. To compare the chart
meridian (RAMC) with local apparent sidereal time (LAST), the chart test converts LAST
to radians and checks `RAMC − LAST` against the clock's equation of the origins minus
the chart's. See the [frame conventions](../docs/conventions.md#2-frames).

`api_validation_rejects_bad_inputs` and `api_every_out_param_is_null_checked` cover
nonfinite inputs, invalid coordinates and null output pointers.
`api_next_phase_has_no_seed_skip` starts one hour before each of the first 12 USNO new moons
from 2020 and checks the next event's kind and time.
`api_next_lunar_day_start_terminates_at_the_domain_edge` requires the search to return at
and near the upper time limit with a boundary no later than that limit or NaN.

The oracle checks the zero-offset lunar series, ΔT and the rotation of the fitted Sun
over the supported domain, with a denser sweep over 1900–2100. A separate sweep checks
time and unit conversions. The native runner also requires bit equality for selected
quantities under `MDC_ORACLE_STRICT`. Use the JPL comparisons to assess the fits.

## Coverage and other checks

```bash
tests/coverage.sh               # instrument the suite and report coverage for src/
tests/coverage.sh "[astro]"     # restrict execution to one tag
tests/check_exports.sh          # exports, C headers, module links, version and changelog vs the last tag
tests/run_tidy.sh               # clang-tidy with the repository configuration; any finding fails
tests/run_tsan.sh               # standalone ThreadSanitizer driver
tests/check_wasm_split.sh       # compare core-only WebAssembly builds with em++
tests/measure_sizes.sh          # the linked sizes in docs/performance.md (macOS, needs em++)
tests/check_public_links.sh     # public files must not name the working record (CONTRIBUTING.md, step 7)
python3 -I tests/check_publishable.py   # no private text or third-party documents, unpushed commits included (run_tests.sh runs it)
tests/check_side_builds.sh      # the demo, benchmark, generators and tools still compile (run_tests.sh runs it)
ACCURACY_SOFA=build/accuracy/out/sofa/src tests/check_side_builds.sh   # also the accuracy sweeps that include SOFA
python3 -I tests/check_docs.py  # links, each function's homes, repeated figures (run_tests.sh runs it)
python3 -I tests/fingerprints.py check   # generated files match their sources (run_tests.sh runs it)
```

The CI `sanitizers` job runs the suite under AddressSanitizer and UndefinedBehaviorSanitizer.
Locally:

```bash
(
    set -e
    . tests/sources.sh
    mkdir -p tests/.build
    clang -std=c99 -O1 -g -w -fsanitize=address,undefined -fno-sanitize-recover=undefined \
        -c tests/third_party/astronomy/astronomy.c -o tests/.build/astronomy_san.o
    clang++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I. \
        $MDC_SRCS tests/.build/astronomy_san.o $MDC_TESTS \
        tests/third_party/catch2/catch_amalgamated.cpp -o tests/.build/mc_tests_san
    tests/.build/mc_tests_san
)
```

[Coverage](coverage.sh) reports the shipping files in [sources.sh](sources.sh). Both
vendored objects are uninstrumented. Line, region and branch results depend on the selected
tests, compiler and source revision. A `constexpr` table constructor evaluated at compile
time can appear uncovered because there is no runtime call to count.

[ThreadSanitizer](run_tsan.sh) instruments the shipping sources and runs selected calls in
four workers. A pass means the script found no ThreadSanitizer warning in that run's output.
It says nothing about unexercised paths or other thread schedules.

## WebAssembly and Android

The [CI workflow](../.github/workflows/tests.yml) runs every job on Ubuntu. It has no macOS job, so
run the suite on macOS before a release. The examples below use the same targets
and keep build products in `tests/.build/`.

### Emscripten

The `emscripten` job builds a library archive without exceptions. The
[split check](check_wasm_split.sh) compares the bytes of a core-only WebAssembly module
linked with and without the optional sources. The job then runs the full suite under Node.js
to exercise musl's math library and the snapshot tolerances on a second implementation.

Put `emcc`, `em++`, `emar` and `node` on PATH. For the split check, set `EM_CACHE` to a
writable copy if the install's cache is read-only. CI uses the default exception mode for Catch2. With `-fwasm-exceptions`, some SDKs
need to build a missing compiler-rt variant in the cache.

```bash
(
    set -e
    . tests/sources.sh
    mkdir -p tests/.build
    out=$(mktemp -d tests/.build/wasm.XXXXXX) || exit 1
    for f in $MDC_SRCS; do
        em++ -std=c++17 -O2 -fno-exceptions -I. -c "$f" -o "$out/${f##*/}.o"
    done
    emar rcs "$out/libmdc.a" "$out"/*.o
    tests/check_wasm_split.sh
    emcc -std=c99 -O2 -w -c tests/third_party/astronomy/astronomy.c -o "$out/astro.o"
    em++ -std=c++17 -O2 -I. $MDC_SRCS $MDC_TESTS \
        tests/third_party/catch2/catch_amalgamated.cpp "$out/astro.o" \
        -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=4MB -o "$out/mc_tests.js"
    node "$out/mc_tests.js"
)
```

### Android NDK

The `android-ndk` job links shared libraries for arm64 and x86-64 at API level 21 and
links the suite for arm64. Catch2 uses Android logging, so the suite needs `-llog`.
Running it against Android's Bionic math library requires a device or emulator. CI stops
at the link check. Set `ANDROID_NDK_LATEST_HOME` to an NDK installation for your host
(Android Studio on macOS puts them in `~/Library/Android/sdk/ndk/<version>`).

```bash
(
    set -e
    . tests/sources.sh
    mkdir -p tests/.build
    out=$(mktemp -d tests/.build/android.XXXXXX) || exit 1
    bins=("${ANDROID_NDK_LATEST_HOME:?}"/toolchains/llvm/prebuilt/*/bin)
    bin=${bins[0]}
    for target in aarch64-linux-android21 x86_64-linux-android21; do
        for f in $MDC_SRCS; do
            "$bin/clang++" --target="$target" -std=c++17 -O2 -fno-exceptions -I. \
                -c "$f" -o "$out/${f##*/}.$target.o"
        done
        "$bin/clang++" --target="$target" -shared "$out"/*."$target".o \
            -o "$out/libmdc.$target.so"
    done
    "$bin/clang" --target=aarch64-linux-android21 -std=c99 -O2 -w \
        -c tests/third_party/astronomy/astronomy.c -o "$out/astro.o"
    "$bin/clang++" --target=aarch64-linux-android21 -std=c++17 -O2 -I. \
        $MDC_SRCS $MDC_TESTS tests/third_party/catch2/catch_amalgamated.cpp \
        "$out/astro.o" -llog -o "$out/mc_tests_android"
    file "$out/mc_tests_android"
)
```

## Goldens

Regenerate a header in [goldens/](goldens/) only for an intended change. Never edit it by
hand or regenerate it to clear a failure. Keep contract checks such as identities, event
order and termination intact. Accuracy limits may only tighten. See the
[contribution rules](../CONTRIBUTING.md) and [measured accuracy](../docs/accuracy.md).

For API inputs, [`Eng`](test_helpers.h) converts UTC dates to engine seconds from
2000-01-01T11:58:56Z. The library reads the input clock as [UT1](../docs/conventions.md#1-time).
Reference tables use the clocks below. [testing.h](testing.h) provides the range matcher,
phase enumeration wrapper and diagnostic formatting.

The recipes overwrite their named headers. Set the shell variables to the indicated
local files or directories. For scripts with pinned SHA-256 values, use the matching
files unchanged. A new service response can differ even for the same query. Investigate
any mismatch before replacing reference data.

### Generated files and their sources

[fingerprints.py](fingerprints.py) lists every generated file in the repository: each golden
here, the fitted data under `src/`, and the generated parts of hand-written files (the measured
tables in `docs/accuracy.md` and `docs/performance.md`, the spot-check table in the Sun and Moon
README and the values the accuracy sweeps pin in three test files). For each one,
[fingerprints.tsv](fingerprints.tsv) records:

- a digest of every source it was computed from: the generator, the modules it imports, the
  library files it compiles and the headers they include, its fetch script, the code blocks of
  the README section that regenerates it, and for the accuracy sweeps their pinned inputs.
  Comments and blank lines in code do not count;
- a digest of each generated file as its generator wrote it;
- for a generated part, each printed line or figure it must still contain.
  Each entry may list only one generated part per file because the stored
  lines identify their file without a section name.

`run_tests.sh` runs `python3 -I tests/fingerprints.py check`, which fails when a source has
changed since the file was generated, when a generated file was edited afterwards, when a printed
line or figure is gone, and when a golden, a file whose first lines say it is generated, a
generator or a fetch script has no entry. The message names the file and the recipe that
regenerates it.

The generators write their own entry when they run. The Sun and Moon driver, the planet recipe,
`tests/measure_sizes.sh` and `tools/accuracy/tables.py --compare` write it only once the fresh
output matches the checkout, so copy a reviewed change in first and run them again. Never edit
`fingerprints.tsv` by hand, and never record an entry without regenerating its file: that hides
the stale file the check exists to find. When regenerating needs inputs you do not have, leave
the check failing and say so in the change.

### USNO almanacs and sidereal time

Use Python 3 with access to the [USNO API](https://aa.usno.navy.mil/data/api) for uncached
requests. None of these scripts verifies a response digest. Every header they write records
SHA-256 over the JSON responses, with sorted keys, in request order. Compare the hashes before
and after regeneration.

```bash
python3 -I tests/gen_usno_goldens.py    # optionally add --cache DIR
python3 -I tests/gen_usno_sidereal.py
python3 -I tests/gen_usno_seasons.py
```

- [Phases and local events](gen_usno_goldens.py) reuse nonempty JSON files in
  `tests/.usno_cache/` by default. The script fetches missing or empty entries.
  `/api/moon/phases/year` supplies UT minutes for [usno_phases.h](goldens/usno_phases.h).
  `kUsnoPhases` covers 1997 and 2020–2030. `phase_pre2000_enumeration_1997` checks
  September through November. For 2020–2030, `phase_usno_2020_2030_raw_error_statistics` matches
  events of the same kind within a day and computes the mean and RMS of the raw errors.
  `kUsnoPhasesFar` holds 2055, 2070, 2085 and 2100 separately for the
  [ΔT comparison](phase_tests.cpp) of mean time differences and matching minutes.
- The same script requests `/api/rstt/oneday` with `tz=0` for
  [usno_riseset.h](goldens/usno_riseset.h). It pairs Greenwich, New York, Sydney, Quito
  and Tromsø with each of 2024-04-08, 2025-08-15, 2026-01-05, 2026-03-10, 2026-06-21,
  2026-09-02, 2026-12-21 and 2027-02-01. The fixture stores UTC minutes from midnight
  or −1 for an absent event, including civil twilight and the Moon's upper transit.
- [usno_twilight.h](goldens/usno_twilight.h) comes from the same generator. It caches the
  HTML of [USNO's annual tables](https://aa.usno.navy.mil/data/RS_OneYear) for tasks 2–4,
  1700, 2026 and 2100, at 0°, 45°, 48.5°, 50°, 54.5°, 56°, 60.5°, 62° and 66.5° N on the
  Greenwich meridian. The header records each response digest. [The grid](twilight_grid.h)
  pairs all crossings, including continuation lines, with noon-to-noon searches. Raw limits
  are the [measured maxima](../docs/accuracy.md#us-naval-observatory) rounded up to seconds.
- The same script requests `/api/rstt/oneday` for the day name and lit percent of
  [usno_daynames.h](goldens/usno_daynames.h): every day of 2026 at UTC, February to May 2027 at
  UTC−5, and every 121st day from 1700-01-01 to 2100-12-31 at UTC, UTC−5 and UTC+9 in turn, 1,694
  days. The name does not depend on the coordinates, so the requests use (0°, 0°).
  `phase_usno_day_names_match_usno` asks `mdcPhaseUsno` for local noon of each day and requires
  USNO's percent and name; the script stops on a name it does not know.
- `day_phase_follows_usno_phase_list` asks `mdcDayPhase` for every UT day of 2020–2030 and requires
  the name of each phase in [usno_phases.h](goldens/usno_phases.h) on its printed day.
- [Sidereal time](gen_usno_sidereal.py) requests `/api/siderealtime` at (0°, 0°)
  without a cache. The grid has 41 UT1 instants from 1800-01-01 00:00:00 through
  2050-10-09 15:59:20, roughly 6¼ years apart at varying hours. Of the three values
  stored at each instant, the test compares only Greenwich apparent sidereal time
  (GAST) in seconds. See the
  [response hash and columns](goldens/usno_sidereal.h).
- [Seasons](gen_usno_seasons.py) requests `/api/seasons` for each year from 1700 through
  2100 and reuses `tests/.usno_cache/seasons_YEAR.json`. It expects all 1,604 equinoxes
  and solstices in the 401 annual responses. See the
  [UT minutes and response hash](goldens/usno_seasons.h) and
  [USNO results](../docs/accuracy.md#us-naval-observatory).

`astro_sun_crossings_match_usno_seasons` reports both. **Raw** error subtracts the printed
minute from the library's unrounded instant. **Rounded** error rounds the library instant to
the minute first, so a rounded error of zero means the same printed minute. See [almanac rounding](../docs/accuracy.md#published-almanacs).

`newmoon_most_recent_at_or_before` samples every ninth new moon in 2020–2030. At +1 hour,
+2 days, +14 days and +28 days it checks that the result matches that new moon within a
minute and never follows the query. A separate check samples every fifth new moon in
2024–2026 and requires the lookup and phase enumeration to agree within 15 seconds.

`riseset_usno_grid_within_documented_bands` checks event presence and applies a ±1 minute
limit to raw times. `api_riseset_usno_grid_within_documented_bands` checks paired times.
Both start at UTC midnight. The [USNO sample](../docs/accuracy.md#us-naval-observatory)
reports raw timing errors for 142 events in 2024–2027. For other
[windows](../docs/rise-set.md#windows-and-missing-events), pass the desired start
explicitly. The [crossing check](riseset_tests.cpp)
tests direction and topocentric altitude with allowances for differences from the
[calendar crossing convention](../docs/rise-set.md#the-crossing-condition).

### IAU SOFA

Set `SOFA` to `sofa_c-20231011.tar.gz` from the
[IAU SOFA ANSI C release of 2023-10-11](https://www.iausofa.org/2023-10-11c).
Both the [SOFA generator](gen_sofa_goldens.sh) and the
[lunar node generator](gen_de441_node.sh) verify the archive with `shasum`,
extract it with `tar`, compile with `clang` and run SOFA's validation program.
Each leaves its build in the temporary directory it prints.

```bash
tests/gen_sofa_goldens.sh "$SOFA"
```

[The grid](gen_sofa_goldens.c) starts at −1,460,999 UT1 days from J2000.0 and
steps by 2,500.1 days while the offset is at most 365,249 days. Both sides use
`TT = UT1 + 0.0008` days for this comparison. [sofa_astro.h](goldens/sofa_astro.h)
stores nutation, GAST, the equation of the origins, precession and mean node longitude.

### DE441 Earth, Moon and lunar node

Use the [JPL Horizons API](https://ssd-api.jpl.nasa.gov/doc/horizons.html) to save the
full text responses with CSV data. The generators read local files. The linked requests
give the exact parameters and SHA-256 checks for each directory.

**Earth.** In `EARTH_DIR`, save [geometric Earth vectors](gen_de441_earth.py)
(`399` from `500@10`, ICRF, table 1, au) at 10-day steps. Use consecutive pairs of TDB
Julian dates 990600.5, 1599600.5, 2208600.5 and 2817600.5 for `earth_helio_0.txt`,
`earth_helio_1.txt` and `earth_helio_2.txt` respectively.

```bash
python3 -I tests/gen_de441_earth.py "$EARTH_DIR"
```

The generator merges shared endpoints before sampling. [de441_earth.h](goldens/de441_earth.h)
keeps every 100th epoch of the merged grid and all epochs in `[2458849.5, 2462503.5)`.
The Sun test negates these vectors to get the geometric Sun seen from Earth.

**Moon.** In `MOON_DIR`, save [geometric lunar state vectors](gen_de441_node.sh)
(`301` from `500@399`, ICRF, table 2, km and km/s, TT). Both generators verify the
[same three files](gen_de441_moon.sh). The last two columns give each header's
sampling stride from the first epoch.

| File | Start (TT) | Stop (TT) | Step in minutes | Node | Moon |
|---|---|---|---:|---:|---:|
| `modern.txt` | 2020-01-01 | 2030-01-01 | 1973 | 6 | 6 |
| `wide.txt` | 1700-01-01 | 2300-01-01 | 15840 | 50 | 20 |
| `domain.txt` | JD 991000.5 | JD 2816000.5 | 131487 | 50 | 20 |

```bash
tests/gen_de441_node.sh "$SOFA" "$MOON_DIR"
tests/gen_de441_moon.sh "$MOON_DIR"
```

- The node script uses SOFA to derive the osculating ascending node on the ecliptic of
  date from the true equinox. It writes [de441_moon_node.h](goldens/de441_moon_node.h)
  and copies the full `modern.node`, `wide.node` and `domain.node` lists into `MOON_DIR`.
- The Moon script writes raw positions to [de441_moon.h](goldens/de441_moon.h).
  At equal TT the test compares latitude and longitude in the library's frame of
  date. It scales the longitude difference by cos(latitude). The separate
  [fit](gen_de441_moon.cpp) uses only `domain.txt`. The program prints fitted
  lunar argument coefficients, the eccentricity term and residuals by era to stdout.
  The script leaves the library sources unchanged. Its coefficients differ slightly from the
  committed `kArgumentFit`; read the note there before replacing them.
  See [the Sun and Moon tools](../tools/sunmoon/README.md) for the fitted series
  and Earth orientation data in `src/`.

### Four asteroids

The [asteroid recipe](../tools/planets/README.md#four-asteroids) produces
[horizons_asteroids.h](goldens/horizons_asteroids.h). The position sample takes
every 1,461st six-hour observation of each body. The event lists keep all stations
and sign changes found from the six-hour tables, with a zero longitude increment
counted as direct to avoid duplicating a turn. The [tests](planets_tests.cpp) also
check cycles, Moon aspects and the integration limits. The largest differences occur on a few dates only, so
the RMS of each body's longitude, latitude and distance is limited too. The snapshot exercises all
four bodies from 2026-01-01.

### Exact Moon aspects from Horizons

[The generator](gen_horizons_aspects.py) uses the Sun, Mercury through Pluto excluding
Earth and Chiron. It finds each crossing of 0°, ±60°, ±90°, ±120° and 180°
on a three-hour grid of Horizons apparent longitudes (quantity 31). It then requests both
bodies at the nearest estimated TT minute and the two adjacent minutes. The signed difference
must bracket the crossing. Linear interpolation of the bracketing pair gives the TT instant.
The [header](goldens/horizons_aspects.h) records SHA-256 digests for every URL and response.
The cache is keyed by URL digest. A fresh directory requests new data from Horizons.

```bash
python3 -I tests/gen_horizons_aspects.py "$ASPECTS_DIR"
```

### Planet and Chiron tables from Horizons

Use a separate empty directory for each product. The fetch scripts need `curl` and
network access. Observer tables use `500@399`, TT Julian dates, degrees, CSV and extra
precision. The planet IDs are 1, 2, 4, 5, 6, 7, 8 and 9. The station, Chiron and ingress
generators require NumPy in the Python environment visible to `python3 -I`.

The four generators write the input filenames and SHA-256 digests to the headers
without validating them. Before regenerating, check the file set and hashes against
the linked header for each product.

**Positions.** [Fetch two tables per planet](fetch_horizons_planets.sh) into `PLACES_DIR`.
Both include distance (quantity 20). For [horizons_planets.h](goldens/horizons_planets.h),
`7` selects every seventh row of `q31_ID.txt` (apparent ecliptic longitude and latitude of
date, quantity 31, JD 2437700.5–2461330.5 every 5 days). The generator also keeps apparent rows
within 1° of the estimated Sun. `29` selects every 29th row of `q1_ID.txt` (astrometric
ICRF right ascension and declination, quantity 1, JD 990600.5–2816700.5 every 97 days).

```bash
tests/fetch_horizons_planets.sh "$PLACES_DIR"
python3 -I tests/gen_horizons_planets.py "$PLACES_DIR" 7 29
```

**Stations.** Send the [observer request](gen_horizons_stations.py) to Horizons
once per planet. Save each full response as `q31h_ID.txt` in `STATIONS_DIR`. Request
quantity 31 hourly from JD 2458484.5 to 2461314.5 TT. For
[horizons_stations.h](goldens/horizons_stations.h) the generator finds turns in
longitude and takes the stationary point of a quartic fitted over ±12 hours.

```bash
python3 -I tests/gen_horizons_stations.py "$STATIONS_DIR"
```

**Chiron.** [Fetch the small-body solution](../tools/planets/fetch_horizons_chiron.sh)
with command `2060;` into `CHIRON_DIR`. Check the solution identifier as well as the
digests in [horizons_chiron.h](goldens/horizons_chiron.h). The
[integration interval](../docs/accuracy.md#reading-the-results) runs from 1600-01-01
to 2500-01-01 TDB.

- `vec_1.txt` through `vec_5.txt` contain daily barycentric ICRF positions in au
  (`500@0`, table 1, TDB). The generator samples 400 distinct days with a fixed seed.
- `q1.txt` uses quantities 1 and 20 every 97 days from JD 2305448.5 to 2634165.5 TT.
  `q31.txt` uses the five-day apparent grid above. The generator keeps every fourth
  astrometric and every seventh apparent row.
- `q31h_1600.txt`, `q31h_2019.txt` and `q31h_2492.txt` supply hourly quantity 31 for
  stations in 1600–1607, 2019–2026 and 2492–2499.

```bash
tools/planets/fetch_horizons_chiron.sh "$CHIRON_DIR"
python3 -I -B tests/gen_horizons_chiron.py "$CHIRON_DIR"
```

**Sign changes.** [Fetch hourly quantity 31](fetch_horizons_ingress.sh) for the planets
and Chiron (ID 2060 in filenames) from 1989-12-30 through 2050-01-03 TT. Each body
has files `q31h_ID_0.txt` through `q31h_ID_8.txt` in `INGRESS_DIR`. Pieces span up to
2,500 days and share endpoints. The generator stops if the pieces report different Earth
orientation prediction end dates.

```bash
tests/fetch_horizons_ingress.sh "$INGRESS_DIR"
python3 -I tests/gen_horizons_ingress.py "$INGRESS_DIR"
```

[horizons_ingress.h](goldens/horizons_ingress.h) includes changes of 30° sector
between consecutive hourly samples, refined by a local quartic fit and selected in
`[1990-01-01, 2050-01-01)` TT. Two crossings within an hour can escape this selection.
`planets_zodiac_ingress_matches_horizons` compares each body's list, sign and direction.
It converts the time difference to a longitude difference using the crossing rate and
accounts for the frame offset. The library [caps the search](../src/planets/stations.cpp)
for the next sign change at 40 Julian years.

### Raw DE441 planet comparisons

Use the [DE441 download, checksum and separate commands](../tools/planets/README.md#regenerate)
for the following headers. The event generators run the library's solvers on raw DE441
to isolate the effect of compression. They compile the core sources,
`src/planets/apparent.cpp` and `src/planets/stations.cpp`, so regenerate the event tables
after changing any of them: the tests can still pass with stale tables.

- `gen_planets.py golden` writes [de441_planets.h](goldens/de441_planets.h) with
  barycentric ICRF positions at 250 seeded random epochs per series over TDB JD
  `[990545.5, 2816795.0)` and 50 more in 2000–2030.
- `gen_stations.cpp` writes [de441_stations.h](goldens/de441_stations.h) with stations
  and retrograde cycles in eleven TT windows between years −1999 and 2999.
- `gen_ingresses.cpp` writes [de441_ingress.h](goldens/de441_ingress.h) for
  `planets_zodiac_ingress_matches_exact_de441`. It uses the same windows plus two
  80-day windows near tangencies of Pluto and Saturn to sign boundaries.

### Lunar apogee

[gen_apogee.py](gen_apogee.py) needs Python 3.10 or later, curl and clang. It verifies
the SOFA 2023-10-11 ZIP digest, compiles [the conversion](gen_apogee.c) with those
sources and records the SHA-256 of three Horizons element tables in [apogee.h](goldens/apogee.h).
Use a fresh cache to download new responses.

```bash
python3 -I tests/gen_apogee.py build/apogee
```

The tables give geocentric osculating elements for the Moon in the J2000 ecliptic,
at 1,001 equally spaced TDB dates from 1600 to 2500 and at ±0.01 day for rates.
SOFA rotates the orbital pole and perigee into the ecliptic of date. The angle
from the new node to perigee in the orbital plane gives the argument of perigee.
The mean check is the sum of three SOFA arguments, F + Ω − l, described in
[the accuracy guide](../docs/accuracy.md#lunar-apogee).
The second array gives both projected directions at these same epochs.
SOFA rotates the mean apogee through its node and Simon's mean inclination.
For the osculating apogee the generator takes the opposite of the
rotated Horizons periapsis vector. Both projected longitudes include
nutation and their rates use the same flanking epochs as the elements.

### Fagan–Bradley, Krishnamurti and Raman

[annual_ayanamsa.h](goldens/annual_ayanamsa.h) holds the printed yearly values: 1840–2001 for
Krishnamurti, 1880–2000 for Raman and the Besselian years 1800–2000 for Fagan–Bradley.
[The generator](../tools/ayanamsa/README.md) writes this file and the library's Krishnamurti
and Raman tables from the same checked transcriptions.

- For Krishnamurti and Raman the tests check every yearly value, every midpoint and the
  continuation on both sides of the table.
- For Fagan–Bradley the library does not use the yearly table. The tests check the 1950.0 value
  from p. 13 of the *Primer*, SOFA's IAU 2006 precession from that epoch at every date of
  [sofa_astro.h](goldens/sofa_astro.h), the difference from all 201 printed rows, and the worked
  examples on pp. 16 and 138.
- The snapshot stores Krishnamurti and Raman offsets in 1700, 1912 and 2026. For Fagan–Bradley in
  1700, 1963 and 2026 it stores the offset, the four crossing searches, a position within a sign,
  both sign stays and the void-of-course interval.

### Indian Astronomical Ephemeris

Set `IAE` to `IAE2026.zip` from the
[Positional Astronomy Centre](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php).
The [script](gen_iae_ayanamsa.sh) verifies its SHA-256 pin with `shasum`.
Extraction needs macOS, `unzip`, [Swift and PDFKit](gen_iae_pdfpages.swift) and
[Python 3](gen_iae_parse_table.py).

```bash
tests/gen_iae_ayanamsa.sh "$IAE"
```

[iae_ayanamsa.h](goldens/iae_ayanamsa.h) includes the true ayanamsa on page 419 every
three days from 2026-01-01 through 2027-02-10. The test uses 05:29 IST, one minute
before the listed date's 00:00 UT. The script removes duplicate column boundaries
and excludes the last 25 entries starting 2027-02-13 because of the
[offset in the printed table](../docs/accuracy.md#indian-astronomical-ephemeris).
The printed means use J2000.0, 2026.0 and 2027.0 (January 0.0 TT for the latter two).

### Indian Astronomical Ephemeris tithi ends

Use the [archived editions](https://archive.org/details/Indian_Astronomical_Ephemeris)
and the four ZIPs from the almanacs group. The [generator](gen_iae_tithi.py)
checks each file's SHA-256 pin and reads the day tables with
[PyMuPDF](https://pymupdf.readthedocs.io/).

```bash
D=build/accuracy/data/iae
P=$(mktemp -d) || exit 1
for year in {2018..2022}; do
    curl -fsSL "https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%20$year.pdf" -o "$P/IAE$year.pdf" || exit 1
done
build/accuracy/venv/bin/python -I tests/gen_iae_tithi.py "$P"/IAE{2018..2022}.pdf "$D"/IAE{2024..2027}.zip
```

[iae_tithi.h](goldens/iae_tithi.h) separates first and parenthesised second
ends in 2024–2027 and keeps both in the archive comparison. Only dates
in the issue's own year enter the sample. Each row gives the
date, tithi and IST hours and tenths of a minute. Hours above 24 belong to the
following civil day. The generator checks the calendar sequence, sunrise
interval and succession of tithis. It reads both attached and spaced
fortnight letters and requires repeated letters to agree. Its header
records print discrepancies.
Both suspect end times remain in the fixture. The generator also includes
the five whole-minute endings transcribed from the [English Rashtriya Panchang,
Saka 1944, p. 2](https://archive.org/download/rashtriya-panchang/English_RP_1944SE/page/n20_medium.jpg)
with the page digest for independent verification.

### Swiss Ephemeris house calculations

Use `pyswisseph` 2.10.3.2 (Swiss Ephemeris 2.10.03) to reproduce
[swe_houses.h](goldens/swe_houses.h). The [generator](gen_swe_houses.py) stops unless it
finds both of those versions. Install the hash-pinned source distribution:

```bash
python3 -m venv tests/.build/houses
sha256=c54c305e83dbd5d2b71e58d8a69d8ee41de24c4d3328ce09e2af860a3537624d
echo "pyswisseph==2.10.3.2 --hash=sha256:$sha256" |
    tests/.build/houses/bin/pip install --no-binary=pyswisseph --require-hashes -r /dev/stdin
tests/.build/houses/bin/python -I tests/gen_swe_houses.py
```

The grid pairs 12 UT instants from year −1499 through 2950 with 16 sites for Placidus,
Porphyry and Whole Sign. Where Placidus fails, the row flags the fallback and stores
Porphyry cusps. The [house tests](astro_chart_tests.cpp) first supply Swiss
Ephemeris's meridian angle and true obliquity to isolate cusp arithmetic. The public
API comparison checks angles and cusps for grid dates in 1850–2050 and reports the
meridian difference outside that interval. This checks compatibility between programs.

### NASA eclipses

Put the [solar catalogue](https://eclipse.gsfc.nasa.gov/5MCSE/5MCSEcatalog.txt) and
[lunar catalogue](https://eclipse.gsfc.nasa.gov/5MCLE/5MKLEcatalog.txt) in `NASA_DIR`
as `5MCSEcatalog.txt` and `5MKLEcatalog.txt`. The [generator](gen_nasa_eclipses.py)
checks both SHA-256 pins.

```bash
python3 -I tests/gen_nasa_eclipses.py "$NASA_DIR"
```

The generator selects every eclipse by its peak time in TD (Dynamical Time).
Each window runs from January 1 at 00:00 up to but excluding January 1 of the end
year. The eight windows in [nasa_eclipses.h](goldens/nasa_eclipses.h) are
`[−1990, −1970)`, `[−1000, −980)`, `[0, 20)`, `[1000, 1020)`, `[1500, 1520)`,
`[1900, 2100)`, `[2500, 2520)` and `[2970, 2990)`. The test converts library instants
to TT Julian dates to compare peaks and checks eclipse kinds and list membership.
Each lunar row also gives gamma, penumbral and umbral magnitude and three durations
in minutes. A missing duration is stored as −1. The test compares TT intervals
and checks each visibility bit against the next moonrise or moonset.

### Physical lunar phase angle

[The generator](gen_phase_angle.py) samples [four observer tables](../tools/accuracy/inputs/phase.tsv)
for Moon 301 from Earth centre in TT. [The fixture](goldens/phase_angle.h)
includes each table's ends and extrema of φ, with columns for the lit
percentage, Sun–target–observer angle and physical phase angle. Each
checksum covers the Horizons data rows. Set `DATA` to an accuracy input directory.

```bash
python3 -I tools/accuracy/fetch.py "$DATA" reference
python3 -I tests/gen_phase_angle.py "$DATA/helpers"
```

### Sun equatorial and Moon longitude

[The generator](gen_observer.py) selects geocentric apparent places from
[Horizons tables](../tools/accuracy/inputs/observer.tsv) pinned by data-row SHA-256.
The [fixture](goldens/horizons_sun_moon.h) samples Sun right ascension,
declination and distance over the input range and Moon longitude from
1900 through 2100. Set `DATA` to an accuracy input directory.

```bash
python3 -I tools/accuracy/fetch.py "$DATA" reference
python3 -I tests/gen_observer.py "$DATA/helpers"
```

### Local solar eclipses

[The generator](gen_solar_local.py) reads the [pinned requests](../tools/accuracy/inputs/solar.tsv)
for USNO solar eclipse circumstances and NASA's polynomial Besselian elements.
The [shared reader](../tools/accuracy/solar_inputs.py) checks the file set,
sizes and digests before use. Keep unrelated JSON files outside this directory.
Run with NumPy installed. Set `DATA` to an accuracy input directory.

```bash
python3 -I tools/accuracy/fetch.py "$DATA" eclipses
python3 -I -B tests/gen_solar_local.py "$DATA/eclipses/local"
```

[solar_local.h](goldens/solar_local.h) contains only sea-level cases. USNO
lists visible events. Its obscuration percent becomes an area fraction here.
The [independent calculation](../tools/accuracy/solar.py) first checks its
predictions against every USNO answer, including the elevated controls.
It supplies rows at greatest eclipse for 1900–2100 and each fiftieth year
across the canon, plus below-horizon events and local misses on seven dates.

### Perigees and apogees

[The generator](gen_moon_apsides.py) reads two published lists on TT, from the
[pinned requests](../tools/accuracy/inputs/almanacs.tsv) of the accuracy sweeps, through their
[reader](../tools/accuracy/apsides.py). It needs lxml. Set `DATA` to an accuracy input directory.

```bash
python3 -I tools/accuracy/fetch.py "$DATA" almanacs
python3 -I -B tests/gen_moon_apsides.py "$DATA"
```

[moon_apsides.h](goldens/moon_apsides.h) keeps every 23rd event of IMCCE's OPALE service for
1600–2199, with the distance in kilometres, and every 5th event of NAOJ's long-term tables for every
fiftieth year from −1950 to 2950, printed to the minute. OPALE also answers for 1000–1599, but its
ephemeris [leaves DE441 there](../docs/accuracy.md#imcce-and-naoj-perigees-and-apogees), so the golden
starts at 1600.

### Values stated in the tests

Three tests state their reference values inline. The `tests` group of the
[accuracy sweeps](../tools/accuracy/README.md) prints each from pinned inputs:

- [astro_eclipses_tests.cpp](astro_eclipses_tests.cpp): the DE441 peaks and kinds of eight
  solar eclipses decided by a contact margin under 11 km, a solar near miss and the two
  lunar extremes in `[1000, 1020)`;
- [moonday_zodiac_tests.cpp](moonday_zodiac_tests.cpp): the DE441 moonrises at 68° N, 0° E
  from the 2000-09-27 new moon to noon UT on 2000-10-20;
- [astro_constellations_tests.cpp](astro_constellations_tests.cpp): the J2000.0 zodiac
  constellation starts from CDS VI/49 `bound_20.dat`.

```bash
tools/accuracy/run.sh "$DATA" "$OUT" eclipses   # the tests group reads its census
tools/accuracy/run.sh "$DATA" "$OUT" tests
```

## Characterization

[The snapshot](goldens/engine_characterization.h) records the local shipping build's
output. No external input checksum applies. [The generator](gen_characterization.cpp)
uses scenario starts from 1970 through 2126, including polar sites and both sides of
the date line. Each scenario supplies inputs for the core, chart, ayanamsa and node checks.

[The field definitions](characterization_common.h) also specify separate sequences.

- Phases, octants, forward solar and sidereal longitude crossings, global
  eclipses and lunar details start on 2026-01-01, and so do the next and
  previous times of ten Moon–Sun angles and six perigees and apogees on each side.
- The next two and the previous two passages of three longitudes for each planet and small body, from
  2026-01-01.
- Local solar eclipses include Albuquerque in 2023, Dallas in 2024,
  Barcelona in 2026 and a local miss. Calendar calls cover both 2026
  clock changes in New York, including previous Moon crossings.
- The lunar longitude and zodiac searches start on 2026-02-01 and 2026-03-01 respectively.
- Pars Fortunae and the day flag use two latitudes on 1700-01-01,
  2026-06-21 and 2026-12-21, including polar day and night.
- House numbers use 2026-01-01 cusps with all three systems and the polar
  fallback, for a fixed longitude and the start of house 12.
- Zodiac lookups and complete stays cover every system on 2000-01-30,
  with separate cases for unknown bounds at both time limits.
- Previous Sun crossings use engine zero, 2026-01-01 and the lower
  time limit, including each supported sidereal origin.
- Projected apogee directions and rates cover both kinds in 1700,
  at engine zero and in 2026.
- Physical phase angles include two eclipse dates in 2024 and 2025,
  engine zero and a date in 1700.
- Geographic subpoints and the Moon's parallactic angle at Greenwich and
  at the sublunar point use dates in 1700, 2000 and 2026.
- Moonrise and lunar day starts use 12:00 UTC on 2026-01-20 at Greenwich and 2026-01-01 at Tromsø.
- Complete lunar days use 2000-11-02 at 68° N and 2026-01-01 at both poles, at midnight and zero longitude.
- Transit records cover the 25-hour day in Paris on 2012-10-28 and both absent results at the upper time limit.
- Planet positions, rates and sign changes use 1700-06-01 and 2026-01-01. Stations and
  retrograde cycles start on 2026-01-01. Exact Moon aspects use both search directions
  from 1900-01-01 and 2026-01-01, including the winning indices.
- Void-of-course intervals include tropical and astronomical stays
  without a selected contact in 2002 and 2001 and stays with contacts
  in 2026 and 2032.

For finite values, [`CharClose`](characterization_common.h) accepts an absolute
difference up to `max(absTol, 1e-12 * max(1, abs(got), abs(want)))`. NaNs match only
other NaNs. See [the per-field comparisons](characterization_tests.cpp) for wider
allowances on fit-dependent fields, finite-difference rates and selected event times,
and for exact checks on discrete values.

Run the following **only for an intended output change**.

```bash
tests/regen_characterization.sh
git diff -- tests/goldens/engine_characterization.h
```

Review every changed value against its field definition. Check the inputs, angle wraps,
Sun and Moon distances in kilometres, ages in days and event times in seconds. Inspect
each transition to or from NaN. Trace each difference to the intended change and report
which fields moved and by how much. Investigate unexplained changes before accepting
the snapshot.
