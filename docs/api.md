# API guide

For C and C++ developers, this page explains how to call the three modules,
interpret their outputs and continue searches. The linked headers give exact
types and parameter order. See [building and linking](../README.md),
[measured accuracy](accuracy.md) and [call costs](performance.md).

## Calling conventions

- Every function returns an `int`. Read outputs only on success (0).
  `InvalidDate` (3) means an empty or reversed phase range. `ArgumentRange`
  (5) covers invalid or nonfinite inputs, missing required storage and
  unavailable planet data or search results.
- Arguments and outputs are radians, kilometres and engine seconds unless
  indicated. Geographic longitude is east-positive in [−π, 2π] and latitude
  north-positive in [−π/2, π/2]. Longitude targets use the same longitude range.
  Periodic angles normally wrap to [0, 2π).
  Both poles are accepted. At a pole the meridian used for azimuth is
  conventional, so the bearing has no unique geographic interpretation.
- Use `t = unixSeconds − 946727936`. Valid inputs span −40 through +10
  Julian centuries from 2000-01-01 11:58:56 UTC. See [time scales](time-and-coordinates.md).
- Provide writable storage for every required output, including both times
  in a rise/set call. Check for NaN when a local event can be absent.
  Calls use no persistent handle. `mdcVersion` returns the compiled major,
  minor and patch values for comparison with the `MDC_VERSION_*` macros.

## Core

[mdc.h](../src/mdc.h) declares these functions.

| Function | Outputs |
|---|---|
| `mdcMoonEcliptic` | Apparent geocentric longitude and latitude of date, geometric reception distance |
| `mdcMoonEquatorial` | Apparent right ascension and declination of date, same distance |
| `mdcSunEcliptic` | Apparent geocentric longitude of date and retarded distance |
| `mdcSunEquatorial(t, &ra, &dec, &distKm)` | Apparent geocentric right ascension and declination of date in radians, same retarded distance |
| `mdcMoonSemidiameter`, `mdcSunSemidiameter` | Geocentric angular radius from the corresponding distance |
| `mdcMoonHorizontal`, `mdcSunHorizontal` | Airless topocentric altitude and azimuth of the centre for a sea-level WGS84 observer, north through east |
| `mdcMoonParallacticAngle(t, lon, lat, &angle)` | Position angle from celestial north to the zenith at the topocentric Moon, positive toward east, (−π, π]. NaN on success at the zenith and nadir within the [singularity threshold](conventions.md) |
| `mdcSunMoonSubpoints(t, &sunLon, &sunLat, &moonLon, &moonLat)` | Sea-level WGS84 points where each centre is overhead. East longitudes [−π, π), geodetic latitudes [−π/2, π/2] |
| `mdcMoonBrightLimbAngle` | Pre-parallax position angle toward the Sun, measured at the Moon from the zenith toward increasing azimuth, (−π, π] |
| `mdcGmst`, `mdcLmst` | Greenwich and local mean sidereal seconds in [0, 86400) |
| `mdcElongation` | Apparent Moon longitude minus apparent Sun longitude, wrapped |
| `mdcElongationPrecise` | Angular separation with solar latitude approximated as zero, reflected about π on the waning side |
| `mdcPhaseInfo` | Cycle fraction in [0, 1) and lit fraction in [0, 1] |
| `mdcMoonPhaseAngle(t, &angle)` | Physical Sun–Moon–observer angle for Earth centre, Horizons quantity 43. Radians in [0, π], zero at full illumination. The [lit fraction](phases-and-new-moon.md) uses a separate approximation |
| `mdcEarthshine` | Complement of lit fraction, an approximation to Earth's phase |
| `mdcPhaseOctant` | Sector 0–7 in 45° steps beginning at new moon |
| `mdcPhaseUsno` | USNO's day name 0–7 and the rounded lit percent it rests on, at the instant the caller gives |
| `mdcDayPhase(from, to, system, &phase)` | The one name 0–7 of the day [from, to). System 0 (`MDC_DAY_PHASE_ASTRONOMICAL`) uses the main phases, system 1 (`MDC_DAY_PHASE_ASTROLOGICAL`) the 45° sectors. [Which to use where](choosing-a-phase.md). A length outside (0, 172800] seconds or another system returns 5 |
| `mdcTithi` | Tithi 1–30, a 12° step of the elongation numbered from new moon, and the instants it starts and ends |
| `mdcMoonAge` | Elapsed days since the most recent new moon |
| `mdcMostRecentNewMoon` | New moon at or before the input, including a returned event exactly |
| `mdcNextPhaseAfter` | Next quarter event and kind 0 new, 1 first quarter, 2 full, 3 last quarter |
| `mdcNextOctantAfter` | Next sector boundary and sector entered |
| `mdcNextMoonElongation(from, target, &when)` | Next time `mdcElongation` reaches the target, in [−π, 2π] and taken modulo 2π, strictly after the input |
| `mdcMostRecentMoonElongation(before, target, &when)` | Last such time strictly before the input. NaN if it lies before the supported times |
| `mdcNextMoonApsis(from, &when, &kind, &distKm)` | Next perigee (kind 0) or apogee (kind 1) strictly after the input, with the distance in km that `mdcMoonEcliptic` gives at that time |
| `mdcMostRecentMoonApsis(before, &when, &kind, &distKm)` | Last one strictly before the input, with the same outputs |
| `mdcPhasesInRange` | Up to `capacity` ordered `MdcPhaseEvent` records with `when` and `kind`, and number written |
| `mdcMoonRiseSet`, `mdcSunRiseSet` | First rise and first set in the 86,400 s window beginning at the input, end excluded |
| `mdcMoonRiseSetWindow`, `mdcSunRiseSetWindow` | Pass `from, to, lon, lat, &rise, &set` for the first events in [from, to). Both endpoints must be supported. A length outside (0, 172800] seconds returns 5 |
| `mdcSunAltitudeCrossings` | In 86,400 seconds, first upward and downward crossings of `altRad` by the centre as in `mdcSunHorizontal`. Outside [−π/2, π/2] returns 5 |
| `mdcMoonTransit` | Upper and lower meridian transit in 86,400 seconds, including passages below the horizon |
| `mdcNextMoonTransit(from, lon, lat, kind, &when)` | First upper (0) or lower (1) passage strictly after the input. NaN if the supported range ends first |
| `mdcMoonTransitsWindow(from, to, lon, lat, out, capacity, &count)` | Earliest `MdcMoonTransitEvent` records that fit, in time order, and the total number of both kinds in [from, to) |
| `mdcMoonNextRise` | First rise strictly after the input, through 30 h later |
| `mdcLunarDayNumber` | One plus the number of rises after the latest new moon through the input |
| `mdcLunarDayBounds(t, lon, lat, &number, &start, &end)` | Same number, most recent start at or before t, and the result of `mdcNextLunarDayStart`. A start outside the range or an end beyond the search window is NaN |
| `mdcLunarDayInterval(t, lon, lat, &number, &start, &end)` | Same local number and start, with the next rise or new moon even across a gap longer than 30 h. Each bound outside the time range is NaN |
| `mdcNextLunarDayStart` | Earlier of the next rise and new moon within 30 h. A new moon starts day 1 even without a rise |
| `mdcNextZodiacIngress` | Next tropical Moon sign change and boundary longitude in radians |
| `mdcNextMoonLongitude` | Next time apparent lunar longitude reaches the requested target |
| `mdcMostRecentMoonLongitude(before, target, &when)` | Previous crossing of the same target, strictly before the input |

See [phases and illumination](phases-and-new-moon.md), [rise and set](rise-set.md)
and [lunar days and crossings](moon-days-and-zodiac.md) for formulas.

## Continuation and endpoint rules

### Continuing a search

To walk through events one after another, start each call from the result of the one before:

| Calls | Start the next call at |
|---|---|
| `mdcNextPhaseAfter`, `mdcNextOctantAfter`, `mdcNextZodiacIngress`, `mdcNextSolarEclipse`, `mdcNextLunarEclipse`, `mdcNextPlanetStation`, `mdcNextPlanetZodiacIngress`, and the next longitude and constellation searches of the Moon and the Sun | `when + 60` |
| `mdcMostRecentNewMoon`, and the most recent longitude and constellation searches of the Moon and the Sun | `when − 60` |
| `mdcPhasesInRange` | 60 seconds after the last event written |
| `mdcNextRetrogradeCycle` | `stationRetrograde + 60` |
| `mdcMoonNextRise`, `mdcNextLunarDayStart`, `mdcNextMoonTransit` | the exact returned time |
| `mdcNextMoonElongation`, `mdcMostRecentMoonElongation` | the exact returned time |
| `mdcNextMoonApsis`, `mdcMostRecentMoonApsis` | the exact returned time |
| `mdcNextMoonAspect`, `mdcMostRecentMoonAspect` | the exact returned time |
| `mdcNextPlanetLongitude`, `mdcMostRecentPlanetLongitude` | the exact returned time |
| `mdcTithi`, `mdcLunarDayInterval`, `mdcMoonSignBounds`, `mdcSunSignBounds` | the exact end of the interval |

The 60 seconds are needed because the returned time is rounded and can fall on either side of the
event. From the time itself, the same event can be found again. A backward walk needs `− 60`:
with `+ 60` it returns the same event for ever.

Before continuing, check that the time is not NaN and that the new start is within the supported
times. Convert to a calendar only for display, and continue from the original `double`.

**Local events.** Searches stop at the end of the supported times. A missing event is NaN with
success. If a rise or a lunar day start is missing from its 30-hour window, continue from the end
of that window.

For a complete local calendar, call `mdcLunarDayInterval` at the
first instant of interest and then at each finite `end`. Stop at
the desired cutoff or a missing end. A new moon starts day 1 even
if it falls between two rises on the same civil date. A search failure
within a supported lunation returns 5.

**Moon transits.** For a civil day pass the two local midnights converted
to engine seconds. A window must be longer than zero and at most 48 hours.
Provide storage for both outputs, even at zero capacity. A successful
empty window gives zero. Read only the first `min(count, capacity)`
records. If `count` exceeds capacity, retry with that much storage.
Each record contains `when` and `kind`. For one kind at a time, resume
`mdcNextMoonTransit` at the exact returned instant. All these calls
include meridian passages below the horizon.

**Keeping a search position.** Convert an external timestamp to engine
seconds once. Keep the returned `double` alongside the date you display.
Persist it in a form that restores the same binary64 value. Adding the
Unix epoch offset and subtracting it again can change the last bit.
At a boundary that can select the previous interval or repeat an event.
See [time scales](time-and-coordinates.md#from-a-timestamp-to-tt) for
the distinction between UTC timestamps and UT1.

**Tithis.** The interval is `[start, end)`. Reuse `start` for the same
tithi or `end` to advance one tithi. Check the time before reuse since
either bound can lie outside the supported input range. At an in-range
new or full moon from the phase calls, pass `when` directly to
`mdcTithi` for tithi 1 or 16.

**Phase ranges.** `mdcPhasesInRange` uses `t0 < when < t1`. Capacity must
be nonnegative. Supply both `out` and `count` even at zero capacity.
An invalid time, negative capacity or null pointer returns 5. With
otherwise valid arguments, `t1 <= t0` returns 3. If a buffer of positive
capacity fills, more events may remain. Set `t0` to 60 seconds after the
last `when` and continue only while `t0 < t1`. Use each event's `kind`
directly: `when` can round to either side of the quarter.

**Other forward searches.** Check that the event time is finite before
reading its label, even on success. If `mdcNextPhaseAfter`,
`mdcNextOctantAfter` or either eclipse search runs out of candidates,
it returns 0 with NaN for `when` or `peak` and −1 for `kind` or `octant`.
Use the returned phase kind or octant directly for a finite event.
Rounding can put the time on either side of an angular boundary.

A next search looks for the first event strictly after `from`. If the body is exactly at the
target, that is the next revolution. In `mdcNextMoonLongitude`,
a crossing just ahead can round back to `from`. The astro module treats
a target or sign boundary at most 10⁻¹² rad ahead as already reached and
searches for the next revolution or the following boundary.
If `mdcNextMoonLongitude` or an astro longitude or sign search cannot
bracket the crossing, it returns 0 with NaN for `when`.
See [equal targets and rounding](moon-days-and-zodiac.md#search-and-continuation).

**Moon–Sun angles.** Each lunation reaches every angle once, and both searches return the same
instant for it. Two cases need care. If the angle at the start already equals the target, the search
goes to the next lunation: from a new moon, a target of 0 gives the next new moon. An angle the
caller read from `mdcElongation` can also round back to the start, so a target less than 10⁻⁹ rad
(0.4 ms) ahead can give the event a lunation later. To map a cycle from 0° to 360°, follow
[the recipe](phases-and-new-moon.md#8-any-moonsun-angle), which treats the two ends apart.

**Perigees and apogees.** The two kinds alternate, 11.7 to 16.1 days apart, and both searches return
the same time and distance for one event. An event outside the supported times has no distance, so both
searches then return 0 with NaN for `when` and `distKm` and −1 for `kind`. To find the perigee and the
apogee nearest to a full moon, follow [the recipe](moon-position.md#perigee-and-apogee).

**Previous crossings.** A previous search looks for the last event strictly before `before`, with
the same rules in reverse. If the crossing lies before the supported times or cannot be bracketed,
the time is NaN and the sign, where there is one, is −1.

**Results outside the supported times.** The forward phase, octant, Moon–Sun angle, longitude and
sign searches of the core and astro modules can return a time past the upper limit, and
`mdcMostRecentNewMoon` one before the lower limit. Planet searches return 5 instead, as they do for
missing ephemeris data or a failed search.

**Sign stays.** `mdcMoonSignBounds` and `mdcSunSignBounds` return a stay with `entry ≤ t < exit`.
Pass the exact exit to get the next stay, and stop when it is NaN. Do not look up the sign at the
`when` of a crossing search. That time can fall just before the entry which the interval call
finds, and the answer is then the old sign. For the 8,022 tropical sign changes of the Moon in
2000–2050 this happened 4,066 times. At `when + 60` it never did.

## Astro module

[mdc_astro.h](../src/mdc_astro.h) adds the following calls.

| Function | Definition |
|---|---|
| `mdcNutation` | IAU 2000B Δψ and Δε, IAU 2006 mean obliquity and their true tilt (mean + Δε) |
| `mdcGast`, `mdcLast` | Greenwich and local apparent sidereal seconds in [0, 86400), IAU 2000B nutation |
| `mdcChartAngles` | Right ascension of the meridian, eastern Ascendant and upper Midheaven. The meridian angle uses position nutation and can differ from `mdcLast` converted to radians |
| `mdcHouseCusps` | Twelve cusps beginning with house 1, plus system actually used |
| `mdcHouseOfLongitude(lon, cusps, &house)` | House 1 through 12 containing the longitude. A cusp belongs to the house beginning there. Duplicate or disordered cusps return 5 |
| `mdcParsFortunae(t, lon, lat, &longitude, &isDay)` | Tropical Lot of Fortune in radians and the day flag. Airless solar centre on or above the local horizon gives 1, below gives 0 |
| `mdcAyanamsa` | Signed true offset including position Δψ. Model 0 Lahiri, 1 Fagan–Bradley, 2 Krishnamurti, 3 Raman. Other values return 5 |
| `mdcMoonNode` | Ascending node longitude and rate in radians per day. Kind 0 uses the mean-node polynomial plus position Δψ. Kind 1 uses the osculating plane from the apparent Moon vector sampled at the input and ±1 h |
| `mdcMoonApogee` | Lunar apogee (Lilith) longitude in [0, 2π) and signed rate in radians per TT day. Kind 0 mean, 1 osculating, other values return 5. Both use the element sum on the true equinox of date |
| `mdcMoonApogeeEcliptic(t, kind, &lon, &lat, &rate)` | Geometric sky direction of the same apogee. Ecliptic longitude and latitude in radians and rate of the projected longitude in radians per TT day. Kind 0 mean, 1 osculating. Undefined apsides give NaNs on success |
| `mdcNextSunLongitude` | Next apparent solar longitude crossing, including the seasonal targets at multiples of 90° |
| `mdcMostRecentSunLongitude(before, target, &when)` | Last such crossing strictly before the input. NaN on success if out of range or unbracketed |
| `mdcNextSunLongitudeSidereal`, `mdcNextMoonLongitudeSidereal` | Next crossing of apparent longitude minus the moving ayanamsa. Same model codes as `mdcAyanamsa` |
| `mdcMostRecentMoonLongitudeSidereal(before, model, target, &when)` | Previous Moon crossing, same moving target and models |
| `mdcMostRecentSunLongitudeSidereal(before, model, target, &when)` | Previous Sun crossing, same moving target and models |
| `mdcNextSolarEclipse`, `mdcNextLunarEclipse` | Greatest eclipse time and kind |
| `mdcLunarEclipseDetails(peak, &details)` | Gamma, both magnitudes, greatest eclipse and contact times in `MdcLunarEclipse` |
| `mdcLunarEclipseLocal(peak, lon, lat, &local)` | Moon altitudes and visibility bits in `MdcLunarLocal` |
| `mdcSolarEclipseLocal(peak, lon, lat, &local)` | Contact times, maximum, magnitude, obscuration, solar position and visibility in `MdcSolarLocal` |
| `mdcAspects` | Matching pairs of input longitudes, winning rule and signed orb |
| `mdcConstellation` | Constellation index (0–87) for a true-of-date ecliptic longitude and latitude |
| `mdcZodiacConstellation` | Sign index (0–12) at zero latitude and angular offset from its start |
| `mdcZodiacConstellationStarts` | Thirteen start longitudes by sign index at the requested instant |
| `mdcZodiacPosition(t, lon, system, model, &sign, &offset, &width)` | Sign containing an apparent geocentric longitude of date. Radians, 0 ≤ offset < width |
| `mdcMoonSignBounds(t, system, model, &sign, &entry, &exit)`, `mdcSunSignBounds(t, system, model, &sign, &entry, &exit)` | Complete stay containing t, including entry and excluding exit. Each out-of-domain bound is NaN on success |
| `mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation` | Time of the next moving boundary crossing and index of the sign entered |
| `mdcMostRecentMoonZodiacConstellation(before, &when, &signEntered)` | Previous Moon crossing and the sign entered then in forward time |
| `mdcMostRecentSunZodiacConstellation(before, &when, &signEntered)` | Previous Sun crossing and the sign entered then in forward time. NaN and −1 on success if out of range or unbracketed |

**Zodiac selectors.** Choose `MDC_ZODIAC_TROPICAL` (0) or
`MDC_ZODIAC_ASTRONOMICAL` (2) with model 0. With
`MDC_ZODIAC_SIDEREAL` (1) choose `MDC_AYANAMSA_LAHIRI` (0),
`MDC_AYANAMSA_FAGAN_BRADLEY` (1), `MDC_AYANAMSA_KRISHNAMURTI` (2)
or `MDC_AYANAMSA_RAMAN` (3).
Invalid combinations return 5. Aries is zero. Only astronomical
signs include Ophiuchus, index 8. Use the sign returned with the
interval. See [covering a civil day](moon-days-and-zodiac.md#covering-a-civil-day).

**Houses.** System 0 is Placidus, which trisects semi-diurnal and semi-nocturnal
arcs. When |latitude| ≥ π/2 − true obliquity it uses system 1, Porphyry,
which trisects quadrants in longitude. Check `systemUsed`. System 2, Whole
Sign, starts at the beginning of the sign containing the Ascendant.
Use origin 0 for tropical signs or the ayanamsa for sidereal signs. All
systems require `signOriginRad` in [−π, 2π], even when they ignore it.

For a transit in natal houses, calculate the natal cusps once. Check
`systemUsed`, then pass the transit longitude and those twelve cusps to
`mdcHouseOfLongitude` in the same coordinate convention. No additional
rotation is applied. The call accepts a strictly ordered full turn
including the last-to-first step, and ignores the body's latitude.

**Aspects.** Supply 0 to 65,536 ecliptic longitudes in [−π, 2π].
`ruleCount` and `capacity` must be nonnegative. Always supply `found`.
`lonRad`, `rules` and `out` may be null only when their respective sizes
(`count`, `ruleCount` and `capacity`) are zero. Invalid sizes, missing
required pointers or invalid array values return 5.

A pair qualifies if its shorter-arc separation is within the rule's orb
of the rule angle. Both rule values must be in [0, π]. The smallest
absolute deviation wins, with the first rule winning a tie. Edge and tie
comparisons allow 10⁻¹² rad. With `ruleCount = 0`, a non-null `rules`
selects no rules. Pass `rules = NULL` and `ruleCount = 0` to use these
defaults in order.

| Rule index | Name | Angle | Orb |
|---:|---|---:|---:|
| 0 | Conjunction | 0° | 10° |
| 1 | Opposition | 180° | 10° |
| 2 | Trine | 120° | 8° |
| 3 | Square | 90° | 5° |
| 4 | Sextile | 60° | 6° |
| 5 | Quintile | 72° | 1° |

Convert degrees to radians for custom rules. `found` counts every match.
To size storage, pass `out = NULL` with capacity zero. Each written
`MdcAspect` gives point indices `a < b` in pair order, the rule index
and `orbRad = separation − rule angle`.

**Eclipses.** Kind 1 is penumbral lunar, 2 partial, 3 annular solar,
4 total and 5 hybrid solar. Greatest eclipse minimizes the shadow axis
distance from Earth's centre for a solar eclipse or the Moon's centre
for a lunar eclipse. Solar classification checks shadow cones against
Earth's ellipsoid over the event. See [eclipse comparisons](accuracy.md#eclipses)
for grazing cases.

Pass a supported lunar peak to either detail call. Both return 5 on invalid
input or if no greatest eclipse is within one hour. The details give
`gamma` in Earth equatorial radii (north positive), `penumbralMagnitude`
and `umbralMagnitude` in lunar diameters, then `p1, u1, u2, greatest, u3, u4, p4`
in engine seconds. Those seven times index `altitude` (airless centre,
radians) and bits 0–6 of `visibleMask` in that order. A set bit means the
Moon is above the rise/set threshold. Missing contacts have NaN times
and altitudes and clear bits. See the [definitions](conventions.md).

For a solar eclipse pass the **global** peak from `mdcNextSolarEclipse`.
Invalid inputs, a null output or no global peak within one hour return 5.
At the given sea-level site `c1, c2, maximum, c3, c4` are engine seconds.
Maximum is the closest approach of the two centres,
[held between the contacts](conventions.md) at the very edge of a path.
The same order indexes `altitude`, `azimuth` (airless radians, azimuth east
of north) and bits 0–4 of `visibleMask`. Bits follow the sunrise threshold.
Times can be finite below the horizon. Missing contacts, including C2 and
C3 in a partial eclipse, have NaN times and angles. At maximum,
`magnitude` is measured in solar diameters and can exceed one.
`obscuration` is an area fraction from zero to one. A local miss is a
success with all times and angles NaN and all other fields zero.
An external graze has finite C1 and C4. Use the times to distinguish
a miss from an event with no visible contacts.

The masks sample individual instants. To ask whether **any part** of
an eclipse is visible, also check for a rise between P1 and P4 or
C1 and C4 using the corresponding rise/set window. The body can rise
and set between two contacts. Check for finite, ordered times first.

The constants are those of NASA's Five Millennium Canons: the Sun's radius
959.63″ at 1 au; for solar eclipses the Moon's radius 0.2724880 Earth radii
for penumbral contact and 0.272281 for umbral contact; for lunar eclipses
the Earth's shadow enlarged by Danjon's factor 1.01. The lunar kinds use
the Moon's radius 0.2725076 (the IAU 1982 value, also named by the solar
canon) instead of the lunar canon's 0.2724880. The two differ by 0.0000196
Earth radii, 0.125 km at the canons' equatorial radius of 6378.137 km, which
can change a borderline penumbral or partial classification.

**Constellation inputs.** `mdcConstellation` and `mdcZodiacConstellation`
take ecliptic longitude in [−π, 2π]. `mdcConstellation` also takes ecliptic
latitude in [−π/2, π/2]. Both return 5 for coordinates outside these ranges.

**Sign indices.** In the 13-sign zodiac, `sign` and `signEntered` use
indices 0–12. `starts[k]` is the longitude where sign `k` begins. The
last column gives the `mdcConstellation` index at zero latitude.

| Sign index | Sign | Constellation index |
|---:|---|---:|
| 0 | Aries | 6 |
| 1 | Taurus | 77 |
| 2 | Gemini | 37 |
| 3 | Cancer | 21 |
| 4 | Leo | 45 |
| 5 | Virgo | 85 |
| 6 | Libra | 47 |
| 7 | Scorpius | 71 |
| 8 | Ophiuchus | 58 |
| 9 | Sagittarius | 76 |
| 10 | Capricornus | 11 |
| 11 | Aquarius | 4 |
| 12 | Pisces | 66 |

**Constellation indices.** `mdcConstellation` numbers the 88 IAU
abbreviations in case-insensitive alphabetical order. `Ser` covers
both halves of Serpens (Caput and Cauda).

|  |  |  |  |  |  |  |  |
|---|---|---|---|---|---|---|---|
| 0 And | 1 Ant | 2 Aps | 3 Aql | 4 Aqr | 5 Ara | 6 Ari | 7 Aur |
| 8 Boo | 9 Cae | 10 Cam | 11 Cap | 12 Car | 13 Cas | 14 Cen | 15 Cep |
| 16 Cet | 17 Cha | 18 Cir | 19 CMa | 20 CMi | 21 Cnc | 22 Col | 23 Com |
| 24 CrA | 25 CrB | 26 Crt | 27 Cru | 28 Crv | 29 CVn | 30 Cyg | 31 Del |
| 32 Dor | 33 Dra | 34 Equ | 35 Eri | 36 For | 37 Gem | 38 Gru | 39 Her |
| 40 Hor | 41 Hya | 42 Hyi | 43 Ind | 44 Lac | 45 Leo | 46 Lep | 47 Lib |
| 48 LMi | 49 Lup | 50 Lyn | 51 Lyr | 52 Men | 53 Mic | 54 Mon | 55 Mus |
| 56 Nor | 57 Oct | 58 Oph | 59 Ori | 60 Pav | 61 Peg | 62 Per | 63 Phe |
| 64 Pic | 65 PsA | 66 Psc | 67 Pup | 68 Pyx | 69 Ret | 70 Scl | 71 Sco |
| 72 Sct | 73 Ser | 74 Sex | 75 Sge | 76 Sgr | 77 Tau | 78 Tel | 79 TrA |
| 80 Tri | 81 Tuc | 82 UMa | 83 UMi | 84 Vel | 85 Vir | 86 Vol | 87 Vul |

## Planets module

[mdc_planets.h](../src/mdc_planets.h) accepts NAIF codes 1 Mercury,
2 Venus, 4 Mars, 5 Jupiter, 6 Saturn, 7 Uranus, 8 Neptune, 9 Pluto,
2000001 Ceres, 2000002 Pallas, 2000003 Juno, 2000004 Vesta and
2002060 Chiron. Codes 4–9 identify system barycentres, the centres of
mass of each planet and its moons.

The five small-body ephemerides span 1600-01-01 through 2500-01-01 TDB (Barycentric Dynamical
Time, the time scale of JPL's data, within 2 ms of TT). Each position
or search step needs data at the evaluation time (the anchor) and at
emission, one light time earlier. For a longitude rate, the ±1 h samples
share Earth's segment at the anchor and the body's segment selected by the
first sample's light-time calculation. The sample times need no separate
segment lookups.

| Function | Outputs |
|---|---|
| `mdcPlanetEcliptic` | Geocentric apparent longitude, latitude and retarded distance. Includes light time, solar deflection even behind the disc, aberration and the shared position frame |
| `mdcPlanetLongitudeRate` | Radians per TT day from a centred ±1 h difference. Negative means retrograde |
| `mdcNextPlanetStation` | Next reversal of ecliptic longitude, kind 1 turning retrograde or 2 turning direct |
| `mdcNextRetrogradeCycle` | First cycle with retrograde station after the input. Returns pre-shadow start, both stations, post-shadow end and station longitudes |
| `mdcNextPlanetZodiacIngress` | Next 30° crossing, tropical sign entered (0 Aries through 11 Pisces) and retrograde flag (1 for decreasing longitude). Resume at `when + 60` |
| `mdcNextPlanetLongitude(from, body, targets, count, &when, &targetIndex, &retrograde)` | First time strictly after the input when the longitude reaches one of the targets, in [−π, 2π] radians modulo 2π. Zero-based index of that target and the retrograde flag. Resume at `when` |
| `mdcMostRecentPlanetLongitude` | Last such time strictly before the input, same arguments and the same result for one event. Resume at `when` |
| `mdcMostRecentMoonAspect`, `mdcNextMoonAspect` | Latest exact Moon aspect strictly before the input or earliest strictly after it, with zero-based body and angle indices. Resume at `when` |
| `mdcMoonVoidOfCourseInSign(entry, exit, bodies, bodyCount, angles, angleCount, &start, &end, &hasAspect, &bodyIndex, &angleIndex)` | Last selected aspect in [entry, exit) through exit. With no match, the whole stay, `hasAspect = 0` and indices −1 |

For Moon aspects pass two nonempty arrays with their counts. `bodies` accepts the codes
above and 10 for the Sun. Each `anglesRad` entry in [0, π] requests both signs of the
Moon minus body longitude difference. An opposition at π counts once.
If a ΔT step gives a crossing two engine times, both searches use only
the earlier one. A crossing at either domain endpoint can be returned.
Ties take the first body and then the first angle.
In either direction resume at the exact `when`. Adding or subtracting
even one second can skip a different aspect.
Invalid entries, empty lists or missing coverage for any body through the event return 5.
The Moon is void of course from its last exact aspect in a sign until it leaves that sign.
`mdcMoonSignBounds` in the astro module gives the stay in the chosen zodiac. Pass both of its
bounds, unchanged, to `mdcMoonVoidOfCourseInSign` with the bodies and angles that count.
`hasAspect` is 1 when there was an aspect, and the indices then name its body and angle. It is 0
when there was none, and the whole stay is void.

Do not cut the stay to a calendar day first. The call cannot tell a shortened interval from a whole
one: it succeeds, ignores the aspects outside, and can return a wrong period. Cut the result
instead. A bound that is NaN returns 5, and so does a body whose data do not cover the stay.

**Lists of longitudes.** Pass every longitude of interest to `mdcNextPlanetLongitude` in one
list instead of calling it once for each. One call finds the earliest event, and a long list
[costs less](performance.md#native-calls) than a single longitude because its next event is nearer. For transits
to a chart, give each point's longitude plus and minus each angle, brought into [−π, 2π], and keep the
order so that `targetIndex` leads back to the point and the angle. If a transit is defined by an orb,
put the two edges of the orb in the list. `mdcMostRecentPlanetLongitude` then tells when a transit
already under way began.

A retrograde loop can pass one target three times, and Pluto five times in two years, so do
not stop at the first result when you need all of them. A target that the planet turns back from is
not reached. Within 10⁻⁶ rad (0.2″) of the turning longitude the
[error of the positions](accuracy.md#positions) decides, and the search can give two passages,
one or none. Two different targets can be reached less than a minute apart: always continue from
the exact `when`. Targets reached at one returned time, such as equal ones, give one event with the lowest
index. The search has no time limit of its own. The longest wait for one longitude is
246 years, for Pluto. If the times or the body's data end first, the call returns 5.

A pre-shadow starts when the planet first reaches its later direct-station
longitude. The post-shadow ends when it passes its retrograde-station
longitude again. The entire cycle must fit the supported span, including
the pre-shadow, which can precede the query.
