# Conventions: what each result means

For developers using this library. For each result, this page states exactly what is computed: the
time scale, the frame, the definition of the event and the edge cases. It is the library's
contract: a release that breaks a statement here is a breaking change, even if every test passes.

Where else to look:
- **Whose definition** each result follows, and why it can be trusted: [sources.md](sources.md).
- **How close** each result comes to its reference: [accuracy.md](accuracy.md).
- **How to call** the functions (units, status codes, buffers, continuation): [api.md](api.md).
- **Rules for contributors** who change a figure or a claim: [CONTRIBUTING.md](../CONTRIBUTING.md).

## 1. Time

- **Input and output time** is engine seconds. `t = 0` is 2000-01-01T11:58:56Z: J2000.0 TT
  expressed in the UTC of 1999–2005 (when TT − UTC was exactly 64.184 s), rounded to the whole
  second. The engine-time to UT bridge is therefore exactly **64 s**. For Unix time,
  `t = unixSeconds − 946727936`.
- **The input clock is read as UT1.** Positions are evaluated at Terrestrial Time, reached
  internally with the **Espenak–Meeus ΔT model**. Never apply ΔT before calling. Passing UTC leaves
  DUT1 (under 0.9 s while leap seconds exist) in the sidereal clocks and the horizon.
- **Supported domain:** −40 … +10 Julian centuries from the epoch, about −2000 … +3000, the ΔT
  model's published coverage in whole centuries. Outside it, and for NaN or ±infinity, every
  time-taking function returns `ArgumentRange`. The exact endpoint rules for searches are in
  [api.md](api.md#continuation-and-endpoint-rules).

**The ΔT convention: the published instant, not the physical one.** TT − UTC is known exactly
from the leap-second count, and the Espenak–Meeus model does not reproduce it: it reads several
seconds high today, and the gap grows. From 1700 through about 2055, USNO's published phase times
match this model to within their minute rounding, so the model gives the instant almanacs print.
After about 2055 USNO's times no longer follow the model, and USNO does not publish the prediction
it uses; the library gives the model's instant there. The library has no option for the physical
instant. Sizes: [accuracy.md](accuracy.md#δt-and-calendar-time).

## 2. Frames

- **Positions** of the Sun, the Moon and the planets are **apparent and geocentric** (light time,
  aberration and, for the planets, the Sun's light bending included), on the **true ecliptic and
  equinox of date**.
- **The frame** is IAU 2006 bias and precession in the Fukushima–Williams form, plus the **position
  nutation**: the 77 IAU 2000B terms evaluated with the IERS Conventions 2010 polynomial arguments
  and the IAU 2006 adjustment. Every position, chart angle, house cusp, node, ayanamsa and
  constellation boundary uses it, so they are mutually consistent.
- **`mdcNutation`, `mdcGast` and `mdcLast`** are IAU 2000B exactly as the IAU defines it (linear
  arguments, as SOFA `iauNut00b`). Reconstructing a position from `mdcNutation` can therefore differ
  from the library's own position by up to about 1″.
- **`mdcGmst` and `mdcLmst`** are mean sidereal time by the IAU 1982 formula, on the input clock.
- **The chart's meridian** (RAMC, the Ascendant, the Midheaven, the houses) uses the apparent
  rotation with the position nutation, so it can differ from `mdcLast` converted to radians by up to
  about 1″.
- **`mdcMoonEquatorial`** rotates the apparent ecliptic position by the true obliquity (IAU 2006 mean
  obliquity plus the position nutation in obliquity).
- **Distances:** the Moon's is the geometric distance at reception; the Sun's and the planets' are
  the light-time distances. Sizes use these distances (§3).
- **Local sky** (`mdcMoonHorizontal`, `mdcSunHorizontal`): airless, for an observer at sea level on
  the WGS84 ellipsoid; latitude is geodetic. The exact parallax vector is applied to both bodies.
  Azimuth runs eastward from north and is undefined at the zenith and nadir. No refraction, polar
  motion, observer height or terrain.

Details: [time-and-coordinates.md](time-and-coordinates.md).

## 3. Core results (`mdc.h`)

- **Phases.** New moon, first quarter, full moon and last quarter are the instants when the Moon's
  apparent longitude exceeds the Sun's by 0°, 90°, 180° and 270°, both seen from the Earth's centre.
  A phase instant is therefore the same everywhere.
- **The eight phases** (`mdcPhaseOctant`, `mdcNextOctantAfter`): eight half-open 45° sectors of
  that longitude difference, **starting at the quarter events**, numbered 0 new, 1 waxing crescent,
  2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent. A
  quarter event of kind k begins sector 2k; the even boundaries are the same instants as the phases.
- **Age** (`mdcMoonAge`): time elapsed since the most recent new moon. `mdcMostRecentNewMoon`
  includes its input: passed a new moon it returned, it returns that same instant, and the age
  there is 0.
- **Lit fraction** (`mdcPhaseInfo`): the lit fraction of the disc, from the phase angle of the
  Sun–Moon–Earth triangle on the apparent directions and the distances above. The Sun's latitude is
  neglected in this triangle. The phase fraction is the longitude difference in turns.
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
- **Next moonrise** (`mdcMoonNextRise`): the first moonrise strictly after `from`, through 30 hours
  later or the domain end, whichever comes first; NaN when there is none. Resume at the returned
  time to get the next one.
- **Lunar day** (`mdcLunarDayNumber`): day 1 begins at the new moon; each moonrise after it begins
  the next day, until the next new moon. A moonrise at exactly `t` counts. The day depends on the
  place.
- **Next lunar day start** (`mdcNextLunarDayStart`): the earlier of the next new moon and the next
  moonrise, both strictly after `from`, within the same 30 hours. A new moon starts day 1 even when
  no moonrise precedes it, as in polar winter. NaN when neither falls in the window. Resume at the
  returned time.
- **Tropical sign changes** (`mdcNextZodiacIngress`): the Moon's apparent longitude crossing a
  multiple of 30°, counted from the true equinox of date; no ayanamsa.
- **Longitude crossings** (`mdcNextMoonLongitude`): the next instant the Moon's apparent longitude
  equals the caller's target. A sidereal boundary is the caller's target plus the caller's
  ayanamsa; the core encodes none.

Searches stop when their correction falls below 0.01 s (phases, sectors, sign and longitude
crossings) or 0.1 ms (rise and set). Paging and continuation rules:
[api.md](api.md#continuation-and-endpoint-rules).

## 4. Astro module (`mdc_astro.h`)

- **The Ascendant** is the ecliptic point on the **eastern** horizon at every latitude, so
  (Ascendant − MC) mod 2π ∈ (0, π). Inside the polar circles some charting software reports the
  western point for part of each day; this library never does.
- **Placidus is undefined for |latitude| ≥ 90° − true obliquity.** There `mdcHouseCusps` uses
  Porphyry and reports it in `systemUsed`. It never returns approximate Placidus cusps.
- **The ayanamsa is the true one**: Lahiri's mean value (23°51′25.53″ at J2000 plus IAU 2006 general
  precession) plus the position nutation in longitude. A sidereal longitude is the library's
  apparent longitude minus it, exactly, for the Sun, the Moon, the planets and the chart angles.
- **The lunar node:** mean, the IERS Conventions 2010 expression plus the position nutation; true,
  the osculating node, where the plane of the Moon's instantaneous geocentric orbit (from the
  library's Moon position and velocity) crosses the ecliptic. Node and ayanamsa **rates are the
  derivatives of the returned longitudes**.
- **A sidereal crossing** is where (published longitude − `mdcAyanamsa`) reaches the target, the
  same subtraction a caller makes, with the ayanamsa's own motion included.
- **Aspects:** the shorter arc between two ecliptic longitudes is within the orb of the aspect
  angle, \|separation − angle\| ≤ orb, with no whole-degree truncation. The closest rule wins; on a
  tie, the first. Defaults and custom rules: [api.md](api.md#astro-module).
- **Eclipses:** the instant of greatest eclipse and its type, by the definitions of NASA's Five
  Millennium Canons. Lunar: the Earth's shadow enlarged by Danjon's rule, as in NASA's lunar canon, with the Moon's radius
  ratio 0.2725076 (the IAU 1982 value; NASA's lunar canon uses 0.2724880, which can change a
  borderline penumbral or partial type). Solar: the canon's lunar radius ratios (0.2724880 for
  penumbral contact, 0.272281 for umbral), with the shadow cones tested against the Earth's WGS84
  ellipsoid. No contacts, magnitude, path or local circumstances.
- **Constellations** (`mdcConstellation`): the IAU's 1928 boundaries (Delporte, 1930), lines of
  constant right ascension and declination of the equinox B1875.0, searched in the order of Roman's
  table (1987, CDS VI/42) with each value restored to Delporte's exact second or arcminute. The
  position is moved to B1875.0 with IAU 2006 precession, the position nutation removed first. The
  FK4 frame of the 1875 coordinates is not modelled separately.
- **The 13-sign zodiac** (`mdcZodiacConstellation`): the constellation containing the **ecliptic
  point** at the given longitude, latitude ignored. For the Sun that is the Sun's constellation; the
  Moon and the planets can lie in another, which `mdcConstellation` gives. Over the whole domain the
  ecliptic passes through exactly 13 constellations. The signs are fixed to the stars: their starts
  move about 1.4° a century, and they are unequal, 6° to 44° wide
  (`mdcZodiacConstellationStarts`).
- **A change of sign in that zodiac** (`mdcNextSunZodiacConstellation`,
  `mdcNextMoonZodiacConstellation`) is the instant the body's longitude equals the start of the next
  sign at that same instant, so it is exactly where `mdcZodiacConstellation` changes.

## 5. Planets module (`mdc_planets.h`)

- **A planet's position** is its apparent place, in the IAU order: light time, the Sun's light
  bending (SOFA `iauLd`, applied behind the solar disc too), annual aberration (`iauAb`), then the
  frame of §2. Bodies are NAIF codes; 4–9 are DE441's **system barycentres** (the planet with its
  moons).
- **Chiron** (NAIF 2002060) exists only over JPL's integration span, 1600–2500. Outside it the
  answer is `ArgumentRange`, never an extrapolation.
- **The station, cycle and sign-change searches never answer outside the domain** (or Chiron's
  span): they return `ArgumentRange`, where the core's and astro's searches may answer past the
  domain top.
- **A station** is where the apparent **ecliptic longitude** stops and reverses. Almanacs such as
  NAOJ's use right ascension, which gives a different instant.
- **A retrograde cycle's pre-shadow** begins when the planet, still direct, first reaches the
  longitude of its direct station. The **post-shadow** ends when, direct again, it passes the
  longitude of its retrograde station.
- **A planet's sign change** is a crossing of a multiple of 30° by its apparent longitude, in the
  tropical zodiac of the true equinox of date. Each crossing in either direction is its own event,
  so a retrograde loop can cross a boundary three times. A station that turns back short of a
  boundary crosses nothing.

## 6. What this library does not claim

- **Not an ephemeris of record.** The Sun, the Moon and the planets reproduce JPL DE441 within the
  figures of [accuracy.md](accuracy.md), compared at Terrestrial Time; they are not DE441 itself.
- **Clock times carry the ΔT convention** (§1): the instant almanacs print from 1700 to about 2055,
  the model's own after that, never the physical instant.
- **Not valid outside the declared domain**, by construction (§1).
- **The local sky is airless and at sea level** (§2); rise and set use the standard thresholds
  (§3). Weather, terrain and observer height are not modelled.
- **Planets are geocentric only**, Mercury–Pluto and Chiron; no other asteroids; Mars–Pluto are
  system barycentres.
- **Houses:** Placidus, Porphyry and Whole Sign only. **Ayanamsa:** Lahiri only.
- **Eclipses:** greatest eclipse and type only.
