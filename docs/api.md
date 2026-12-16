# API reference — v2 (`src/mdc.h`, the primary surface since 2.0.0)

Stateless, C-valid, thread-safe by construction. Design record: [_analysis/05-v2-api-design.md](../_analysis/05-v2-api-design.md);
It is the only surface: the deprecated `mc*` object API was removed at 3.0.0 on 2026-09-03.

**Modules (since 3.2.0).** `mdc.h` is the **core**, and builds and links alone. The **astro** module
(`mdc_astro.h`, [below](#astro-module-srcmdc_astroh-320)) adds chart math on top of it, and the
**planets** module (`mdc_planets.h`, [below](#planets-module-srcmdc_planetsh-320)) adds Mercury … Pluto
from JPL DE441; a client links each only if it calls it. All three follow every convention on this
page. Design: [_analysis/16](../_analysis/16-astrology-extension.md) §11.

## Conventions

- **Pure functions**: no objects, no lifecycle, no hidden state, no caching. Any thread, any time.
  The thread-safety claim is **proved, not asserted**: `tests/run_tsan.sh` runs this surface on
  four concurrent threads under ThreadSanitizer, every source in the binary instrumented, and fails
  on any race ([architecture.md](architecture.md) §6).
- **Units, uniformly** (owner decision V3 — one lossless native unit per dimension):
  **radians** for every angle in and out; **kilometers** for every distance; **engine-seconds**
  for time (seconds since the consumer J2000 epoch 2000-01-01T11:58:56Z —
  [time-and-coordinates.md](time-and-coordinates.md) §1); fractions and days dimensionless.
- **Accepted time domain**: −40 … +10 Julian centuries from the epoch, i.e.
  `[−126 230 400 000, +31 557 600 000]` engine-seconds ≈ years −2000 … +3000, **endpoints
  inclusive** (verified). It is the published coverage of the ΔT model the ephemeris uses; the
  ephemeris itself does not self-report limits (it returns plausible-looking values from year
  −3000 to +10000 and finite garbage at t = 1e30), so the surface enforces the domain.
- Longitude east-positive, accepted `[−π, 2π]` inclusive (the radian mirror of the historical
  range; values are used as-is, not wrapped); latitude north-positive `[−π/2, +π/2]` — **both
  poles valid**. Azimuth from North, eastward,
  `[0, 2π)`.
- **At a pole the azimuth is degenerate and must not be read.** Verified: `±π/2` returns Success,
  and the altitude stays exact (at +π/2 it is the body's declination, at −π/2 its negation, less
  the Moon's topocentric parallax term). Azimuth is the formula's limit — measured across four
  instants, `(H − π) mod 2π` at the north pole and `(−H) mod 2π` at the south, `H` being the local
  hour angle, agreeing to ≤ 9·10⁻¹⁶ rad. No NaN, no error: the caller is responsible for not
  treating it as a compass bearing.
- Output ranges: longitudes/RA `[0, 2π)`; latitudes/declinations/altitudes signed; azimuth
  `[0, 2π)`; bright-limb χ `(−π, π]`; GMST `[0, 86400)`; fractions `[0, 1]`.
- **Returns**: `0` Success · `3` InvalidDate (empty range) · `5` ArgumentRange. `5` covers a
  **non-finite time, a time outside the domain above, a null output pointer, and an out-of-range
  location** — verified for each. Nothing invalid is answered with
  Success. Absent rise/set events are **NaN with Success**.
- Validation applies to the **arguments**, not to the interior of a search window: a rise/set day
  or a next-rise horizon that starts inside the domain may extend past its end. Measured, one hour
  below the domain maximum, `mdcMoonRiseSet` reports events computed beyond it. Keep windows a day
  clear of the endpoints if that matters.
- Accuracy: see [Accuracy](#accuracy) below and [accuracy.md](accuracy.md). Both surfaces compute
  through the same two position funnels and the same expressions (the removed v1 surface kept its own copy of the
  layer, held in step until its removal), so positions and events are the same numbers on both —
  the phase scalars are the deliberate exception, noted at the end.

## Functions

| function | notes |
|---|---|
| `mdcVersion(&maj, &min, &pat)` | compiled-library version; assert against `MDC_VERSION_*` header macros to catch a header/binary mismatch (sqlite idiom) |
| `mdcMoonEcliptic(t, &lon, &lat, &distKm)` | geocentric, **true ecliptic and equinox of date**, from the unabridged Brown/ILE theory transcribed into `src/moon/`; distance = ratio × 384 400 km. Arcsecond-class near J2000, era-dependent ([accuracy.md](accuracy.md) §1) |
| `mdcMoonEquatorial(t, &ra, &dec, &distKm)` | converted with **mean** obliquity, so it pairs a true-ecliptic longitude with a mean-obliquity rotation: α 2.54″ and δ 8.88″ from astronomy-engine's rigorous chain (the nutation-in-obliquity term). Accepted and documented, not series error. Against JPL Horizons' apparent RA/Dec, position error included: RA·cos δ RMS 1.4″, δ RMS 4.3″, worst 9.8″ (2020–2030) |
| `mdcSunEcliptic(t, &lon, &distKm)` | **apparent** geocentric longitude (light-time, precession and nutation applied inside the engine); distance = AU × 149 597 870.7 km. No latitude out-param: the model treats solar β ≡ 0 (≤1.2″ physically) |
| `mdcMoonSemidiameter(t, &sd)` (3.1.0) | geocentric semidiameter, asin(1737.4 km / distance) on the same true-of-date, no-light-time distance `mdcMoonEcliptic` publishes (G11 — "apparent" deliberately not claimed); one shared expression with the rise/set limb condition. 14.7′–16.8′ over the distance extremes; Horizons-verified, the residual being the known distance error at predicted size ([accuracy.md](accuracy.md) §1 owns the figures) |
| `mdcSunSemidiameter(t, &sd)` (3.1.0) | same with the IAU 2015 B3 nominal radius 695 700 km on the Sun's apparent (light-time-retarded) distance; 15.7′–16.3′ over the year, Horizons-verified ([accuracy.md](accuracy.md) §1). The rise/set convention keeps its FIXED 16′ by USNO's definition — this is the true instantaneous value |
| `mdcElongation(t, &e)` | λ_moon − λ_sun mod 2π |
| `mdcElongationPrecise(t, &e)` | great-circle separation, folded to the waning half |
| `mdcPhaseInfo(t, &phase, &illum)` | The two instantaneous phase scalars, from ONE ephemeris evaluation. phase = e/2π (position in the cycle, exact by definition). **`illum` is `(1 + cos i)/2` from the true phase angle `i`** (`tan i = R sin ψ / (D − R cos ψ)`), not `sin²(e/2)`: against JPL Horizons RMS 0.0017 pp, worst 0.0031 pp over 1700–2300 (against astronomy-engine's `Astronomy_Illumination` the worst was 0.228 pp before the 2026-09-02 change, 0.00513 pp after). Measured **0.71 µs/call** (clang −O2, arm64, best-of-7) |
| `mdcPhaseOctant(t, &octant)` (3.1.0) | the 8-phase octant, a convention fixed by this library ([conventions.md](conventions.md) §2): floor(elongation/45°), half-open sectors starting AT the quarter events — 0 new, 1 waxing crescent, … 7 waning crescent; a quarter event of kind k begins octant 2k. One elongation evaluation |
| `mdcMoonAge(t, &ageDays)` | Days since the **actual** preceding new moon — USNO's own definition — not `phase·29.53`, which drifts from it by up to 18.46 h across a single lunation (22.64 h sampled hourly over 2020–2030). Carries the new-moon solver's accuracy: worst 34.88 s vs USNO, of which ±30 s is USNO's rounding. **This is a search, not a getter**: ~4.6 µs/call, about 6× `mdcPhaseInfo` since the solver pass ([performance.md](performance.md)). Split out of `mdcPhaseInfo` on 2026-09-03 (design note [_analysis/08](../_analysis/08-v2-phase-scalars-split.md)) precisely so callers who want only phase and illumination do not pay for it |
| `mdcEarthshine(t, &frac)` | the physical quantity that v1's "planetshine" display curve stood in for: illuminated fraction of Earth seen from the Moon = `(1 − cos i)/2`, maximal at new moon. Exact complement — `earthshine + illum == 1.0` bit-for-bit (verified). The v1 display curve is `pow(illum, 1.25)` if a caller wants it |
| `mdcMoonHorizontal(t, lon, lat, &alt, &az)` | topocentric altitude, no refraction. The parallax correction is altitude-only on a spherical Earth: ≤ 0.58′ of error above the horizon, and the ≤ 0.21′ topocentric **azimuth** shift is not applied at all |
| `mdcSunHorizontal(t, lon, lat, &alt, &az)` | geometric, no refraction; solar parallax (8.8″) not applied |
| `mdcMoonBrightLimbAngle(t, lon, lat, &χ)` | the corrected replacement for v1's quadrant-ambiguous "posAngle": zenith-referenced bright-limb position angle, full-quadrant atan2, (−π, π], positive toward increasing azimuth; verified against an independent vector derivation |
| `mdcMoonRiseSet(dayStart, lon, lat, &rise, &set)` | events in the **explicit** window `[dayStart, dayStart+86400)` — the caller defines the day; no timezone anywhere in v2. Convention (**changed 2026-09-02**): apparent **upper limb** per USNO — Moon topocentric centre at −(34′ + asin(1737.4 km / distance)) |
| `mdcSunRiseSet(dayStart, lon, lat, &rise, &set)` | same window semantics; Sun centre at −50′ (34′ refraction + 16′ mean semidiameter) |
| `mdcMoonNextRise(from, lon, lat, &rise)` | first rise within a flat **30 h** horizon; NaN when none. (The header comment used to say "~25 h" against a 30 h code horizon; it was corrected after the audit and now states the flat 30 h, widened because the Moon can stay down longer than 24 h at high latitude) |
| `mdcNextPhaseAfter(from, &when, &kind)` | next quarter event strictly after `from`; kinds 0 new / 1 FQ / 2 full / 3 LQ. **No v1 seed skip** (D7-immune by design, proven in tests) |
| `mdcPhasesInRange(t0, t1, out[], cap, &n)` | batch form; `InvalidDate` when t1 ≤ t0. **If n == cap the range may hold more** — continue from `out[n-1].when + 60` (documented idiom; truncation is not an error) |
| `mdcMostRecentNewMoon(t, &when)` | new moon at/before t. The solver now exits on the **residual** (elongation under 0.1″) instead of on step size, which used to stop ~50 s short of its own root (D14), and is bounded at 60 iterations. Measured 2026-12-03: worst \|engine − USNO\| **34.88 s** (35.29 s before 3.2.0) over 2020–2030, probed at four offsets past each new moon (+1 h, +2 d, +14 d, +28 d), of which ±30 s is USNO's minute rounding |
| `mdcNextOctantAfter(from, &when, &octant)` (3.1.0) | next octant boundary. **Even boundaries ARE the quarter events** — the same instants `mdcNextPhaseAfter` returns, bit-identically, by construction — and odd boundaries (elongation 45°+90°k) come from the same mean-grid Newton at the same 60 s tolerance; the returned instant carries that tolerance, so read `mdcPhaseOctant` a few minutes past it (or continue from `when + 60`). Verified against an independent whole-domain fine-scan ([accuracy.md](accuracy.md) §4). On the never-observed solver-exhaustion path: `when` NaN, `octant` −1 — loud, never a substituted boundary |
| `mdcNextZodiacIngress(from, &when, &boundary)` | next tropical 30°-multiple crossing; boundary is the exact multiple in radians |
| `mdcNextMoonLongitude(from, targetLonRad, &when)` (3.1.0) | next instant the Moon's **ecliptic longitude of date** — the same true-of-date, no-light-time longitude `mdcMoonEcliptic` publishes (G11) — reaches the target (accepted [−π, 2π] like every longitude, reduced mod 2π). Strictly next — a target equal to the current longitude answers one revolution (~27.3 d) out; a target within one ulp has two faithful answers (essentially at `from` — the returned instant may equal `from` by rounding, the internal offset being strictly positive — or one revolution out, depending on whether the ulp survives the internal degree conversion). Near the domain top the answer may lie up to a synodic month past it (the window-overshoot rule at month scale); NaN only on a never-observed rate-envelope violation. The tropical ingress is the k·30° special case; a **sidereal** boundary is this call with the caller's ayanamsa added, or, for Lahiri, the astro module's `mdcNextMoonLongitudeSidereal` (the core encodes no ayanamsa — [conventions.md](conventions.md) §2). Measured: residual worst 4.2e-8° and agreement with `mdcNextZodiacIngress` at its boundaries worst 4.4 ms over 4 000 whole-domain probes; the suite pins ≤ 1e-5° and ≤ 0.5 s |
| `mdcLunarDayNumber(t, lon, lat, &day)` | traditional lunar day: 1 at the new moon, +1 per moonrise, counted on the same upper-limb definition as rise/set. The heaviest call in the library — ~700 hourly grid points, ~55 % evaluated, ≈0.12 ms ([performance.md](performance.md)) |
| `mdcNextLunarDayStart(from, lon, lat, &when)` | earlier of next new moon / next moonrise; NaN propagates in polar night |
| `mdcGmst(t, &seconds)` | GMST seconds in [0, 86400). The +64.18 s bias (D5) is gone: verified GMST(2000-01-01 12:00:00 UTC) = 67310.548 s, the published value exactly. It stays **mean** sidereal time by owner decision — the equation of the equinoxes (up to about 1.1 s; 0.65 s at most over the 1068 samples measured against astronomy-engine's apparent sidereal time) is not applied; apparent sidereal time is `mdcGast` in the astro module. Against USNO's sidereal-time service at 8 dates 1800–2050: −0.036 s … +0.0085 s |
| `mdcLmst(t, lon, &seconds)` | local **mean** sidereal time at the east-positive longitude `lon`, seconds in [0, 86400): GMST plus the longitude, no equation of the equinoxes, exactly as `mdcGmst` (added 2026-09-03 with the v1 removal) |

## Astro module (`src/mdc_astro.h`, 3.2.0)

Sources: `src/astro/` (CMake target `mcApiAstro`, `MDC_ASTRO_SRCS` in `tests/sources.sh`). Same
units, statuses and argument rules as the core; time `t` in engine-seconds, TT from the core's ΔT.

| function | notes |
|---|---|
| `mdcNutation(t, &dpsi, &deps, &meanObl, &trueObl)` | nutation in longitude and obliquity by the **full IAU 2000B** (77 terms, McCarthy & Luzum 2003), mean obliquity IAU 2006, true = mean + Δε; all radians. The core keeps its own 5-term truncation for its positions, so no core number moves. Matches SOFA's `iauNut00b` to rounding ([accuracy.md](accuracy.md) §11) |
| `mdcGast(t, &seconds)` | **apparent** Greenwich sidereal time, seconds in `[0, 86400)`: GAST = ERA − EO, the IAU 2006 definition (IERS 2010 eq. 5.30), computed as SOFA's `iauGst06a` does with 2000B in place of 2000A. Within 0.016″ (0.001 s) of SOFA over 1500–2500, 0.84″ at −2000; USNO's service within 0.00017 s ([accuracy.md](accuracy.md) §11). UTC is taken for UT1, as `mdcGmst` does |
| `mdcLast(t, lonRad, &seconds)` | local apparent sidereal time = GAST + east longitude, `[0, 86400)`; longitude accepted on `[−π, 2π]` like every other |
| `mdcChartAngles(t, lon, lat, &ramc, &asc, &mc)` | radians `[0, 2π)`. **RAMC** = `mdcLast`'s angle. **MC** = the ecliptic point on the upper meridian. **Ascendant** = the ecliptic point on the **eastern** horizon, the rising one, at every latitude: inside the polar circles the usual closed form gives the Descendant for part of each day, and this does not. So `(asc − mc) mod 2π` is always in `(0, π)`. True obliquity of date; both poles accepted. Verified against the definitions ([accuracy.md](accuracy.md) §11) |
| `mdcAyanamsa(t, model, &rad)` | radians, **signed** (negative before ~285 AD). `model` 0 = Lahiri as the Indian Astronomical Ephemeris defines it: 23°51′25.53″ at J2000.0 + the IAU 2006 general precession in longitude. **True** (nutation included), so a sidereal longitude = this library's true-of-date longitude − this value. Matches the IAE 2026 table to its 0.1″ print ([accuracy.md](accuracy.md) §11) |
| `mdcMoonNode(t, kind, &lon, &rate)` | the Moon's ascending node, longitude from the true equinox of date, `[0, 2π)`, and its rate in rad/day (negative = backward). `kind` 0 **mean** (IERS 2010 eq. 5.43 + Δψ), 1 **true** (osculating: the plane of the Moon's instantaneous geocentric orbit, from the core's Moon). The rate is the derivative of the returned longitude. True node vs JPL DE441: RMS 5.3″ over 2020–2030, 3.6–6.1″ in every era, worst 20.3″ ([accuracy.md](accuracy.md) §11) |
| `mdcNextSunLongitude(from, target, &when)` | next instant strictly after `from` at which the Sun's apparent longitude (`mdcSunEcliptic`'s) reaches `target` (`[−π, 2π]`, mod 2π): sign ingresses at k·30°, equinoxes and solstices at k·90°. A target equal to the current longitude (within 1e−12 rad, so a caller's own rounding of it counts) answers one year out, and the answer is always strictly after `from`; enumerate by continuing from `when + 60`. vs USNO's equinoxes and solstices 1700–2100: RAW RMS 0.47 min ([accuracy.md](accuracy.md) §11) |
| `mdcNextSunLongitudeSidereal`, `mdcNextMoonLongitudeSidereal(from, model, target, &when)` | the same for a **sidereal** target: longitude − `mdcAyanamsa(model)` = target, the ayanamsa's motion inside the solve, so a caller's own subtraction agrees with the answer. A target equal to the current sidereal longitude answers one revolution out: a sidereal return searched from the natal instant is the next return. (The Sun's and Moon's longitudes carry the core's 5-term nutation and the ayanamsa the full IAU 2000B, so a sidereal Sun or Moon differs from the planets' frame by up to 0.27″, RMS 0.08″) |
| `mdcNextLunarEclipse`, `mdcNextSolarEclipse(from, &peak, &kind)` | the first eclipse whose greatest eclipse is strictly after `from`; `kind` 1 penumbral (lunar), 2 partial, 3 annular, 4 total, 5 hybrid (solar). NASA's definitions on this library's Sun and Moon. Against NASA's Five Millennium Canons, 1900–2100: every lunar eclipse and all but one grazing solar partial, types equal, greatest eclipse within seconds (TD) from 500 AD on; before 500 AD NASA's instants run early, ~276 s on average over −2000…−1500 and ~330 s at −1990, which is NASA's ephemeris against DE441, not ours ([accuracy.md](accuracy.md) §11). Enumerate from `peak + 60` |
| `mdcAspects(lon[], count, rules, ruleCount, out[], capacity, &found)` | aspects among `count` ecliptic longitudes: in aspect when the shorter arc between two of them is within a rule's orb of its angle, \|separation − angle\| ≤ orb; the closest rule wins (the first on a tie); `out` gets pairs in index order with the rule index and the signed orb, `found` the total (may exceed `capacity`). `rules = NULL`, `ruleCount = 0`: the default set — 0 conjunction 0°/10, 1 opposition 180°/10, 2 trine 120°/8, 3 square 90°/5, 4 sextile 60°/6, 5 quintile 72°/1. Pure geometry; no ephemeris |
| `mdcHouseCusps(t, lon, lat, system, signOrigin, cusps, &used)` | 12 cusps into `cusps[0..11]`, radians `[0, 2π)`; `system` 0 Placidus, 1 Porphyry, 2 Whole Sign. Cusp 1 = Ascendant and cusp 10 = MC exactly (Placidus, Porphyry). Whole Sign starts its signs at `signOrigin` (0 tropical, the ayanamsa for sidereal); the others ignore it, but it is validated like any longitude. **Placidus is undefined for \|lat\| ≥ π/2 − ε** (some ecliptic degrees never rise or set): Porphyry is used there and `used` reports 1 |
| `mdcConstellation(t, lon, lat, &index)` | *(not yet released)* the IAU constellation containing a direction given as **true ecliptic longitude and latitude of date** (the frame of `mdcSunEcliptic`, `mdcMoonEcliptic`, `mdcPlanetEcliptic`); `lon` on `[−π, 2π]`, `lat` on `[−π/2, π/2]`; `index` 0–87, the table below. The IAU boundaries (Delporte 1930, equinox B1875.0) by Roman's (1987) method: the direction precessed to B1875.0 (IAU 2006) and looked up in the boundaries, each at Delporte's exact second of time or arcminute ([conventions.md](conventions.md) §2) |
| `mdcZodiacConstellation(t, lon, &sign, &offset)` | *(not yet released)* the **13-sign zodiac by constellation**: the constellation containing the ecliptic point at `lon`, latitude ignored by definition. `sign` 0 Aries, 1 Taurus, 2 Gemini, 3 Cancer, 4 Leo, 5 Virgo, 6 Libra, 7 Scorpius, 8 Ophiuchus, 9 Sagittarius, 10 Capricornus, 11 Aquarius, 12 Pisces; `offset` radians past the sign's start, `[0, 2π)`. The ecliptic crosses no other constellation from −2000 to +3000. Not the tropical zodiac: the signs are fixed to the stars, so their longitudes move about 1.4° a century, and they are 6° to 44° wide. For the Moon or a planet off the ecliptic the constellation actually behind it may differ (Orion, Cetus, …): that is `mdcConstellation` |
| `mdcZodiacConstellationStarts(t, starts)` | *(not yet released)* the 13 signs' starts at `t` into `starts[0..12]`, numbered as above: true longitude of date, radians `[0, 2π)`, ascending in sign order except for one wrap through 0. `mdcZodiacConstellation` is exactly "the start least far behind `lon`". Within 0.64″ of Davenhall and Leggett's independent J2000 boundaries ([accuracy.md](accuracy.md) §11) |
| `mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation(from, &when, &signEntered)` | *(not yet released)* the next instant strictly after `from` at which the Sun's apparent longitude (`mdcSunEcliptic`'s) / the Moon's true-of-date longitude (`mdcMoonEcliptic`'s) reaches the start of the next 13-sign zodiac sign, and that sign (numbered as above). The start's own motion (precession, nutation) is inside the solve, so the answer is where `mdcZodiacConstellation` changes, not where a start frozen at `from` would be crossed (measured 1900–2100: up to 21 min for the Sun with the starts taken on 1 January, 1.5 s for the Moon). A body within 1e−12 rad of a start has entered that sign. Same idiom as `mdcNextSunLongitude`: the answer may sit a fraction of a millisecond before the exact crossing; enumerate from `when + 60`. For the Moon's sign changes, the void-of-course end and the Sun's date ranges in the 13-sign system |

`mdcGmst` stays the IAU 1982 **mean** sidereal time it has always been; `mdcGast` is the separate
apparent one, so no existing number changes.

**Constellation indices** (`mdcConstellation`): the IAU abbreviations in case-insensitive alphabetical
order. `Ser` is Serpens, both halves (Caput and Cauda), one of the IAU's 88. The 13-sign zodiac's
signs are these constellations: Aries 6, Taurus 77, Gemini 37, Cancer 21, Leo 45, Virgo 85, Libra 47,
Scorpius 71, Ophiuchus 58, Sagittarius 76, Capricornus 11, Aquarius 4, Pisces 66.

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

**Do not use a fixed table of sign starts.** The constellation boundaries are fixed to the stars, so
their tropical longitudes change with the date: a table of 13 start longitudes is right for one year
only. Call `mdcZodiacConstellation` with the body's longitude, and for the time a sign changes, the two
searches above.

## Planets module (`src/mdc_planets.h`, 3.2.0; sign changes 3.3.0)

Sources: `src/planets/` (CMake target `mcApiPlanets`, `MDC_PLANETS_SRCS` in `tests/sources.sh`). It
carries about 2.1 MB of JPL DE441 data compiled in (the whole domain, −2000…+3000), so link it only
if you call it. Same units, statuses and argument rules as the core, with one difference: the
station, cycle and sign-change searches return `ArgumentRange` when their answer (any of a cycle's four instants)
would fall outside the domain or Chiron's span, where the core's and astro's searches may answer past
the domain top. Bodies are **NAIF codes**:
1 Mercury, 2 Venus, 4 Mars, 5 Jupiter, 6 Saturn, 7 Uranus, 8 Neptune, 9 Pluto, **2002060 Chiron**. For
4–9 the position is DE441's system barycentre, which differs from the planet's centre by at most about
0.1″ (Pluto, pulled by Charon; Jupiter ≤ 0.08″). **Chiron** comes from JPL's small-body solution
(JPL#171, via Horizons) and exists only over JPL's integration span, **1600-01-01 … 2500-01-01 TDB**:
any call that needs it outside is `ArgumentRange`, which includes the span's first ~1.2 h (a position
needs Chiron one light time earlier). Any other code is `ArgumentRange` (5).

| function | notes |
|---|---|
| `mdcPlanetEcliptic(t, body, &lon, &lat, &distKm)` | **apparent** geocentric position in the true ecliptic and equinox of date. It includes light time, the Sun's light deflection (IAU SOFA `iauLd`), annual aberration (`iauAb`, the Earth's own velocity), the IAU 2006 frame bias and precession and the full IAU 2000B nutation: the astro module's frame. (`mdcSunEcliptic` and `mdcMoonEcliptic` use a 5-term truncation of that nutation, up to 0.27″ apart, equal for every planet.) `lon` in `[0, 2π)`; `distKm` is the light-time distance ([accuracy.md](accuracy.md) §12) |
| `mdcPlanetLongitudeRate(t, body, &rate)` | the rate of `mdcPlanetEcliptic`'s longitude, rad/day; negative while retrograde. A ±1 h difference: within ~0.02″/day (worst Mercury 0.022″, Venus 0.015″; Mars–Pluto ≤ 0.005″), except within a few degrees of the Sun, where the light deflection changes steeply (up to ~1.5″/day) |
| `mdcNextPlanetStation(from, body, &when, &kind)` | the first **station** strictly after `from`: where the apparent ecliptic longitude stops and reverses. `kind` 1 turns retrograde, 2 turns direct. Enumerate from `when + 60` |
| `mdcNextRetrogradeCycle(from, body, &cycle)` | the cycle whose retrograde station is the first one strictly after `from`. `MdcRetrogradeCycle` holds `shadowStart`, `stationRetrograde`, `stationDirect`, `shadowEnd` (engine seconds) and `lonStationRetrograde`, `lonStationDirect` (radians). The **pre-shadow** begins when the planet, still direct, first reaches `lonStationDirect`. The **post-shadow** ends when, direct again, it passes `lonStationRetrograde`. Enumerate from `cycle.stationRetrograde + 60`. `ArgumentRange` if any of the four instants falls outside the domain (or Chiron's span), even when `from` and the stations lie inside |
| `mdcNextPlanetZodiacIngress(from, body, &when, &sign, &retrograde)` | the first **sign change** strictly after `from`: where `mdcPlanetEcliptic`'s longitude crosses a multiple of 30° (tropical zodiac, true equinox of date), in either direction. `sign` 0 Aries … 11 Pisces is the sign just after `when`; `retrograde` 1 when the longitude is decreasing (back into the previous sign). Each crossing of a retrograde loop is its own event; a station that turns back short of a boundary crosses nothing. Enumerate from `when + 60`: no crossing is skipped (two crossings of one boundary closer than 60 s would need a station within ~0.00004″ of it, and none in the domain comes within 0.1″). Solved to 1 s. The instant's error is the position error over the rate: typically seconds, more near a station, and against an IAU 1976 frame such as JPL Horizons' it differs by 0.047″ ÷ rate, under a second for Mercury, about a minute for Pluto ([accuracy.md](accuracy.md) §12) |

Stations are defined by **ecliptic longitude**, which is what astrology means. Almanacs (NAOJ, the
Astronomical Almanac) define them by right ascension, a different instant (for Mercury in 2026, up to
about a day apart). The solver is
checked on NAOJ's own definition too ([accuracy.md](accuracy.md) §12).

## Accuracy

Measured on this surface: first 2026-09-02; the phase-instant rows re-measured 2026-10-20 with
3.2.0's DE441 corrections; illumination against JPL Horizons on 2026-12-03. The full budget is in
[accuracy.md](accuracy.md).

| quantity | measured |
|---|---|
| phase instants vs USNO 2020–2030 (n=545) | **93.0 % (507/545) exact to USNO's published minute**, 100 % within ±1 min. **RAW** mean +0.0749 min, RMS 0.2975, range −0.58…+0.63; **ROUNDED** mean +0.0624, RMS 0.2641, range −1.00…+1.00. Per kind (ROUNDED): new +0.044, first quarter +0.117, full +0.059, last quarter +0.029 (3.2.0, with the DE441 corrections; 92.8 % before) |
| phase instants, 1997 (n=50) / all goldens (n=595) | 90.0 % exact, RAW mean −0.0800 min, RMS 0.3201 / 92.8 % exact, RAW mean +0.0619, RMS 0.2995 |
| Sun longitude at USNO 2026 equinox/solstice instants | worst 1.58″ — about 1″ of that is USNO's own minute rounding (the Sun moves ≈2.5″/min) |
| Moon–Sun elongation at USNO new moons | worst 0.00492°, which is **oracle-limited**: ±0.5 min of USNO rounding is ±0.0042° at 12.19°/day |
| rise/set vs the USNO grid (5 locations × 8 dates 2024–2027, incl. 70°N) | sun rise mean +0.05 (worst +0.49) min, sun set +0.09 (+0.53), moon rise −0.05 (−0.50), moon set +0.10 (+0.49); worst case anywhere 32 s (2026-12-03; 38 s at 78°N in a wider, uncommitted USNO sample); **presence disagreements with USNO: 0** |
| illuminated fraction vs JPL Horizons 1700–2300 (n=19 923) | RMS 0.0017 pp, worst 0.0031 pp |
| Moon RA·cos δ / δ vs JPL Horizons apparent, 2020–2030 (n=3 654) | RMS 1.4″ / 4.3″, worst 4.7″ / 9.8″ (frame difference and position error together) |

**Two comparison methods, always labelled.** **RAW** is the engine instant minus USNO's published
instant; USNO publishes rounded minutes, so ±0.5 min of any RAW spread is the oracle's own
quantisation. **ROUNDED** rounds the engine instant to the nearest minute in absolute UT first and
subtracts the same published instant — the "does a reader see the same printed minute?" statistic,
and the one the minute-exact percentages count. Both are legitimate; mixing them unlabelled is what
the post-refactor audit found in these docs, so every phase-instant mean and RMS now names its
method. (The distinction is specific to the phase-instant oracle; the rise/set row above is a
different comparison and carries no such label.)

**Historical note on phase instants.** The removed v1 enumerator landed on USNO's published minute
slightly more often over the 2020–2030 goldens — 94.5 % against 92.8 % — because the two surfaces
seeded the same solver differently. The gap was a fraction of the oracle's own ±0.5 min rounding,
neither surface was the more accurate one, and only one solver remains.

Per-output honesty — different outputs sit in different accuracy classes, and the gap is frame
difference, not series error:

- **Ecliptic** positions (`mdcMoonEcliptic`, `mdcSunEcliptic`) are arcsecond-class.
- **Equatorial** outputs carry up to ~10″ of pure frame difference (α 2.54″, δ 8.88″ against
  astronomy-engine's rigorous chain), because `e2q` rotates by the **mean** obliquity while the
  ephemeris returns true-of-date coordinates. Against JPL Horizons, frame and position error
  together: δ RMS 4.3″, worst 9.8″.
- **Horizontal** altitude carries 42.5″ (0.71′) of the same, worth about 7 s of rise/set time; our
  GMST minus astronomy-engine's apparent sidereal time is 0.65 s at most over those samples. Keeping the mean-obliquity +
  mean-sidereal pairing is a decision taken **by measurement**, not by inheritance.
- **ΔT is the dominant long-term error term and it grows.** The ephemeris's Espenak/Meeus
  model returns 75.05 s for 2026 where the actual TT−UTC is 69.184 s: +5.87 s, and +8.41 s by
  2030, +15.54 s by 2040, +23.78 s by 2050 (it was −5.34 s in 2000 and crossed zero around 2017,
  where it is +0.81 s). The
  model extrapolates a rotation slowdown that stalled after ~2005. Inside today's accuracy, but it
  degrades every year.
- **Measured against JPL Horizons since 2026-09-03** (TT-pinned; [accuracy.md](accuracy.md) §1
  and [_analysis/11](../_analysis/11-jpl-horizons.md)): Moon longitude RMS 0.81″ over 2020–2030 and
  ≤ 1.3″ in every century 1700–2300 since 3.2.0's DE441 correction (before it, a parabola — 14.1″ at
  1700); distance RMS 10.6 km against DE441's geometric range (Horizons' light-time-aberrated "delta"
  reads 29.3 km, a convention); topocentric altitude RMS
  0.45′–1.45′; and since 3.1.0 the angular diameters ([accuracy.md](accuracy.md) §1 owns those
  figures). Event times are a
  different question — they carry the ΔT convention, measured against USNO
  ([accuracy.md](accuracy.md) §5.1).
- **Astro** (3.2.0, [accuracy.md](accuracy.md) §11): nutation equals SOFA's `iauNut00b` to rounding;
  apparent sidereal time is SOFA's procedure to < 2e−6″ and within 0.00017 s of USNO; houses meet
  their definitions to ~1e−13 rad and Swiss Ephemeris to ≤ 0.034″ over 1850–2050; the Lahiri
  ayanamsa matches the IAE 2026 table to 0.029″ RMS; the true node is 5.3″ RMS from DE441 over
  2020–2030; eclipses match NASA's canons over 1900–2100 (every lunar eclipse, all but one grazing
  solar partial, types equal, greatest eclipse within 2–4 s RMS).
- **Planets** (3.2.0, [accuracy.md](accuracy.md) §12): against JPL Horizons, the astrometric (ICRF)
  direction is within 0.002–0.039″ RMS for every planet over the domain (each millennium within 0.01″
  of that), and the
  apparent ecliptic place 0.055–0.069″ RMS over 1962–2026, of which 0.03″ is the data and the rest
  Horizons' older frame. Stations are within 5–36 s of those timed from Horizons' own longitudes
  (2019–2026), and within 2.6–7 s RMS of the same solver on exact DE441 over the whole domain (worst
  87 s, Mars, at a segment join). Chiron:
  0.011″ RMS astrometric over 1600–2500, stations within 25 s of Horizons'.
- **Sign changes** (3.3.0, [accuracy.md](accuracy.md) §12): over 1990–2050 the same 2 276 crossings as
  JPL Horizons' hourly longitudes, every sign and direction equal. Their longitudes differ by Horizons'
  frame (ours − Horizons: +0.047″ at the equinox; once its Earth-orientation predictions end, IAU 1976
  precession's −0.29″/century and IAU 1980 nutation's 18.6-year error as well) plus the
  data's own 0.003–0.026″ RMS. Against the same solver on exact DE441 over the whole domain, all 188 911
  crossings match one to one.

## Usage (C or C++)

```c
#include "src/mdc.h"

double phase, age, illum;
if (mdcPhaseInfo(unixSeconds - 946727936.0, &phase, &illum) == 0) {
    /* ... */
}
```

## What changed when v1 was removed (2026-09-03)

The `mc*` object API is gone. It shared this core and computed bit-equal positions, so nothing in
the table above moved when it went; what disappeared was its own layer:

| the old v1 behaviour | now |
|---|---|
| age = `phaseFraction × 29.53` mean days | `mdcMoonAge`: elapsed time since the actual preceding new moon (differs by up to 22.64 h) |
| illuminated fraction = `sin²(e/2)` | `mdcPhaseInfo`: true phase angle, `(1 + cos i)/2` |
| `posAngle`, a quadrant-ambiguous `acos` | `mdcMoonBrightLimbAngle`, full-quadrant `atan2` |
| "planetshine", a display curve with no referent | `mdcEarthshine`, the physical quantity |
| day window taken from the object's stored timezone | explicit `[dayStart, dayStart+86400)` — the caller picks the window |
| a caller-allocated object with a four-bit invalidation cache | nothing; every call is a pure function |
| `mcGetLocalStellarTime` | `mdcLmst`, added 2026-09-03 so the capability was not lost with the surface |
