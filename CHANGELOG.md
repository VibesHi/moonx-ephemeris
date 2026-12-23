# Changelog

What changed in each release, for programs that use the library, newest first. The version rule is
in [CONTRIBUTING.md](CONTRIBUTING.md#versions): a major version means a program may need changes;
a minor or patch version keeps every function, argument, unit and return code, while computed values
may move by the amounts listed here. Releases before 3.4.0 are available as git tags.

## 3.7.0

Every existing function keeps its arguments, units, return codes and results. The size figures
compare this release with 3.6.1.

| [Linked modules](docs/performance.md#linked-size) | Native 3.6.1 | Native 3.7.0 | Change | WebAssembly 3.6.1 | WebAssembly 3.7.0 | Change |
|---|---:|---:|---:|---:|---:|---:|
| Core | 72,324 | 73,876 | +1,552 | 71,892 | 73,114 | +1,222 |
| Core + astro | 120,000 | 121,552 | +1,552 | 116,272 | 117,514 | +1,242 |
| Core + astro + planets | 2,507,700 | 2,512,424 | +4,724 | 2,503,390 | 2,507,488 | +4,098 |

### Added

In the core (`mdc.h`):

- `mdcNextMoonElongation` and `mdcMostRecentMoonElongation`: the next and the previous time when the
  Moon is a given angle ahead of the Sun, for calendars that divide the month in their own way.
  Before, only the multiples of 90°, 45° and 12° had calls. Both directions return the same instant
  for one event, and a walk continues from the exact returned time. Against DE441 the 509,457
  multiples of 0.1° taken through the supported times differ by 0.283 s RMS and 1.698 s at worst.
  [How to map a whole cycle](docs/phases-and-new-moon.md#8-any-moonsun-angle) covers the two ends,
  0° and 360°.
- `mdcNextMoonApsis` and `mdcMostRecentMoonApsis`: the next and the previous perigee or apogee of the
  Moon, with the distance in kilometres. Before, a program had to search `mdcMoonEcliptic` for them.
  Both directions return the same time and distance for one event. The distance is nearly constant around
  its extreme, so the time is less certain than the distance: against DE441 the 132,555 events of the
  supported times differ by 9.22 s RMS and 52.64 s at worst for perigees, 8.54 and 42.64 s for apogees,
  and by 0.194 and 0.163 km RMS, 0.805 km at worst.
  [How to find the perigee and apogee nearest to a full moon](docs/moon-position.md#perigee-and-apogee)
  serves programs that show "supermoons".

In the planets module (`mdc_planets.h`):

- `mdcNextPlanetLongitude` and `mdcMostRecentPlanetLongitude`: the next and the previous time when a
  planet, Chiron or an asteroid reaches one of a list of longitudes, with the index of that longitude and
  the direction of motion. Before, only the sign boundaries had a call. One call covers the whole list, and
  [a long list costs no more than a single longitude](docs/performance.md#native-calls).
  Both directions return the same result for one event, and a walk continues from the exact returned time.
  Against DE441 and Horizons the 189,130 passages of the middle of each sign by the planets
  and Chiron differ by 1.25 s RMS and 32.58 s at worst away from stations, and by 7.73 and 296.89 s
  within ten days of one, where the motion is slow.
  [How to use it for transits](docs/api.md#planets-module).

## 3.6.1

The library is now called MoonX Ephemeris. Earlier releases are named MoonDataCalculator, which is
where the prefix `mdc` comes from. Function names, headers and link targets are unchanged.
No result changes, and a program needs no change.

The README now names the sources the library is built on and the products that use it.

## 3.6.0

This release adds 17 functions and one ayanamsa. Every existing function keeps its arguments, units
and return codes. The size and speed figures compare it with 3.5.0.

| [Linked modules](docs/performance.md#linked-size) | Native 3.5.0 | Native 3.6.0 | Change | WebAssembly 3.5.0 | WebAssembly 3.6.0 | Change |
|---|---:|---:|---:|---:|---:|---:|
| Core | 67,704 | 72,320 | +4,616 | 68,312 | 71,892 | +3,580 |
| Core + astro | 108,136 | 119,996 | +11,860 | 105,774 | 116,272 | +10,498 |
| Core + astro + planets | 2,493,236 | 2,507,696 | +14,460 | 2,490,705 | 2,503,390 | +12,685 |

### Added

In the core (`mdc.h`):

- `mdcDayPhase`: the one phase that names a whole calendar day, from the day's start and end. In the
  astronomical system the day of a new moon, quarter or full moon takes its name, as in almanacs
  and weather services, and every other day is a crescent or gibbous. In the astrological
  system the day takes one of Rudhyar's eight equal stages. [Choosing a phase name](docs/choosing-a-phase.md)
  says which call to use for a date, a birth or a text. On all but 12 of the 146,462 days of
  1700–2100 the astronomical names follow USNO's list of phases. The 12 surround six phases that
  USNO prints at midnight.
- `mdcMoonPhaseAngle`: the angle Sun–Moon–observer in radians, from 0 for a fully lit Moon to π for
  a dark one, as JPL Horizons defines its quantity 43.
- `mdcMoonParallacticAngle`: the direction of the zenith at the Moon for an observer on the ground.
  With `mdcMoonBrightLimbAngle` it tells how to draw the lit side of the Moon in the local sky.
- `mdcSunMoonSubpoints`: the places on the Earth where the Sun and the Moon are overhead.
- `mdcLunarDayInterval`: the number, start and complete end of the local lunar day, also when the
  Moon stays below the horizon for days. `mdcLunarDayBounds` stops looking after 30 hours.
- `mdcNextMoonTransit` and `mdcMoonTransitsWindow`: the next upper or lower meridian passage, and
  all passages in a window of up to 48 hours. A civil day of 25 hours can contain two of one kind,
  as in Paris on 2012-10-28.

In the astro module (`mdc_astro.h`):

- Ayanamsa model 1, Fagan–Bradley, in `mdcAyanamsa` and in the sidereal searches. In 3.5.0 it
  returned 5. It is the mean ayanamsa of 24°02′31.36″ that Fagan and Firebrace print for 1950.0,
  carried to other dates by IAU 2006 precession, the same form as Lahiri.
- The enums `MdcAyanamsaModel` and `MdcZodiacSystem`, with names for the numbers that the calls
  accept. The calls still take `int`.
- `mdcZodiacPosition`: the sign of a longitude, how far into the sign it is and how wide the sign
  is, in the tropical, the sidereal or the 13-sign zodiac.
- `mdcMoonSignBounds` and `mdcSunSignBounds`: the sign that the Moon or the Sun is in, and the times
  it entered and leaves, in the same zodiacs.
- `mdcMostRecentSunLongitude`, `mdcMostRecentSunLongitudeSidereal` and
  `mdcMostRecentSunZodiacConstellation`: the last time the Sun reached a longitude or entered a
  constellation.
- `mdcHouseOfLongitude`: the house of a longitude, from twelve given cusps.
- `mdcParsFortunae`: the Lot of Fortune, with the day and night formulas of Paulus Alexandrinus.
- `mdcMoonApogeeEcliptic`: the direction of the mean or osculating lunar apogee on the sky, with
  latitude. `mdcMoonApogee` gives the orbital element, which has none.

In the planets module (`mdc_planets.h`):

- `mdcMoonVoidOfCourseInSign`: the time from the Moon's last exact aspect in a sign until it leaves
  the sign.

### Changed

- The mean lunar apogee (`mdcMoonApogee`, kind 0) uses the elements that Simon et al. (1994) print
  for a precession rate of 5028.8200″ per century, §3.4(b.3), in place of those for 5029.0966″,
  §3.4(b.2). They fit the library's IAU 2006 precession and share the node of `mdcMoonNode`. The
  longitude moves by 0.2766″ per century from 2000: by at most 0.28″ in 1900–2100 and 11.06″ at the
  earliest supported date. The rate moves by about 0.000008″ per day. The osculating apogee (kind 1) is
  unchanged.
- `mdcSolarEclipseLocal` keeps `maximum` between C2 and C3 when they exist. 3.5.0 kept it only
  between C1 and C4, so at the very edge of a central path it could fall outside the central
  phase. Along 592 path edges of the 46 solar eclipses of 2010–2029 this moves `maximum` by up to
  0.57 s, and only at sites within 0.6 m of the edge. The results at all 780 sites of the
  library's own eclipse tests, 89 of them from USNO, are the same as in 3.5.0.
- The Whole Sign cusps of `mdcHouseCusps` are exactly the starts of the signs that the new
  `mdcZodiacPosition` uses, so each cusp lies in its own sign. A cusp can differ from 3.5.0 in
  its last bit, by up to 8.9×10⁻¹⁶ rad.
- `mdcNextMoonAspect` and `mdcMostRecentMoonAspect` do more work for the fixes below. On
  [the benchmark machine](docs/performance.md#native-calls) a call with nine bodies and five angles
  takes 92 µs where 3.5.0 took 75 µs (`-O2`), and 124 µs where it took 103 µs (`-Os`).

### Fixed

- A walk with `mdcNextMoonAspect` or `mdcMostRecentMoonAspect` from one returned time to the next
  gives every event once. 3.5.0 repeated some oppositions: 6 forward and 10 backward among the
  46,656 aspects of the Moon to the Sun and planets in 2000–2050 at 0°, 60°, 90°, 120° and 180°.
  It could also repeat one event for ever at engine time 0.
- Both directions of that search return the same time for the same aspect. In 3.5.0, 462 of those
  46,656 differed, by up to 7.3 µs. 437 forward and 412 backward times moved by at most 7.6 µs.
- When the ΔT model steps back and an aspect is reached twice, both directions count it once, at
  the earlier time. In 3.5.0 the two directions could differ by up to 0.25 s there. A backward
  search now also finds an aspect exactly at the lower time limit.
- `mdcTithi` returns the same time for a boundary from both of the tithis that share it, and a
  call at the returned end gives the next tithi. In 3.5.0 a call at the end repeated the same
  tithi in 207,903 of the 1,855,276 tithis of the supported range. The bounds move by less than a
  millisecond: at most 0.63 ms at 4,000,000 random times.
- The lunar day and the Moon's rise and set use one time for each moonrise. In 3.5.0 the day number
  could briefly step back, as from 6 to 5 at 68° N, 0° longitude on 2000-11-02. In 210,000 queries
  over the whole range at 21 latitudes no day number changed and no time moved by more than 0.2 ms.
  A query within rounding of a moonrise can now belong to the neighbouring day: 2 of 17,648 placed
  there did.
- `mdcZodiacConstellation` puts a longitude that is exactly the start of a sign into that sign, at
  offset 0. In 3.5.0 a longitude within 8.9×10⁻¹⁶ rad of a start could be given to the wrong side.
  The starts themselves are unchanged.

## 3.5.0

This release adds 17 functions and keeps all previous signatures. The
[linked sizes](docs/performance.md#linked-size) are 67,704 native bytes
and 68,312 WebAssembly bytes for the core, 108,136 and 105,774 for core
plus astro, and 2,493,236 and 2,490,705 for all three modules. The size
changes below measure each addition in order.

### Added

- `mdcPhaseUsno`, in the core: the name USNO gives a civil day and the lit percent it rests on, for
  the instant the caller passes (local noon of the day). It returns the eight values of
  `mdcPhaseOctant`. Against 1,694 USNO answers from 1700 to 2100 at UTC, UTC−5 and UTC+9 the names
  agree on all days and the percent on 1,693; on 1842-02-15 the library's 21.5001 rounds to 22 and
  USNO prints 21. It adds 240 bytes to the native core and 399 to the WebAssembly core.
- `mdcTithi`, in the core: the tithi containing an instant (1 to 30, one of the thirty 12° steps of
  the apparent elongation, numbered from the new moon) and the instants it starts and ends. Against
  the 1,415 tithi ends printed in the Indian Astronomical Ephemeris 2024–2027 it gives −4.70 s
  mean and 5.75 s RMS, library minus print, worst +20.4 s; the print has a resolution of 6 s, and
  one more end is printed an hour later than the library's. It adds 396 bytes to the native core and
  268 to the WebAssembly core.
- `mdcSunAltitudeCrossings` gives the first upward and downward crossings of a chosen airless
  altitude by the Sun's centre. `mdcMoonTransit` gives both meridian crossings, even below the
  horizon. Against USNO's printed UT minutes, the largest raw differences were 32.78 s for
  52,438 twilight events in 1700, 2026 and 2100 and 31.86 s for 549 upper transits sampled
  across 1700–2100. Together the calls add 2,724 bytes to the native core and 2,047 to WebAssembly.
- `mdcMostRecentMoonAspect` and `mdcNextMoonAspect` in the planets module find exact
  Moon aspects to the caller's choice of bodies and angles. Against 2,516 crossings derived
  from JPL Horizons in 2026–2027 and January samples from 1900 to 2100, both directions
  give 0.265 s RMS and 3.061 s worst in TT. The full build grows by 1,676 native bytes
  and 1,585 WebAssembly bytes. The core and core plus astro sizes are unchanged.
- `mdcAyanamsa`, `mdcNextSunLongitudeSidereal` and `mdcNextMoonLongitudeSidereal`
  accept model 2 Krishnamurti and 3 Raman. The annual means reproduce 162 Krishnamurti
  rows (1840–2001) and 121 Raman rows (1880–2000) within 0.000001″ after resolving
  a 1932 misprint. The core plus astro build grows by 1,308 native bytes and
  1,242 WebAssembly bytes. Model 0 remains Lahiri.
- `mdcMoonApogee` in astro returns the mean or osculating lunar apogee longitude
  (Lilith) and its rate. On 365,250 samples every five days over the full interval,
  longitude gives 0.000608″ RMS and 0.003297″ worst against SOFA for the mean,
  7.989″ RMS and 51.309″ worst against DE441 for the osculating orbit. Core plus
  astro grows by 1,136 native bytes and 1,495 WebAssembly bytes.
- All planets-module functions accept Ceres (2000001), Pallas (2000002), Juno (2000003)
  and Vesta (2000004) from 1600 through the start of 2500 TDB, subject to light time
  and search coverage. Against 5,259,476 six-hour Horizons samples, longitude differs
  by 0.738″ RMS and 3.523″ worst. The full build grows by 266,392 native bytes and
  266,160 WebAssembly bytes. Both smaller builds keep their previous sizes.
- `mdcLunarEclipseDetails` gives contacts, gamma and magnitudes.
  `mdcLunarEclipseLocal` gives the Moon's altitude and visibility at each contact
  and greatest eclipse. Over 459 lunar eclipses in 1900–2100 the penumbral
  duration differs from NASA by 4.45 s RMS and 34.04 s worst. Core plus astro
  grows by 1,176 native bytes and 1,218 WebAssembly bytes. Sharing the rise
  criterion adds 28 native bytes to the core alone, with no WebAssembly increase.
- `mdcSolarEclipseLocal` gives the local contacts, maximum, magnitude, obscuration
  and the Sun's position and visibility at each instant. The raw differences
  from 335 USNO times at sea level in 1999–2026 are 1.377 s RMS and 3.955 s
  worst. Core plus astro grows by 6,036 native bytes and 2,396 WebAssembly bytes.
  The core alone gains 64 native bytes and keeps its WebAssembly size.
- `mdcSunEquatorial` gives apparent solar right ascension and declination.
  `mdcMoonRiseSetWindow` and `mdcSunRiseSetWindow` accept windows of up to
  48 hours. `mdcLunarDayBounds` gives the lunar day number and its bounds
  with the same 30-hour limit on the next start. `mdcMostRecentMoonLongitude`,
  `mdcMostRecentMoonLongitudeSidereal` and `mdcMostRecentMoonZodiacConstellation`
  find the preceding crossings. The core grows by 1,632 native bytes and
  1,161 WebAssembly bytes. Core plus astro grows by 3,992 and 3,235 bytes.

## 3.4.0

Sizes compare 3.4.0 with 3.3.0 on the same inputs, as RMS / worst: 20,000 random instants from 1900
to 2100 at five sites (New York, Greenwich, Tromsø, Quito and Sydney), and 400 searches from random
start times in the same years. Agreement with the authorities is in
[docs/accuracy.md](docs/accuracy.md).

### Added

- Constellations, in the astro module: `mdcConstellation` gives the IAU constellation (0–87) of an
  ecliptic direction; `mdcZodiacConstellation`, `mdcZodiacConstellationStarts`,
  `mdcNextSunZodiacConstellation` and `mdcNextMoonZodiacConstellation` give the thirteen
  constellations along the ecliptic, their moving starts, and the times the Sun and Moon enter them.

### Changed

- Sun and Moon positions use new series fitted to JPL DE441, and the Moon's position is now
  apparent: light time is applied, as it already was for the Sun. Sun longitude moved 0.62″ / 2.45″
  and its distance 722 / 2,182 km; Moon longitude 0.78″ / 4.25″, latitude 0.37″ / 1.30″ and distance
  10.6 / 15.7 km; the Sun–Moon elongation 0.96″ / 4.53″.
- Event times moved with them: equinoxes, solstices and other Sun longitude crossings 14 / 49 s,
  sidereal Sun crossings 13 / 37 s, Moon phases and octants 2.9 / 9.1 s, Moon longitude crossings
  1.4 / 5.6 s, the Moon's age 2.0 / 6.7 s, eclipse peaks 2.0 / 6.1 s (lunar) and 2.2 / 5.9 s
  (solar). The true lunar node moved 5.6″ / 21.2″.
- `mdcMoonEquatorial` rotates with the true obliquity instead of the mean: right ascension moved
  1.33″ / 5.02″ and declination 4.49″ / 9.96″.
- `mdcSunHorizontal` and `mdcMoonHorizontal` apply parallax as a vector for a sea-level observer on
  the WGS84 ellipsoid. 3.3.0 corrected only the Moon's altitude, for a spherical Earth, and left out
  the Sun's parallax. Altitude moved 10.6″ / 26.0″ for the Sun and 23.1″ / 52.5″ for the Moon; azimuth 13.0″ / 79.3″
  and 15.5″ / 105.1″ below 80° altitude, more near the zenith. `mdcMoonBrightLimbAngle` moved
  11.4″ / 286″ below 80° altitude. Rise and set times moved 1.1 / 10.0 s.
- `mdcNextLunarDayStart` starts day 1 at a new moon even when the Moon does not rise after it, as in
  polar night, where 3.3.0 returned NaN. Other lunar-day starts moved 1.1 / 7.3 s.
- `mdcLunarDayNumber` counts every moonrise after the new moon. 3.3.0 sampled the Moon's height once an hour
  and missed rises shorter than that, so the number was too low on stretches of days at high latitudes. At
  Tromsø (69.6° N) it changed at 146 of 4,000 instants (+1 day at 140, +2 at 5, +3 at 1); at New York,
  Greenwich, Quito and Sydney at none of 4,000 each (pseudo-random instants from 1900 to 2100).
- `mdcChartAngles` computes the right ascension of the meridian with the nutation used for
  positions instead of `mdcLast`'s; it, the Ascendant, the Midheaven and the house cusps moved less
  than 0.004″.

### Fixed

- `mdcSunRiseSet`, `mdcMoonRiseSet` and `mdcMoonNextRise` no longer return rises and sets past the
  end of the supported range, which 3.3.0 did for searches starting within a day of it; such events
  are NaN now.
- `mdcMoonRiseSet` and `mdcMoonNextRise` find Moon appearances of a few minutes to under an hour at high
  latitudes that 3.3.0 returned as no rise and no set. On the four such days checked, the Moon was up for 41, 18
  and 36 minutes at Anchorage (61.2° N; 2024-10-09, 2025-02-22, 2025-03-22) and 8 minutes at Arkhangelsk
  (64.5° N; 2027-01-31).
- `mdcNextSolarEclipse` returns the partial eclipse of 1935-01-05 (greatest eclipse 05:35 UT), which 3.3.0
  skipped in favour of the one on 1935-02-03.

### Unchanged

- Every function, argument and return code of 3.3.0.
- `mdcGmst`, `mdcGast`, `mdcLmst`, `mdcLast` and `mdcNutation`: identical results.
- `mdcAyanamsa`, the mean lunar node and planet positions moved less than 0.005″, planet longitude
  rates less than 0.12″ per day, and planet stations and sign changes less than 1 s.
