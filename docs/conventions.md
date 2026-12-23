# Conventions: what each result means

For developers using this library. For each result, this page states exactly what is computed: the
time scale, the frame, the definition of the event and the edge cases. It is the library's
contract. [CONTRIBUTING.md](../CONTRIBUTING.md#versions) says which changes to it need a new major
version, and [CHANGELOG.md](../CHANGELOG.md) lists every change with its size.

Where else to look:
- **Whose definition** each result follows, and why it can be trusted: [sources.md](sources.md).
- **How close** each result comes to its reference: [accuracy.md](accuracy.md).
- **How to call** the functions (units, status codes, buffers, continuation): [api.md](api.md).
- **Rules for contributors** who change a figure or a claim: [CONTRIBUTING.md](../CONTRIBUTING.md).

## 1. Time

- **Input instants and event times** are in engine seconds. `t = 0` is 2000-01-01T11:58:56Z,
  J2000.0 TT expressed in UTC and rounded to the nearest second. At the epoch TT − UTC was
  exactly 64.184 s. The engine-time to UT bridge is therefore exactly **64 s**. For Unix time,
  `t = unixSeconds − 946727936`.
- **Other time units.** `mdcMoonAge` gives elapsed days. `mdcGmst`, `mdcLmst`, `mdcGast` and
  `mdcLast` give sidereal seconds in [0, 86400). `mdcMoonNode`, `mdcMoonApogee`,
  `mdcMoonApogeeEcliptic` and `mdcPlanetLongitudeRate` give longitude rates in radians per day.
- **The input clock is read as UT1.** Positions are evaluated at Terrestrial Time, reached
  internally with the **Espenak–Meeus ΔT model**. Never apply ΔT before calling. Passing UTC leaves
  DUT1 (under 0.9 s while leap seconds exist) in the sidereal clocks and the horizon.
- **Supported inputs** span −40 through +10 Julian centuries from the epoch, inclusive, about
  −2000 to +3000: the ΔT model's published range, −1999 through +3000, rounded to whole
  centuries. The [first model TT date](accuracy.md#domain-and-unmeasured-effects) is −2001-12-03
  (proleptic Gregorian), slightly before that range.
  Functions return `ArgumentRange` for out-of-range times, NaN or ±infinity. Some core and
  astro searches can return events outside that interval. See the
  [search endpoint rules](api.md#continuation-and-endpoint-rules).

**Clock times use the model throughout.** There is no option to supply measured ΔT. The model
exceeds observed ΔT by [6.336 s](accuracy.md#δt-and-calendar-time) on 2026-11-16, so event times
come out a few seconds early: phases of 2020–2026 by 4.63 s on average and 7.63 s at most against
IMCCE's UTC seconds. A time printed to the minute changes only when it lies that close to a rounding
edge. In 2000–2055 the RMS difference between unrounded library phase times and USNO's printed UT
minutes is close to that expected from [minute rounding alone](accuracy.md#published-almanacs). The
largest difference exceeds half a minute. The RMS difference grows in 2056–2100. USNO does not publish
the effective ΔT it uses. See the [comparison by era](accuracy.md#δt-and-calendar-time).

## 2. Frames

- **Angles and distances** are in radians and kilometres. Periodic angles normally wrap to
  [0, 2π). Input longitudes, including targets, are in [−π, 2π] and latitudes in [−π/2, π/2].
  Geographic longitude is east-positive and latitude north-positive. Both poles are valid.
- **Positions** of the Sun, the Moon and the planets are **apparent and geocentric** (light time,
  aberration and, for the planets, the Sun's light bending included), on the **true ecliptic and
  equinox of date**.
- **The frame** is IAU 2006 bias and precession in the Fukushima–Williams form, plus the **position
  nutation**: the 77 IAU 2000B terms evaluated with the IERS Conventions 2010 polynomial arguments
  and the IAU 2006 adjustment. Every position, chart angle, house cusp, node, ayanamsa and
  constellation boundary uses it, so they are mutually consistent.
- **`mdcNutation`** gives IAU 2000B nutation with linear arguments and fixed planetary offsets,
  as in SOFA `iauNut00b`. **`mdcGast` and `mdcLast`** use this nutation for IAU 2006 apparent
  sidereal time. Reconstructing a position with `mdcNutation` can give a different result.
- **`mdcGmst` and `mdcLmst`** are mean sidereal time by the IAU 1982 formula, on the input clock.
- **The chart's meridian** (RAMC, and from it the Ascendant, the Midheaven and the house cusps)
  uses apparent rotation with the position nutation. RAMC can therefore differ from `mdcLast`
  converted to radians. See the
  [clock and chart measurements](accuracy.md#clocks-chart-angles-and-astrology).
- **`mdcMoonEquatorial` and `mdcSunEquatorial`** rotate the apparent geocentric ecliptic
  positions by the true obliquity (IAU 2006 mean obliquity plus position nutation).
  Right ascension in [0, 2π) and declination in [−π/2, π/2] are radians on the
  true equator and equinox of date. Ranges in km match the ecliptic calls.
- **Distances:** the Moon's is the geometric distance at reception; the Sun's and the planets' are
  the light-time distances. Sizes use these distances (§3).
- **Local sky** (`mdcMoonHorizontal`, `mdcSunHorizontal`): airless, for an observer at sea level on
  the WGS84 ellipsoid; latitude is geodetic. The exact parallax vector is applied to both bodies.
  Azimuth runs eastward from north and is undefined at the zenith and nadir. No refraction, polar
  motion, observer height or terrain.
- **Moon parallactic angle** (`mdcMoonParallacticAngle`) measures the
  position angle of the zenith at the airless topocentric Moon from
  celestial north toward east, in (−π, π]. At the geographic North
  Pole it is zero and at the South Pole it is π. At zenith or nadir
  there is no unique direction toward the zenith. The library treats
  an absolute cosine of altitude at most 4 × 10⁻¹² as singular and
  returns NaN on success. This includes rounding in local rotation
  at the ends of the time range.
- **Geographic subpoints** (`mdcSunMoonSubpoints`) are the places where the Sun and the Moon are
  exactly overhead: the points at sea level where the vertical of the WGS84 ellipsoid passes
  through the apparent centre. Longitude is in [−π, π) and geodetic latitude in [−π/2, π/2]. The
  positions and distances are those of the equatorial calls, and the Earth's rotation is that of
  the local sky, so a horizontal call at a subpoint gives an altitude of 90°.

Details: [time-and-coordinates.md](time-and-coordinates.md).

## 3. Core results (`mdc.h`)

- **Phases.** New moon, first quarter, full moon and last quarter are the instants when the Moon's
  apparent longitude exceeds the Sun's by 0°, 90°, 180° and 270°, both seen from the Earth's centre.
  A phase instant is therefore the same everywhere.
- **The eight phases** (`mdcPhaseOctant`, `mdcNextOctantAfter`): eight half-open 45° sectors of
  that longitude difference, **starting at the quarter events**, numbered 0 new, 1 waxing crescent,
  2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent. A
  quarter event of kind k begins sector 2k; the even boundaries are the same instants as the phases.
- **A Moon–Sun angle** (`mdcNextMoonElongation`, `mdcMostRecentMoonElongation`): the instant when
  the Moon's apparent longitude minus the Sun's (`mdcElongation`) reaches a target in [−π, 2π]
  radians, taken modulo 2π. The angle only grows, so each lunation reaches each target once. Multiples
  of 90°, 45° and 12° give the instants of the phase, octant and tithi calls, to within 0.1 ms of
  rounding. The next search looks strictly after its input and the
  previous one strictly before. Both return the same instant for one event, from any start, so a
  walk in either direction continues from the exact returned time. Where the ΔT model steps back,
  the event is reported once, at the earlier engine time, as for [exact Moon aspects](#5-planets-module-mdc_planetsh).
  An input whose own angle equals the target belongs to neither search, so the result is a lunation
  away. Rounding decides this for a target less than 10⁻⁹ rad (0.4 ms) from the angle at the input.
  Like the phase calls, the next search can return a time past the supported times. The previous
  one gives NaN for an event before them.
- **Perigee and apogee** (`mdcNextMoonApsis`, `mdcMostRecentMoonApsis`): the instants when the
  geometric distance between the centres of the Earth and the Moon, as in `mdcMoonEcliptic`, is
  least (kind 0) or greatest (kind 1). These are extremes of the real distance, not points of a mean or
  osculating orbit like [the lunar apogee](#4-astro-module-mdc_astroh) of the astro module. The next
  search looks strictly after its input and the previous one strictly before. Both return the same
  instant and the same distance for one event, from any start, so a walk in either direction
  continues from the exact returned time. No event falls on a step of the ΔT model. The distance is
  the number `mdcMoonEcliptic` gives at the returned time. It cannot be given outside the supported
  times, so for an event there both searches return NaN for the time and the distance and −1 for the
  kind. The library has no call for "supermoons":
  [no authority defines the word](moon-position.md#perigee-and-apogee).
- **USNO's day name** (`mdcPhaseUsno`): the name the U.S. Naval Observatory gives a civil day. It is
  the lit percent of the disc at local noon, rounded to a whole percent: 0 is new, 100 full, 50 a
  quarter, below 50 a crescent and above 50 a gibbous, waxing while the elongation is under 180°. The
  function returns the percent and one of the eight values of `mdcPhaseOctant`, for the instant the
  caller gives; the caller passes local noon of the day, because the function has no time zone. This
  is a naming rule for days, not the 45° sectors, so the two can give different values at the same
  instant, and a day is named after a quarter only when its rounded percent is exactly 50. The
  names follow from that rule, so a phase can have more or fewer than one day of its own name: in
  1950–2050 about one full moon in six has two days named Full Moon and a few have none. The counts
  are in [accuracy.md](accuracy.md#us-naval-observatory).
- **The phase of a day** (`mdcDayPhase`): one of the eight values of `mdcPhaseOctant` for a whole day
  [from, to), given as two instants, normally two local midnights. System 0, astronomical: a day that
  contains one of the four phase instants has its value, 0, 2, 4 or 6, and any other day has the odd
  value between its neighbouring phases. System 1, astrological: the 45° sector that begins in the
  day, or else the sector the day lies in. The instants are those of `mdcNextPhaseAfter` and
  `mdcNextOctantAfter`. An instant equal to `from` belongs to the day and one equal to `to` to the
  next day, so consecutive days count each instant once. A day can last up to 48 hours, which is less
  than any sector, so it never contains two. On a day with a phase instant both systems give the same
  value. USNO defines the phases as instants; giving a day the name of the instant in it is a
  convention that this library fixes. [Choosing a phase name](choosing-a-phase.md) gives the default for each use.
- **Tithi** (`mdcTithi`): one of the thirty 12° steps of the Moon's elongation from the Sun, numbered
  from the new moon. Tithis 1–15 are the waxing half and end at the full moon; 16–30 are the waning
  half and 30 ends at the new moon. A tithi ends when the apparent elongation gains another 12°, so
  it lasts between 20.0 and 26.9 hours. The function returns the number and the two instants that
  bound it. The start belongs to this tithi and the end to its successor, including
  the transition from 30 to 1. It does not depend on place or ayanamsa.
  The Indian Astronomical Ephemeris prints the
  numbers 1–15 with S (the bright half) and 16–30 as K 1–K 14 and K 30. Near the ends of the
  supported times the bounds can fall outside them.
- **Age** (`mdcMoonAge`) is the time elapsed since the most recent new moon. `mdcMostRecentNewMoon`
  returns the latest new moon at or before its input, which can precede the input domain. Passed
  an in-range new moon it returned, it returns that same instant, and `mdcMoonAge` there gives 0.
- **Lit fraction** (`mdcPhaseInfo`): the lit fraction of the disc, from the phase angle of the
  Sun–Moon–Earth triangle on the apparent directions and the distances above. The Sun's latitude is
  neglected in this triangle. The phase fraction is the longitude difference in turns.
- **Physical lunar phase angle** (`mdcMoonPhaseAngle`) is the angle Sun–Moon–observer for an
  observer at the Earth's centre, as JPL Horizons defines its quantity 43, φ. It is measured at the
  Moon at the moment the light left it, between the apparent direction of the Sun and the
  direction to the observer at the input time. It runs from 0 for a fully lit disc to π for a dark
  one. At a full or new moon it does not quite reach 0 or π, because those events compare
  longitudes only and the Moon usually stands north or south of the ecliptic. The lit fraction
  above does not use this angle.
- **Earthshine** (`mdcEarthshine`): the lit fraction of the Earth seen from the Moon, taken as the
  complement of the Moon's.
- **Direction of the lit edge** (`mdcMoonBrightLimbAngle`): from the geocentric directions, before
  parallax; near new and full moon the direction seen from a place can differ widely.
- **Apparent size** (`mdcMoonSemidiameter`, `mdcSunSemidiameter`): asin(R / d), with R = 1737.4 km
  for the Moon and 695 700 km for the Sun (IAU 2015 B3), the radii JPL Horizons also uses.
- **Rise and set** (`mdcSunRiseSet`, `mdcMoonRiseSet`): the **upper limb** on a sea-level horizon
  with 34′ of standard refraction, as USNO defines it. The Sun uses its fixed 16′ semidiameter; the
  Moon its distance-dependent semidiameter and a spherical parallax approximation. These thresholds
  are a calendar convention and differ on purpose from the local-sky functions (§2). Each call
  returns the **first** rise and the **first** set in `[dayStart, dayStart + 86400)`, clipped to the
  domain; an absent event is NaN with success status. On the rare polar days with two events of the
  same kind, the second is not returned. Details: [rise-set.md](rise-set.md).
- **Rise and set in a day of another length** (`mdcMoonRiseSetWindow`, `mdcSunRiseSetWindow`): the
  same events, for a window [from, to) of up to 48 hours. This suits civil days of 23 or 25 hours.
- **Sun altitude crossings** (`mdcSunAltitudeCrossings`) give the first upward and first downward
  passages of the centre through an airless altitude in [−π/2, π/2] radians, as measured by
  `mdcSunHorizontal`. Civil, nautical and astronomical twilight use −6°, −12° and −18°.
  Touching the zenith or nadir is never a crossing.
- **Moon transits** (`mdcMoonTransit`) give the upper and lower passages through the local
  meridian (apparent hour angles 0 and π). A transit can occur below the horizon. The Moon's
  changing declination can put its highest altitude before or after upper transit. Longitude
  defines the meridian even at a pole.
  Both calls use engine seconds and the same clipped, half-open day as rise and set. Each
  absent event is NaN on success. Invalid times, locations, altitudes or null outputs return 5.
- **Next and windowed transits** give the same meridian passages without the limit to one of each
  kind in a day. `mdcNextMoonTransit` finds the first upper (kind 0) or lower (kind 1) transit
  strictly after the given time. `mdcMoonTransitsWindow` lists both kinds from the start of a
  window of at most 48 hours up to, but not including, its end. A civil day can contain two
  passages of one kind, and then both are listed. The latitude does not affect the time.
- **Next moonrise** (`mdcMoonNextRise`): the first moonrise strictly after `from`, through 30 hours
  later or the domain end, whichever comes first; NaN when there is none. Resume at the returned
  time to get the next one.
- **Lunar day** (`mdcLunarDayNumber`) is 1 plus the number of local moonrises after the most
  recent new moon through `t`. A rise at `t` counts unless it coincides with the new moon.
  `mdcLunarDayBounds` gives the same number. Its start is the later of that new
  moon and the last rise at or before `t`. Its end is the next lunar day start below,
  including the 30-hour limit. A start before the input range or a missing end is NaN.
  Every call that needs a moonrise finds the same instant for it, whatever window it searches, so
  the count changes exactly at the rise that `mdcMoonNextRise` returns. If a new moon coincides
  with a rise, day 1 starts there.
- **Complete lunar day** (`mdcLunarDayInterval`) has the same number and start. Its end is the
  earlier of the next moonrise and the next new moon, even when the Moon stays below the horizon
  for days. The day contains its start and not its end. A bound outside the supported times is
  NaN. If the new moon that begins the count lies before the supported times, the number still
  counts from it.
- **Next lunar day start** (`mdcNextLunarDayStart`): the earlier of the next new moon and the next
  moonrise, both strictly after `from`, within the same 30 hours. A new moon starts day 1 even when
  no moonrise precedes it, as in polar winter. NaN when neither falls in the window. Resume at the
  returned time.
- **Tropical sign changes** (`mdcNextZodiacIngress`): the Moon's apparent longitude crossing a
  multiple of 30°, counted from the true equinox of date; no ayanamsa.
- **Longitude crossings.** `mdcNextMoonLongitude` finds the next time the Moon's apparent longitude
  reaches the caller's target. Adding an ayanamsa to the target once gives a fixed offset.
  For a moving sidereal boundary, use `mdcNextMoonLongitudeSidereal` (§4).
- **Previous crossings** (`mdcMostRecentMoonLongitude` and the most recent searches of the astro
  module) find the last crossing strictly before the given time, by the same
  definitions as the next searches. If the body is exactly at the target, they return the crossing
  one revolution earlier. In the astro module, up to 10⁻¹² rad past the target counts as being at
  it. The constellation calls report the sign that the body **entered** at that time, as time runs
  forward.

  A previous and a next search return nearly the same time for one crossing, within the search
  limits below. The exceptions are the eight instants from −500 to 2050 where the
  [ΔT model](#5-planets-module-mdc_planetsh) steps back. A longitude reached inside such a step is
  reached twice in engine time, and the two directions can then differ by up to 0.26 s.

**Search limits.** Phase, octant, tithi, Moon–Sun angle, sign and longitude searches stop refining
when the correction falls below 0.01 s or the iteration limit is reached. The limit is 12 iterations
for phases, octants, tithis and Moon–Sun angles and 30 for sign and longitude crossings. The returned
time of a phase or an octant can therefore fall on either side of the boundary. Use the returned kind
or octant. The perigee and apogee searches use the same 0.01 s and up to 30 iterations, on the change
of the distance over the ten minutes around the event. This adds
[at most 0.06 s](accuracy.md#perigee-and-apogee) to the time.

The [rise and set scanner](rise-set.md#how-the-scanner-finds-short-intervals) subdivides intervals
that might hide a crossing only while they are wider than 0.1 ms. Once it has a crossing between
two times, it narrows them until no representable time remains between them and returns the later
one. The Sun's rises, sets and altitude crossings and `mdcMoonTransit` stop after 48 such steps at
the latest. Moonrise, moonset and the next and windowed transits have no such limit. See the [paging and continuation rules](api.md#continuation-and-endpoint-rules).

## 4. Astro module (`mdc_astro.h`)

- **The Ascendant** comes from the intersection of the ecliptic and the horizon. Let
  `d = north ecliptic pole × zenith`. If `d` is zero, the planes coincide and the library uses
  (Midheaven + π/2) mod 2π. Otherwise the east projection of `d` selects the point. A positive
  projection selects `d` and a negative one selects `−d`. In either case the point lies on the
  eastern horizon and (Ascendant − Midheaven) mod 2π ∈ (0, π). At zero projection neither point
  is strictly east and the library keeps `d`. A zero projection occurs only at or inside the polar
  circles. Near one, and at the poles, rounding can make the difference exactly 0 or π.
- **Placidus is undefined for |latitude| ≥ 90° − true obliquity.** There `mdcHouseCusps` uses
  Porphyry and reports it in `systemUsed`. It never returns approximate Placidus cusps.
- **Whole Sign cusps are the starts of the signs.** They are exactly the values at which
  `mdcZodiacPosition` begins each sign, so it places a cusp in its own sign at offset 0. This
  holds for the tropical zodiac with `signOriginRad` 0, and for a sidereal zodiac with the value
  that `mdcAyanamsa` returns at the same time.
- **House by longitude** (`mdcHouseOfLongitude`): a house contains the longitudes from its own
  cusp eastward up to the next cusp. The cusp belongs to the house it begins. This is the library's
  own convention. The longitude and the twelve cusps must be in the same zodiac. The body's latitude
  and the time play no part. The cusps must go once round the circle in strictly increasing order.
  Near the poles `mdcHouseCusps` can return two equal cusps, also with Porphyry. Such a set has a
  house of zero width and returns 5.
- **The Lot of Fortune**, or Pars Fortunae (`mdcParsFortunae`), follows
  [Paulus Alexandrinus, chapter 23](references.md#charts-constellations-and-counting-conventions).
  By day it is the Ascendant plus the Moon's longitude minus the Sun's. By night the Sun and the
  Moon change places. The Ascendant is that of `mdcChartAngles` and the longitudes are the apparent
  ones of date, so the result is tropical. The library decides between day and night by the Sun's
  centre: altitude 0 or more in `mdcSunHorizontal` is day. Sunrise is defined differently, by the
  upper limb with refraction. Just after sunrise and just before sunset the lot therefore still
  uses the night formula, for a few minutes at middle latitudes and longer near the poles.
- **Ayanamsa** is the signed angle to subtract from an apparent ecliptic longitude for
  sidereal longitude. `mdcAyanamsa` returns the mean offset plus the position nutation
  in longitude, in radians. It and the sidereal searches accept the following models
  over the full input range in §1. Other model numbers return 5.
  - **0 Lahiri.** Mean 23°51′25.53″ at J2000 plus IAU 2006 general precession.
  - **1 Fagan–Bradley.** Mean 24°02′31.36″ at 1950.0 plus IAU 2006 general precession from
    that epoch. Fagan and Firebrace's
    [*Primer of Sidereal Astrology*](references.md#charts-constellations-and-counting-conventions),
    p. 13, places the mean vernal point at sidereal longitude 335°57′28.64″ at 1950.0, and the
    ayanamsa is what remains to 360°. The library reads 1950.0 as the Besselian epoch,
    JD 2433282.42346 on TT, because p. 137 states that the book's yearly positions are for
    Besselian years. Reading it as 1 January 1950 instead would change the offset by 0.01″.
    The book's own yearly table for 1800–2000 stays
    [within 1.328″](accuracy.md#faganbradley-offsets) of this definition.
  - **2 Krishnamurti.** His annual table for 1840–2001. It prints whole arcminutes, so each value
    is uncertain by about 30″ and neighbouring years differ by 0′ or 1′. Before 1840 the library
    continues the first row with IAU 2006 general precession, and after 2001 the last row with his
    50.2388475″ per year.
  - **3 Raman.** His annual table for 1880–2000, printed to 1″. Outside it the library continues
    the first and the last row with his 50⅓″ per year.

  For models 2 and 3 the library treats the printed values as mean offsets on 1 January
  at 00:00 TT, interpolating linearly between successive Gregorian year starts. A fraction
  of a year uses the actual length of that calendar year. Raman, *A Manual of Hindu
  Astrology* (1972), [p. 54](https://archive.org/details/ISVP_a-manual-of-hindu-astrology-by-venkat-raman-english-raman-publications-banglore/page/n56/mode/2up),
  extends the yearly value “by considering the precession for the odd days”.
  Krishnamurti's [pp. 140–141](https://archive.org/details/in.ernet.dli.2015.128044/page/n164/mode/2up)
  label the column “English Year” and give an annual increment beyond 2001.
  These support starting each value at the beginning of its year. The precise clock
  epoch and treatment of nutation are library conventions.
- **The ascending lunar node.** `mdcMoonNode` gives its longitude and rate. The mean node uses
  the IERS Conventions 2010 polynomial plus position nutation in longitude. Its rate is the
  polynomial's derivative plus a centred difference of the nutation at ±1 TT hour. The true
  (osculating) node is where the Moon's instantaneous orbit crosses the ecliptic northward.
  To find this node and its rate, the library estimates velocity and acceleration by central
  differences of the Moon's apparent geocentric position at `t` and `t ± 3600` engine seconds.
- **Lunar apogee** (`mdcMoonApogee`, also called Lilith) is the longitude of perigee plus π
  on the true equinox of date, in [0, 2π). Kind 0 uses the mean element of Simon et al.
  (1994), §3.4(b.3). Kind 1 uses Ω + ω from the instantaneous geometric geocentric orbit.
  This element sum differs from the longitude of the direction to the apogee point on an
  inclined orbit. Both include position nutation. TT stands in for TDB
  (Barycentric Dynamical Time, which stays within 2 ms of TT). The signed rate
  in radians per TT day uses a centred difference at ±0.01 day, unwrapped across zero.
  The full input range in §1 applies, including the endpoints where the rate samples
  extend beyond it. Invalid times, other kinds and null outputs return 5.
- **Direction of lunar apogee** (`mdcMoonApogeeEcliptic`) is geometric
  and geocentric, on the true ecliptic and equinox of date. For kind 0
  the apogee of [Simon et al.'s mean orbit](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=8)
  (1994, p. 670, §3.4(b.3)) is rotated about its ascending node into
  the ecliptic of date. The inclination, node and perigee all come
  from that section, and the node is the one `mdcMoonNode` returns
  for kind 0. Kind 1 points opposite the eccentricity vector of the
  instantaneous orbit. Both kinds add position nutation once to the
  projected longitude. Longitude is in [0, 2π) and latitude in [−π/2, π/2],
  in radians. The rate differentiates the projected longitude with
  the same units, stencil and clock as the element rate above. The full
  input range applies. Invalid times, other kinds and null outputs
  return 5. An undefined orbital plane or apsis gives NaNs on success.
  If this happens only at a rate sample, only the rate is NaN.
- **Previous Sun crossings.** `mdcMostRecentSunLongitude` searches the
  apparent geocentric tropical longitude and `mdcMostRecentSunLongitudeSidereal`
  subtracts the moving ayanamsa. Both return the last crossing strictly
  before the input, using engine seconds over the full interval. A backward
  gap of at most 10⁻¹² rad selects the preceding revolution.
  `mdcMostRecentSunZodiacConstellation` uses that same tolerance to step
  past an entry in the moving 13-sign zodiac and reports the sign entered
  in forward time. Outside the supported interval or without a bracket
  the result is NaN on success and the constellation sign is −1. Invalid
  input times, targets outside [−π, 2π], nonfinite arguments, unsupported
  ayanamsas or null outputs return 5.
- **A sidereal crossing** occurs when the Sun's or Moon's apparent longitude minus the moving
  ayanamsa reaches the target. The search subtracts the mean values because the common nutation
  in longitude cancels.
- **Aspects** use the shorter arc between two ecliptic longitudes, without rounding to whole
  degrees. Rule angles and orbs are in [0, π]. A rule matches if
  \|separation − angle\| ≤ orb + 10⁻¹² rad. A later match replaces the current one only if it
  reduces the absolute deviation by more than 10⁻¹² rad. The earlier rule wins ties within that
  tolerance. See [defaults and custom rules](api.md#astro-module).
- **Eclipses:** the instant of greatest eclipse and its type, by the definitions of NASA's Five
  Millennium Canons. Lunar: the Earth's shadow enlarged by Danjon's rule, as in NASA's lunar canon, with the Moon's radius
  ratio 0.2725076 (the IAU 1982 value; NASA's lunar canon uses 0.2724880, which can change a
  borderline penumbral or partial type). Solar: the canon's lunar radius ratios (0.2724880 for
  penumbral contact, 0.272281 for umbral), with the shadow cones tested against the Earth's WGS84
  ellipsoid.
- **Lunar contacts.** Supply the greatest eclipse in engine seconds within the input range.
  A peak within one hour of the calculated instant identifies the same eclipse. Both calls
  return 5 for a missing match or invalid arguments, including a null output. Times refer to
  the whole Earth. P1/P4 bound penumbral overlap, U1/U4 umbral overlap and U2/U3 totality.
  The contacts solve for the changing angular separation of the Moon and shadow axis
  equalling the shadow radius plus the lunar radius (minus for totality). Absent contacts
  have NaN times and altitudes. At greatest eclipse, gamma is the perpendicular distance
  from the shadow axis in Earth equatorial radii, positive north. Each magnitude is the
  overlap along the line of centres as a fraction of the Moon's diameter. An umbral
  magnitude below zero means the Moon misses the umbra.
- **Lunar visibility.** At P1, U1, U2, greatest, U3, U4 and P4 in order, the altitude is
  that of the airless topocentric centre in radians at the sea-level location (§2).
  Bit 0 through bit 6 of the mask refer to these instants. A bit is set only when the
  event exists and the upper limb is above the standard moonrise threshold (§3).
  This tests the same conventional parallax and refraction as moonrise. Testing the
  returned centre altitude against zero would give a different result.
- **Local solar eclipses.** Supply the global peak in engine seconds within the input
  range. As for the Moon, an invalid argument or no peak within one hour returns 5.
  The site is at sea level on the WGS84 ellipsoid. C1 and C4 are the instants when the
  separation of the apparent topocentric centres equals the sum of the two semidiameters.
  C2 and C3 are those when it equals their difference. The solar canon's penumbral lunar
  radius applies to C1, C4, magnitude and obscuration, and its umbral radius to C2 and C3.

  Maximum is the instant when the centres are closest. The discs change size during an
  eclipse, so at the very edge of a path a short phase can begin after that instant or end
  before it. Maximum is then the nearest contact: C2 or C3 when they exist, otherwise C1 or C4.
  It therefore always lies within the innermost phase. This rule is the library's own. On
  crossing the edge of a central path the returned time can
  [step by up to 0.57 s](accuracy.md#solar-maximum-at-the-edge-of-a-path).

  Magnitude and obscuration are those at maximum. The Sun's airless altitude and azimuth in
  radians (§2) and the visibility bits run in C1, C2, maximum, C3, C4 order. Bit 0 is C1. A bit is
  set for an existing event above the sunrise threshold (§3). Contact times
  include those below the horizon. Missing times and angles are NaN.
  At maximum, magnitude is the sum of the angular radii less the separation,
  divided by the Sun's angular diameter. It can exceed one in totality.
  Obscuration is the area shared by the two apparent discs divided by the Sun's
  disc area, in [0, 1]. A local miss returns 0 with all times and angles NaN,
  both measures zero and no bits set. An external tangency has finite C1 and C4.
- **Constellations** (`mdcConstellation`): the IAU's 1928 boundaries (Delporte, 1930), lines of
  constant right ascension and declination of the equinox B1875.0, searched in the order of Roman's
  table (1987, CDS VI/42) with each value restored to Delporte's exact second or arcminute. The
  position is moved to B1875.0 with IAU 2006 precession, the position nutation removed first. The
  FK4 frame of the 1875 coordinates is not modelled separately.
- **The 13-sign zodiac** (`mdcZodiacConstellation`) uses the constellation at the given longitude
  and zero latitude. The Sun's sign describes its ecliptic projection. Near a boundary even the
  Sun's small latitude, which the library does not publish, can place it in a different
  constellation. The Moon and the planets can lie in another constellation; pass their longitude
  and latitude to `mdcConstellation`. Over the whole domain the
  ecliptic passes through exactly 13 constellations. The signs are fixed to the stars: their starts
  move about 1.4° a century, and they are unequal, 6° to 44° wide
  (`mdcZodiacConstellationStarts`).
  A start returned by that call belongs to the sign it begins, at offset 0. The next smaller
  `double` belongs to the sign before.
- **Zodiac position** (`mdcZodiacPosition`) takes any apparent geocentric longitude of date and
  gives the sign, how far into the sign it is, and how wide the sign is. System 0 is the tropical
  zodiac: twelve signs of 30° from the true equinox. System 1 is the sidereal zodiac: the same
  signs, moved forward by the ayanamsa at that time. Both number Aries 0 to Pisces 11. System 2 is
  the 13-sign zodiac above, with its own numbering and unequal widths. Latitude plays no part.
- **Complete sign stays** (`mdcMoonSignBounds`, `mdcSunSignBounds`) give the sign the Moon or the
  Sun is in, and the times it entered and leaves. The entry belongs to the stay and the exit to the
  next one, so consecutive stays join without a gap. The bounds do not depend on the time asked
  about: every `t` inside a stay returns the same two values. Where the ΔT model steps back and a
  boundary is reached twice, the earlier time counts. A longitude looked up separately at such a
  bound can still round into the neighbouring sign, so use the sign returned with the stay.
- **A change of sign in that zodiac** (`mdcNextSunZodiacConstellation`,
  `mdcNextMoonZodiacConstellation`) occurs when the body's longitude reaches the moving start of
  the next sign. The search treats a boundary at most 10⁻¹² rad ahead at `from` as already reached.
  The estimate in `when` can fall slightly before the crossing, so `mdcZodiacConstellation` can
  still give the old sign. On success with a finite `when`, use `signEntered` for the new sign.

## 5. Planets module (`mdc_planets.h`)

- **A planet's position** is its apparent place, in the IAU order: light time, the Sun's light
  bending (SOFA `iauLd`, applied behind the solar disc too), annual aberration (`iauAb`), then the
  frame of §2. Bodies are NAIF codes; 4–9 are DE441's **system barycentres** (the planet with its
  moons).
- **Planet inputs and returned events** must lie within the domain (§1), including all four times
  of a retrograde cycle. **Ceres, Pallas, Juno, Vesta** (NAIF 2000001 through 2000004
  respectively) and **Chiron** (NAIF 2002060) are further limited to JPL's integration span,
  1600-01-01 through 2500-01-01 TDB. A position also needs the body at emission, one light time
  earlier. All positions, rates, stations, cycles, sign changes and Moon aspect searches
  use the same geocentric apparent frame and time scales as the planets. Out-of-range
  times and unavailable ephemeris data give `ArgumentRange` (5).
- **Longitude rates** in radians per TT day use a centred difference of apparent longitudes
  one TT hour before and after the requested instant. Both samples use the same ephemeris
  segments for Earth and the body to avoid a jump at a join. A sample can fall slightly outside
  the selected segment.
- **Exact Moon aspects** (`mdcMostRecentMoonAspect`, `mdcNextMoonAspect`) are the instants
  when the Moon's apparent geocentric longitude minus a body's equals either sign of a
  requested angle modulo 2π. Both longitudes use the true ecliptic and equinox of date.
  Angles are in [0, π] radians. Body codes are the planet codes above plus 10 for the Sun.
  The search returns the last instant strictly before or the first strictly after its input
  in engine seconds, and zero-based body and angle indices. Ties use the first body, then
  the first angle. Each opposition counts once because +π and −π describe
  the same crossing. Resume at the returned time in either direction.
  Both directions refine the same crossing within the same pair of
  whole engine seconds, clipped at the limits of coverage. Refinement
  proceeds in time order until the two times are adjacent doubles.
  The later endpoint belongs to the new side of the crossing. This
  gives a common answer even where rounding in the positions puts
  successive doubles on alternating sides of the target. The one-second
  bracket does not limit the separation of two different aspects.
  A crossing at either supported endpoint is eligible from inside the range.
  The Espenak–Meeus pieces step back at eight joins from −500 through 2050.
  The largest step is 0.251 s at 1600. The step at 2005 is 0.050 s.
  Engine times in each step repeat a short stretch of TT. Both aspect
  searches report a crossing in that stretch once, at the earlier engine
  time. The positions at the later time still show the same exact aspect.
  All bodies must cover the search. Empty lists, invalid arguments,
  null pointers and searches outside available times return 5. Which bodies, angles
  and sign boundaries define a void-of-course period is the caller's choice.
- **Void of course** (`mdcMoonVoidOfCourseInSign`): the Moon is void of course from its last exact
  aspect in a sign until it leaves the sign. No authority fixes which bodies and angles count, so
  the caller chooses them, and the caller's bounds of the stay decide the zodiac. The aspects are
  those of the exact aspect searches above. An aspect at the entry counts and one at the exit does
  not, because the exit belongs to the next sign.
  An aspect exactly at entry gives `hasAspect = 1`. If there is none,
  return the whole stay, `hasAspect = 0` and both indices −1. A contact
  at exit belongs to the next stay. The arrays must be nonempty and every
  requested body must cover the interval, including light travel where
  applicable. Invalid inputs, null outputs, insufficient data and failed
  solves return 5.
- **A station** is where the apparent **ecliptic longitude** stops and reverses. Almanacs such as
  NAOJ's use right ascension, which gives a different instant.
- **A retrograde cycle's pre-shadow** begins when the planet, still direct, first reaches the
  longitude of its direct station. The **post-shadow** ends when, direct again, it passes the
  longitude of its retrograde station.
- **A planet's sign change** is a crossing of a multiple of 30° by its apparent longitude, in the
  tropical zodiac of the true equinox of date. Each crossing in either direction is its own event,
  so a retrograde loop can cross a boundary three times. A station that turns back short of a
  boundary crosses nothing.
- **A planet's longitude** (`mdcNextPlanetLongitude`, `mdcMostRecentPlanetLongitude`): the instant when
  the apparent longitude of `mdcPlanetEcliptic` reaches one of the caller's targets, each in [−π, 2π]
  radians and taken modulo 2π, in either direction of motion. The next search looks strictly after
  its input and the previous one strictly before. Both return the same time, target index and
  direction for one event, from any start, so a walk in either direction continues from the
  exact returned time. Every passage in a retrograde loop is its own event. A station that turns
  back short of a target reaches nothing, and one that turns within the error of the positions, 10⁻⁶ rad,
  gives two passages, one or none.
  Times are solved to 0.01 s, so targets reached closer together than that can come out in either
  order. Targets that come out at one time are one event with the lowest index.
  Where the ΔT model steps back, the event is reported once, at the earlier engine time, as for exact
  Moon aspects. At multiples of 30° the times agree with `mdcNextPlanetZodiacIngress` to the
  half second to which that search is solved.

## 6. What this library does not claim

- **Not an ephemeris of record.** Positions come from the library's own series and its fits to
  JPL DE441 and Horizons, not from those ephemerides directly. The [position comparisons](accuracy.md#positions) at equal
  Terrestrial Time use JPL DE441 for the Sun, Moon and planets and JPL Horizons for small bodies.
- **Clock times depend on the ΔT model** (§1). They can differ from observed times and from
  published almanac times.
- **Not valid outside the declared domain**, by construction (§1).
- **The local sky is airless and at sea level** (§2); rise and set use the standard thresholds
  (§3). Weather, terrain and observer height are not modelled.
- **Planets are geocentric only**, Mercury–Pluto, Chiron, Ceres, Pallas, Juno and Vesta. Mars–Pluto are
  system barycentres.
- **Houses:** Placidus, Porphyry and Whole Sign only. **Ayanamsa:** Lahiri, Fagan–Bradley, Krishnamurti and Raman.
- **Solar eclipses** use smooth circular limbs. There is no lunar terrain model or path map.
