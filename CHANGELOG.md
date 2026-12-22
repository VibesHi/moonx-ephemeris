# Changelog

What changed in each release, for programs that use the library, newest first. The version rule is
in [CONTRIBUTING.md](CONTRIBUTING.md#versions): a major version means a program may need changes;
a minor or patch version keeps every function, argument, unit and return code, while computed values
may move by the amounts listed here. Releases before 3.4.0 are available as git tags.

## 3.6.0

All previous public signatures are unchanged. Compared with 3.5.0, the
[linked native size](docs/performance.md#linked-size) grows by 4,308, 9,660 and
12,260 bytes for core, core plus astro and all modules, respectively. WebAssembly
grows by 3,302, 12,030 and 14,216 bytes in the same order.

### Added

- Fagan–Bradley (model 1) is available for `mdcAyanamsa`, forward and backward
  sidereal Sun and Moon crossings, zodiac lookup and complete sign intervals. It
  uses 201 printed means from B1800 to B2000 and extends them by precession. Each
  build with astro grows by 1,120 native bytes. WebAssembly grows by 1,116 bytes
  with core and astro, or 1,115 with all modules.
- `mdcParsFortunae` returns the Lot of Fortune and its day flag. It reverses the
  Sun-to-Moon arc at night, using the airless topocentric solar centre for the
  horizon decision. Builds with astro grow by 424 native bytes and 251
  WebAssembly bytes.
- `mdcHouseOfLongitude` assigns a longitude to one of twelve supplied houses. A
  cusp belongs to its own house. Coincident or disordered cusps return 5. Each
  build with astro grows by 528 native bytes and 788 WebAssembly bytes.
- `mdcMoonVoidOfCourseInSign` returns the last selected exact Moon aspect through
  the end of a supplied sign. With no contact it reports the whole stay and
  clears `hasAspect`. The full build grows by 1,280 native bytes and 933
  WebAssembly bytes. Builds without planets are unchanged.
- `mdcZodiacPosition` returns sign, offset and width for a supplied longitude.
  `mdcMoonSignBounds` and `mdcSunSignBounds` give complete tropical, sidereal or
  astronomical stays. Reuse an exit exactly to find the next stay, even on a day
  with two entries. Together with the boundary correction these add 2,960 native
  bytes and 2,989 WebAssembly bytes to each build with astro. The core is
  unchanged.
- `mdcMostRecentSunLongitude`, `mdcMostRecentSunLongitudeSidereal` and
  `mdcMostRecentSunZodiacConstellation` search backward for solar crossings in
  all three zodiacs. Each build with astro grows by 2,024 native bytes and 1,999
  WebAssembly bytes. The core is unchanged.
- `mdcMoonApogeeEcliptic` gives the mean or osculating apogee direction and
  projected longitude rate.
  Builds with astro grow by 1,132 native bytes. WebAssembly grows by 1,005 bytes
  with astro alone and 992 bytes with both optional modules. Core size is
  unchanged.
- `mdcMoonPhaseAngle` gives the physical phase angle in radians as seen from
  Earth centre, following Horizons quantity 43. The cycle, lit fraction and event
  times retain their definitions. The new call adds 812 native bytes per build,
  813 WebAssembly bytes to the core and 756 to each larger selection.
- `mdcMoonParallacticAngle` gives the direction of the zenith at the topocentric
  Moon. `mdcSunMoonSubpoints` locates both centres on a WGS84 map. Together they
  add 1,064 native bytes and 770 WebAssembly bytes to the core, and 1,048 native
  bytes and 745 WebAssembly bytes to each larger selection.
- `mdcLunarDayInterval` returns the complete local lunar day, continuing
  through polar gaps to the next rise or new moon. In 25,107 intervals
  at 17 latitudes in 1900, 2000, 2024, 2026 and 2100 it supplied all
  1,110 ends beyond the existing 30-hour limit. The addition and shared
  rise change together add 1,152 native bytes to each build and 743,
  751 and 751 WebAssembly bytes to the three selections in order.
- `mdcNextMoonTransit` finds the next upper or lower meridian passage.
  `mdcMoonTransitsWindow` lists both kinds between supplied times,
  including repeated passages on a long civil day. On 2012-10-28
  in Paris it finds two upper passages and one lower. The two calls
  add 1,072 native and 907 WebAssembly bytes to each selection.

### Changed

- The mean lunar apogee (`mdcMoonApogee`, kind 0) uses the elements that Simon et al.
  (1994) print for a precession rate of 5028.8200″ per century, §3.4(b.3), in place of
  those for 5029.0966″, §3.4(b.2). They fit the library's IAU 2006 precession and share
  the node of `mdcMoonNode`. The longitude moves by 0.2766″ per century from 2000: by
  at most 0.28″ in 1900–2100 and 11.06″ at the earliest supported date. The rate moves
  by 0.000008″ per day. The osculating apogee (kind 1) is unchanged.
- `mdcZodiacConstellation` compares directly with the published starts,
  which are unchanged. Each exact start has offset zero. In a targeted
  grid of 14,861,862 queries across the supported era, 1,441,346 signs
  and 2,100,722 offsets changed. All changes were within 8.89×10⁻¹⁶ rad
  of a start. Switching signs can move the offset by almost the width of
  a sign, up to 0.769812 rad here. Without a sign change the maximum
  offset difference was under 8.89×10⁻¹⁶ rad. None of the 650,013
  [ordinary controls](docs/accuracy.md#constellation-boundary-ownership)
  moved.
- Lunar-day membership and Moon rise and set searches use the same
  refined crossing time. This removes a brief reversal from day 6 to
  day 5 at 68° N, 0° longitude on 2000-11-02. The rise definition,
  short-appearance detection and 30-hour searches stay the same.

  The table compares each call with 3.5.0's lunar-day and moonrise
  calculations. The grid uses two times per sampled week at 21
  latitudes over 5,000 Julian years across the supported range.
  The separate boundary sample uses the previous rise times, adjacent
  doubles and window edges every 25th year, plus the 2000 case.
  Each cell gives changed calls and the largest difference between
  finite results. A change in the selected day can move a bound to a
  different event.

  | Call | Grid, 210,000 queries | Boundary sample, 17,648 queries |
  |---|---:|---:|
  | `mdcLunarDayNumber` | 0 | 2, one day |
  | `mdcLunarDayBounds` | 31, 198.365 µs | 8, 180,650.769 s at start and 83,945.586 s at end |
  | `mdcNextLunarDayStart` | 1, 76.294 µs | 6, 83,945.586 s |
  | `mdcMoonNextRise` | 1, 76.294 µs | 6, 83,945.586 s |
  | `mdcMoonRiseSet` | 1, 61.036 µs | 5, 83,945.586 s |
  | `mdcMoonRiseSetWindow` (23 h) | 1, 61.036 µs | 4, 0.012 µs |

  In the boundary sample two queries selected a different lunar day
  and the following rise. For the same event, times shifted by at most
  0.012 µs. One daily window gained a rise. One 23-hour window gained
  a rise and two lost one. No grid window changed event presence.

- At a grazing solar eclipse, `mdcSolarEclipseLocal` keeps maximum inside the
  innermost contact pair. If closest approach lies outside, the maximum
  uses the greatest angular depth of that phase. Magnitude, obscuration,
  position and visibility at maximum use that same instant. Across 40
  selected path-edge sites in 1999, 2017, 2023 and 2024, all eight
  inner maxima moved by up to 0.234 s and six of 32 outer maxima by up
  to 4.216051 s. At four additional sites selected near the change of
  rule in 1999 and 2023, all four maxima moved by up to 11.498484 s.
  Contact times and masks stayed fixed. All 89 sea-level
  USNO cases from 1999–2026 and all 11,896 greatest-eclipse queries
  from −1999 through 2999 gave the same results as in 3.5.0.

### Fixed

- Resuming `mdcMostRecentMoonAspect` or `mdcNextMoonAspect` at a returned
  opposition skips the same event expressed with the opposite sign. From
  January 2000 to January 2050, walking the Sun and Mercury through Pluto
  at 0°, 60°, 90°, 120° and 180° removed six repeated oppositions forward
  and ten backward. Each direction took 46,657 calls including the first
  crossing beyond the cutoff.
- Forward and backward Moon aspect searches now refine each event
  from the same whole-second bracket. Of 46,656 events inside the
  2000–2049 walk above, all timestamps now agree exactly across
  directions. After the opposition fix alone, 456 pairs differed by
  up to 7.272 microseconds. The additional refinement moved 432
  forward and 409 backward results by at most 7.630 microseconds.
  Keep the original engine seconds for continuation. Converting
  through Unix seconds can change the last bit.
- Both searches now count a crossing once at the earlier engine time
  when ΔT steps backward. For one Moon–Sun angle at each of the eight
  steps from −500 through 2050, the two directions now agree exactly.
  Previously they differed by up to 0.251114 s. At engine time zero a
  custom Moon–Sun angle returned once in a backward walk that previously
  repeated the crossing through all 10,000 calls. Searching back from ten
  seconds inside the lower time limit now finds an exact endpoint match
  for all nine full-span bodies, previously none.
- `mdcTithi` returns the same instant for both sides of each boundary.
  Passing an in-range end advances exactly one tithi. Walking from
  2020-01-01 to 2030-01-01 took 3,712 steps, eliminating 833 repeats.
  Across the 15 snapshot scenarios in 1970–2126, 24 bounds moved
  by less than one microsecond. All other snapshot values stayed fixed.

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
