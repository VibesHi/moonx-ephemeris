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

"RMS" is the typical difference and "worst" the largest found. "Same Terrestrial Time" means both
sides are compared at the same uniform time, so the figure describes the sky alone, without the
clock correction ΔT (§2.2). Unless a line says otherwise, a figure covers the library's whole range,
about −2000 to +3000.

## 1. In short

**Every result is computed with the published data, method or definition of the authority that
defines it, and checked against that authority wherever it publishes values.** The Sun, the Moon
and the planets reproduce NASA JPL's DE441 ephemeris over the whole range. Where no authority
defines a result, as with the default aspect orbs, the library says so and states its own choice.

| topic | computed from | published by | checked against: how close |
|---|---|---|---|
| Sun | **a compact fit to NASA JPL's DE441** | NASA JPL | DE441: longitude RMS 0.011″, worst 0.056″ |
| Moon | an established lunar theory **with a correction fitted to NASA JPL's DE441** | U.S. Naval Observatory (the theory); NASA JPL (the data it is fitted to) | DE441: longitude RMS 0.15″, worst 1.1″; distance RMS 0.19 km |
| planets Mercury–Pluto, Chiron | **NASA JPL's data**: DE441 and JPL's orbit of Chiron, compressed | NASA JPL | DE441: longitude RMS 0.002–0.039″ per planet; Chiron against JPL's solution: 0.0012″ (1600–2500) |
| the Earth's orientation: precession, nutation, sidereal time | IAU standards | International Astronomical Union, IERS | the IAU's reference software SOFA: 0.0006″ RMS for positions; the public nutation and sidereal-time functions equal their IAU definitions to rounding |
| clock correction ΔT | **NASA's formula** (Espenak and Meeus) | NASA Goddard | IERS observations: RMS 0.05 s (1962–1999), 1.0 s (2000–2019), 4.5 s (2020–2026) |
| Moon phases, equinoxes and solstices, sign changes | U.S. Naval Observatory definitions | USNO | DE441, same Terrestrial Time: every event within 2 s, RMS 0.3 s |
| sunrise, sunset, moonrise, moonset | USNO definitions | USNO | DE441 with the same definition: RMS 0.001 s (Sun) and 0.012 s (Moon) up to 55° latitude; USNO's printed minutes, 1700–2100: RMS 17.5 s, the minute rounding |
| eclipses | **NASA's definitions** (Five Millennium Canons) | NASA Goddard | DE441 with the canons' conventions: every eclipse found, none extra, greatest eclipse RMS 0.3 s |
| sidereal zodiac (Lahiri) | the Indian Astronomical Ephemeris's definition | Positional Astronomy Centre, India | its 2024–2027 tables, printed to 0.1″: RMS 0.03″ |
| constellations and the 13-sign zodiac | the IAU's official boundaries, by the published method for finding a constellation | International Astronomical Union | the boundary catalogues with SOFA's precession: sign starts RMS 0.0006″ |
| houses and chart angles | the published geometric definitions of Placidus, Porphyry and Whole Sign houses | see §3.6 | their definitions, to rounding; a printed Placidus table of 1900 (§3.6) |
| tropical signs, aspects | Ptolemy's definitions | see §3.6 | their definitions, exactly |
| lunar days | the moonrise count published by P. P. Globa | see §3.6 | the definition, on DE441 events: day starts RMS 0.06 s |
| the eight phases | Rudhyar's eight 45° sectors | see §3.6 | the definition, on DE441 events: RMS 0.3 s |

## 2. What "NASA" means here

"NASA" here includes its centers: the Jet Propulsion Laboratory (JPL), which publishes the DE
ephemerides and the Horizons service, and the Goddard Space Flight Center, which publishes the
eclipse canons and the ΔT formula at `eclipse.gsfc.nasa.gov`.

### 2.1 Five relations

They are kept apart because they are easy to blur:

| relation | what it means | results |
|---|---|---|
| **computed from NASA data** | the numbers are evaluated from JPL's ephemeris data, compressed or fitted | the Sun, the planets and Chiron, and everything built on them (stations, retrograde cycles, planet sign changes) |
| **a published theory with a fit to NASA data** | an established theory of motion from another institution, plus a correction fitted to JPL's DE441 | the Moon |
| **NASA's formula or definition** | NASA published the formula or definition; this library implements it | ΔT; greatest eclipse and eclipse type |
| **checked against NASA** | NASA's output is the test. This makes nothing NASA's method | every position (DE441 and Horizons); eclipses (DE441, and NASA's canons) |
| **not NASA** | another authority's standard, or a written definition | the Earth's orientation (IAU); event definitions (USNO); Lahiri (India); constellations (IAU); astrology definitions |

Every result built on the Moon and Sun (phases, rise and set, lit fraction, sign changes, eclipses,
lunar days) inherits their agreement with DE441, which §3 states topic by topic.

### 2.2 The clock correction ΔT

The Earth's rotation is irregular, so a clock time has to be converted to uniform time before the
Moon and planets can be placed. The difference is ΔT. Every result that takes a clock time goes
through NASA's ΔT formula, except mean sidereal time, which uses the clock time directly. For past
dates ΔT is measured; for future dates every publisher has to predict it (§5.3).

## 3. Topic by topic

### 3.1 Moon and Sun positions

**What it is.** Where the Moon and the Sun are, seen from the Earth's centre: their position along
the ecliptic (the Sun's yearly path) and above or below it, their distance and apparent size, the
angle between them, and how much of the Moon is lit. Also their height above the horizon and compass
direction at a place.

**Computed from.**
- The Sun: a series fitted directly to the Sun's apparent position in
  [JPL's DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) over −2000…+3000, with light
  time and aberration included, in the IAU 2006 frame. The fit has 216 frequencies; the
  [VSOP87](https://vizier.cfa.harvard.edu/ftp/cats/6/81/vsop87.txt) Earth theory (Bretagnon and
  Francou, Bureau des Longitudes, Paris, 1988) only supplies the starting frequencies.
- The Moon: the Improved Lunar Ephemeris (1954), derived from E. W. Brown's lunar theory
  ([NASA's account of the lineage](https://eclipse.gsfc.nasa.gov/SEhelp/limb.html)), in the compact
  form of Montenbruck and Pfleger, plus a correction fitted to DE441 (slow terms and 304 periodic
  terms). The result is the apparent Moon, light time included.
- [`tools/sunmoon/`](../tools/sunmoon/README.md) rebuilds both fits from JPL's and the IAU's public
  files, byte for byte.
- Sizes: the radii JPL Horizons also uses (Moon 1737.4 km; Sun 695 700 km,
  [IAU 2015 Resolution B3](https://arxiv.org/html/1510.07674v1)).
- The lit fraction: the Sun–Moon–Earth angle from the two positions. The direction of the lit edge:
  the formula of [Taylor et al. 2011](https://webarchive.library.unt.edu/web/20161018231417id_/http://aa.usno.navy.mil/publications/reports/Tayloretal2011.pdf)
  (USNO and HM Nautical Almanac Office).
- Height and compass direction: the observer on the WGS84 ellipsoid at sea level, with the exact
  parallax.

**Checked**, against DE441 evaluated with the IAU's SOFA software, same Terrestrial Time:
- Sun longitude: RMS 0.011″, worst 0.056″; latitude 0.004″; distance RMS 4.9 km.
- Moon longitude: RMS 0.15″, worst 1.1″; latitude 0.07″; distance RMS 0.19 km, worst 1.1 km.
- The Moon's right ascension and declination: RMS 0.15″ and 0.08″.
- Height and direction at five places from 34° S to 50° N: Moon 0.16″ RMS, Sun 0.012″ RMS.
- Against [JPL Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html)' own output:
  - lit fraction: RMS 0.0017, worst 0.0025 percentage points;
  - apparent size: RMS 0.07″ (Moon), 0.00015″ (Sun);
  - height and direction, 1900–2100: RMS 0.30″ (Moon) and 0.26″ (Sun). Over the whole range the
    difference grows to about 12″ RMS, the same for an independent DE441 calculation, because
    Horizons rotates the Earth with an older IAU model (§5.2).

**The library's own choices.** Height has no atmospheric refraction. The direction of the lit edge
is taken from the Earth's centre, not from the observer's place; near new and full moon the two can
differ widely.

**Not claimed.** At a clock time, ΔT adds to these figures (§5.3). Height and direction are for a
sea-level observer without terrain.

Functions: `mdcMoonEcliptic`, `mdcSunEcliptic`, `mdcMoonEquatorial`, `mdcMoonSemidiameter`,
`mdcSunSemidiameter`, `mdcElongation`, `mdcElongationPrecise`, `mdcPhaseInfo`, `mdcEarthshine`,
`mdcMoonBrightLimbAngle`, `mdcMoonHorizontal`, `mdcSunHorizontal`.

### 3.2 Time and the Earth's orientation

**What it is.** The clock correction ΔT (§2.2), and the slow turning and wobble of the Earth's axis
(precession and nutation) and its rotation (sidereal time), which fix where the equator and the
equinox are at a given date.

**Computed from.**
- ΔT: [Espenak and Meeus's polynomials](https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html),
  published by NASA for −1999…+3000. NASA's page also gives a small correction tied to a different
  lunar theory (ELP-2000/82); this library does not apply it.
- Precession: IAU 2006, in the Fukushima–Williams form the IAU's SOFA uses.
- Nutation for every position: the 77 terms of IAU 2000B
  ([IERS Conventions 2010, ch. 5](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf);
  [USNO Circular 179](https://aa.usno.navy.mil/downloads/Circular_179.pdf)), evaluated with the IERS
  Conventions' full arguments and the IAU 2006 adjustment, so that it tracks the full IAU 2006/2000A
  model over the whole range.
- The public nutation and apparent sidereal time: IAU 2000B exactly as the IAU defines it, by SOFA's
  procedure. Mean sidereal time: the IAU 1982 formula, on the clock time.

**Checked.**
- ΔT against the IERS's observed Earth rotation: RMS 0.05 s (1962–1999), 1.0 s (2000–2019), 4.5 s
  (2020 to November 2026, worst 6.3 s). The formula was published in 2004; the Earth has since
  turned faster than it predicted.
- Nutation for positions against SOFA's IAU 2006/2000A: RMS 0.0006″, worst 0.003″. The public
  nutation and sidereal time against SOFA's IAU 2000B: equal to rounding.
- Sidereal time against [USNO's sidereal-time service](https://aa.usno.navy.mil/data/siderealtime),
  every date 1800–2050: apparent within 0.0003 s; mean within 0.036 s, because USNO's mean
  sidereal time follows the newer IAU 2006 formula.

**The library's own choices.** The ΔT formula, not today's measured value: from 1700 to about 2055
it is the one that reproduces USNO's published times (§5.3). Results are given for −40 to +10
centuries from 2000, about −2000…+3000, the formula's published range in whole centuries; outside it
the library returns an error rather than an answer.

**Not claimed.** Event times at a clock time are not the physical instant; they carry the ΔT
prediction (§5.3).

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
- Equinoxes and solstices: the Sun's longitude at 0°, 90°, 180° and 270°, as USNO computes the seasons.

**Computed from.** These definitions, on the Moon and Sun positions (§3.1) and ΔT (§3.2).

**Checked.**
- Against instants computed independently from DE441 with SOFA, same Terrestrial Time, every event
  in the range:
  - the four phases, 247 371 events: RMS 0.28 s, worst 1.8 s;
  - equinoxes and solstices, 20 001 events: RMS 0.27 s, worst 1.3 s;
  - sunrise and sunset up to 55° latitude: RMS 0.001 s; moonrise and moonset: RMS 0.012 s, worst
    0.1 s. Toward the poles a rising or setting body can graze the horizon; there the worst case
    reaches 9 s.
- Against USNO's published times, 1700–2100. USNO prints to the minute, which alone makes a typical
  difference of 17.3 s:
  - rise and set, 2 118 events at seven places: RMS 17.5 s, worst 43 s;
  - phases, all 19 839: RMS 19 s for 1700–2055 (17 612 phases), where USNO follows the same ΔT
    formula; over 2056–2100 the two ΔT predictions part, and the difference grows to 53 s RMS
    (2 227 phases, §5.3);
  - equinoxes and solstices, all 1 604: the same pattern.
- Against Paris Observatory's ([IMCCE](https://opale.imcce.fr/)) phases, which are printed to the
  second: 9 945 phases in 1900–2100, RMS 0.6 s, worst 2.4 s.
- Against Japan's national almanac ([NAOJ](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html)),
  in Terrestrial Time: all 120 002 solar terms over −2001…2999, and 14 649 phases in 296 sampled
  years: RMS 17.3 s, which is what the minute rounding alone gives; worst 31 s.

**The library's own choices.** Phases are taken as seen from the Earth's centre, so a phase instant
is the same everywhere; USNO says phases are location-independent *"for practical purposes"*. The
daily rise and set functions return the first rise and the first set of each day; on the rare
polar days with two of the same kind, the second is not returned.

**Not claimed.** Not exact to the second in clock time (§5.3). Rise and set assume standard
refraction and a sea-level horizon; weather and terrain can move the observed instant by more.

Functions: `mdcNextPhaseAfter`, `mdcPhasesInRange`, `mdcMostRecentNewMoon`, `mdcMoonAge`,
`mdcSunRiseSet`, `mdcMoonRiseSet`, `mdcMoonNextRise`, `mdcNextSunLongitude`.

### 3.4 Eclipses

**What it is.** For each lunar and solar eclipse, the instant of greatest eclipse and its type
(total, annular, partial and so on), as NASA's canons define them.

**Computed from.** The definitions of NASA's Five Millennium Canons
([lunar](https://eclipse.gsfc.nasa.gov/SEpubs/5MCLE.html), [solar](https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html)),
on this library's Moon and Sun, with the shadow tested against the Earth's ellipsoid.

**Checked**, −1999…3000:
- Against an independent search on DE441 with the canons' conventions: all 11 897 solar and 12 067
  lunar eclipses found, none extra; greatest eclipse RMS 0.3 s, worst 1.6 s. One solar and one
  lunar type differ, both at a boundary between types.
- Against NASA's canons: in 1900–2100, greatest eclipse RMS 0.4 s (solar) and 3.6 s (lunar). Over
  the whole range NASA's instants differ from DE441's by about 2 minutes RMS, up to 6 minutes: the
  canons were computed on older theories (VSOP87 and ELP-2000/82), not DE441. The two lists agree
  on 11 896 solar and 12 062 lunar eclipses. The 16 that differ in occurrence or type are grazing
  events; DE441 supports this library's answer in all but one, a solar eclipse in 985 whose path
  begins a few metres from the boundary between total and hybrid.

**Not claimed.** No contact times, magnitude, path or local circumstances.

Functions: `mdcNextLunarEclipse`, `mdcNextSolarEclipse`.

### 3.5 Planets and Chiron

**What it is.** Where Mercury–Pluto and Chiron appear from the Earth's centre, and the events built
on that: stations (where a planet turns retrograde or direct), retrograde cycles with their shadows,
and planet sign changes.

**Computed from.**
- [JPL DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) ([Park et al. 2021](https://iopscience.iop.org/article/10.3847/1538-3881/abd414)),
  refitted and packed into 2.1 MB for −2000…+3000. Light time, the bending of light by the Sun and
  aberration are applied by the methods of the IAU's SOFA, in the same frame as the Sun and Moon.
- Chiron: JPL's orbit solution, from [Horizons](https://ssd-api.jpl.nasa.gov/doc/horizons.html), for
  1600–2500 only.

**Checked.**
- Positions against DE441 with SOFA: longitude RMS 0.002″ (Pluto) to 0.039″ (Venus). Chiron
  against JPL's solution: RMS 0.0012″.
- Stations, 92 818 against DE441: every one found, RMS 7.6 s. Sign changes, 189 170: every one
  found, RMS 2.2 s. The worst cases, up to a few minutes, are where a planet moves very slowly
  against the boundary.
- Sun–planet conjunctions, oppositions and quadratures: 134 375 against DE441, RMS 0.6 s, worst
  10 s. Against NAOJ's almanac in Terrestrial Time, 7 365 in 296 sampled years: RMS 21 s; the
  largest difference, the 2016 conjunction of Venus behind the Sun, is NAOJ's, and DE441 supports
  this library.
- Stations as NAOJ defines them (by right ascension), 4 794 in sampled years: RMS 18 s against
  times printed to the minute, worst 56 s.

**The library's own choices.**
- A station is where the planet's position along the ecliptic stops and reverses, which is what
  astrology means. Almanacs such as NAOJ's use right ascension, which gives a different instant (the
  NAOJ check above uses their definition).
- The shadows of a retrograde cycle are an astrological convention: the pre-shadow begins when the
  planet first reaches the position of its later direct station; the post-shadow ends when it passes
  the position of its retrograde station again.
- Every crossing of a sign boundary is its own sign change, so a retrograde loop can cross one
  boundary three times.

**Not claimed.** Positions from the Earth's centre only; no other asteroids. For Mars–Pluto the
position is DE441's system barycentre (the planet with its moons). Chiron only within 1600–2500,
where JPL's solution exists: its orbit is chaotic over centuries.

Functions: `mdcPlanetEcliptic`, `mdcPlanetLongitudeRate`, `mdcNextPlanetStation`,
`mdcNextRetrogradeCycle`, `mdcNextPlanetZodiacIngress`.

### 3.6 Zodiac, houses and other astrology tools

**What it is**, and whose definition:
- **Tropical signs**: twelve 30° divisions of the ecliptic counted from the spring equinox. Ptolemy
  reckons the beginnings of the signs from the equinoxes and solstices (*Tetrabiblos* I.22,
  [Robbins's translation, 1940](https://penelope.uchicago.edu/Thayer/E/Roman/Texts/Ptolemy/Tetrabiblos/1B*.html)).
  A sign change is the instant a body's longitude crosses a boundary.
- **Aspects**: two positions whose separation along the ecliptic is within the orb of an aspect
  angle. Ptolemy names four aspects: opposition (180°), trine (120°), quartile or square (90°) and
  sextile (60°) (*Tetrabiblos* I.13). The library's defaults add the conjunction (0°), which
  Ptolemy does not class as an aspect but treats as one throughout, and the quintile (72°), a later
  convention.
- **The Ascendant, the Midheaven and the houses**: their spherical definitions, on the IAU's
  apparent sidereal time (§3.2). Placidus: the cusps are where the ecliptic meets the lines of equal
  seasonal hours (Casulleras and Hogendijk, *Suhayl* 11, 2012). Porphyry and Whole Sign: as
  Houlding describes them (*The Houses: Temples of the Sky*, 2006).
- **The sidereal zodiac**: the Lahiri ayanamsa as the
  [Indian Astronomical Ephemeris](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php)
  defines it: 23°51′25.53″ at 2000 plus IAU 2006 precession, with nutation.
- **The Moon's node**: mean, the IERS Conventions 2010 formula; true, from the Moon's orbit at that
  moment.
- **Lunar days**: day 1 begins at the new moon and each later day at local moonrise, until the next
  new moon. This count comes from Russian astrology: P. P. and T. M. Globa, *О чем молчит Луна*
  (1991), p. 7, and P. P. Globa, *Лунная астрология*, 2nd ed. (Мир Урании, 2006,
  ISBN 5-900191-81-8). Other traditions count lunar days differently (for example the Indian
  tithi); this library implements Globa's.
- **The eight phases**: eight 45° sectors starting at the new moon and the quarters
  ([Rudhyar, 1951](https://www.khaldea.com/rudhyar/astroarticles/lunationguidance.php)), with
  [USNO's](https://aa.usno.navy.mil/faq/moon_phases) names for the eight phases.

**Checked.**
- Houses and chart angles: exact to rounding against their definitions; the Ascendant and Midheaven
  against SOFA's IAU 2006/2000A sky: RMS under 0.001″ outside the polar circles. Against a printed
  Placidus table (J. G. Dalton, *The Spherical Basis of Astrology*, 1900), 775 cusps: RMS 3′,
  against values printed to 1′ (Ascendant) and 6′ (other cusps).
- Lahiri: the Indian Astronomical Ephemeris's 2024–2027 tables: RMS 0.03″, worst 0.05″, over 619
  entries; one block of 25 entries in the 2026 issue is offset, which the 2027 issue corrects.
  Its sidereal sign-entry times, printed to 0.1 minute: Sun RMS 6 s (60 entries); Moon RMS 6 s
  (789 entries). Eleven further Moon entries differ by hours from DE441 as well, consistent with
  printing errors.
- Node: mean, against SOFA: RMS 0.0006″. True, against DE441's instantaneous orbit: RMS 1.4″.
- Sign changes against DE441, same Terrestrial Time: Sun RMS 0.27 s, Moon RMS 0.26 s, tropical and
  sidereal alike.
- Lunar days, on DE441 events at 45° N: day starts RMS 0.06 s. Of 95 000 day numbers sampled
  from the equator to 85° latitude, one differs: there a moonrise falls a quarter of a second after
  the new moon.
- Aspects and the eight phases: exactly their definitions; the phase boundaries against DE441: RMS
  0.28 s.

**The library's own choices**, where no authority decides:
- The default orbs (10° for the conjunction and opposition, 8° trine, 5° square, 6° sextile, 1°
  quintile). Callers can pass their own aspects and orbs ([api.md](api.md)).
- An aspect counts when the shorter arc differs from the aspect angle by no more than the orb,
  with no rounding to whole degrees; when several fit, the closest wins.
- The Ascendant is always where the ecliptic meets the eastern horizon, also inside the polar
  circles, where some charting software reports the western one for part of each day.
- Placidus houses do not exist inside the polar circles, where part of the ecliptic never rises or
  sets. There the library uses Porphyry and says so; it never returns approximate Placidus cusps.
- Sidereal positions use the true ayanamsa, nutation included, consistently with the positions.

**Not claimed.** No other house systems or ayanamsas.

Functions: `mdcChartAngles`, `mdcHouseCusps`, `mdcAyanamsa`, `mdcMoonNode`, `mdcNextZodiacIngress`,
`mdcNextMoonLongitude`, `mdcNextSunLongitudeSidereal`, `mdcNextMoonLongitudeSidereal`, `mdcAspects`,
`mdcLunarDayNumber`, `mdcNextLunarDayStart`, `mdcPhaseOctant`, `mdcNextOctantAfter`.

### 3.7 Constellations and the 13-sign zodiac

**What it is.** Which of the 88 constellations a position lies in, by the boundaries the IAU adopted
in 1928; and a 13-sign zodiac of the constellations the Sun's path crosses, Ophiuchus included.

**Computed from.** The IAU boundaries (published by Delporte, 1930, as lines of constant right
ascension and declination on the sky of 1875), in [Roman's table and method](https://vizier.cfa.harvard.edu/ftp/cats/6/42/ReadMe)
(1987, CDS catalogue VI/42), the published way to find the constellation of a position. Positions
are moved to 1875 with the IAU 2006 precession.

**Checked.**
- Roman's eight worked examples: all eight.
- [Davenhall and Leggett's boundaries](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/ReadMe)
  (CDS VI/49), an independent digitization: every 1875 boundary segment agrees.
- The 13 sign starts against the catalogue's boundaries moved with SOFA's precession: RMS 0.0006″.
  The constellation of 73 052 Sun and Moon positions from DE441: all as Roman's catalogue gives.
- Sign changes against DE441: Sun RMS 0.27 s, Moon RMS 0.26 s.

**The library's own choices.**
- The 13-sign zodiac uses the position along the ecliptic only. For the Sun that is the
  constellation it is in. The Moon and planets can sit above or below the ecliptic in another
  constellation, such as Orion or Cetus; a separate function gives that real constellation.
- The signs are fixed to the stars, so their positions in the tropical zodiac move about 1.4° a
  century. They are unequal, 6° to 44° wide.

**Not claimed.** No authority publishes sign-change instants for this zodiac. The star-catalogue
frame of the 1875 boundaries (FK4) is not modelled separately.

Functions: `mdcConstellation`, `mdcZodiacConstellation`, `mdcZodiacConstellationStarts`,
`mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation`.

## 4. Statements that are accurate, and statements that are not

**Accurate**, each with what it rests on:

1. "The positions of the Sun, the Moon and the planets reproduce NASA JPL's DE441 ephemeris over
   −2000 to +3000: the Sun to 0.011″, the Moon to 0.15″ and the planets to 0.04″ or better (RMS,
   ecliptic longitude, at the same Terrestrial Time)." — §3.1, §3.5.
2. "The Sun, the planets and Chiron are computed from NASA JPL data; the Moon uses an established
   lunar theory with a correction fitted to NASA JPL's DE441." — §2.1.
3. "Moon phases, equinoxes and solstices are within 2 seconds of the instants computed from NASA
   JPL's DE441, at the same Terrestrial Time, over −2000 to +3000 (RMS 0.3 s)." — §3.3.
4. "The Earth-rotation correction (ΔT) and the eclipse definitions are NASA's." — §3.2, §3.4.
5. "Every solar and lunar eclipse that DE441 gives under NASA's canon conventions over −1999 to 3000
   is found, with the instant of greatest eclipse within 2 seconds." — §3.4.
6. "Built on the published data and standards of NASA JPL, NASA Goddard, the U.S. Naval
   Observatory, the IAU and IERS, and the Indian Astronomical Ephemeris." — §1.

**Not accurate**, and why:

- "Everything is calculated from NASA data or with NASA's algorithms." The Moon's underlying theory
  comes from the U.S. Naval Observatory; the Earth's orientation is an IAU standard; the event
  definitions are USNO's; the astrology definitions come from their own authors.
- "The Moon and Sun are JPL's tables" or "interpolated from JPL tables". They are fits that
  reproduce DE441 within the figures above, not copies of it (§5.1).
- "Uses NASA's Moon formula." NASA has no Moon formula of its own: JPL's Moon is its DE tables
  (§5.1).
- "NASA-endorsed", "NASA-certified" or "NASA-approved". No agency named on this page endorses,
  certifies or approves this library.
- "Exact to the second" for times on a clock, or an accuracy figure without its comparison.
  Clock times carry the ΔT prediction (§5.3), and almanacs round to the minute.

## 5. Questions a careful reader asks

### 5.1 Why are the Moon and Sun fits, not JPL's tables?

- **A fit reaches the same answer in far less space.** JPL's DE441 is a set of numerical tables.
  Stored the way the planets are, the Moon at 0.1″ would need about 10.6 MB for −2000…+3000. The
  fitted Moon and Sun reach 0.15″ and 0.011″ within a core library of 65 KB (see
  [performance.md](performance.md)).
- **NASA has no Moon formula of its own.** JPL's Moon is its DE tables. NASA's eclipse canons
  computed the Moon with ELP-2000/82, a theory of the Bureau des Longitudes in Paris
  ([the canons' ephemeris page](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html)).
- **Fitting a theory to JPL's ephemeris is standard practice.** A theory of motion is a published
  series whose constants are fitted to the best numerical ephemeris of its day: VSOP87's authors
  fitted it to JPL's DE200. This library keeps the Moon's classical theory and fits a correction to
  DE441; the Sun it fits to DE441 directly.

### 5.2 Why is the Earth's orientation IAU, not NASA?

There is no NASA formula for precession, nutation or sidereal time. These are standards of the
International Astronomical Union, maintained in the IERS Conventions and in the IAU's reference
software SOFA; USNO uses them too. NASA follows them: DE441 is given in the IAU's reference frame
(ICRF), and JPL Horizons "currently uses the IAU76/80 precession-nutation theory", an earlier IAU
edition, "corrected daily by GPS measurements over the modern era"
([Horizons manual](https://ssd.jpl.nasa.gov/horizons/manual.html)). That older edition is why
Horizons' height and direction depart from an IAU 2006 calculation by about 12″ far from the
present (§3.1).

This library uses IAU 2006 precession for every position, with a nutation that matches the full IAU
2006/2000A model to 0.0006″. Its public nutation and apparent sidereal time are IAU 2000B exactly, as
the IAU defines that abridged model, and its mean sidereal time is the IAU 1982 formula. A chart's
meridian uses the positions' nutation, so it can differ from the public apparent sidereal time by
up to about 1″.

### 5.3 Why NASA's ΔT formula, and not today's measured value?

For past dates ΔT is measured; for future dates every publisher must predict it. This library uses
NASA's formula (Espenak and Meeus). Other authorities predict differently: JPL Horizons holds the
last leap second constant into the future ([Horizons API](https://ssd-api.jpl.nasa.gov/doc/horizons.html)).

The formula is the one that reproduces the almanacs. USNO's published phase times agree with this
library's to within the minute rounding from 1700 through about 2055, which shows USNO's tables use
the same or an equivalent ΔT there (USNO does not say which). After about 2055 USNO's times no
longer follow the formula; the library keeps the formula's own instant there, because USNO does not
publish the prediction it uses.

The cost: the Earth has turned faster than the 2004 formula predicted, so it reads about 6 s above
the measured value in 2026 (worst 6.3 s, §3.2). Event times on a clock carry that: about 6 s early
in 2026 against the physical instant. So does a position asked for at a clock instant: about 3″ for
the Moon and 0.25″ for the Sun at that difference. The figures in §3 leave this out, because they
compare at the same Terrestrial Time.

## 6. Where the code came from

- **The Sun's fit, the Moon's correction, the positions' nutation arguments and the horizon's
  sidereal-time fit** are generated by [`tools/sunmoon/`](../tools/sunmoon/README.md) from JPL's
  DE441, the IAU's SOFA and VSOP87 (starting frequencies only); each generated file names its
  inputs and their SHA-256.
- **The IAU 2000B nutation table** comes from USNO's NOVAS.
- **The planet and Chiron data** are generated by [`tools/planets/`](../tools/planets/README.md) from
  JPL's files; each generated file names its source and the SHA-256 of what was read.
- **The constellation boundaries** are generated by [`tools/constellations/`](../tools/constellations/README.md)
  from the CDS catalogues named in §3.7; the tool pins the SHA-256 of each file it reads.
- Licences and data credits: [LICENSE](../LICENSE).
