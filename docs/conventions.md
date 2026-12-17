# Conventions: what each result means

For anyone using this library or checking a statement about it. For each result this page says
which definition the library follows and who defines it, the units, time scales and frames, and
what the library does not claim. When a result differs from another program's, this page tells you
whether the two follow different definitions.

This page is the library's contract. A release that breaks a statement here is a breaking change,
even if every test passes, and a statement elsewhere in this repository that contradicts this page,
in the documentation, a header comment or a test, is an error there.

Where else to look:
- **How close** each result comes to its reference, with the era and method of every comparison:
  [accuracy.md](accuracy.md). The few sizes on this page only explain what a choice means.
- **Where each result comes from**, its data and formulas with links, and which parts are NASA's:
  [sources.md](sources.md).
- **Rules for contributors** who change a figure or a claim: [CONTRIBUTING.md](../CONTRIBUTING.md).

## 1. Whose definition each result follows

For each result the library implements the definition of the authority that publishes it. Where
that authority publishes values, the library is tested against them; the last two rows of the table
have none.

**Moon events.** Phase instants and rise and set times reproduce the **United States Naval
Observatory's Astronomical Applications data** (`aa.usno.navy.mil`): its definitions (§2) and its
published times. USNO publishes times in UT, rounded to the minute. The USNO pages this library
cites do not state which ephemeris its services use, and this page does not assume one.

| result | definition followed |
|---|---|
| phase instants | USNO |
| rise and set | USNO |
| equinoxes, solstices (the Sun's longitude crossings) | USNO, like the phases |
| nutation | IAU 2000B (McCarthy & Luzum 2003), as in IAU SOFA |
| apparent sidereal time | IAU 2006 / IERS Conventions 2010 (GAST = ERA − EO) |
| Lahiri ayanamsa | the Indian Astronomical Ephemeris (p_A with SOFA's coefficients) |
| lunar node | mean: IERS 2010 (SOFA `iauFaom03`); true: the osculating node of JPL DE441 |
| eclipses | NASA's Five Millennium Canons: their definitions of greatest eclipse and of each type |
| planet positions | JPL DE441, as the IAU apparent place (below) |
| constellations (not yet released) | the IAU's boundaries (Delporte 1930), found by Roman's method (1987) (§2) |
| chart angles, houses | the spherical definitions; no authority publishes cusp tables. Tested by their defining properties; Swiss Ephemeris, the usual reference for house systems, cross-checks the arithmetic only |
| aspects, lunar days, the eight phase sectors, sign changes | written definitions with no published values (below and §2) |

**Conventions of the astro module** (`mdc_astro.h`):
- The **Ascendant** is the ecliptic point on the **eastern** horizon at every latitude, so
  (Ascendant − MC) mod 2π ∈ (0, π). Inside the polar circles some charting software reports the
  western point for part of each day; this library never does.
- **Placidus is undefined for |latitude| ≥ 90° − true obliquity.** There `mdcHouseCusps` uses
  Porphyry and reports it in `systemUsed`. It never returns approximate Placidus cusps.
- Chart quantities are on the **true ecliptic and equinox of date**, with apparent sidereal time.
- The **ayanamsa is the true one** (nutation included, the full IAU 2000B). A sidereal longitude is a
  true-of-date longitude minus it. For the chart angles and the planets, which use the same nutation,
  that equals the mean longitude minus the mean ayanamsa exactly. The core Sun and Moon carry a
  5-term nutation, so for them it holds to within the difference between the two nutation models
  ([accuracy.md](accuracy.md) §12).
- Node and ayanamsa **rates are the derivatives of the returned longitudes**.
- A **sidereal crossing** is where (published longitude − `mdcAyanamsa`) reaches the target, the same
  subtraction a caller makes.
- **Aspects** follow the definition of an orb: the shorter arc between two ecliptic longitudes is
  within the orb of the aspect angle, \|separation − angle\| ≤ orb. There is no whole-degree truncation.
  The closest rule wins. The default aspects and orbs are listed in [api.md](api.md); callers may
  pass their own.

**Conventions of the planets module** (`mdc_planets.h`). Positions come from **JPL DE441** only,
compressed ([sources.md](sources.md) §4.6).
- A planet's position is its **apparent** place, in the IAU order: light time, the Sun's light
  deflection (IAU SOFA `iauLd`, applied behind the solar disk too), annual aberration (`iauAb`, the
  Earth's own velocity), then the IAU 2006 frame bias and precession and the **full IAU 2000B**
  nutation into the **true ecliptic and equinox of date**: the astro module's frame. The core Sun and
  Moon use a 5-term truncation of that nutation (§4). The planets cannot: a station depends on the
  frame's rate, and the truncation would move a slow planet's station by up to tens of minutes.
- Bodies are **NAIF codes**, and 4–9 are DE441's **system barycentres**, a fraction of an arcsecond
  from the planet ([accuracy.md](accuracy.md) §12).
- **Chiron** (NAIF 2002060) is JPL's small-body solution and exists only over **JPL's integration span,
  1600–2500**. Outside it the answer is `ArgumentRange`, never an extrapolation.
- The planets' **station, cycle and sign-change searches never answer outside the domain** (or Chiron's
  span): they return `ArgumentRange` where the core's and astro's searches may answer past the domain top.
- A **station** is where the apparent **ecliptic longitude** stops and reverses: what astrology means.
  Almanacs use right ascension, which gives a different instant.
- A retrograde cycle's **pre-shadow** begins when the planet, still direct, first reaches the
  longitude of its direct station. The **post-shadow** ends when, direct again, it passes the
  longitude of its retrograde station.
- A planet's **sign change** is a crossing of a multiple of 30° by that same apparent longitude, in
  the tropical zodiac of the true equinox of date (the Moon's `mdcNextZodiacIngress` convention).
  Each crossing in either direction is its own event, so a retrograde loop can cross a boundary three
  times (Pluto crossed 0° Aquarius five times in 2023–2024). A station that turns back short of a
  boundary crosses nothing. No authority publishes planets' sign changes; this is the library's
  definition, on the IAU apparent place.

## 2. The definitions we implement

Quoted from USNO, with our own reading marked as ours.

- **Phases.** *"the phases New Moon, First Quarter, Full Moon, and Last Quarter are defined to occur
  when the excess of the apparent ecliptic (celestial) longitude of the Moon over that of the Sun is
  0, 90, 180, and 270 degrees, respectively"* (`/faq/moon_phases`). The same page adds that *"For
  practical purposes, phases of the Moon … are independent of the location on the Earth"*.
  **Ours:** we adopt the *geocentric* reading — USNO does not use that word on that page — which is
  what makes the instant exactly rather than practically location-independent. We solve the excess
  of the Sun's *apparent* longitude by the Moon's *true-of-date* longitude; the Moon's own
  light-time displacement (under 1″, about 1.5 s of event time) is not applied. We do **not** use
  geometric, aberration-free longitudes, which would put each phase about 40 s later.
- **Rise/set.** USNO's stated criterion for the Sun is *"the geometric zenith distance of center of
  the Sun is 90.8333 degrees"* — 50′ below the horizon, being 34′ of mean horizontal refraction plus
  the 16′ mean solar semidiameter, i.e. the apparent **upper limb** at the horizon. For the Moon
  USNO states a **geocentric** criterion (zenith distance 90.5666° + apparent radius − horizontal
  parallax), whose consequence is that the centre sits *"5 to 10 arcminutes above the observer's
  'geocentric horizon'"* (`/faq/RST_defs`). **Ours:** we implement the equivalent **topocentric**
  criterion — parallax is applied first, then the event is the centre at −(34′ + semidiameter). The
  5–10′ figure belongs to USNO's geocentric formulation and must not be quoted for ours.
- **Age of the Moon.** *"the time counted from New Moon"* (`/faq/crescent`) — elapsed time, not a
  rescaled elongation.
- **Illuminated fraction.** The lit fraction of the apparent disc, from the phase angle, not from
  the ecliptic longitude difference.

No function in the library computes these quantities any other way.

**Three outputs of the core reproduce no astronomical authority**: the traditional lunar day
(day 1 at the new moon, +1 at each moonrise, location-dependent), the zodiac ingress (tropical,
30° boundaries, no ayanamsa), and the **8-phase octant**: eight half-open 45°-sectors of elongation
**starting at the quarter events**, numbered 0 new, 1 waxing crescent, 2 first quarter, 3 waxing
gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent, so that a quarter event of
kind k begins octant 2k and the even octant boundaries are the same instants the phase machinery
publishes (bit-identical by construction). USNO names the same eight phases ("eight distinct,
traditionally recognized stages", its Phases of the Moon page) but describes the four between the
quarters only by how much of the disc is lit; it times and defines by angle only the four quarters.
The eight 45° sectors, beginning at the new moon, are Dane Rudhyar's eight lunation types (*A New
Type of Lunation Guidance*, Horoscope, November 1951), so the partition has an astrological source;
the names are USNO's, the numbering is this library's. No authority publishes these three, so there
is no reference list to compare with: their searches are tested for consistency and against
independent scans
([phases-and-new-moon.md](phases-and-new-moon.md) §4,
[moon-days-and-zodiac.md](moon-days-and-zodiac.md)).

Two more conventions. The **apparent semidiameter** is asin(R/d) on the same true-of-date distances
the position functions return, with the IAU mean lunar radius (1737.4 km) and the IAU 2015 B3
nominal solar radius (695 700 km), the radii JPL Horizons also uses; the Sun's rise/set condition
keeps its fixed 16′ by USNO's published definition regardless. And `mdcNextMoonLongitude` takes the
target longitude as an argument: a *sidereal* boundary is the caller's target plus the caller's
ayanamsa. The core encodes no ayanamsa, since several are published, as with the tropical ingress
above; the astro module offers one, Lahiri as the Indian Astronomical Ephemeris defines it, with
sidereal searches built on it (§1).

**Constellations** (astro module, not yet released). The authority is the IAU: the boundaries it
adopted in 1928, published by E. Delporte (*Délimitation scientifique des constellations*, 1930) as
arcs of constant right ascension and declination of the equinox **B1875.0**, every one a whole second
of time or a whole arcminute. The method is N. G. Roman's (PASP 99, 695, 1987; CDS catalogue VI/42),
the published way to find the constellation of a position: precess it to B1875.0, then search the
boundaries in her table's order. The library embeds that table with each value restored to Delporte's
exact second or arcminute (Roman prints 0.0001 h and 0.0001°). **Ours:** the precession to B1875.0 is
the library's IAU 2006 model, not the older Newcomb-based precession in Roman's program. The two
agree for positions near 1875 and drift apart away from it; IAU 2006 is the one that reproduces
Davenhall and Leggett's independent J2000 boundaries (CDS VI/49) more closely. The FK4 reference frame
of the 1875 coordinates is not modelled ([accuracy.md](accuracy.md) §11). Two outputs:

- **The constellation of a position** (`mdcConstellation`): the one containing the direction given by
  ecliptic longitude and latitude.
- **The 13-sign zodiac by constellation** (`mdcZodiacConstellation`): the constellation containing
  the **ecliptic point** at the given longitude, latitude ignored. This is our definition. For the
  Sun, which stays within about 1″ of the ecliptic, it is the Sun's constellation. The Moon (up to
  about 5° off the ecliptic) and the planets can lie in a different constellation from that point,
  such as Orion or Cetus; `mdcConstellation` gives that one. Over the whole supported domain the
  ecliptic passes through exactly these 13 constellations (measured; [accuracy.md](accuracy.md) §11),
  so the band has 13 signs. Unlike the tropical zodiac its signs are fixed to the stars: their
  longitudes move about 1.4° a century, and their widths are unequal, 6° to 44°.

A **change of sign** in this zodiac (`mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation`)
is the instant the body's longitude equals the start of the next sign at that same instant: the
start's own motion is part of the definition, so the change is exactly where
`mdcZodiacConstellation` changes. As with the tropical sign changes, no authority publishes these
instants.

## 3. Conventions this library fixes

**Units.** Radians, kilometres and engine-seconds throughout, in and out — uniformly, with no
per-call exceptions. ([api.md](api.md).)

**Time.** `t = 0` is 2000-01-01T11:58:56Z — J2000.0 TT expressed in the UTC of 1999–2005 (when
`TT − UTC` was exactly 64.184 s) and **rounded to the whole second**, so the epoch is 0.184 s later
than the unrounded instant. The engine-time → UT bridge is therefore exactly **64 s**
(`kEngineEpochToUtSeconds`).

**Positions** are evaluated at Terrestrial Time, reached with the **Espenak/Meeus ΔT model** (NASA's
*Five Millennium Canon of Solar Eclipses*), which the ephemeris applies internally. ΔT must **never**
be pre-applied at the bridge.

**Sidereal time** is a function of UT1 and is fed the UTC-based value. The residual is DUT1, bounded
by ±0.9 s for as long as leap seconds exist; for its current value see IERS `finals2000A.daily`.

**Supported domain**: −40 … +10 Julian centuries from the epoch (≈ years −2000 … +3000), whole
centuries taken from the ΔT model's published coverage (−1999 … +3000). Outside it — and for NaN or
±infinity — every time-taking entry point returns `ArgumentRange` (5).

### The ΔT convention: the published instant, not the physical one

`TT − UTC` is known exactly from the leap-second count (IERS Bulletin C), and the Espenak/Meeus
model does not reproduce it: it reads several seconds high today, and the gap grows. Substituting
the exact value would make agreement with published almanacs **worse**. From 1700, about where USNO's
published phases begin, through about 2055, USNO's published times match this model (USNO does not
say which ΔT it uses), so the model keeps our phase times within USNO's minute rounding, while the
exact value drifts away from them.

After about 2055 USNO's published times no longer match the model, and ours drift away from USNO's.
The library does not follow USNO there: ΔT is observed, not computed, so every future value is an
extrapolation, and USNO does not publish the one it uses. Measured year by year against USNO:
[accuracy.md](accuracy.md) §5.1 from 2020, [_analysis/11](../_analysis/11-jpl-horizons.md) §8 from
1700.

**Therefore this library targets the instant published almanacs print, not the physical instant**,
for 1700 to about 2055. After about 2055 it gives the model's instant, which USNO no longer prints.
Before about 2005 the almanac and physical instants agreed to well under a second; they now differ by
several seconds, and the gap is part of the almanac convention, not an error in either engine. The
library has no option for the physical instant.

## 4. What this library does not claim

- **Not an ephemeris of record.** The Moon and Sun come from published theories with constants
  fitted to JPL DE441, and the planets from a compressed DE441 ([sources.md](sources.md)). Their
  agreement with JPL is measured era by era ([accuracy.md](accuracy.md) §1, §12): the Moon's and
  Sun's is best near the present, the planets' does not depend on the era. An accuracy figure holds
  for the era it was measured in; a figure given without its era is not a claim this library makes.
  These figures are at Terrestrial Time and say nothing about event times (next item).
- **Event times carry the ΔT convention.** Every clock time the library returns goes through the ΔT
  model (§3): from 1700 to about 2055 that is the instant USNO prints; after that it is the model's
  own, which USNO no longer follows; never the physical instant.
- **Not sub-second on event times.** The reference publishes to the minute; our agreement with it
  is measured in seconds, and single-era figures carry uncertainty of that order.
- **Not valid outside the declared domain**, by construction — see §3.
- **Not a topocentric position service.** The Moon's parallax correction is altitude-only on a
  spherical Earth, topocentric azimuth is not corrected, and solar parallax (8.8″) is not applied
  (their sizes: [accuracy.md](accuracy.md) §5.3). Height and compass direction are compared with JPL
  Horizons for three places in 2026 ([accuracy.md](accuracy.md) §7); no topocentric accuracy is
  claimed beyond that comparison.
- **The modules claim only what [accuracy.md](accuracy.md) §11–§12 measures**, and no more:
  - **Planets are geocentric only**, Mercury–Pluto and Chiron. No topocentric or heliocentric
    positions and no other asteroids. For Mars–Pluto the position is DE441's system barycentre.
  - **Chiron exists only over JPL's integration span**, 1600-01-01…2500-01-01 TDB. Its orbit is
    chaotic over centuries and no trusted source extends it.
  - **Stations are not exact to the second.** The planet data are fitted in segments, and at a
    segment join a slow turn magnifies the small difference between two fits' slopes.
  - **Eclipses give the greatest-eclipse instant and type only**: no contacts, magnitude, path or
    local circumstances. In early eras NASA's canon instants differ from ours by minutes; that comes
    from the ephemeris NASA used, not from the definitions ([accuracy.md](accuracy.md) §11).
  - **Houses:** Placidus, Porphyry and Whole Sign only. Placidus is undefined where some ecliptic
    point never rises or sets (|latitude| ≥ 90° − ε), so Porphyry is used there and reported.
  - **Ayanamsa:** Lahiri only, as the Indian Astronomical Ephemeris defines it.
  - **Two nutation models:** the core Sun and Moon keep their 5-term series, while the planets and
    chart angles use the full IAU 2000B. Sidereal Sun and Moon longitudes can therefore differ from
    the planets' frame by a fraction of an arcsecond ([accuracy.md](accuracy.md) §12).
