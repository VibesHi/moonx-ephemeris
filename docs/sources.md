# Where the results come from

This page is for anyone deciding whether to trust this library's results, or checking a statement
about it: a user, a reviewer, a journalist or an AI agent. For each result it says what the result
is, whose published method or data computes it, what it was checked against and how closely, and
where the library makes its own choice because no authority decides.

Other pages hold the detail:
- the measurements, with their method, era and sample size: [accuracy.md](accuracy.md);
- the exact rules a developer needs (frames, time scales, edge cases): [conventions.md](conventions.md)
  and [api.md](api.md);
- the publications behind each part of the code: [references.md](references.md).

"RMS" is the root mean square difference and "worst" the largest absolute difference found.
Pairs below give RMS / worst. Comparing at the same Terrestrial Time (TT) removes the effect of
different clock corrections ΔT (§2.2). Unless stated otherwise, comparisons span the full input
interval, about −2000 to +3000. The small bodies use JPL's 1600–2500 integrations throughout.

## 1. In short

**The position checks use NASA JPL's DE441 for the Sun, Moon and planets from Mercury through
Pluto (excluding Earth). The small bodies have separate JPL Horizons references.** The event checks
include complete series of phases and seasons, samples of local events and selected annual
almanacs. These comparisons measure agreement with the named references. They cannot establish
physical accuracy or cover unsampled dates and sites. The library also makes choices of its own,
such as the default aspect orbs.

| topic | computed from | published by | checked against: how close |
|---|---|---|---|
| Sun | **a compact fit to NASA JPL's DE441** | NASA JPL | DE441 longitude 0.01097 / 0.05573″ |
| Moon | a lunar series **with a fit to the residual against JPL DE441** | U.S. and UK Nautical Almanac Offices, NASA JPL | DE441 longitude 0.1453 / 1.0973″, distance RMS 0.187 km |
| planets Mercury–Pluto, Chiron | packed fits to DE441 and JPL's orbit of Chiron | NASA JPL | longitude RMS 0.00202–0.03894″ per planet against DE441, 0.00123″ against the Horizons reconstruction for Chiron (1600–2500) |
| Ceres, Pallas, Juno and Vesta | packed fits to individual orbit solutions | NASA JPL | [six-hour Horizons sample](accuracy.md#four-asteroids) over 1600–2499, longitude 0.738 / 3.523″, and 0.095 / 2.318″ on the same axes |
| precession, nutation and sidereal time | IAU standards | International Astronomical Union (IAU), IERS | position nutation in longitude 0.000609 / 0.00329″ against IAU SOFA 2006/2000A. See §3.2 for the public clocks |
| clock correction ΔT | **Espenak and Meeus's polynomials** | NASA Goddard | [four periods of daily IERS C04 observations](accuracy.md#δt-and-calendar-time), 1962-01-01 to 2026-11-16 |
| four principal Moon phases, equinoxes and solstices | apparent longitude criteria | U.S. Naval Observatory (USNO) | DE441 at equal TT gives 0.282 / 1.847 s for phases and 0.27 / 1.305 s for seasons |
| sunrise, sunset, moonrise, moonset | USNO definitions | USNO | DE441 at 0°, ±35° and ±55° in sampled weeks gives RMS 0.00083 s (Sun) and 0.0122 s (Moon) for each direction |
| eclipses | Five Millennium Canons with a lunar eclipse radius ratio of 0.2725076 in place of 0.2724880 | NASA Goddard, IAU 1982 | DE441 peak times over −1999 through reachable events in 3000 give 0.306 / 1.512 s solar and 0.295 / 1.606 s lunar |
| sidereal zodiac (Lahiri) | Indian Astronomical Ephemeris | Positional Astronomy Centre, India | 2024–2027 true ayanamsa tables give 0.957 / 5.416″ for all 644 entries and 0.0295 / 0.0527″ for 619 after excluding the offset block (§3.6) |
| sidereal zodiac (Fagan–Bradley) | the 1950.0 value in the *Primer of Sidereal Astrology*, p. 13, plus IAU 2006 precession | Fagan and Firebrace | [within 1.328″ of the book's 201 yearly positions](accuracy.md#faganbradley-offsets) |
| sidereal zodiac (Krishnamurti, Raman) | interpolation of their yearly tables | Krishnamurti, Raman | [every transcribed row returned](accuracy.md#annual-ayanamsas) |
| constellations and the 13-sign zodiac | IAU boundaries, Roman's lookup and the library's ecliptic projection | IAU, Roman | sign starts against catalogue boundaries with SOFA precession give 0.000607 / 0.00305″ |
| houses and chart angles | geometric definitions of Placidus, Porphyry and Whole Sign houses | see §3.6 | [geometric checks](accuracy.md#definition-checks), SOFA angles and Dalton's printed Placidus cusps (§3.6) |
| tropical signs | twelve 30° signs from the spring equinox | Ptolemy | DE441 crossing times for the Sun and Moon (§3.6) and planets (§3.5) |
| aspects | four angles from Ptolemy, plus conjunction and quintile | Ptolemy and library defaults | independent shorter-arc checks of the default rules, including the library's orbs and numerical tolerances (§3.6) |
| lunar days | Globa's moonrise count | see §3.6 | 1 826 221 day starts against DE441 at 45° N, 0° longitude, RMS 0.05675 s |
| times of any Moon–Sun angle | the apparent longitude difference that defines the phases | USNO | 509,457 angles against DE441 at equal TT, 0.283 / 1.698 s |
| perigee and apogee | the least and greatest geometric distance between the centres | IMCCE, NAOJ | [132,555 events against DE441](accuracy.md#perigee-and-apogee), within 9.22 / 52.64 s and 0.194 / 0.805 km |
| tithis | twelve-degree steps of the apparent elongation | Positional Astronomy Centre, India | 1,415 printed ends in the 2024–2027 issues give −4.70 s mean and 5.75 / 20.40 s |
| the eight phases | Rudhyar's eight 45° sectors | see §3.6 | 494 741 sector boundaries against DE441 at equal TT, RMS 0.284 s |
| USNO's day names | rounded illumination at local noon | USNO | [1,694 answers of USNO's service](accuracy.md#us-naval-observatory): every name the same |
| the phase of a day | the principal phase in the day, or Rudhyar's sector | USNO for the phases, Rudhyar for the sectors | [USNO's list for 1700–2100](accuracy.md#us-naval-observatory): 19,833 of 19,839 phases on the listed day, the others printed at midnight |
| lunar apogee | mean and osculating elements and sky directions | Simon et al., JPL | [SOFA, Horizons and DE441 comparisons](accuracy.md#lunar-apogee) |

## 2. What "NASA" means here

"NASA" here includes its centers: the Jet Propulsion Laboratory (JPL), which publishes the DE
ephemerides and the Horizons service, and the Goddard Space Flight Center, which publishes the
eclipse canons and the ΔT formula at `eclipse.gsfc.nasa.gov`.

### 2.1 Five relations

They are kept apart because they are easy to blur:

| relation | what it means | results |
|---|---|---|
| **computed from NASA data** | the numbers are evaluated from JPL's ephemeris data, compressed or fitted | the Sun, the planets and five small bodies, and everything built on them (stations, retrograde cycles, planet sign changes) |
| **a published theory with a fit to NASA data** | the library fits the residual of a lunar series against JPL DE441 | the Moon |
| **NASA's formula or definition** | the library implements a published formula or convention | ΔT, greatest eclipse and eclipse type (lunar radius exception in §3.4) |
| **checked against NASA** | JPL or Goddard supplies the reference | DE441 for Sun, Moon and planet positions, a Horizons reconstruction with a DE441 observer for Chiron, direct Horizons output for illumination, apparent size and local pointing, DE441 and NASA's canons for eclipses |
| **other sources** | another authority's standard or a written definition | Earth orientation (IAU), phases, seasons and rise and set (USNO), Lahiri and tithi (India), constellations (IAU) and astrology definitions |

The same position difference can shift event times by different amounts. For example, a body
that grazes the horizon can take a long time to cross it. Section 3 gives separate checks for
each kind of event.

### 2.2 The clock correction ΔT

The Earth's rotation is irregular. The library treats the input clock as UT1 and adds a model
of ΔT (TT − UT1) to obtain the uniform time used for positions. Mean sidereal time uses UT1
directly. The model differs from measured Earth rotation and predicts it for future dates (§5.3).

## 3. Topic by topic

### 3.1 Moon and Sun positions

**What it is.** The Moon's and Sun's positions along the ecliptic (the Sun's yearly path), their
distances and apparent sizes, the angle between them and how much of the Moon is lit. The library
returns the Moon's ecliptic latitude and uses the Sun's latitude internally. It also gives each
body's height above the horizon and compass direction at a place.

**Computed from.**
- The Sun: a series fitted directly to the Sun's apparent position in
  [JPL's DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) over −2000…+3000, with light
  time and aberration included, in the IAU 2006 frame. The fit has 216 frequencies; the
  [VSOP87](https://vizier.cfa.harvard.edu/ftp/cats/6/81/vsop87.txt) Earth theory (Bretagnon and
  Francou, Bureau des Longitudes, Paris, 1988) only supplies the starting frequencies.
- The Moon: the Improved Lunar Ephemeris (1954), derived from E. W. Brown's lunar theory
  ([NASA's account of the lineage](https://eclipse.gsfc.nasa.gov/SEhelp/limb.html)), in the compact
  form of Montenbruck and Pfleger. A fit to the residual against DE441 adds slow terms and 304
  harmonics. The direction is apparent, light time included. The distance is geometric at reception.
- [The generator guide](../tools/sunmoon/README.md) lists the inputs and toolchain for rebuilding
  both fits and comparing them byte for byte.
- Sizes use the [mean lunar radius and nominal solar radius](references.md#positions-calendars-and-eclipses)
  of 1737.4 km (NASA's Moon Fact Sheet) and 695 700 km (IAU 2015 Resolution B3) respectively.
- The lit fraction uses the Sun–Moon–Earth angle, neglecting the Sun's latitude. The
  [bright limb angle](moon-position.md#choosing-an-output) is the position angle of the Sun
  at the Moon, measured from the direction toward the observer's zenith before parallax: the
  horizon-frame form of Meeus's bright-limb angle (*Astronomical Algorithms*, ch. 48).
- Height and compass direction: the observer on the WGS84 ellipsoid at sea level, with the exact
  parallax.

**Checked.** The [position grid](accuracy.md#positions) compares each coordinate at 7 305 001
six-hourly instants with DE441 evaluated independently using the IAU's SOFA software at equal TT.
- Sun longitude differs by 0.01097 / 0.05573″, latitude by 0.00394 / 0.02052″ and distance by
  4.86 / 27.94 km.
- Moon longitude differs by 0.1453 / 1.0973″, latitude by 0.0691 / 0.5409″ and distance by
  0.187 / 1.134 km. Right ascension differs by 0.147 / 1.144″ and declination by 0.078 / 0.677″.

The [local pointing checks](accuracy.md#local-pointing-and-appearance) measure angular separation
on the sky at five sea-level sites from 34° S to 50° N, with TT and UT1 aligned on both sides.

| Comparison | Site-times per body | Moon ″ | Sun ″ |
|---|---:|---:|---:|
| Library against DE441, daily over the full interval | 1 826 251 | 0.161 / 1.123 | 0.0117 / 0.0562 |
| Library against Horizons Q4, full interval | 151 887 | 11.52 / 66.05 | 11.54 / 64.57 |
| Library against Horizons Q4, 1900–2100 subset | 6 106 | 0.301 / 1.016 | 0.258 / 0.809 |
| Independent DE441 calculation against Horizons Q4, full interval | 151 887 | 11.52 / 65.92 | 11.54 / 64.57 |

[JPL Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html) supplies airless azimuth and
elevation directly as quantity 4 (Q4). The control compares the same sites and times. Both the
rotation and the observer model differ from Horizons (§5.2).

On 69 980 samples per quantity over the full interval, the Moon's lit fraction differs from
Horizons Q10 by 0.00168 / 0.00254 percentage points. Against half the Horizons Q13 diameter,
semidiameter differs by 0.0655 / 0.0986″ for the Moon and 0.000148 / 0.000408″ for the Sun.

The [Sun's right ascension and declination](accuracy.md#solar-equatorial-coordinates) at 58,053
instants over the supported era differ by 0.0110 / 0.0533″ and 0.0049 / 0.0275″ from DE441 with SOFA.
Horizons differs by 2.6424 / 3.8297″ and 0.8659 / 2.4773″, nearly all of it because Horizons uses
older axes of date (§5.2).

The [physical phase angle](accuracy.md#physical-lunar-phase-angle), `mdcMoonPhaseAngle`, is
Horizons quantity 43. On 5,136 rows spanning the supported era and two eclipse days it differs by
0.18357 / 0.68647″. Horizons quantity 24 is a different angle, with the aberration for the observer
included, and differs by 14.45264 / 20.98157″. A daily check against DE441 over the full interval,
1,826,251 dates, gives 0.15501 / 1.17083″.

The [parallactic angle](accuracy.md#parallactic-angle-and-geographic-subpoints) uses the Moon's
airless place at the site and the sign convention of SOFA's `iauHd2pa`. On 1,826,251 site-times over
the full interval it differs from DE441 with SOFA by 0.4809 / 434.4011″. Horizons quantity 4 gives
25.212 / 4,655.834″ on 151,887 site-times over the full interval and 0.852 / 37.375″ in 1900–2100.
The large values occur close to the zenith and the nadir, where the angle is very sensitive.

The [subpoints](accuracy.md#parallactic-angle-and-geographic-subpoints) are where the vertical of
the WGS84 ellipsoid [points at the body](references.md). On the same daily grid the directions of
those verticals differ from an independent DE441 solution by 0.1606 / 1.1094″ for the Moon and
0.0117 / 0.0562″ for the Sun.

**The library's own choices.** Height excludes atmospheric refraction. Near new and full moon,
using directions after parallax can change the bright limb angle substantially.

**Not claimed.** At a given clock time, uncertainty in ΔT can also affect the position (§5.3).
Height and direction are for a sea-level observer without terrain.

Functions: `mdcMoonEcliptic`, `mdcSunEcliptic`, `mdcMoonEquatorial`, `mdcSunEquatorial`, `mdcMoonSemidiameter`,
`mdcSunSemidiameter`, `mdcElongation`, `mdcElongationPrecise`, `mdcPhaseInfo`, `mdcEarthshine`,
`mdcMoonBrightLimbAngle`, `mdcMoonHorizontal`, `mdcSunHorizontal`, `mdcMoonPhaseAngle`,
`mdcMoonParallacticAngle`, `mdcSunMoonSubpoints`.

### 3.2 Time and the Earth's orientation

**What it is.** The clock correction ΔT (§2.2), and the slow turning and wobble of the Earth's axis
(precession and nutation) and its rotation (sidereal time), which fix where the equator and the
equinox are at a given date.

**Computed from.**
- ΔT: [Espenak and Meeus's polynomials](https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html),
  published by NASA for −1999…+3000. NASA's page also gives a small correction tied to a different
  lunar theory (ELP-2000/82); this library does not apply it.
- Precession: IAU 2006, in the Fukushima–Williams form the IAU's SOFA uses.
- For positions the library evaluates the 77 IAU 2000B nutation terms with the IERS polynomial
  arguments and the IAU 2006 adjustment. This approximates the full IAU 2006/2000A model.
- The [public nutation](references.md#earth-orientation-and-time) uses IAU 2000B with linear
  arguments. Apparent sidereal time uses the IAU 2006 rotation with this nutation. Mean sidereal
  time uses the IAU 1982 formula on UT1.

**Checked.**
- The [daily IERS C04 comparison](accuracy.md#δt-and-calendar-time) gives ΔT model differences
  of 0.0463 / 0.122 s in 1962–1971 (3 652 days), 0.0569 / 0.165 s in 1972–1999 (10 227 days),
  0.966 / 2.215 s in 2000–2019 (7 305 days) and 4.484 / 6.336 s from 2020 through 2026-11-16
  (2 512 days).
- On the [five-day SOFA grid](accuracy.md#clocks-chart-angles-and-astrology) of 365 251 dates,
  position nutation differs from IAU 2006/2000A by 0.000609 / 0.00329″ in longitude and
  0.000477 / 0.00168″ in obliquity. The reference for `mdcNutation` is SOFA's `iauNut00b`.
- On the daily SOFA grid (1 826 251 Greenwich and 10 957 506 local readings per clock), GMST
  and LMST differ from `iauGmst82` by 0.00000549 / 0.0000259 s. GAST and LAST differ from
  `iauGst06` with 2000B nutation by 0.00000325 / 0.0000101 s. Local references add longitude.
- Against [USNO's sidereal-time service](https://aa.usno.navy.mil/data/siderealtime), 235 936
  readings per clock covering every date in 1800–2050, the largest differences are 0.000270 s
  for apparent time and 0.03641 s for mean time. This comparison cannot identify USNO's
  implementation.

**The library's own choices.** The library uses the same ΔT model throughout (§5.3). It accepts
inputs from −40 through +10 Julian centuries from the engine epoch, inclusive. The lower limit
falls on −2001-12-03 in model TT, slightly before the polynomials' published start. Some core
and astro searches can return an event beyond the input interval, including a preceding new
moon before the lower limit. Planet searches stay within their span. See the
[endpoint rules](api.md#continuation-and-endpoint-rules).

**Not claimed.** The model cannot establish the physical clock time of an event (§5.3).

Functions: `mdcNutation`, `mdcGmst`, `mdcLmst`, `mdcGast`, `mdcLast`.

### 3.3 Moon phases, rise and set, equinoxes and solstices

**What it is.** In the U.S. Naval Observatory's words:
- Phases: *"the phases New Moon, First Quarter, Full Moon, and Last Quarter are defined to occur when
  the excess of the apparent ecliptic (celestial) longitude of the Moon over that of the Sun is 0,
  90, 180, and 270 degrees, respectively"* ([USNO](https://aa.usno.navy.mil/faq/moon_phases)).
- The Moon's age: *"the time counted from New Moon"* ([USNO](https://aa.usno.navy.mil/faq/crescent)).
- Sunrise and sunset: *"the geometric zenith distance of center of the Sun is 90.8333 degrees"*
  ([USNO](https://aa.usno.navy.mil/faq/RST_defs)): the Sun's upper edge on the horizon, with 34′ of
  refraction. Moonrise and moonset: USNO's criterion, with the Moon's distance-dependent size and
  parallax.
- [USNO twilight and transit](https://aa.usno.navy.mil/faq/RST_defs) use the Sun's geometric
  centre altitude and the body's meridian passage. The library generalises the three twilight
  limits to any altitude and includes the opposite meridian and transits below the horizon.
- Equinoxes and solstices: the Sun's longitude at 0°, 90°, 180° and 270°, as USNO computes the seasons.
- Perigee and apogee: IMCCE's [OPALE service](https://opale.imcce.fr/webservices/api.html) lists them as
  the minimum and maximum geometric distances between two bodies, without light time or aberration.
  [NAOJ](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html) defines them as the moments when the Moon
  comes closest to the Earth and is farthest from it.
- Day names: USNO's [one-day service](https://aa.usno.navy.mil/data/api) prints a phase name and a lit
  percent for each civil day. USNO publishes those answers, not the rule behind them.

**Computed from.** These definitions, on the Moon and Sun positions (§3.1) and ΔT (§3.2).

**Checked.**
- Independent DE441 searches with SOFA at equal TT cover all 247 371 principal Moon phases
  (0.282 / 1.847 s) and all 20 001 equinoxes and solstices (0.27 / 1.305 s).
- The same search covers [every multiple of 0.1°](accuracy.md#phase-and-longitude-events) between
  the Moon and the Sun, 509,457 events over the supported times, with 0.283 / 1.698 s.
- A search of DE441 for [every perigee and apogee](accuracy.md#perigee-and-apogee) finds the same
  132,555 events. Perigees differ by 9.22 / 52.64 s and 0.194 / 0.805 km, apogees by 8.54 / 42.64 s and
  0.163 / 0.611 km.
- [IMCCE's list for 1600–2199](accuracy.md#imcce-and-naoj-perigees-and-apogees), printed to 0.1 s,
  gives 9.40 / 48.14 s for perigees and 8.27 / 38.64 s for apogees. NAOJ's long-term tables,
  printed to the minute, give 19.98 / 63.46 s and 19.24 / 55.24 s in 99 years from −1950 to 2950.
- Against [USNO's printed minutes](accuracy.md#us-naval-observatory), the 15,870 astronomical
  twilight crossings in 1700, 2026 and 2100 give 17.35 / 32.78 s. The 549 upper Moon transits
  sampled across 1700–2100 give 17.23 / 31.86 s.
- For the [next and windowed Moon transit searches](accuracy.md#meridian-passages),
  the library refines the apparent meridian crossing on a fixed grid.
  An independent DE441 and SOFA search over 5,000 two-day windows
  across the full interval gives 0.010118 / 0.055527 s for 9,656
  upper passages and 0.010089 / 0.055923 s for 9,666 lower ones.
- The [rise and set checks](accuracy.md#local-events-and-lunar-days) use DE441 with the same
  limb definitions, TT and UT1. One rotating seven-day window per Julian year, with changing
  longitude, gives 665 000 site-days across the latitude groups. At 0°, ±35° and ±55° the RMS
  is 0.00083 s for sunrise and sunset and 0.0122 s for moonrise and moonset. A grazing crossing
  is sensitive to small changes in height. At ±66° and ±68° the worst moonset difference is
  9.009 s in 110 764 events. A separate continuous sweep covers 45° N, 0° longitude (§3.6).
- The [USNO comparison](accuracy.md#us-naval-observatory) subtracts each printed UT minute
  from the unrounded library time. In 1700–2100 the differences are 25.17 / 113.63 s for all
  19 839 phases, 25.15 / 110.31 s for all 1 604 equinoxes and solstices, and 17.81 / 42.77 s
  for 2 121 sampled rises and sets at seven sites. A nearest-minute print alone gives up to
  30 s, or 17.32 s RMS for uniform rounding errors; the clock enters as well (§5.3).
- Paris Observatory's [IMCCE](https://opale.imcce.fr/) prints seconds. Against 9 945 phases in
  1900–2100, with UTC converted to TT, the difference is 0.592 / 2.430 s.
- Against Japan's national almanac ([NAOJ](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html))
  in TT, the differences from printed minutes are 17.32 / 30.74 s for all 120 002 eligible
  solar terms in −2001…2999 and 17.30 / 30.51 s for 14 649 phases in
  [296 sampled annual editions](accuracy.md#naoj-imcce-and-nasa-phases). The annual sample
  for phases and planets includes every year in 1900–2100 and every fiftieth year from −2000
  to 2950. Pluto uses the available standard editions.
- The [windows of another length](accuracy.md#civil-windows-and-lunar-days) use the same search as
  the daily functions. On 142 USNO events in 2024–2027 the differences from the printed minutes are
  17.59 / 33.25 s. All 740 events on New York's days of 23 and 25 hours agree with the daily
  functions.
- [USNO's one-day service](accuracy.md#us-naval-observatory) printed 1,694 day names for dates in
  1700–2100. The library gives the same name every time, and the same percent on all but one day.
- `mdcDayPhase` in its astronomical system [follows USNO's list of phases](accuracy.md#us-naval-observatory)
  on 146,450 of the 146,462 UT days of 1700–2100. The 12 others surround six phases that USNO prints
  at 00:00 and the library puts 4 to 81 seconds earlier.

**The library's own choices.** Phases are taken as seen from the Earth's centre, so a phase instant
is the same everywhere; USNO says phases are location-independent *"for practical purposes"*. The
daily rise and set functions return the first rise and the first set of each day; on the rare
polar days with two of the same kind, the second is not returned. The day name is the library's
reading of USNO's answers: the lit percent at local noon, rounded to a whole number, with 0 new,
100 full, 50 a quarter, otherwise a crescent or a gibbous by whether the Moon is waxing.
The Moon–Sun angle searches extend USNO's definition of the four phases to every other angle.
The library gives the time and the distance of a perigee but no rule for a "supermoon". Published rules
differ and none comes from an authority.
`mdcDayPhase` instead gives a day the name of the principal phase it contains. USNO defines those
phases as instants and calls the crescents and gibbouses intermediate; naming the whole day after
the instant is a convention. [Choosing a phase name](choosing-a-phase.md) lists almanacs and
weather services that use it.

**Not claimed.** Not exact to the second in clock time (§5.3). Rise and set assume standard
refraction and a sea-level horizon; weather and terrain can move the observed instant by more.

Functions: `mdcNextPhaseAfter`, `mdcPhasesInRange`, `mdcMostRecentNewMoon`, `mdcMoonAge`, `mdcPhaseUsno`, `mdcDayPhase`,
`mdcNextMoonElongation`, `mdcMostRecentMoonElongation`, `mdcNextMoonApsis`, `mdcMostRecentMoonApsis`,
`mdcSunRiseSetWindow`, `mdcMoonRiseSetWindow`,
`mdcSunRiseSet`, `mdcMoonRiseSet`, `mdcSunAltitudeCrossings`, `mdcMoonTransit`, `mdcMoonNextRise`,
`mdcNextMoonTransit`, `mdcMoonTransitsWindow`, `mdcNextSunLongitude`, `mdcMostRecentSunLongitude`.

### 3.4 Eclipses

**What it is.** For each lunar and solar eclipse, the instant of greatest eclipse and its type
(total, annular, partial and so on). Lunar details include contacts,
magnitudes, axis distance and local visibility. For solar eclipses a
location gives the contacts, maximum, magnitude and obscuration there.
Local maximum is the closest approach of the two centres. The rule that
[holds it between the contacts](conventions.md) at the very edge of a path is the library's own.

**Computed from.** The library applies the methods of NASA's Five Millennium Canons to its Sun
and Moon positions. For [solar eclipses](https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html) it
tests the shadow cones against the Earth's WGS84 ellipsoid. For
[lunar eclipses](https://eclipse.gsfc.nasa.gov/SEpubs/5MCLE.html) it uses Danjon's enlargement
of the Earth's shadow. The library uses the IAU 1982 ratio of lunar to equatorial Earth radius,
0.2725076. The lunar canon uses 0.2724880. This can change a borderline classification.

**Checked.** The [eclipse comparisons](accuracy.md#eclipses) begin in −1999 and end at the last
peaks in 3000 reachable from supported inputs. They pair events by body and lunation. Timing
figures include pairs whose types differ.

- The independent DE441 search with the canon conventions yields 11 897 solar and
  12 067 lunar pairs, with no missed or extra events. Greatest eclipse at equal TT differs by
  0.306 / 1.512 s for solar and 0.295 / 1.606 s for lunar eclipses. One type differs in each
  series. The solar path on 0985-07-20 is sensitive to lunar range at first contact. On
  1553-07-25 the two lunar radius ratios give partial and penumbral eclipses on the DE441 sky.
- Against NASA's canons, the library pairs 11 896 solar events and 12 062 lunar events. Types
  differ in five solar pairs and four lunar pairs. The library misses one solar event and adds
  one solar and five lunar events. Peak times differ by 109.33 / 358.49 s for solar eclipses
  and 109.48 / 354.05 s for lunar eclipses. The canons use VSOP87 and ELP-2000/82; on the same
  pairs DE441 itself differs from them by 109.32 / 358.47 s (solar) and 109.48 / 353.59 s
  (lunar).
  In 1900–2100 the differences are 0.403 / 1.315 s for 454 solar pairs and 3.572 / 15.605 s
  for 459 lunar pairs.

- The [lunar catalogue comparison](accuracy.md#lunar-eclipse-details) uses the
  same Danjon shadow and lunar radius as the type calculation. For 459 eclipses
  in 1900–2100, the penumbral duration differs by 4.45 / 34.04 s RMS / worst.
  The local flags use the moonrise rule. All 175,551 visibility checks matched
  the order of the next rise and set across the catalogue.
- The [local solar comparison](accuracy.md#local-solar-eclipses) checks the
  separation of the two apparent topocentric centres against USNO and an
  independent projection of NASA's Besselian elements. Raw differences
  for 335 USNO contact and maximum times at sea level in 1999–2026
  give 1.377 / 3.955 s RMS / worst. The library uses the solar canon's
  two lunar radii, and the same airless pointing and sunrise threshold
  as the rest of the library.

Functions: `mdcNextLunarEclipse`, `mdcNextSolarEclipse`, `mdcLunarEclipseDetails`,
`mdcLunarEclipseLocal`, `mdcSolarEclipseLocal`.

### 3.5 Planets and small bodies

**What it is.** Where Mercury–Pluto and the five small bodies appear from the Earth's centre, and the events built
on that: stations (where a planet turns retrograde or direct), retrograde cycles with their shadows,
planet sign changes and exact aspects to the Moon.

**Computed from.**
- [JPL DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) ([Park et al. 2021](https://iopscience.iop.org/article/10.3847/1538-3881/abd414)),
  refitted and packed into 2.1 MB ([linked size](performance.md#linked-size)) for −2000…+3000.
  Light time, the bending of light by the Sun and aberration are applied by the methods of the
  IAU's SOFA, in the same frame as the Sun and Moon.
- Chiron: JPL's orbit solution, from [Horizons](https://ssd-api.jpl.nasa.gov/doc/horizons.html), for
  1600–2500 only.
- Ceres, Pallas, Juno and Vesta use [JPL Horizons solutions](references.md#ephemerides-and-fits)
  48, 74, 144 and 36, the orbits behind its published observer tables.

**Checked.**
- The six-hour DE441 grid with SOFA gives longitude RMS from 0.00202″ (Pluto) to 0.03894″
  (Venus) over 7 305 001 instants per planet. For Chiron, the
  [reference calculation](accuracy.md#positions) reconstructs barycentric emission positions
  from Horizons astrometric directions and ranges, then applies the DE441 observer and SOFA
  reduction. Longitude differs by 0.00123 / 0.00961″ over 164 359 two-day samples in 1600–2500.
- Against DE441 for Mercury–Pluto and the Horizons reconstruction for Chiron, the
  [event sequences](accuracy.md#planets-stations-and-cycles) agree on the kind of station,
  sign entered and direction of crossing. Timing differences are 7.57 / 88.55 s for 92 818
  stations and 2.22 / 281.59 s for 189 170 tropical sign changes. Chiron contributes 1 763
  stations and 543 crossings. Slow motion near a boundary can magnify a timing difference.
- The [passages of twelve longitudes](accuracy.md#planet-longitudes) in the middle of the signs give
  1.25 / 32.58 s for the planets and Chiron away from their stations and 7.73 / 296.89 s within ten days
  of one, over 189 130 passages. For the four asteroids 12 966 passages differ from Horizons' tables,
  in its older ecliptic of date, by 62.26 / 512.39 s and 1 173.30 / 5 810.86 s.
- A search for Sun–planet conjunctions, oppositions and quadratures from the position calls
  gives 0.600 / 9.951 s against DE441 for 134 375 crossings. For these angles the DE441
  reference follows the Horizons occultation convention and suppresses solar light bending
  when the Sun blocks the planet. The library keeps it.
- The [exact Moon aspects](accuracy.md#exact-moon-aspects) match 2,516 crossings derived
  from Horizons quantity 31 over 2026–2027 and five January samples from 1900 to 2100
  to 0.265 / 3.061 s in TT in both search directions.
- In the [four-asteroid comparison](accuracy.md#four-asteroids) with Horizons, 5,259,476
  six-hour longitudes over 1600–2500 give 0.738 / 3.523″. Most of this is Horizons' older ecliptic
  of date. With the library's places turned to it, 0.095 / 2.318″ remain. The 5,510 stations and
  12,957 sign changes give 3.66 / 31.76 s and 77.67 / 1,545.52 s in TT.
- Against [NAOJ's printed TT minutes](accuracy.md#naoj-imcce-and-nasa-phases) in the annual
  sample (§3.3), 7 365 Sun–planet events differ by 21.49 / 633.61 s. The largest difference is at
  the conjunction of Venus behind the Sun on 2016-06-06. The DE441 reference above differs
  from the printed time by 634.38 s. The comparison does not isolate the cause.
- For NAOJ's 4 794 sampled stations the check solves for a reversal in right ascension using
  the library's positions. The difference from the printed TT minutes is 18.20 / 55.63 s.

**The library's own choices.**
- The library defines a station by a reversal in apparent ecliptic longitude. NAOJ uses right
  ascension, which can reverse at a different instant.
- The shadows of a retrograde cycle are an astrological convention: the pre-shadow begins when the
  planet first reaches the position of its later direct station; the post-shadow ends when it passes
  the position of its retrograde station again.
- Every crossing of a sign boundary is its own sign change, so a retrograde loop can cross one
  boundary three times. The same holds for the longitudes a caller passes to `mdcNextPlanetLongitude`:
  the library gives the instants, and which longitudes make a transit is the caller's choice.
- An exact Moon aspect uses the difference of the apparent longitudes in §§3.1 and 3.5.
  Both signs of the requested angle count. Both search directions
  locate the crossing on the same whole-second grid before refining
  its time between adjacent grid points. When the clock repeats a TT
  interval, the library [counts each crossing once](conventions.md#5-planets-module-mdc_planetsh),
  at its earlier engine time. The caller chooses the bodies and angles since
  the library assumes no single definition of a void-of-course Moon.
- `mdcMoonVoidOfCourseInSign` uses that same geometry in a supplied
  half-open sign interval. Treating the whole stay as void when there
  is no selected contact is a library convention. Across 52,760 complete
  stays in the [DE441 comparison windows](accuracy.md#void-of-course-intervals),
  the last body and angle and all 210 empty stays agreed with
  independent sign and contact scans. Different lists can give
  different intervals.

**Not claimed.** Positions from the Earth's centre only; no other asteroids. For Mars–Pluto the
position is DE441's system barycentre (the planet with its moons). Small-body emission and search
times must stay within JPL's 1600–2500 integration.

Functions: `mdcPlanetEcliptic`, `mdcPlanetLongitudeRate`, `mdcNextPlanetStation`,
`mdcNextRetrogradeCycle`, `mdcNextPlanetZodiacIngress`, `mdcNextPlanetLongitude`,
`mdcMostRecentPlanetLongitude`, `mdcMostRecentMoonAspect`, `mdcNextMoonAspect`, `mdcMoonVoidOfCourseInSign`.

### 3.6 Zodiac, houses and other astrology tools

**What it is**, and whose definition:
- **Tropical signs**: twelve 30° divisions of the ecliptic counted from the spring equinox. Ptolemy
  reckons the beginnings of the signs from the equinoxes and solstices (*Tetrabiblos* I.22,
  [Robbins's translation, 1940](http://penelope.uchicago.edu/Thayer/E/Roman/Texts/Ptolemy/Tetrabiblos/1B*.html)).
  A sign change is the instant a body's longitude crosses a boundary.
- **Aspects** compare the shorter arc between two longitudes with a rule angle and an allowed
  deviation (orb). Ptolemy names opposition (180°), trine (120°), quartile or square (90°) and
  sextile (60°) in *Tetrabiblos* I.13. Robbins's note there observes that Ptolemy does not class
  the conjunction as an aspect, though he treats it as one throughout. The library's defaults add
  the conjunction (0°) and the later quintile (72°).
- **The Ascendant, the Midheaven and the houses** use the chart's local apparent rotation.
  It adds longitude to the IAU 2006 Greenwich rotation computed with position nutation.
  The public `mdcLast` uses IAU 2000B nutation (§3.2). Placidus cusps lie where the ecliptic
  meets the lines of equal seasonal hours (Casulleras and Hogendijk, *Suhayl* 11, 2012).
  Porphyry and Whole Sign follow Houlding (*The Houses: Temples of the Sky*, 2006).
  For house membership the library assigns longitudes eastward from
  each supplied cusp up to the next, including only the starting cusp.
- **The Lot of Fortune**, or Pars Fortunae, follows
  [Paulus Alexandrinus, chapter 23](references.md#charts-constellations-and-counting-conventions).
  By day the arc from the Sun to the Moon is added to the Ascendant, and by night the arc from the
  Moon to the Sun. His example has the Sun at 28° Pisces, the Moon at 28° Aquarius and the
  Ascendant at 11° Leo, and gives 11° Cancer for a day birth. The library gives the same.
- **The sidereal zodiac**: the Lahiri ayanamsa as the
  [Indian Astronomical Ephemeris](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php)
  defines it: 23°51′25.53″ at 2000 plus IAU 2006 precession, with nutation.
  Fagan–Bradley has the same form, with the origin that
  [Fagan and Firebrace](references.md#charts-constellations-and-counting-conventions) print on
  p. 13 for 1950.0: a mean ayanamsa of 24°02′31.36″.
  The [Krishnamurti and Raman tables](references.md#charts-constellations-and-counting-conventions)
  define the other two origins. Their annual values take precedence over approximate
  rates. Krishnamurti supplies a rate after 2001. Before his first row the library
  continues IAU 2006 precession. Raman's rate continues both ends of his table.
  Both use the same position nutation as Lahiri.
- **The Moon's node** uses the IERS Conventions 2010 formula plus position nutation for the
  mean node and the Moon's instantaneous orbital plane for the true node.
- **The Moon's apogee** uses [Simon et al. §3.4(b.3)](references.md#charts-constellations-and-counting-conventions)
  for the mean perigee. The paper prints the mean elements twice, for two values of the precession
  rate. Section (b.3) uses 5028.8200″ per century, the closer to the 5028.796195″ of the IAU 2006
  precession in this library, and its node is the IERS polynomial of the mean node above. Section
  (b.2) is for 5029.0966″.
  For the osculating element the library estimates the geometric direction
  by advancing the apparent Moon by one lunar light time, keeping the reception range.
  At first order annual aberration cancels the effect of Earth moving during light travel.
  A fourth-order velocity difference at ±0.1 and ±0.2 day uses fixed axes. The position
  and velocity on the mean ecliptic of date give the node and argument of latitude.
  Subtracting true anomaly gives the argument of perigee. The calculation uses the
  Earth–Moon gravitational parameter in the Horizons element tables.
  For the projected direction, the mean inclination and node come from
  the same section as the mean perigee. The osculating
  direction is opposite the geometric eccentricity vector. Both
  longitudes include the position nutation once.
- **Lunar days**: day 1 begins at the new moon and each later day at local moonrise, until the next
  new moon. This count comes from Russian astrology: P. P. and T. M. Globa, *О чем молчит Луна*
  (1991), p. 7, and P. P. Globa, *Лунная астрология*, 2nd ed. (Мир Урании, 2006,
  ISBN 5-900191-81-8). Other traditions count lunar days differently; `mdcLunarDayNumber`
  implements Globa's, and the Indian tithi is the next item.
- **The tithi** is one of thirty 12° steps of the Moon's elongation from the Sun, numbered from the new
  moon, as the Positional Astronomy Centre's
  [Indian Astronomical Ephemeris](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php)
  prints it in Indian Standard Time: S 1–S 15 for the bright half, K 1–K 14 and K 30 for the dark
  half. The Ephemeris does not say in every paragraph which longitudes it differences. The library
  uses apparent ones, and the printed ends support that: with the observed ΔT,
  [1,018 ends printed for 2024–2026](accuracy.md#tithi-ends-on-the-observed-clock) agree with
  them to 3.508 / 25.081 s, with a mean of 1.159 s. Without the Sun's aberration of about 20″ every
  end would move by the 40 s or so that the Moon needs to cover it.
- **The eight phases** use [Rudhyar's eight 45° sectors](https://www.khaldea.com/rudhyar/astroarticles/lunationguidance.php)
  with [USNO's](https://aa.usno.navy.mil/faq/moon_phases) phase names. The first sector starts
  at new moon. The four principal phases mark alternate boundaries. In its astrological system
  `mdcDayPhase` gives a day the sector that begins in it.

**Checked.**
- The [Lot of Fortune comparison](accuracy.md#lot-of-fortune)
  matched all 365,251 day flags on the full five-day grid against a
  DE441 solar horizon vector. The longitude difference was
  0.14589 / 1.06893″ RMS / worst, with two tropical sign differences.
- The [house checks](accuracy.md#definition-checks) test the geometry with common inputs.
  A separate daily comparison uses horizon and meridian intersections from SOFA IAU 2006/2000A.
  The Midheaven differs by 0.000554 / 0.00321″ across all 12 sampled latitudes (21 915 012
  angles). For the Ascendant, the differences are 0.000771 / 0.00857″ at −55°, −34°, 0°, 27°,
  51° and 55°, and 0.00642 / 4.675″ at ±66.56°, ±70° and ±89.9° (10 957 506 angles per group).
- Against 775 Placidus cusps in J. G. Dalton's *The Spherical Basis of Astrology* (1900), the
  difference is 3.014 / 17.106′ at the printed sidereal times and fixed obliquity 23°27′15″.
  Dalton prints the Ascendant to 1′ and intermediate cusps to 6′.
- The [independent sorted partition](accuracy.md#house-by-longitude)
  agreed on all 11,335,632 assignments over the full interval, including
  longitudes immediately to either side of each cusp. All 4,024 arrays
  with coincident cusps were rejected on the targeted polar grid.
- The [Indian Astronomical Ephemeris](accuracy.md#indian-astronomical-ephemeris) prints true
  Lahiri ayanamsa to 0.1″. All 644 entries in the 2024–2027 issues give 0.957 / 5.416″.
  The last 25 entries of the 2026 issue show an offset absent from the overlapping 2027 issue.
  Excluding this block leaves 619 entries at 0.0295 / 0.0527″.
- [Fagan–Bradley](accuracy.md#faganbradley-offsets): the 201 yearly positions printed in the
  *Primer* for 1800–2000 differ from the library's mean offset by 0.644 / 1.328″. Most of that
  grows steadily away from 1950, because the book's positions move about 0.008″ a year less than
  IAU 2006 precession.
  The offset with nutation differs from the same calculation in SOFA by 6.08×10⁻⁴ / 2.73×10⁻³″
  on 50,001 dates over the full interval.
- [At the annual epochs](accuracy.md#annual-ayanamsas) the library returns the transcribed rows
  of both books to 0.000001″: 162 of Krishnamurti (1840–2001) and 121 of Raman (1880–2000). This
  checks the interpolation, not the tables themselves. Krishnamurti prints whole arcminutes, so his
  values are uncertain by about 30″. Raman's 1932 row lacks a tens digit, which the library
  restores. With the misprint kept, the difference is 109.091 / 1,200.000″.
- Against the same issues' sign-entry times printed to 0.1 minute, 60 Sun entries give
  6.16 / 10.88 s and all 800 timed Moon entries give 4 386 / 52 706 s. The 789 Moon entries
  within one minute of DE441 give 5.67 / 14.06 s. The other eleven differ by hours from DE441 too.
- The same issues print tithi endings to 0.1 minute. Of the 1,416 first ends on
  sunrise days, 1,415 give −4.70 s mean and 5.75 / 20.40 s, library minus print.
  The mean moves from −3.74 s in 2024 to −5.52 s in 2027.
  One print names a tithi that the library ends 3,604.8 s earlier.
  [Additional comparisons](accuracy.md#additional-tithi-comparisons) cover
  parenthesised second ends, all printed ends from the 2018–2022 archive
  and a page of whole-minute times in the English *Rashtriya Panchang*.
- On the five-day grid (365 250 samples), the mean node differs from SOFA's mean node plus
  nutation by 0.000608 / 0.00330″ and the true node from DE441's orbital plane by 1.356 / 8.653″.
- [Apogee longitude](accuracy.md#lunar-apogee) on the same full grid gives 0.000608 / 0.003297″
  for the mean against SOFA and 7.989 / 51.309″ for the osculating element against DE441.
  Against 1,001 Horizons element rows in 1600–2500 the latter gives 7.223 / 30.424″.
- [Projected apogee direction](accuracy.md#projected-apogee-directions)
  over 365,250 five-day samples gives 0.0006065 / 0.0032948″ in separation
  for the mean orbit against the independent SOFA construction and
  7.9900 / 51.3061″ for the osculating orbit against DE441.
- Against [DE441 crossings at equal TT](accuracy.md#phase-and-longitude-events), tropical sign
  changes give 0.27 / 1.305 s for the Sun (60 001) and 0.26 / 1.632 s for the Moon (802 112).
  Sidereal changes give 0.266 / 1.299 s for the Sun (59 999) and 0.262 / 1.701 s for the Moon
  (802 110).
- In the continuous DE441 sweep at 45° N, 0° longitude, 1 826 221 lunar-day starts give
  0.05675 / 1.847 s. Of 95 000 day numbers sampled at the midpoints of the weeks in §3.3, one
  differs. DE441 puts a moonrise 0.254 s after new moon and the library puts it 0.029 s before.
- All 365 251 default aspect decisions on a five-day grid match independent shorter-arc checks
  on the same Sun and Moon longitudes. The 121 995 matching aspects give signed orb differences
  of 3.70×10⁻¹¹ / 9.16×10⁻¹¹″.
- All 494 741 boundaries of the eight 45° sectors give 0.284 / 1.847 s against DE441 at equal TT.
- [Previous Moon crossings](accuracy.md#most-recent-moon-crossings) reverse the same searches. In
  1900–2100 the Moon of Horizons is at most 0.8128″ from the tropical or sidereal sign boundary at
  the returned times. [Previous Sun crossings](accuracy.md#previous-sun-crossings) over the full
  interval give 0.2659 / 1.3046 s against DE441 for 60,001 tropical events, and the four sidereal
  models have 59,999 events each.
- [Fagan–Bradley Moon crossings](accuracy.md#faganbradley-moon-crossings) give 0.2615 / 1.7084 s
  against DE441 for 802,110 crossings in either direction.
- [Complete lunar days](accuracy.md#civil-windows-and-lunar-days): all 25,107 starts and ends in the
  five-year sample agree with a walk of successive day starts, also across windows without a
  moonrise. A [continuous walk](accuracy.md#local-events-and-lunar-days) at 45° N, 0° longitude
  matches 1,826,212 boundaries of DE441 at 0.05675 / 1.847 s.
- [Signs and sign stays](accuracy.md#zodiac-position) in all six zodiacs: at 5,001 annual instants
  every sign agrees with an independent classification of DE441 longitudes. In the
  [sampled windows](accuracy.md#complete-sign-intervals) the exits from the 13 signs differ from
  DE441 by 0.2479 / 1.1952 s for 17,381 Moon exits and 0.2695 / 0.9949 s for 1,300 Sun exits.

**The library's own choices**, where no authority decides:
- The default orbs (10° for the conjunction and opposition, 8° trine, 5° square, 6° sextile, 1°
  quintile). Callers can pass their own aspects and orbs ([api.md](api.md)).
- An aspect qualifies when the shorter arc differs from the rule angle by at most the orb
  plus 10⁻¹² rad, without rounding to whole degrees. The closest rule wins. The first wins
  a tie within 10⁻¹² rad ([aspect rules](api.md#astro-module)).
- The Ascendant is always the ecliptic's intersection with the eastern horizon, also inside the
  polar circles. The library takes the cross product of the ecliptic pole and the zenith.
  It reverses that direction if its eastward projection is negative. If the ecliptic and horizon
  coincide, it uses the Midheaven longitude plus 90°.
- At absolute latitudes of 90° minus the true obliquity or higher, part of the ecliptic never
  rises or sets and Placidus is undefined. The library returns Porphyry cusps there and reports
  the system used.
- Sidereal positions use the true ayanamsa, nutation included, consistently with the positions.

**Not claimed.** No other house systems or ayanamsas.

Functions: `mdcChartAngles`, `mdcHouseCusps`, `mdcHouseOfLongitude`, `mdcParsFortunae`,
`mdcAyanamsa`, `mdcMoonNode`, `mdcMoonApogee`,
`mdcMoonApogeeEcliptic`, `mdcNextZodiacIngress`,
`mdcMostRecentMoonLongitude`, `mdcMostRecentMoonLongitudeSidereal`, `mdcLunarDayBounds`, `mdcLunarDayInterval`,
`mdcNextMoonLongitude`, `mdcNextSunLongitudeSidereal`, `mdcMostRecentSunLongitudeSidereal`,
`mdcNextMoonLongitudeSidereal`, `mdcAspects`,
`mdcLunarDayNumber`, `mdcNextLunarDayStart`, `mdcPhaseOctant`, `mdcNextOctantAfter`, `mdcTithi`,
`mdcZodiacPosition`, `mdcMoonSignBounds`, `mdcSunSignBounds`.

### 3.7 Constellations and the 13-sign zodiac

**What it is.** Which of the 88 constellations a position lies in, by the boundaries the IAU adopted
in 1928; and a 13-sign zodiac of the constellations the Sun's path crosses, Ophiuchus included.

**Computed from.** The IAU boundaries (published by Delporte, 1930, as lines of constant right
ascension and declination on the sky of 1875), in [Roman's table and method](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/ReadMe)
(1987, CDS catalogue VI/42), the published way to find the constellation of a position. Positions
are moved to 1875 with the IAU 2006 precession.

**Checked.**
- The [lookup tests](../tests/astro_constellations_tests.cpp) check all eight of Roman's worked
  examples, interpreting the supplied directions in the mean equator and equinox of B1950.
- The [generator](../tools/constellations/README.md) samples both sides of each retained
  segment at its midpoint in Davenhall and Leggett's B1875 polygons (CDS VI/49). Roman's
  lookup assigns exactly one sample to the named constellation at each checked midpoint.
  The check skips repeated points and the extra line inside Octans that closes its polygon.
- For 474 838 sign starts sampled every 50 days, the difference from catalogue boundaries
  rotated with SOFA is 0.000607 / 0.00305″. All 73 052 supplied DE441 Sun and Moon directions
  give the same constellation as Roman's catalogue.
- Independent [sign-change searches](accuracy.md#phase-and-longitude-events) at equal TT find
  when the ecliptic point at the DE441 longitude crosses a B1875 boundary rotated with SOFA.
  The differences are 0.27 / 1.310 s for the Sun (64 999 crossings) and 0.26 / 1.698 s for the
  Moon (868 954 crossings).
- Backwards, the [previous Sun crossings](accuracy.md#previous-sun-crossings) give
  0.2682 / 1.3096 s for the same 64,999 crossings. For 34,931
  [previous Moon crossings](accuracy.md#most-recent-moon-crossings) in 1900–2100 the Moon of
  Horizons is 0.1623 / 0.8126″ from the boundary at the returned times.

**The library's own choices.**
- For every body, `mdcZodiacConstellation` looks up the point at the body's longitude and zero
  ecliptic latitude. `mdcConstellation` uses both longitude and latitude. Near a boundary even
  the Sun's small latitude can put its full direction in a different constellation.
- The signs are fixed to the stars, so their positions in the tropical zodiac move about 1.4° a
  century. They are unequal, 6° to 44° wide.

**Not claimed.** The library does not model the historical FK4 frame of the B1875 boundaries
separately.

Functions: `mdcConstellation`, `mdcZodiacConstellation`, `mdcZodiacConstellationStarts`,
`mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation`,
`mdcMostRecentMoonZodiacConstellation`, `mdcMostRecentSunZodiacConstellation`.

## 4. Statements that are accurate, and statements that are not

**Accurate**, each with what it rests on:

1. "On the full six-hour grid at equal TT, longitude RMS against NASA JPL's DE441 is 0.01097″
   for the Sun, 0.1453″ for the Moon and 0.00202–0.03894″ for Mercury through Pluto." — §3.1, §3.5.
2. "The Sun and planets use DE441 data. The five small bodies use JPL Horizons for 1600–2500. The Moon uses
   a lunar series with a fit to the residual against JPL DE441." — §2.1, §3.5.
3. "At equal TT over the full interval, the largest differences from DE441 are 1.847 s for
   principal Moon phases and 1.305 s for equinoxes and solstices." — §3.3.
4. "The library uses NASA's ΔT polynomials and eclipse methods. For lunar eclipses it uses the
   IAU 1982 lunar radius ratio 0.2725076 in place of the canon's 0.2724880." — §3.2, §3.4.
5. "From −1999 through the reachable peaks in 3000, all eclipses in the independent DE441 search
   pair with a library event. One solar and one lunar classification differ." — §3.4.
6. "Built on the published data and standards of NASA JPL, NASA Goddard, the U.S. Naval
   Observatory, the IAU and IERS, and the Indian Astronomical Ephemeris." — §1.
7. "Every principal Moon phase of 1900–2100 is within a minute of the time NASA prints." The largest
   of the 9,945 differences is 47.85 s ([comparison](accuracy.md#naoj-imcce-and-nasa-phases)).

**Not accurate**, and why:

- "Everything is calculated from NASA data or with NASA's algorithms." The library uses IAU
  standards for Earth orientation, USNO definitions for phases and rise and set, and the sources
  in §3.6 for astrology.
- "The Moon and Sun are JPL's tables" or "interpolated from JPL tables". Both use fits (§5.1).
- "Uses NASA's Moon formula." The library evaluates a Brown-based lunar series with a fit to
  the residual against JPL DE441 (§5.1).
- "NASA-endorsed", "NASA-certified" or "NASA-approved". Use of published data and standards
  does not imply endorsement, certification or approval.
- "Exact to the second" for times on a clock, or an accuracy figure without its comparison.
  Clock times depend on the ΔT model (§5.3) and published tables vary in precision.

## 5. Questions a careful reader asks

### 5.1 Why fit the Moon and Sun to JPL's tables?

The fits let the core calculate positions offline from compact series. The
[linked size measurements](performance.md#linked-size) include both fits and the rest of the core.
They give the native section totals and WebAssembly file size separately.

JPL's DE441 provides the numerical reference for both fits. The library fits the Sun directly
and fits the residual of the Moon's series (§3.1). NASA's
[eclipse canons](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html) use a different pair of
models, VSOP87 for the Sun and ELP-2000/82 for the Moon. VSOP87's constants of integration were
themselves fitted to JPL's DE200
([VSOP87 README](https://vizier.cfa.harvard.edu/ftp/cats/6/81/vsop87.txt)).

### 5.2 How do the IAU standards relate to JPL's positions?

DE441 is tied to ICRF3, the frame the IAU adopts ([Park et al. 2021](references.md)). The
library uses IAU precession, nutation and rotation to express positions in the sky of date
and at a local horizon. The [IERS Conventions and IAU SOFA](references.md#earth-orientation-and-time)
give the methods and reference calculations. The chart uses position nutation for its meridian,
which differs from SOFA's 2000B local apparent angle by 0.231 / 0.844″
([measured](accuracy.md#clocks-chart-angles-and-astrology)).
The public apparent clock uses IAU 2000B nutation, and the mean clock uses IAU 1982 (§3.2).

The [Horizons manual](https://ssd.jpl.nasa.gov/horizons/manual.html) describes an IAU76/80
precession and nutation model with modern Earth orientation data for its true-of-date frame.
The independent DE441 calculation uses IAU 2006/2000A. The local observer models also differ.
The full-interval control and the 1900–2100 subset in §3.1 cannot separate these effects.

### 5.3 How does the ΔT model affect a clock time?

The Espenak–Meeus polynomials supply a single conversion between UT1 and TT across the input
interval, including dates without observations. Future Earth rotation is unknown. The daily
IERS comparison in §3.2 measures how the model differs from observations where they overlap.

For an event at fixed TT, overestimating ΔT gives an earlier UT1. For a position at fixed UT1,
it gives a later TT, so the change in longitude depends on the body's motion. Only comparisons
at equal TT remove this clock difference. Comparisons with printed UT minutes retain it.

USNO does not publish the effective ΔT for its phase tables. Subtracting the printed UT minute
from the unrounded library time gives [these phase differences](accuracy.md#δt-and-calendar-time).

| Period | Phases | RMS s | Worst s |
|---|---:|---:|---:|
| 2000–2055 | 2 770 | 17.53 | 36.57 |
| 2056–2100 | 2 227 | 53.04 | 113.63 |

Even in the first period the largest difference exceeds half a minute. Substituting DE441 on
the same clock gives 52.99 / 113.65 s in the second period. These comparisons cannot identify
the formula behind the printed times.

## 6. Where the code came from

The [Sun and Moon generator guide](../tools/sunmoon/README.md#inputs) gives the SHA-256
digests of all three downloads. The four generated headers print only the DE441 slice digest.

- **Sun.** `solar_fit.inc` holds the direct fit to the DE441 Sun using SOFA for the reference
  calculation. VSOP87B Earth terms supply starting frequencies only.
- **Moon.** The library combines its [lunar series](../src/moon/lunar_series.cpp) with a fit
  to the residual against JPL DE441. The generator uses SOFA for the reference and writes the
  fit to `lunar_fit.inc`.
- **Position nutation.** The generator derives the angle differences and indices in `terms.inc`
  from the multipliers in [nutation2000b.cpp](../src/math/nutation2000b.cpp). The 77-row
  IAU 2000B table comes from USNO's NOVAS.
- **Horizon rotation.** `origins.inc` fits SOFA's Greenwich apparent sidereal time minus the
  Earth rotation angle on the solar grid, using nutation and the lunar node.
- **Apparent sidereal time.** [sidereal.cpp](../src/astro/sidereal.cpp) includes data extracted
  from [IERS Conventions 2010](https://www.iers.org/iers/en/publications/technicalnotes/tn36), Table 5.2d
  ([complete table, archived copy](https://web.archive.org/web/20240920231636/https://iers-conventions.obspm.fr/content/chapter5/additional_info/tab5.2d.txt)),
  for the non-polynomial part of `s + XY/2` in the celestial intermediate origin calculation.
- **The planet and small-body data** are generated by [`tools/planets/`](../tools/planets/README.md) from
  JPL's files; each generated file names its source and the SHA-256 of what was read.
- **The constellation boundaries** are generated by [`tools/constellations/`](../tools/constellations/README.md)
  from the CDS catalogues named in §3.7; the tool pins the SHA-256 of each file it reads.
- Licences and data credits: [third-party notices](../THIRD_PARTY_NOTICES.md).
