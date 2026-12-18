# JPL Horizons comparison rig

Compare the Sun's and Moon's ecliptic positions, ranges and angular diameters with
[JPL Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html#specific-quantities). For the Moon,
you can also compare illumination, right ascension (RA) and declination (Dec). These checks run
separately from `tests/run_tests.sh`. They need local Horizons observer tables, Python 3 and the
C++17 evaluators below. Only fetching new tables requires network access.

## What the comparisons measure

The geocentric tables use Earth's centre (`CENTER='500@399'`) and Terrestrial Time
(`TIME_TYPE='TT'`). The scripts pass each Julian date in TT to the evaluators. Where a function
needs UT, the evaluator inverts the [time conversion](../../docs/time-and-coordinates.md) to
find the UT that gives the requested TT. This keeps differences in ΔT models out of the
geocentric residuals.

The narrow span samples 2020–2030 daily. The wide span samples 1700–2300 every 11 days.
Compare the wide run's results by century to spot slow drift that a decade can hide.
See [measured accuracy](../../docs/accuracy.md) for published results and the grids and
references used there.

## Build the evaluators

Run the examples in one Bash session from the repository root. Both the position and diameter
scripts look for `horizons_eval` beside themselves. Copy them into the temporary build directory
so they share that executable.

```bash
hz_build=$(mktemp -d "${TMPDIR:-/tmp}/mdc-horizons.XXXXXXXX") || exit 1
. tests/sources.sh
for name in horizons_eval horizons_illum_eq_eval horizons_topo_eval; do
    clang++ -std=c++17 -O2 -I. "tests/horizons/$name.cpp" $MDC_CORE_SRCS -o "$hz_build/$name"
done
cp tests/horizons/horizons_compare.py tests/horizons/horizons_angdiam_compare.py "$hz_build/"
```

## Fetch the input files

Fetch the tables from the [Horizons API](https://ssd-api.jpl.nasa.gov/doc/horizons.html) with
`curl`. The targets are the Moon (`301`) and Sun (`10`). Horizons answers from its current
solution, named in the `{source: …}` field of each table's `Target body name` line. The scripts
do not check digests: when you report a figure, record that solution and a SHA-256 of each file.
To rerun on tables you already have, set `MDC_HZ_DIR` to their directory and skip the downloads.

```bash
export MDC_HZ_DIR="$hz_build/inputs"
mkdir -p "$MDC_HZ_DIR"

fetch_horizons() {
    local file=$1 body=$2 quantities=$3 start=$4 stop=$5 step=$6
    curl -fsSG 'https://ssd.jpl.nasa.gov/api/horizons.api' -o "$MDC_HZ_DIR/$file" \
        -d "format=text&EPHEM_TYPE=OBSERVER&COMMAND='$body'&CENTER='500@399'" \
        -d "START_TIME='$start-01-01'&STOP_TIME='$stop-01-01'&STEP_SIZE='$step'" \
        -d "TIME_TYPE='TT'&QUANTITIES='$quantities'&ANG_FORMAT=DEG&CAL_FORMAT=JD" \
        -d 'CSV_FORMAT=YES&EXTRA_PREC=YES'
}

fetch_horizons jd_301.txt        301 31,20 2020 2030 1d
fetch_horizons jd_10.txt          10 31,20 2020 2030 1d
fetch_horizons wide_301.txt      301 31,20 1700 2300 11d
fetch_horizons wide_10.txt        10 31,20 1700 2300 11d
fetch_horizons angdiam_301.txt   301 13    2020 2030 1d
fetch_horizons angdiam_10.txt     10 13    2020 2030 1d
fetch_horizons q2_10_narrow.txt  301 2,10  2020 2030 1d
fetch_horizons q2_10_wide.txt    301 2,10  1700 2300 11d
```

## Geocentric positions and angular diameters

```bash
python3 -I "$hz_build/horizons_compare.py"
python3 -I "$hz_build/horizons_angdiam_compare.py"
```

**Position and range (31, 20).** The script subtracts Horizons from the library values.
It reports differences in apparent ecliptic longitude and latitude of date in arcseconds
and range differences in kilometres. Both directions include light time. The script uses
the first lunar position and ignores the extra `moonlt_*` columns.

The [Moon's range](../../docs/moon-position.md) is geometric at reception. The
[Sun's range](../../docs/sun-position.md) and Horizons quantity 20 for both bodies include
light time. The lunar range residual therefore includes a difference in range conventions.

**Angular diameter (13).** The script checks that the first radius on each `Target radii` line
matches the corresponding library radius and that both tables cover the same dates. It reports
one set of full-diameter residuals per body in arcseconds.

## Lunar illumination and RA/Dec

`mdcPhaseInfo` supplies the illuminated fraction for comparison with `Illu%` (10).
`mdcMoonEquatorial` rotates the apparent lunar direction by the true obliquity of date to
obtain RA and Dec (2). The script reports illumination differences in percentage points
and angular differences in arcseconds.

```bash
python3 -I tests/horizons/horizons_illum_eq_compare.py "$hz_build/horizons_illum_eq_eval" \
    "$MDC_HZ_DIR/q2_10_narrow.txt"
python3 -I tests/horizons/horizons_illum_eq_compare.py "$hz_build/horizons_illum_eq_eval" \
    "$MDC_HZ_DIR/q2_10_wide.txt" --by-century
```

## Topocentric altitude and azimuth

Pass east-positive longitude and north-positive geodetic latitude in degrees for a sea-level
site. Supply one Julian date in TT per line on standard input.

```bash
printf '%s\n' 2451545.0 2451545.25 | "$hz_build/horizons_topo_eval" 30 50
```

The evaluator writes CSV with columns `jd_tt,moon_alt_deg,moon_az_deg,sun_alt_deg,sun_az_deg`.
Angles are airless, with azimuth measured eastward from north. If either calculation fails,
the evaluator skips that date.

For the example site, request each target at the same TT dates with `CENTER='coord@399'`,
`COORD_TYPE='GEODETIC'`, `SITE_COORD='30,50,0'`, `QUANTITIES='4'` and `APPARENT='AIRLESS'`.
No comparison script is supplied for these tables. Match rows by date and compare Horizons
azimuth and elevation with the evaluator's azimuth and altitude. Matching TT alone leaves
possible differences in UT1, which sets Earth's rotation.
