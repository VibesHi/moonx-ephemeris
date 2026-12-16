# Sources: where every result comes from, and what is NASA's

This page is for anyone checking a public statement about this library: a reader, a reviewer or an
AI agent. For every result it names what the result is computed from, the authority whose data or
method stands behind it (with a link), what part of it, if any, is NASA's, and what it was checked
against.

- **Version:** 3.3.0. **Sources read:** 2026-12-03, unless a line says otherwise.
- **Figures** are copied from [accuracy.md](accuracy.md) and the provenance notes in
  [`_analysis/19-data-provenance/`](../_analysis/19-data-provenance/README.md), each with its era and
  comparison method, as [conventions.md](conventions.md) §4–§5 require. accuracy.md holds the
  measurements: if a figure here differs from it, this page is stale.
- **"NASA"** here includes its centers: the Jet Propulsion Laboratory (JPL), which publishes the DE
  ephemerides and the Horizons service, and the Goddard Space Flight Center, which publishes the
  eclipse canons and the ΔT formulas at `eclipse.gsfc.nasa.gov`.

## 1. The short answer

The library does not take everything from NASA, and does not claim to. It computes with the
published method of whichever authority defines each quantity, and checks the result against that
authority's own output:

| quantity | computed from | authority |
|---|---|---|
| planets Mercury–Pluto, Chiron | **NASA JPL's data** (DE441; JPL's orbit solution for Chiron), compressed | NASA JPL |
| Moon and Sun positions | published theories of motion (the Improved Lunar Ephemeris of 1954, from Brown's lunar theory; VSOP87), **with their constants fitted to NASA JPL's DE441** | U.S. Naval Observatory's Nautical Almanac Office; Bureau des Longitudes, Paris; NASA JPL's DE441 for the fit |
| Earth-rotation clock correction (ΔT) | **NASA's formula** (Espenak and Meeus) | NASA Goddard |
| eclipses | **NASA's definitions** (Five Millennium Canons) | NASA Goddard |
| Earth's orientation: precession, nutation, sidereal time | IAU standards | International Astronomical Union, IERS |
| phase, rise, set and season times | event definitions of the U.S. Naval Observatory, checked against its tables | USNO (U.S. Navy, not NASA) |
| sidereal zodiac (Lahiri) | the Indian Astronomical Ephemeris's definition | Positional Astronomy Centre, India |
| houses, aspects, lunar days, the eight phase sectors, tropical sign boundaries | written definitions (astrology or geometry) | none publishes these as data |

## 2. What "NASA" means for each result

Five different relations, kept apart because they are easy to blur:

| relation | what it means | results |
|---|---|---|
| **computed from NASA data** | the numbers are evaluated from JPL's ephemeris data | planet and Chiron positions, and everything built on them (stations, retrograde cycles, planet sign changes) |
| **NASA's formula or definition** | NASA published the formula or definition; this library implements it | ΔT; greatest eclipse and eclipse type |
| **published theory, fitted to NASA data** | an established theory of motion from another institution, with its constants fitted to JPL DE441 (§5 explains why this is standard practice) | Moon and Sun positions, and everything built on them: phases, rise and set, lit fraction, Moon sign changes, eclipses, the true node |
| **checked against NASA** | NASA's output is the test. This makes nothing NASA's method | Moon and Sun positions, sizes, lit fraction and elongation (JPL Horizons); eclipses (NASA canons); planets (Horizons) |
| **not NASA** | another authority's standard, or a convention | Earth orientation (IAU); event definitions (USNO); Lahiri (India); astrology conventions |

Everything that takes a clock time (UTC) also goes through NASA's ΔT formula, except mean sidereal
time (`mdcGmst`, `mdcLmst`), which uses the clock time directly.

## 3. Statements that are accurate, and statements that are not

**Accurate**, each with what it rests on:

1. "Planet and Chiron positions are computed from NASA JPL data (the DE441 ephemeris; JPL's orbit
   solution for Chiron)." — §4.6. The data file names its JPL source file and the SHA-256 of the
   record range extracted from it (`src/planets/planet_data.cpp`).
2. "The Moon's and the Sun's positions come from established theories of motion fitted to NASA
   JPL's DE441; their ecliptic longitudes agree with NASA JPL Horizons to about one arcsecond RMS: 0.8″ and 0.6″ over 2020–2030, at most 1.3″ RMS
   in any century 1700–2300, compared at the same Terrestrial Time." — §4.1. At a clock time, ΔT adds
   to this (§7).
3. "The Earth-rotation correction (ΔT) and the eclipse definitions are NASA's." — §4.2, §4.5.
4. "Eclipse times agree with NASA's Five Millennium Canons within 16 s over 1900–2100 (RMS 4 s
   lunar, 2 s solar), compared in Terrestrial Time; all 457 lunar and 451 of 452 solar eclipses are
   found." — §4.5.
5. "Moon phase times match the U.S. Naval Observatory's printed minute for 93 % of phases over
   2020–2030, and all of those are within one minute." — §4.3.
6. "Built on the published data and methods of NASA JPL, NASA Goddard, the U.S. Naval Observatory,
   the IAU and IERS, the Bureau des Longitudes (Paris), and the Indian Astronomical Ephemeris." — §1.

**Not accurate**, and why:

- "Everything is calculated from NASA data or with NASA's algorithms." Only the planets and Chiron
  are computed from NASA data, and only ΔT and the eclipse definitions are NASA's formulas. The Moon
  and Sun are established theories from other institutions, fitted to JPL data; the Earth's
  orientation is IAU; the event definitions are USNO's.
- "The Moon and Sun are computed from NASA JPL data" or "interpolated from JPL tables". They are
  not. §5 explains why, with the measured cost.
- "Uses NASA's Moon formula." NASA has no Moon formula of its own: JPL's Moon is its DE tables, and
  NASA's eclipse canons use ELP-2000/82, a Paris theory (§5).
- "NASA-endorsed", "NASA-certified" or "NASA-approved". No agency named on this page endorses,
  certifies or approves this library.
- "Exact to the second" for event times, or an arcsecond figure with no era. See
  [conventions.md](conventions.md) §4: event times carry the ΔT prediction, and accuracy depends on
  the era.

## 4. Result by result

"RMS" is the typical (root-mean-square) difference, "worst" the largest. **RAW** = our instant minus
the authority's printed instant; **ROUNDED** = ours rounded to the minute first, which is what
"minute-exact" counts. "Same Terrestrial Time" means both sides are compared at the same uniform
time, so ΔT is left out and the figure describes the position alone.

### 4.1 Moon and Sun positions

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| Moon's ecliptic longitude, latitude, distance (`mdcMoonEcliptic`) | the Improved Lunar Ephemeris (1954), derived from E. W. Brown's lunar theory ([NASA's account of the lineage](https://eclipse.gsfc.nasa.gov/SEhelp/limb.html)), in the compact form of Montenbruck and Pfleger as the code's upstream states; plus 17 constants fitted to DE441 | fitted to JPL DE441 | [JPL Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html), same Terrestrial Time: longitude RMS 0.8″ (2020–2030), worst 4.4″ (1700–2300). Distance against [DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html): RMS 10.6 km in every era −2000…+3000 |
| Sun's ecliptic longitude and distance (`mdcSunEcliptic`) | [VSOP87](https://vizier.cfa.harvard.edu/ftp/cats/6/81/vsop87.txt) (Bretagnon and Francou, Bureau des Longitudes, Paris, 1988; itself fitted to JPL's DE200), Earth series shortened to 51 terms; plus 11 rows fitted to DE441; light time applied | fitted to JPL DE441 | Horizons, same Terrestrial Time: RMS 0.6″ (2020–2030), worst 3.4″ (1700–2300). [USNO](https://aa.usno.navy.mil/data/api) 2026 equinoxes and solstices: within 1.6″ |
| Moon's right ascension and declination (`mdcMoonEquatorial`) | the ecliptic position (true of date), turned to the equator with the mean obliquity (IAU 1980), so without the nutation in obliquity | through the position | Horizons, 1700–2300: RMS 1.4″ and 4.5″, worst 9.9″, mostly the nutation in obliquity left out ([accuracy.md](accuracy.md) §5.2) |
| apparent sizes (`mdcMoonSemidiameter`, `mdcSunSemidiameter`) | the radii JPL Horizons also uses (Moon 1737.4 km; Sun 695 700 km, [IAU 2015 Resolution B3](https://arxiv.org/html/1510.07674v1)) at the distances above | through the distances | Horizons angular diameters, daily 2020–2030: RMS 0.14″ (Moon), 0.008″ (Sun) |
| height and compass direction (`mdcMoonHorizontal`, `mdcSunHorizontal`) | the positions above, sidereal time, and for the Moon a spherical-Earth parallax correction (the Sun's 8.8″ parallax is not applied) | through the positions and ΔT | Horizons, three places from the equator to 70° N, 2026: height RMS 0.45′–1.45′, direction 1.7′–3.2′ |
| Moon–Sun angle (`mdcElongation`, `mdcElongationPrecise`) | the two positions; USNO's definition of elongation | through the positions | Horizons, daily 2020–2030: RMS 1.0″, worst 5.4″ |

The fitted constants come from this repository's own least-squares fits to DE441 (`tests/gen_de441_moon.cpp`,
`tests/gen_de441_earth.py`; [references.md](references.md) §2). Checked on 1 442 DE441 dates the
fit never saw, 1700–2300: Moon longitude RMS 0.9–1.3″ depending on the era. Over the whole domain
the drift is reduced, not gone: at most 2.3″ RMS for the Moon in any 500 years, 2.4″ for the Sun in
−2000…−1000 ([accuracy.md](accuracy.md) §1).

### 4.2 Time and the Earth's orientation

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| ΔT, the Earth-rotation clock correction (inside every function that takes a clock time, except mean sidereal time) | [Espenak and Meeus's polynomials](https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html), published by NASA for −1999…+3000. NASA's page also gives a small correction tied to the ELP-2000/82 Moon; this library does not apply it (−0.065 s in 2026) | **NASA's formula** | the observed values NASA tabulates for 1955–2005 (from the Astronomical Almanac; the data the formula was built from): within 0.10 s. Today's TT − UTC, 69.184 s from the [IERS leap-second count](https://datacenter.iers.org/data/latestVersion/16_BULLETIN_C16.txt) (true ΔT differs from it by under 0.9 s): the formula reads 5.87 s higher in 2026 (§7) |
| precession and nutation inside the Moon and Sun | IAU 2006 precession; IAU 2000B nutation, its 5 largest terms ([IERS Conventions 2010, ch. 5](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf); [USNO Circular 179](https://aa.usno.navy.mil/downloads/Circular_179.pdf)) | none (§6) | coefficients equal the published ones; the 5-term cut costs RMS 0.08″, worst 0.27″, against the full IAU 2000B (77 terms) |
| mean sidereal time (`mdcGmst`, `mdcLmst`) | the IAU 1982 formula, on the clock time | none | [USNO's sidereal-time service](https://aa.usno.navy.mil/data/siderealtime), 41 instants 1800–2050: worst 0.036 s |
| nutation (`mdcNutation`) | the full IAU 2000B (its table as in USNO's NOVAS) | none | IAU [SOFA](https://www.iausofa.org/2023-10-11c), 731 dates −2000…+3000: equal to rounding |
| apparent sidereal time (`mdcGast`, `mdcLast`) | IAU 2006 / IERS Conventions 2010 (GAST = ERA − EO), by SOFA's procedure, with IAU 2000B nutation | none | USNO, 41 instants 1800–2050: worst 0.00017 s. SOFA's `iauGst06a` (IAU 2000A): within 0.016″ over 1500–2500, the 2000B-versus-2000A difference |

### 4.3 Moon events

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| new moon, quarters, full moon (`mdcNextPhaseAfter`, `mdcPhasesInRange`) | [USNO's definition](https://aa.usno.navy.mil/faq/moon_phases): the Moon's ecliptic longitude 0°, 90°, 180°, 270° ahead of the Sun's | through the positions and ΔT | USNO, 545 phases 2020–2030: ROUNDED 93.0 % minute-exact (507), all within ±1 min; RAW RMS 18 s, worst 38 s. Further out agreement falls as the ΔT predictions part: about 31 % minute-exact in 2070, none in 2100 ([accuracy.md](accuracy.md) §5.1) |
| latest new moon, Moon's age (`mdcMostRecentNewMoon`, `mdcMoonAge`) | time since the actual new moon (USNO's meaning of age) | through the positions and ΔT | USNO, 136 new moons 2020–2030: RAW worst 35 s |
| lit fraction, earthshine (`mdcPhaseInfo`, `mdcEarthshine`) | the Sun–Moon–Earth angle from the two positions | through the positions | Horizons lit fraction, 1700–2300: RMS 0.0017, worst 0.0031 percentage points |
| direction of the lit edge (`mdcMoonBrightLimbAngle`) | the formula of [Taylor et al. 2011](https://webarchive.library.unt.edu/web/20161018231417id_/http://aa.usno.navy.mil/publications/reports/Tayloretal2011.pdf) (USNO and HM Nautical Almanac Office) on the two positions | through the positions | checked as an identity with that formula; no published values were compared |
| rise and set (`mdcSunRiseSet`, `mdcMoonRiseSet`, `mdcMoonNextRise`) | [USNO's definitions](https://aa.usno.navy.mil/faq/RST_defs): upper edge on the horizon, 34′ refraction; for the Moon, their topocentric equivalent | through the positions and ΔT | USNO, the test suite's grid (5 places up to 70° N, 2024–2027): RAW worst 32 s. A wider sample pulled for the provenance notes (1 049 events, 11 places up to 78° N, 1850–2090): RAW RMS 17 s, worst 38 s; no disagreement on whether an event happens |
| Moon sign changes (`mdcNextZodiacIngress`) and crossings of a chosen longitude (`mdcNextMoonLongitude`) | the tropical zodiac: the longitude from the spring equinox crossing each 30° (or the target) | through the positions and ΔT | no authority publishes Moon sign changes ([conventions.md](conventions.md) §2), so there is no official list to compare with. A one-off check in the provenance notes, not in the test suite: 442 of the 1 766 crossings of 2020–2030 found in JPL Horizons' longitudes, same Terrestrial Time, RMS 1.4 s, worst 5.1 s |
| lunar days (`mdcLunarDayNumber`, `mdcNextLunarDayStart`), eight-phase index (`mdcPhaseOctant`, `mdcNextOctantAfter`) | conventions: day 1 at new moon, a new day at each moonrise; eight 45° sectors (names [USNO's](https://aa.usno.navy.mil/faq/moon_phases), sectors [Rudhyar's, 1951](https://www.khaldea.com/rudhyar/astroarticles/lunationguidance.php)) | through the positions and ΔT | no authority publishes them; their inputs are checked above |

### 4.4 Astrology tools

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| Ascendant, Midheaven, houses (`mdcChartAngles`, `mdcHouseCusps`: Placidus, Porphyry, Whole Sign) | the definitions ([Robert Hand on house division](https://library.keplercollege.org/wp-content/uploads/2022/01/WarburgPresentationfeb2007.pdf)) on apparent sidereal time | none | the definitions, exact to rounding; Swiss Ephemeris as a cross-check only, 1850–2050: within 0.034″ |
| Lahiri ayanamsa (`mdcAyanamsa`) | the [Indian Astronomical Ephemeris](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php)'s definition: 23°51′25.53″ at 2000 plus IAU 2006 precession | none | its 2026 and 2027 tables: RMS 0.03″, worst 0.05″ (they print 0.1″) |
| Moon's node (`mdcMoonNode`) | mean: the IERS Conventions 2010 formula; true: the Moon's osculating orbit, from its position and motion | true node: through the Moon's position | mean: identical to SOFA. True: JPL DE441, 42 577 dates −2000…+3000, RMS 5.3″, worst 20″ |
| equinoxes, solstices, Sun sign changes (`mdcNextSunLongitude`) | the Sun's longitude reaching the target (USNO's definition for the seasons) | through the Sun and ΔT | [USNO seasons](https://aa.usno.navy.mil/data/api), 1 604 events 1700–2100: ROUNDED 74.3 % minute-exact; RAW RMS 28 s, worst 140 s (2097, where the ΔT predictions part, §7) |
| sidereal sign changes (`mdcNextSunLongitudeSidereal`, `mdcNextMoonLongitudeSidereal`) | the same searches minus the ayanamsa | through the positions and ΔT | the definition; the Indian ephemeris's printed times are not yet compared |
| aspects (`mdcAspects`) | the definition of an orb | none | no authority publishes aspects |
| constellation of a position, 13-sign zodiac by constellation, and the Sun's and Moon's changes of sign in it (`mdcConstellation`, `mdcZodiacConstellation`, `mdcZodiacConstellationStarts`, `mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation`; not yet released) | the IAU boundaries (Delporte 1930, equinox 1875) in [Roman's table and method](https://vizier.cfa.harvard.edu/ftp/cats/6/42/ReadMe) (1987, CDS VI/42), each value restored to Delporte's whole second or arcminute; IAU 2006 precession to 1875 | none | Roman's eight worked examples: all eight. [Davenhall and Leggett's boundaries](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/ReadMe) (CDS VI/49), an independent digitization: every 1875 boundary segment agrees; their year-2000 boundaries, converted with other software: the 13 zodiac starts within 0.64″ ([conventions.md](conventions.md) §2, [accuracy.md](accuracy.md) §11) |

### 4.5 Eclipses

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| lunar and solar eclipses: time of greatest eclipse and type (`mdcNextLunarEclipse`, `mdcNextSolarEclipse`) | the definitions of NASA's Five Millennium Canons ([lunar](https://eclipse.gsfc.nasa.gov/SEpubs/5MCLE.html), [solar](https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html)), on this library's Moon and Sun | **NASA's definitions** | the canons, 1900–2100, compared in Terrestrial Time: all 457 lunar and 451 of 452 solar eclipses found (the missing one is a grazing partial, 1935-01-05); time RMS 4 s and worst 16 s (lunar), RMS 2 s and worst 6.5 s (solar). Type, all 5 000 years: 99.96 % (lunar) and 99.94 % (solar) of the eclipses both list |

Before about 500 AD the canons' times run up to about 6 minutes earlier than this library's. The
canons were computed on VSOP87 and ELP-2000/82, not DE441: on the two lunar eclipses of the 1990s BC
checked against DE441's own greatest eclipse, this library is within 10 s and the canons 338–351 s
([accuracy.md](accuracy.md) §11).

### 4.6 Planets and Chiron

| result (functions) | computed from | NASA's part | checked against: how close |
|---|---|---|---|
| positions of Mercury–Pluto (`mdcPlanetEcliptic`, `mdcPlanetLongitudeRate`) | [JPL DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) ([Park et al. 2021](https://iopscience.iop.org/article/10.3847/1538-3881/abd414)), refitted and packed into 2.1 MB for −2000…+3000 by `tools/planets/gen_planets.py`; light time, light deflection and aberration by SOFA's methods. The Earth is DE441's Earth–Moon barycentre less this library's Moon's share (under 0.001″) | **computed from NASA data** | Horizons, astrometric (light time only), −2000…+3000: RMS 0.002–0.039″ per planet. Apparent place, 1962–2026: 0.055–0.069″, mostly a constant 0.047″ between Horizons' older frame and ours |
| Chiron, 1600–2500 | JPL's orbit solution, from [Horizons](https://ssd-api.jpl.nasa.gov/doc/horizons.html) | **computed from NASA data** | Horizons: RMS 0.011″ (checks the compression, not the orbit) |
| stations, retrograde cycles, planet sign changes (`mdcNextPlanetStation`, `mdcNextRetrogradeCycle`, `mdcNextPlanetZodiacIngress`) | the positions above; the shadow is an astrological convention | built on NASA data | stations: Horizons 2019–2026, worst 5–36 s per planet; [NAOJ](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html) Mercury 2026, −11…+24 s. Sign changes: the same 2 276 as Horizons over 1990–2050 |

## 5. Why the Moon and Sun are not taken from JPL's tables

- **NASA has no Moon formula of its own.** JPL's Moon is its DE tables. NASA's eclipse canons
  computed the Sun with VSOP87 (its complete version D) and the Moon with ELP-2000/82, both
  theories of the Bureau des Longitudes in Paris
  ([the canons' ephemeris page](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html)). This library's
  Sun is a 51-term VSOP87 series; its Moon is the older theory derived from Brown's, which NASA's
  eclipse pages describe as having "a similar precision" to Newcomb's solar theory, about 0.5″, for
  modern-day eclipse predictions ([Espenak](https://eclipse.gsfc.nasa.gov/SEhelp/limb.html)).
- **Fitting such a theory to JPL's ephemeris is standard practice, not a repair.** A theory of
  motion is a published series whose constants are fitted to the best numerical ephemeris of its
  day: VSOP87's authors fitted it to JPL's DE200. Away from the era it was fitted for, a theory
  slowly drifts. This library refits the constants to JPL's current DE441 (17 for the Moon, 11 rows
  for the Sun), which largely removes that drift over −2000…+3000 (§4.1).
- **What JPL tables would cost**, measured on 2026-12-16 with the same method that builds the planet
  data ([`_analysis/21`](../_analysis/21-nasa-sources.md)): at a 0.1″ budget the Moon needs about
  0.42 MB for 1900–2100 or 10.6 MB for −2000…+3000, the Sun about 11 KB or 0.32 MB. Today's Moon
  and Sun code is about 16 KB. Tables covering part of the domain would make "computed from JPL
  data" true only for that part.
- **What they would gain:** the Moon from about 1″ RMS to under 0.1″. That is about 2 seconds of the
  Moon's motion, below the minute these event times are shown to.

## 6. Why the Earth's orientation is IAU, not NASA

There is no NASA formula for precession, nutation or sidereal time. These are standards of the
International Astronomical Union, maintained in the IERS Conventions and in the IAU's reference
software SOFA; USNO uses them too. NASA follows them: DE441 is given in the IAU's reference frame
(ICRF), and JPL Horizons "currently uses the IAU76/80 precession-nutation theory", the earlier IAU
edition, "corrected daily by GPS measurements over the modern era"
([Horizons manual](https://ssd.jpl.nasa.gov/horizons/manual.html)).

In this library, the positions and the astro module use IAU 2006 precession with IAU 2000B
nutation, the abridged form of IAU 2000A (the core Sun and Moon use its 5 largest terms). `mdcGmst`
and the core's equatorial and horizontal outputs keep the IAU 1982 sidereal time and the IAU 1980
mean obliquity ([accuracy.md](accuracy.md) §5.2). The general precession of the 2006 and 1976
editions differs by about 0.3″ per century
([USNO Circular 179](https://aa.usno.navy.mil/downloads/Circular_179.pdf)); that is likely much of
why the Sun's agreement with Horizons loosens away from 2000 (§4.1), an inference not yet tested by
switching the frame.

## 7. Why ΔT is NASA's formula, and what that means

ΔT is the difference between uniform time and the Earth's irregular rotation. For past dates it is
measured; for future dates every publisher must predict it. This library uses NASA's formula
(Espenak and Meeus). Other authorities predict differently: JPL Horizons holds the last leap second
constant into the future ([Horizons API](https://ssd-api.jpl.nasa.gov/doc/horizons.html)). Through
about 2055, USNO's published phase times agree best with NASA's formula, even for 2020–2024
([`_analysis/10`](../_analysis/10-delta-t.md)). So the library keeps it and targets the published
almanac instant ([conventions.md](conventions.md) §3). For future dates nobody can know the physical
instant yet; for 2017–2026 it is known, and it is about 6 s later than the published one.

The cost: the formula reads 5.87 s above today's TT − UTC in 2026, and about 24 s by 2050 if the
Earth keeps today's pace. Event times carry that: about 6 s early in 2026. So does a position asked
for at a clock (UTC) instant: about 3″ for the Moon and 0.24″ for the Sun in 2026, 13″ and 1″ by
2050. The figures in §4.1 leave it out, because they compare at the same Terrestrial Time.

## 8. Where the code came from

- **Moon series, Sun series, ΔT, precession and the 5-term nutation** are this repository's own
  transcription (2026-09-03) of those models as implemented in
  [Astronomy Engine](https://github.com/cosinekitty/astronomy) 2.1.19 (MIT licence, Don Cross).
  A copy of that engine, with one recorded patch, lives under
  [`tests/third_party/astronomy/`](../tests/third_party/astronomy/) only to check, on every test
  run, that the transcription is faithful; nothing in `src/` links it. That check is not evidence
  of accuracy; accuracy is measured against the authorities above.
- **The DE441 fits of the Moon and Sun** are this repository's own (§4.1).
- **The full IAU 2000B nutation table** comes from USNO's NOVAS.
- **The planet and Chiron data** are generated by [`tools/planets/`](../tools/planets/README.md) from
  JPL's files; each generated file names its source and the SHA-256 of what was read.
- Licences and data credits: [LICENSE](../LICENSE).

## 9. Results with no official answer

Lunar days, the eight phase sectors, house systems, aspects, retrograde shadows and the tropical
sign boundaries are conventions. The library follows each written definition exactly; for most of
them no authority publishes a number to compare with. See [conventions.md](conventions.md).
