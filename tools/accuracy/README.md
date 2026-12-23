# tools/accuracy — the sweeps behind docs/accuracy.md

These programs re-measure the results in [docs/accuracy.md](../../docs/accuracy.md) on the
library sources of this checkout. Each group prints its tables with the rows, columns and decimals
of the published page, followed by the results that the page quotes in its prose. After a library
change, run the affected groups and compare: `tables.py --compare` names every table row that no
longer matches the page.

The independent reference is JPL's DE441 with the IAU SOFA 2023-10-11 routines: apparent places
from SOFA's precession–nutation (`iauPn06a`), light deflection (`iauLd`) and aberration
(`iauAb`), with light time iterated and the Moon's range geometric at reception. The published
almanacs are compared at their printed precision.

## Requirements

- `clang` and `clang++` with C++17, `ar`, `unzip`, `gunzip`, `bash`.
- Python 3 with NumPy and lxml. The Indian Astronomical Ephemeris step also needs PyMuPDF (the
  figures were made with PyMuPDF 2.2); set `PYTHON` to an interpreter that has it.
- About 1.2 GB for the inputs and 830 MB for the build directory.

## Inputs

[fetch.py](fetch.py) downloads what a group needs, checks every file against its SHA-256 and
never downloads a file that is already present. The digests of the reference group are in
`fetch.py`, [asteroids.tsv](inputs/asteroids.tsv), [observer.tsv](inputs/observer.tsv)
and [phase.tsv](inputs/phase.tsv).
Those of the eclipse and almanac groups, with each file's size and URL, are in
[inputs/](inputs/). JPL Horizons prints the time of the request in its header, so a Horizons
file is pinned by the digest of its data rows (the lines between `$$SOE` and `$$EOE`). The DE441
input is records 125225–182977 of `linux_m13000p17000.441` (bytes 1019848688–1490189119),
requested as a byte range, which covers the library's whole supported interval.
The local solar sweep and the golden generator share [one input reader](solar_inputs.py).
It checks the bytes used in the calculation and rejects extra JSON files and
duplicate observations for the same date, site and height.

| Group | Inputs | Requests |
|---|---|---|
| reference | DE441 slice (470 MB), SOFA `sofa_c-20231011.zip`, CDS VI/42 `data.dat` and VI/49 `bound_18.dat`, `bound_20.dat.gz`, JPL Horizons Chiron, 16 sky tables, 80 asteroid observer tables, 22 Sun and Moon tables and 4 lunar phase tables | 128 |
| houses | Dalton's 1900 table of houses, transcribed in [dalton.csv](dalton.csv) | none |
| eclipses | DE441 slice, NASA's eclipse canons and Besselian elements, NAOJ's eclipse list, USNO local circumstances | 339 |
| almanacs | DE441 slice; USNO phases, seasons, rise/set, day-name and sidereal-time responses; NAOJ annual tables, solar terms, perigees and apogees; IMCCE OPALE phases, perigees and apogees; NASA Goddard phase tables; IERS EOP 20u24 C04; Indian Astronomical Ephemeris 2024–2027 | 12,974 |
| tests | the eclipse inputs and `bound_20.dat.gz` | — |

NAOJ's long-term tables come from one page, `eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi`.
Its requests in [almanacs.tsv](inputs/almanacs.tsv) give the `year`, one `phenom` for each kind of event,
and the clock. `dtm=99&dt=0` sets ΔT to 0, which prints TT, and `dtm=0` prints UT with NAOJ's own
ΔT. The kinds used are 0–6 for the planets' angles and stations, 10–13 for the phases, 34 for perigees, 35 for
apogees and 50 for the solar terms.

`fetch.py` sends at most one request per second to USNO, NAOJ, IMCCE and JPL Horizons, so a
first download of the almanac inputs takes more than three hours. The services may change a
response for the same query. A digest mismatch stops the download: investigate it before
replacing a pinned file. The IERS file is published at a URL that IERS updates as new values
arrive, so a fresh copy will not match its digest. Re-measuring with a newer copy means replacing
its line in `inputs/almanacs.tsv`, and the most recent era of the ΔT table will move.

## Run

```bash
D=build/accuracy/data O=build/accuracy/out
python3 -I tools/accuracy/fetch.py $D reference     # likewise eclipses and almanacs
PYTHON=/path/to/python-with-pymupdf tools/accuracy/all.sh $D $O
```

[all.sh](all.sh) builds, runs the five groups, those that do not depend on each other at the same time,
and compares their tables with the page. To work on one group, run its steps by hand:

```bash
tools/accuracy/build.sh $D $O
tools/accuracy/run.sh $D $O reference               # houses, eclipses, almanacs (with PYTHON) or tests
python3 -I tools/accuracy/tables.py reference $O/reference --compare docs/accuracy.md
```

`build.sh` compiles SOFA unchanged from the ZIP with the flags of SOFA's own makefile and runs
SOFA's validation program, then compiles the library at `-O3` with assertions on and links every
program against it. `run.sh` verifies the group's inputs, runs its sweeps (in parallel where they
are independent), writes the raw outputs, each sweep's log and its wall time (`times.txt`) to
`OUT/GROUP/`, and prints the tables. `tables.py GROUP OUT/GROUP` prints them again from the raw
outputs. The almanacs group reads the reference group's outputs, and the tests group reads the
eclipse group's. `run.sh` requires the dependency to have completed with the same build.
Only one build can write to a directory at a time. A rebuild invalidates its
source record immediately and publishes a new one only after all programs
link and the sources still match. A sweep requires a completed build.
It publishes the source record it started with only if the build still
matches after all sweeps and the table renderer succeed.

The test run fails, through [tests/fingerprints.py](../../tests/fingerprints.py), when the library,
a sweep program or script, or a pinned input has changed since a group's figures were last
confirmed. `build.sh` notes the sources it compiled. `tables.py --compare` checks every printed
table row and every figure of the "Text:" lines against `docs/accuracy.md` (for the tests group,
each value against the test that pins it), lists what moved, and once everything matches records
the group's sources with those rows, figures and values. It refuses to record if the sources have
changed since the build. The test run then also fails when one of the recorded rows, figures or
values is edited or removed.

Wall times on an Apple M4 Max (16 cores), Apple clang 21, Python 3.12:

| Step | Wall time | docs/accuracy.md sections |
|---|---:|---|
| `build.sh`, first build | 22 s | |
| reference | 8 min 41 s with concurrent checks | Positions, output ranges, local pointing, phase and longitude events, local events and search, complete days at 45° N, planets, stations and cycles, clocks, chart angles, definition checks, ΔT sizes |
| houses | 1 s | Dalton's table and longitude assignment |
| eclipses | 45 s | Eclipses |
| almanacs | 85 s | USNO; sidereal time; NAOJ, IMCCE and NASA phases; IMCCE and NAOJ perigees and apogees; Indian Astronomical Ephemeris; model minus observed ΔT |
| tests | 1 s | the reference values in the tests, below |

## What each group runs

- **reference.** [positions](src/positions.cpp) compares apparent Sun, Moon and planet places
  every 6 hours over the supported interval, [chiron](src/chiron.cpp) Chiron against Horizons,
  and [ranges](src/ranges.cpp) the hourly output extremes. [local_sky](src/local_sky.cpp)
  compares topocentric pointing, parallactic angle, illumination and parallax daily against
  DE441 and against the Horizons sky tables. For the angle it recovers hour angle and
  declination with SOFA and measures the residual separately within 2° of the zenith and
  nadir. For the subpoints it minimizes Cartesian distance to WGS84 using the DE441
  centres. A second check points each horizontal call back at its own subpoint.
  [Physical phase angles](src/phase_angle.cpp) iterate the DE441 light time
  on each leg, with SOFA aberration at reflection. The
  sweep checks the reference against Horizons quantity 43 before the
  daily comparison. It also checks the alternative quantities and velocity steps.
  [crossings](src/crossings.cpp) solves every phase and every Sun and Moon
  sign crossing, tropical and by constellation, independently in TT and compares the library's
  searches;
  [octant_roots](src/octant_roots.cpp), [new_moons](src/new_moons.cpp) and
  [definitions](src/definitions.cpp) check octant labels, new-moon lookups and the library's
  definitions; [sidereal_signs](src/sidereal_signs.cpp) does the same for Lahiri signs.
  [moon_sun_angle](src/moon_sun_angle.cpp) walks the supported times in steps of 43.7° of the
  Moon–Sun angle, which takes every multiple of 0.1° in turn, solves each root in DE441 and
  requires the previous search to return the same time.
  [moon_apsides](src/moon_apsides.cpp) finds every perigee and apogee from the DE441 position and
  velocity of the Moon and compares the two lists one by one, in time and in distance.
  [local_events](src/local_events.cpp) checks rises, sets and lunar days at 19 latitudes from an
  independent DE441 grid ([local_grid.h](src/local_grid.h)). For complete intervals it adds both
  poles and merges rises with geocentric new moons. [lunar_day_stress.py](lunar_day_stress.py)
  replays annual lunar-day counts; [daily_grid](src/daily_grid.cpp),
  [continuous_events](src/continuous_events.cpp) and [site_45n](src/site_45n.cpp) check
  continuous lunar-day starts at 45° N. The interval walk counts unmatched boundaries and checks
  adjacency and numbering from the first shared reset. [rates](src/rates.cpp), [stations](src/stations.cpp) and
  [ingresses](src/ingresses.cpp) check planet speeds, stations, retrograde cycles and sign
  changes. [planet_longitudes](src/planet_longitudes.cpp) finds when each planet, Chiron and the asteroids pass
  the middle of each sign, from DE441 and Horizons, and compares both searches event by event. Passages within
  ten days of a station are scored separately. It also compares the multiples of 30° with the sign-change search. [Nodes](src/nodes.cpp) checks the lunar nodes. [Frame](src/frame.cpp)
  checks nutation, aspects, constellation membership and Pars Fortunae.
  For the latter, compare the topocentric solar horizon flag with a
  DE441 vector from a SOFA geodetic station. Compare longitudes both
  before and after filtering for matching flags. Measure the effect of
  keeping the same arc at night separately.
  [Clocks](src/clocks.cpp) checks sidereal time, obliquity and chart angles
  against SOFA, and the sizes of the ΔT correction. [moon_aspects.cpp](src/moon_aspects.cpp)
  approaches each [Horizons aspect](../../tests/goldens/horizons_aspects.h) from an hour
  before and an hour after and checks the bounded contact on the same interval.
  Its second run independently enumerates signed contacts and complete stays
  from six-hour DE441 samples with [the reference zodiac](src/zodiac_reference.h).
  It reports all void start, exit and duration residuals and separates changes
  of winning contact from errors on matching contacts.
  [annual_offsets.cpp](src/annual_offsets.cpp)
  checks the Fagan–Bradley, Krishnamurti and Raman annual offsets against [the transcribed rows](../../tests/goldens/annual_ayanamsa.h)
  and substitutes both sidereal searches back into the longitude functions.
  For previous solar crossings, [crossings](src/crossings.cpp) checks
  tropical and constellation targets in both directions. The
  [sidereal sweep](src/sidereal_signs.cpp) uses SOFA general precession
  for Lahiri and [independent calendar interpolation](src/offset_reference.h)
  of the printed annual offsets for Krishnamurti and Raman.
  For Fagan–Bradley it takes the printed 1950.0 position, with SOFA for the epoch and the
  precession, and checks the offset every 0.1 Julian year with and without nutation. It also
  compares the library with the book's yearly table. The Sun and Moon crossings are checked
  against DE441 in both directions.
  [Sign intervals](src/sign_intervals.cpp) compares supplied longitudes
  with an independent classification and scans the Moon and Sun against
  DE441, SOFA and the VI/42 Roman bands. The reference samples every six
  hours for the Moon and four days for the Sun. Every matched exit is
  reused exactly and checked on its two adjacent engine times.
  [apogee.cpp](src/apogee.cpp) compares the mean and osculating lunar apogee with
  SOFA arguments, DE441 state vectors and [Horizons elements](../../tests/goldens/apogee.h).
  It checks the element sum and sky direction separately, including projected
  rates, sampled reversals, near-station sign disagreements and sensitivity
  to the differencing step used for the longitude rate.
  [asteroids.cpp](src/asteroids.cpp) checks the six-hour position grid, station and
  sign-change sequences, and the Moon minus body rate for Ceres through Vesta.
  [calendar](src/calendar.cpp) uses the [observer tables](inputs/observer.tsv)
  for solar equatorial coordinates and previous Moon crossings. It also walks
  lunar days at 17 latitudes and checks variable windows against USNO and
  pairs of daily calls on days with clock changes. The same program takes
  the DE441 slice as its second argument and independently bisects upper
  and lower Moon passages in 5,000 two-day windows. The hourly range
  sweep measures the Moon's apparent hour angle. The almanac group compares
  the next and windowed searches with the printed USNO upper transits.
- **houses.** [houses.py](houses.py) compares Placidus cusps with Dalton's printed table.
  The `partition` mode of [houses](src/houses.cpp) sorts cusps by longitude
  with the house numbers attached. On rotating and polar grids, check the
  exact cusps, their adjacent doubles, arc midpoints and rejection of
  duplicate cusps. Count Placidus fallback separately.
- **eclipses.** [eclipse_census](src/eclipse_census.cpp) finds every syzygy in DE441 and samples
  the shadow geometry; [eclipses.py](eclipses.py) classifies it with the NASA canon conventions,
  joins the library's enumeration ([eclipses_api](src/eclipses_api.cpp)), NASA and NAOJ by
  lunation and prints counts and peak-time statistics. For lunar peaks in range
  it also compares gamma, magnitudes and TT contact intervals against NASA
  and checks the local mask against the order of the next rise and set.
  [Local solar comparisons](solar.py) use the [pinned tables and requests](inputs/solar.tsv).
  Project the WGS84 station into the fundamental plane using the tabulated
  declination and hour angle, allowing for ΔT. At each trial time subtract
  the station's sunward coordinate times the tangent of each cone angle
  from the corresponding signed radius. Minimize the distance to the
  shadow axis and bracket each tangency within the polynomial's six hours.
  Validate against every USNO result before comparing the library with the elements.
  The compiled library solves angular separation directly.
  [solar_edges](src/solar_edges.cpp) follows the local maximum across the edges of the partial
  eclipse and of the central path for the eclipses of 2010–2029.
- **almanacs.** [usno.py](usno.py) pairs the library with every USNO phase and season in
  1700–2100 and with rise and set tables at seven sites; [daynames.py](daynames.py) compares
  the library's day names with 1,694 USNO one-day answers and with every phase USNO lists in
  1700–2100, and counts the days named for each phase and the differences between the naming systems;
  [almanac](src/almanac.cpp) solves the
  same rises and sets in DE441. [naoj_events](src/naoj_events.cpp), [relative](src/relative.cpp)
  and [right_ascension](src/right_ascension.cpp) enumerate the events of NAOJ's tables and
  stations in right ascension; [naoj.py](naoj.py) reads NAOJ's pages, [lists.py](lists.py) the
  IMCCE and NASA phase lists, [apsides.py](apsides.py) the perigees and apogees of IMCCE and NAOJ and [iae.py](iae.py) the Indian Astronomical Ephemeris.
  [almanacs.py](almanacs.py) joins all of them to the library and to DE441. It scores the tithi ends
  from [iae_tithi.h](../../tests/goldens/iae_tithi.h) through `clocks tithi`.
  The fixture includes the four issues, five earlier archived editions
  and the whole-minute Panchang sample. For dates within IERS C04,
  `clocks observed` bisects the same apparent elongation using observed
  ΔT interpolated between adjacent daily samples. It intersects the
  two-hour window on either side of print with the UT1 interval of the
  samples bracketing the TT root. The script checks
  those roots by converting the original TT instants to UT1 on the
  observed clock. The one-day answers also check the Moon's
  upper transit in [usno.py](usno.py). [twilight.cpp](src/twilight.cpp) pairs the Sun's
  altitude crossings with the [annual USNO tables](../../tests/goldens/usno_twilight.h)
  by direction in time order.
- **tests.** The reference values that the test suite states inline:
  `eclipses.py --test-cases` for [astro_eclipses_tests.cpp](../../tests/astro_eclipses_tests.cpp),
  [lunar_day_case](src/lunar_day_case.cpp) for [moonday_zodiac_tests.cpp](../../tests/moonday_zodiac_tests.cpp)
  and [constellation_starts](src/constellation_starts.cpp) for
  [astro_constellations_tests.cpp](../../tests/astro_constellations_tests.cpp).

Statistics are pooled from counts, sums and sums of squares, never from rounded RMS values.
"Worst" is the difference of largest magnitude. Each program's header states its inputs, method
and output format.

## [SOFA acknowledgement](https://www.iausofa.org/terms-and-conditions)

The reference uses routines from the IAU SOFA Collection, Issue 2023-10-11
(<https://www.iausofa.org>), compiled unchanged from the downloaded archive. SOFA is not part of
this repository; the sweeps that link it are tools for measurement, not part of the library.
