# Reference standard and conventions (NORMATIVE)

Which published authority this library reproduces, the definitions it implements, the conventions
it fixes, and where it deliberately stops. This page is normative: a change that breaks a statement
here is a breaking change even if every test passes, and any claim elsewhere that contradicts it is
a defect.

**This page fixes conventions; it does not hold measurements.** Every number lives in
[accuracy.md](accuracy.md) or in `_analysis/`, and is cited from here rather than copied, so a
measurement can be re-run without editing a normative document. (The first version of this page
froze figures and one of them was wrong within a day.)

It exists because of a specific failure. On 2026-09-03 an analysis concluded the engine carried a
large positional systematic and recommended a change on that basis. It was wrong: the residual
belonged to a *convention* embedded in the reference data, not to our positions. Nobody could tell,
because the repository had never written down which convention it targets.

## 1. The reference standard

**The United States Naval Observatory's Astronomical Applications data** (`aa.usno.navy.mil`) is the
authority this library reproduces:

| quantity | endpoint | golden file |
|---|---|---|
| phase instants | `/api/moon/phases/year` | `tests/goldens/usno_phases.h` |
| rise/set | `/api/rstt/oneday` | `tests/goldens/usno_riseset.h` |

USNO publishes times in UT, rounded to the minute. Their computations are more accurate than ours;
**we do not know from a published source which ephemeris underlies the AA data services** — the FAQ
pages, the API documentation and the ASA page we cite do not say, and this document will not assert
it. What matters here is that USNO's published values are the reference and our agreement with them
is measured, never assumed ([accuracy.md](accuracy.md)).

**The astro module (`mdc_astro.h`, 3.2.0)** reproduces the authorities that define its quantities.
Since 2026-10-20 the owner's rule is that another library's output is never evidence:

| quantity | authority (definition) | golden file |
|---|---|---|
| nutation | IAU 2000B (McCarthy & Luzum 2003), checked against IAU SOFA `iauNut00b` | `tests/goldens/sofa_astro.h` |
| apparent sidereal time | IAU 2006 / IERS Conventions 2010 (GAST = ERA − EO), checked against IAU SOFA `iauGst06a` and USNO's sidereal-time service | `tests/goldens/sofa_astro.h`, `tests/goldens/usno_sidereal.h` |
| chart angles, houses | the spherical definitions (no authority publishes cusp tables); checked as defining properties. Swiss Ephemeris, the community standard for house systems, is a cross-check of the house math (owner's decision, 2026-10-20), not the evidence | `tests/goldens/swe_houses.h` |
| Lahiri ayanamsa | the Indian Astronomical Ephemeris's definition (p_A with SOFA's coefficients) | `tests/goldens/iae_ayanamsa.h` |
| lunar node | mean: IERS 2010 (SOFA `iauFaom03`); true: JPL DE441's osculating node | `tests/goldens/sofa_astro.h`, `tests/goldens/de441_moon_node.h` |
| equinoxes, solstices (Sun crossings) | USNO, like the phases | `tests/goldens/usno_seasons.h` |
| eclipses | NASA's Five Millennium Canons: their definitions of greatest eclipse and of each type | `tests/goldens/nasa_eclipses.h` |

Conventions the astro module fixes (normative):
- The **Ascendant** is the ecliptic point on the **eastern** horizon at every latitude, so
  (Ascendant − MC) mod 2π ∈ (0, π). Inside the polar circles some charting software reports the
  western point for part of each day; this library never does.
- **Placidus is undefined for |latitude| ≥ 90° − true obliquity.** There `mdcHouseCusps` uses
  Porphyry and reports it in `systemUsed`. It never returns approximate Placidus cusps.
- Chart quantities are on the **true ecliptic and equinox of date**, with apparent sidereal time.
- The **ayanamsa is the true one** (nutation included, the full IAU 2000B). A sidereal longitude is a
  true-of-date longitude minus it. For the chart angles and the planets, which use the same nutation,
  that equals the mean longitude minus the mean ayanamsa exactly; the core Sun and Moon carry the
  core's 5-term nutation, so for them it holds to within the two models' difference (≤ 0.27″, RMS
  0.08″).
- Node and ayanamsa **rates are the derivatives of the returned longitudes**.
- A **sidereal crossing** is where (published longitude − `mdcAyanamsa`) reaches the target, the same
  subtraction a caller makes.
- **Aspects** follow the definition of an orb: the shorter arc between two ecliptic longitudes is
  within the orb of the aspect angle, \|separation − angle\| ≤ orb. There is no whole-degree truncation.
  The closest rule wins. The default set is the owner's (_analysis/16 §12), and clients may pass their
  own.

**The planets module (`mdc_planets.h`, 3.2.0)** takes its positions from **JPL DE441** only (owner
decision, _analysis/16 §10). It is checked against JPL Horizons (`tests/goldens/horizons_planets.h`),
against the same solvers on exact DE441 (`tests/goldens/de441_stations.h`) and against NAOJ's almanac.
Conventions it fixes (normative):
- A planet's position is its **apparent** place, in the IAU order: light time, the Sun's light
  deflection (IAU SOFA `iauLd`, applied behind the solar disk too), annual aberration (`iauAb`, the
  Earth's own velocity), then the IAU 2006 frame bias and precession and the **full IAU 2000B**
  nutation into the **true ecliptic and equinox of date**: the astro module's frame. The core Sun and
  Moon use a 5-term truncation of that nutation, ≤ 0.27″ apart. A station depends on the frame's rate, and the
  truncation would move a slow planet's station by up to tens of minutes (_analysis/16 §22.7).
- Bodies are **NAIF codes**, and 4–9 are DE441's **system barycentres** (≤ ~0.1″ from the planet).
- **Chiron** (NAIF 2002060) is JPL's small-body solution and exists only over **JPL's integration span,
  1600–2500**. Outside it the answer is `ArgumentRange`, never an extrapolation.
- The planets' **station, cycle and sign-change searches never answer outside the domain** (or Chiron's
  span): they return `ArgumentRange` where the core's and astro's searches may answer past the domain top.
- A **station** is where the apparent **ecliptic longitude** stops and reverses: what astrology means.
  Almanacs use right ascension, a different instant (up to about a day apart for Mercury in 2026);
  the solver is checked on that
  definition too.
- A retrograde cycle's **pre-shadow** begins when the planet, still direct, first reaches the
  longitude of its direct station. The **post-shadow** ends when, direct again, it passes the
  longitude of its retrograde station.
- A planet's **sign change** (3.3.0) is a crossing of a multiple of 30° by that same apparent
  longitude, in the tropical zodiac of the true equinox of date (the Moon's `mdcNextZodiacIngress`
  convention). Each crossing in either direction is its own event, so a retrograde loop can cross a
  boundary three times (Pluto crossed 0° Aquarius five times in 2023–2024). A station that turns back
  short of a boundary crosses nothing. No authority publishes a zodiac; the definition here uses
  the IAU apparent place ([_analysis/17](../_analysis/17-planet-ingress.md)).

Further rows join these tables as the modules grow (the plan: [_analysis/16](../_analysis/16-astrology-extension.md) §12).

A second reference is used for verification only: the
[astronomy-engine](https://github.com/cosinekitty/astronomy) sources, compiled as an oracle in the
test suite. It bounds *our own transforms and approximations against the ephemeris we implement* —
it cannot bound that ephemeris against reality, and no claim about agreement with reality may rest
on it.

## 2. The definitions we implement

Quoted from USNO, with our own reading marked as ours.

- **Phases.** *"the phases New Moon, First Quarter, Full Moon, and Last Quarter are defined to occur
  when the excess of the apparent ecliptic (celestial) longitude of the Moon over that of the Sun is
  0, 90, 180, and 270 degrees, respectively"* (`/faq/moon_phases`). The same page adds that *"For
  practical purposes, phases of the Moon … are independent of the location on the Earth"*.
  **Ours:** we adopt the *geocentric* reading — USNO does not use that word on that page — which is
  what makes the instant exactly rather than practically location-independent. We solve the excess
  of the Sun's *apparent* longitude by the Moon's *true-of-date* longitude; the Moon's own
  light-time displacement (≤0.8″, ≈1.5 s of event time) is not applied, an accepted omission
  (audit G11). We do **not** use geometric, aberration-free longitudes, which land ~40 s late.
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

**These are the definitions the `mdc*` surface reproduces, and there is no other surface.** The
deprecated `mc*` object API — which deliberately kept its own age (`phase × 29.53`), illuminated
fraction (`sin²(e/2)`) and a quadrant-ambiguous bright-limb angle — was **removed on 2026-09-03**
rather than carried to a 3.0.0 boundary. Nothing in this library now computes a quantity by a
formula it does not stand behind.

**Three published outputs reproduce no astronomical authority**: the traditional lunar day
(day 1 at the new moon, +1 at each moonrise, location-dependent), the zodiac ingress (tropical,
30° boundaries, no ayanamsa), and — since 3.1.0 — the **8-phase octant**: eight half-open
45°-sectors of elongation **starting at the quarter events**, numbered 0 new, 1 waxing crescent,
2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent,
so that a quarter event of kind k begins octant 2k and the even octant boundaries are the same
instants the phase machinery publishes (bit-identical by construction). USNO names the same eight
phases ("eight distinct, traditionally recognized stages", its Phases of the Moon page) but
describes the four between the quarters only by how much of the disc is lit; it times and defines
by angle only the four quarters. The eight 45° sectors, beginning at the new moon, are Dane
Rudhyar's eight lunation types (*A New Type of Lunation Guidance*, Horoscope, November 1951), so
the partition has an astrological source; the names are USNO's, the numbering is this library's. For all three, **no
accuracy claim against an external oracle exists or is possible**: their solvers are
verified for self-consistency and against independent in-repo scans instead
([phases-and-new-moon.md](phases-and-new-moon.md) §4,
[moon-days-and-zodiac.md](moon-days-and-zodiac.md)).

Two neighbouring 3.1.0 conventions, for completeness: the **apparent semidiameter** is
asin(R/d) on the same true-of-date distances the position surface publishes, with the IAU mean
lunar radius (1737.4 km) and the IAU 2015 B3 nominal solar radius (695 700 km) — measured
against JPL Horizons, which embeds the identical radii ([accuracy.md](accuracy.md)); the Sun's
rise/set condition keeps its fixed 16′ by USNO's published definition regardless. And
`mdcNextMoonLongitude` deliberately takes the target longitude as an argument: a *sidereal*
boundary is the caller's target plus the caller's ayanamsa — the ayanamsa model is policy with
several published variants and the core encodes none, which is the same stance as the tropical
ingress above, restated for the generic solver. (Since 3.2.0 the astro module offers one, Lahiri
as the Indian Astronomical Ephemeris defines it, with sidereal searches built on it: §1.)

**Constellations** (astro module, not yet released). The authority is the IAU: the boundaries it
adopted in 1928, published by E. Delporte (*Délimitation scientifique des constellations*, 1930) as
arcs of constant right ascension and declination of the equinox **B1875.0**, every one a whole second
of time or a whole arcminute. The method is N. G. Roman's (PASP 99, 695, 1987; CDS catalogue VI/42),
the published way to find the constellation of a position: precess it to B1875.0, then search the
boundaries in her table's order. The library embeds that table with each value restored to Delporte's
exact second or arcminute (Roman prints 0.0001 h and 0.0001°). **Ours:** the precession to B1875.0 is
the library's IAU 2006 model, not the older Newcomb-based precession in Roman's program. The two agree
to 0.07″ for positions of 1875 and differ by 1.1″ at 2000 and 82″ at −2000. IAU 2006 is also the one
that reproduces Davenhall and Leggett's independent J2000 boundaries (CDS VI/49): 0.34″ RMS, against
1.2″. The FK4 reference frame of the 1875 coordinates is not modelled; what it leaves is within 0.64″
([accuracy.md](accuracy.md) §11). Two outputs:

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
(`kEngineEpochToUtSeconds`), a value settled by measurement over the alternatives
([_analysis/07](../_analysis/07-calculation-audit.md) G2).

**Positions** are evaluated at Terrestrial Time, reached with the **Espenak/Meeus ΔT model** (NASA's
*Five Millennium Canon of Solar Eclipses*), which the ephemeris applies internally. ΔT must **never**
be pre-applied at the bridge.

**Sidereal time** is a function of UT1 and is fed the UTC-based value. The residual is DUT1, bounded
by ±0.9 s for as long as leap seconds exist; for its current value see IERS `finals2000A.daily`.

**Supported domain**: −40 … +10 Julian centuries from the epoch (≈ years −2000 … +3000), whole
centuries taken from the ΔT model's published coverage (−1999 … +3000). Outside it — and for NaN or
±infinity — every time-taking entry point returns `ArgumentRange` (5).

### The ΔT convention: we target the published instant, not the physical one

`TT − UTC` is exactly knowable from the leap-second count (IERS Bulletin C), and the Espenak/Meeus
model does not reproduce it — it reads about +6 s high today, growing to about +24 s by 2050.
Substituting the exact value is the obvious "fix", **and it makes agreement with published almanacs
worse**: measured across ninety years of USNO data, the model keeps our bias trendless while the
exact value diverges monotonically after ~2005. Through about 2055, USNO's published times evidently
embed the same model (its measured limit follows). The measurement, its method and its uncertainties are in
[_analysis/10-delta-t.md](../_analysis/10-delta-t.md); it is not repeated here.

**MEASURED LIMIT OF THAT CLAIM (2026-09-03).** The agreement above was measured across ninety
years of USNO data and does **not** extend to USNO's full published range. Tested year by year over
1700–2100 ([_analysis/11](../_analysis/11-jpl-horizons.md) §8), our phase instants sit within ±25 s
of USNO from 1700 through about **2055** — inside the oracle's own minute rounding — and then
degrade: −14.3 s at 2060, −35.5 s at 2070, **−88.7 s at 2100**, where none of it can come from the
ephemeris (whose contribution there is ≈4 s). USNO's implied ΔT flattens toward ~114 s while the
Espenak/Meeus parabola climbs to 202.7 s, so USNO evidently does *not* follow that canon past the
mid-2050s. That statement, and the convention below, therefore hold for roughly **1700–2055** and is false at the top of
the published range. The boundary is pinned by
`phase_usno_agreement_boundary_is_the_deltat_model_G57`, and this library deliberately does not
chase USNO's extrapolation: ΔT is observed, not computed, and matching an undocumented model would
be encoding a guess.

**Therefore this library targets the published-almanac instant, not the physical instant.** Before
about 2005 the two agree to well under a second. They have since diverged with the model — by 2026
the published instant already differs from the physical one by about 6 s — and that divergence is
inherent to the almanac convention, not a defect in either engine. A consumer needing the physical
instant needs a different contract; none has asked, and `_analysis/10` records how it would be
offered.

## 4. What this library does not claim

- **Not a positional ephemeris of record**, but no longer unmeasured. The JPL Horizons comparison
  ran on 2026-09-03 against the current code, at pinned Terrestrial Time, over 1700–2300
  ([_analysis/11-jpl-horizons.md](../_analysis/11-jpl-horizons.md)); acceptance criterion 2 of
  [_analysis/02-fix-plan.md](../_analysis/02-fix-plan.md) is discharged. Geocentric positional
  claims are now authorised **with their era attached**. Before 3.2.0 the Moon's longitude error
  was a parabola centred near J2000 — 0.82″ RMS in the 2000s, 14.1″ at 1700, 7.3″ at 2200. Since
  3.2.0's DE441 correction it is 0.8–1.3″ in every century 1700–2300 ([accuracy.md](accuracy.md) §1).
  A bare arcsecond claim with no epoch is still a defect. Nothing is authorised for **topocentric**
  positions (still oracle-bounded only) or for **event times** (the run pins TT and so says nothing
  about ΔT — §3). (The *pre-swap* series was measured against DE441; that number describes the old
  series and must not be read forward.)
- **Before 3.2.0: not accurate across its own declared domain** (kept as the record). The domain
  below is −2000…+3000, and the 3.1.0 ephemeris did not hold it: measured across all 20 069 epochs of
  it, Moon longitude RMS was **1366″** and the worst case **1.223° — 2.3 lunar diameters**, which is
  ≈2.4 hours on a phase instant. The declared range comes from the **ΔT model's** published coverage, not from any
  property of the ephemeris, and until 2026-09-03 nobody had checked whether the ephemeris could
  hold it. Accuracy was only within an arcsecond near J2000 and degraded quadratically away from it
  (era table: [accuracy.md](accuracy.md) §1, full table:
  [_analysis/11](../_analysis/11-jpl-horizons.md) §7). **Resolved in 3.2.0** (owner decision
  2026-10-20). The lunar theory's drift is corrected from JPL DE441: Moon longitude now ≤ 2.3″ RMS in
  every 500 years of the domain ([moon-position.md](moon-position.md) §7), and the Sun's likewise
  ([sun-position.md](sun-position.md) §7).
- **Not sub-second on event times.** The oracle is minute-rounded; our agreement is measured in
  seconds, and single-era figures carry uncertainty of that order.
- **Not valid outside the declared domain**, by construction — see §3.
- **Not a topocentric position service.** The Moon's parallax correction is altitude-only on a
  spherical Earth, topocentric azimuth is not corrected, and solar parallax (8.8″) is not applied.
  The measured sizes of all three are in [accuracy.md](accuracy.md) §5.
- **The modules (3.2.0, 3.3.0) claim only what [accuracy.md](accuracy.md) §11–§12 measures**, and no more:
  - **Planets are geocentric only**, Mercury–Pluto and Chiron. No topocentric or heliocentric
    positions and no other asteroids. For Mars–Pluto the position is DE441's system barycentre,
    at most ~0.1″ from the planet's centre.
  - **Chiron exists only over JPL's integration span**, 1600-01-01…2500-01-01 TDB. Its orbit is
    chaotic over centuries and no trusted source extends it.
  - **Stations are not exact to the second.** Against exact DE441 they are 2.6–7 s RMS, worst 87 s
    (Mars) at a data-segment join, where two fits' slopes differ and a slow turn magnifies it.
  - **Eclipses give the greatest-eclipse instant and type only**: no contacts, magnitude, path or
    local circumstances. Before 500 AD NASA's canon instants run several minutes earlier than ours,
    which is NASA's ephemeris against DE441 (§11).
  - **Houses:** Placidus, Porphyry and Whole Sign only. Placidus is undefined where some ecliptic
    point never rises or sets (|latitude| ≥ 90° − ε), so Porphyry is used there and reported.
  - **Ayanamsa:** Lahiri only, as the Indian Astronomical Ephemeris defines it.
  - **Two nutation models:** the core Sun and Moon keep their 5-term series, while the planets and
    chart angles use the full IAU 2000B. Sidereal Sun and Moon longitudes can therefore differ from
    the planets' frame by up to 0.27″ (RMS 0.08″).

## 5. How accuracy claims must be made here

Four rules. Each exists because it was broken.

1. **Measure, or cite a source read at the time of writing.** Nothing rests on recollection. This
   page's own first version asserted an ephemeris basis for USNO's services that no cited source
   states; §1 now says plainly that we do not know it.
2. **State the comparison method.** Phase-instant errors against USNO are either RAW (against the
   published, minute-rounded instant) or ROUNDED (ours rounded to the minute first, which is what
   decides "minute-exact"). The two differ by design; a figure without its method is not a figure.
   This applies to every event-time comparison, rise/set included.
3. **Do not attribute a discrepancy without testing the attribution outside the goldens' span.**
   The goldens cover 1997 and 2020–2030 — enough to measure accuracy, far too narrow to locate its
   cause, because hypotheses differing only in slope look identical over thirty years. The USNO API
   answers for any year.
4. **Another codebase's output is not evidence.** Not a fork of this engine, not a competing app.
   Only a published authority, or a measurement made here.
