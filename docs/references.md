# References and provenance

Where each number the library computes with comes from. This page was rewritten on 2026-09-02,
when the accuracy phase replaced both position series with astronomy-engine's, and updated as that
code was ported into this repo (2026-09-03) and the modules arrived (3.2.0). The ephemeris is this
repo's own transcription of published models (§1); beyond it, this repo writes a short list of
standard formulas, identified by exact coefficient match against the published source (§2).

The previous edition of this page certified the old in-house series "coefficient by coefficient".
That certification was wrong in one digit, and the error survived it. §5 says what happened; it is
recorded here rather than quietly deleted, because it is the reason vendoring was preferred to
extending the hand-transcribed tables.

## 1. The ephemeris the code computes on

The models below are implemented by this repo's own code — `src/math/{deltat,nutation,frames}.cpp`,
`src/moon/lunar_series.cpp`, `src/sun/solar_series.cpp` — transcribed on 2026-09-03 from
**[Astronomy Engine](https://github.com/cosinekitty/astronomy) v2.1.19, C/C++ edition** (MIT,
Copyright © 2019-2023 Don Cross). That engine was vendored into `src/` between 2026-09-02 and
2026-09-03; it is now retained verbatim, with one recorded patch, under
[`tests/third_party/astronomy/`](../tests/third_party/astronomy/) as a **test-only oracle** —
never compiled into the library, and used by
[`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp) to re-verify the transcription on every test
run. Tag, release date, SHA-256 checksums, the patch, the licence text and the upgrade procedure
are all in
[`tests/third_party/astronomy/README.md`](../tests/third_party/astronomy/README.md) — that file,
not this one, is the authority on the pin.

What it uses internally, read from `astronomy.c` on 2026-09-02:

| our call | engine's model | source it names |
|---|---|---|
| `Astronomy_EclipticGeoMoon` | `CalcMoon`: 104 `AddSol` rows, 10 `SolarN` rows, a `Planetary()` block, the E eccentricity factor; then ECM → EQM → nutation → ECT | Nautical Almanac Office, *Improved Lunar Ephemeris* (1954), from E. W. Brown's theory, adapted from Montenbruck & Pfleger, *Astronomy on the Personal Computer* |
| `Astronomy_SunPosition` | VSOP-derived heliocentric Earth series (`CalcVsop(&vsop[BODY_EARTH])`), negated to geocentric, retarded one light time, then precession + nutation + true obliquity. Since 3.2.0 the port adds DE441-fitted latitude and longitude corrections to the series (§2) | VSOP87 |
| ΔT (applied inside `Astronomy_TimeFromDays`) | `Astronomy_DeltaT_EspenakMeeus`, piecewise polynomials | Espenak & Meeus, *Five Millennium Canon of Solar Eclipses*; the source cites <https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html> |
| precession (inside both) | four-angle ψ_A/ω_A/χ_A rotation with ε₀ = 84 381.406″ | the IAU 2006 obliquity constant, as carried in the engine's `mean_obliq` |
| nutation (inside both) | `iau2000b`, described in its own comment as a truncated, hand-optimized model | IAU 2000B |

VSOP87 itself was fitted to JPL's DE200 (its own README, Bretagnon & Francou, BDL-9502). How close
the truncated series and the lunar series are is not taken from upstream: see §3 and
[accuracy.md](accuracy.md) for what this repo has measured against JPL and USNO.

The ΔT model's published coverage (−1999…+3000) is what sets this library's supported time
domain — [time-and-coordinates.md](time-and-coordinates.md) §1.

## 2. Formulas this repo still writes itself

| where | formula | source, and how it was identified |
|---|---|---|
| `math/transform.cpp: GlobalStellarTime` | 24110.54841 + 8640184.812866·T₀ + 1.0027379093·UT + 0.093104·T² − 6.2·10⁻⁶·T³, +43200 s for the noon-based day origin | **IAU 1982 GMST** (Aoki et al. 1982) — exact coefficient match. Fed **UT** since 2026-09-02 (defect D5); verified GMST(2000-01-01 12:00:00 UTC) = 67310.548 s = the published value |
| `math/transform.cpp: EclipticInclination` | 23.43929111° − 46.8150″T − 0.00059″T² **+** 0.001813″T³ | **IAU 1980 mean obliquity** (Lieske et al.) — exact coefficient match. The cubic sign was negative here until 2026-09-02 (defect D11, ≤0.002″/century); corrected, and cross-checked against astronomy-engine's own polynomial, whose cubic term is likewise positive |
| `math/transform.cpp: e2q/q2e/q2h/h2q` | standard spherical rotations; azimuth from South, shifted 180° to read from North | Montenbruck & Pfleger, coordinate-systems chapter — convention match |
| `core.cpp` rise/set event condition | Sun centre at −50′ = 34′ refraction + 16′ mean semidiameter; Moon topocentric centre at −(34′ + asin(1737.4 km / d)) | **USNO's own published definitions** (<https://aa.usno.navy.mil/faq/RST_defs>). Adopted 2026-09-02 (defect D10); 1737.4 km is the IAU mean lunar radius |
| `core.cpp: PhaseAngleAt` | tan i = R·sin ψ / (D − R·cos ψ); illuminated fraction (1 + cos i)/2 | plane-triangle relation for the Sun–Moon–Earth angle (the Meeus ch. 48 family; derivable from first principles). **Measured against JPL Horizons** (DE441 illuminated fraction, TT-pinned, 2026-12-03): RMS 0.0017, worst 0.0031 percentage points over 1700–2300, the same in every century; rig in `tests/horizons/`. (The first check, against astronomy-engine's `Astronomy_Illumination`, read worst 0.00513 pp) |
| `core.cpp: EarthshineAt` | (1 − cos i)/2 | complement of the above by construction; verified bit-level that earthshine + illuminated = 1.0 |
| `core.cpp: PhaseInfoAt` | age = elapsed time since the **actual** preceding new moon | USNO's definition of the Moon's age. Replaced phaseFraction × 29.53 mean days on 2026-09-02. The two diverge by up to **18.46 h** across a single lunation; the figure grows with the sample, to **22.50 h** sampled hourly through 2026 and **22.64 h** sampled hourly over 2020–2030 — quote whichever scope the sentence means, since a per-lunation claim of ~22.6 h is not what a single lunation shows |
| `mdc.cpp` | astronomical unit 149 597 870.7 km | IAU 2012 definition. Used only for the Sun's public distance; the Moon's uses the engine's own `KM_PER_AU`, because the engine's Moon distance is defined through it |
| `core.cpp: NextMoonLongitudeAfter` (3.1.0) | rate-envelope constants 11.76–15.39 °/day bounding the crossing bracket and first step | measured in-repo: 2026-09-02 hourly over 2020–2040 (the ingress solver's provenance), re-measured across the whole domain 2026-09-07 at 1 h differences — 11.758–15.402 °/day, extremes near the −2000 edge; the coded modern-era values stand because the bracket's +0.5 d slack covers the domain-wide excess ~100× over (`_analysis/15` §7) |
| `core.cpp: MoonSemidiameterAt / SunSemidiameterAt` (3.1.0) | geocentric semidiameter = asin(R/d) on the published distances | R_moon = 1737.4 km, the IAU mean lunar radius already fixed by the rise/set row above; R_sun = **695 700 km**, the IAU 2015 Resolution B3 *nominal* solar radius (6.957×10⁸ m, exact by definition; the resolution's text read at arXiv:1510.07674, Mamajek et al., 2026-12-03). JPL Horizons' result headers state the **identical** radii, so the Horizons verification of these outputs carries no radius-constant term ([accuracy.md](accuracy.md)) |
| `sun/solar_series.cpp: EarthLatitudeCorrection` (3.2.0) | seven rows A·tˢ·cos(B + C·t) added to the truncated series' latitude: C = 0, the Earth's mean motion n and 2n (the series' own values), and the Moon's argument of latitude F | **JPL DE441** (Horizons heliocentric Earth, 399 from 500@10, ICRF, every 10 days over −2000…+3002; checksums and fit in `tests/gen_de441_earth.py`): A and B by linear least squares, C fixed in advance. F's rate, 1739527262.8478″/century: IERS Conventions 2010 eq. 5.43 (Simon et al. 1994). Verified against 2 191 of the fitted DE441 epochs (every 100th, and every one of 2020–2030) by `tests/sun_jpl_tests.cpp` ([sun-position.md](sun-position.md) §7); independently of the fit, against USNO's equinoxes and solstices and Horizons' apparent positions |
| `sun/solar_series.cpp: EarthLongitudeCorrection` (3.2.0) | four rows of the same form added to the series' longitude: C = 0, n and 2n | **JPL DE441**, the same data, fit and test as the row above |
| `moon/lunar_series.cpp: LunarArgumentCorrection` (3.2.0) | offsets to the series' mean arguments l0, l, F, D (c₁T … c₄T⁴ arcseconds) and a T² term on its eccentricity factor | **JPL DE441** (Horizons geocentric Moon, ICRF, TT; the three files of `tests/gen_de441_node.sh`, checksums pinned in `tests/gen_de441_moon.sh`): Gauss–Newton in the library's own frame of date, by `tests/gen_de441_moon.cpp`. Fitted on the whole-domain set alone (19 987 epochs, −2000…+2997). Verified by `tests/moon_jpl_tests.cpp` on 2 442 DE441 epochs: 1 000 of the fitted ones (every 20th) and 1 442 the fit never saw (every 6th of 2020–2030, every 20th of 1700–2300); and, independently of the fit, against Horizons' apparent positions 1700–2300 ([moon-position.md](moon-position.md) §7) |

Removed and not replaced: `TimeEquationRad`, intended as the standard two-term equation of time
but 15× under-scaled by the `HMS` trap, dead code, deleted in the 2026-09 refactor (A9). If an
equation of time is ever wanted, write it fresh against a source.

## 3. Verification oracles — what was actually fetched, and what was not

- **USNO Astronomical Applications API** (`aa.usno.navy.mil/api`) — the primary external oracle.
  Fetched and stored as goldens: moon phases (`/moon/phases/year`, 595 rows incl. 1997 and
  2020–2030) and one-day rise/set (`/rstt/oneday`, 5 locations × 8 dates 2024–2027 incl. 70°N).
  USNO publishes **UT minutes, rounded**, and that rounding is now the limiting factor in two of
  our comparisons: the Moon–Sun elongation residual at new moons (0.00492° worst, against ±0.0042°
  of pure oracle rounding at 12.19°/day) and ~1″ of the 1.58″ solar-longitude residual.
- **USNO rise/set definitions page** (`aa.usno.navy.mil/faq/RST_defs`) — a *convention* source, not
  data: it is where the upper-limb/−50′ definition in §2 comes from, and its published lunar
  parallax range (54′–61′) is the check that our rigorous-parallax probe (60.7′) was right.
- **astronomy-engine's own rigorous chain** (the test-only copy), used as an *internal* oracle for
  our approximations — `Astronomy_Illumination`, its topocentric equator/horizon path, its GAST.
  This is independent of our transform code and our approximations, but **not** of the ephemeris:
  it cannot detect an error in the engine itself, and it is not evidence about reality. Everything it
  produced is labelled as such where quoted
  ([time-and-coordinates.md](time-and-coordinates.md) §3, [accuracy.md](accuracy.md)). Where JPL
  Horizons has since measured the same output (illuminated fraction, equatorial and horizontal
  positions), the JPL figure is the one the docs quote.
- **JPL Horizons** — **fetched and measured, 2026-09-03** (an earlier revision of this bullet
  said "outstanding"; the campaign is [_analysis/11](../_analysis/11-jpl-horizons.md), rig at
  [tests/horizons/](../tests/horizons/), TT-pinned so ΔT stays out of the residuals): geocentric
  longitude/latitude/distance over 1700–2300 and the whole declared domain, topocentric alt/az at
  three sites, and — 2026-09-07, for the 3.1.0 semidiameters — angular diameters
  (`QUANTITIES='13'`, whose result header shows Horizons embedding the same radius constants we
  use: 1737.4 km, 695 700 km), and — 2026-12-03 — the Moon's illuminated fraction and apparent
  right ascension and declination (`QUANTITIES='2,10'`; the result header names DE441 as the source).
  Headline results live in [accuracy.md](accuracy.md). The DE441
  numbers describing the **old** series (Moon λ RMS 74″/±4.5′, ~540 km) remain historical
  baselines and must not be read forward.
- **Phase instants** — on the USNO
  phase oracle, this repo measured 92.8 %
  over 2020–2030 (n = 545) before 3.2.0, and 93.0 % since (the figures below are the pre-3.2.0 ones). (The removed v1 surface scored 94.5 % on the same rows; it was
  the better scorer here, and the two differed only in solver seeding.) Minute-exact throughout is
  the **ROUNDED** statistic (engine instant rounded to the nearest minute in absolute UT vs USNO's
  published minute); the corresponding **RAW** residuals, unrounded against the same published
  minutes, are v2 mean +0.0793 / RMS 0.2987 min and v1 mean +0.0580 / RMS 0.2925 min.

## 4. What the code still does not model

Each is measured and documented where it bites, not hidden here:

| omission | measured size | documented in |
|---|---|---|
| ΔT model divergence from true TT−UTC | +5.87 s in 2026, growing (+23.78 s by 2050) | [time-and-coordinates.md](time-and-coordinates.md) §1 |
| mean obliquity + mean sidereal time against true-of-date positions | α 2.54″, δ 8.88″, altitude 0.71′ (against a rigorous reduction of the same positions); the Moon's RA/Dec against JPL Horizons, position error included: δ RMS 4.3″, worst 9.8″ | [time-and-coordinates.md](time-and-coordinates.md) §3 |
| Moon light time / aberration | ≤0.762″ in λ | [moon-position.md](moon-position.md) §4 |
| solar parallax | 8.8″, not applied | [sun-position.md](sun-position.md) §4 |
| topocentric azimuth shift for the Moon | ≤0.21′ on-sky, ignored | [moon-position.md](moon-position.md) §4 |
| altitude-only, spherical-Earth Moon parallax | ≤0.58′ above the horizon | [rise-set.md](rise-set.md) |
| Sun's ecliptic latitude (β = 0 in `e2q`) | ≤0.618″ over 2020–2030 (0.275″ before 3.2.0) | [sun-position.md](sun-position.md) §3 |

## 5. Correction notice — what the previous edition of this page got wrong

This page used to open with: identification is by exact coefficient match, and "when a claim below
says *matches*, every coefficient was compared, not just the leading one." That was not true, and
the third audit pass proved it.

`moonpos.cpp` carried the Sun's mean-anomaly epoch as **357.32543°** where the source has
**357.52543°** — a 5→3 digit slip, exactly −0.200°. Three independent lines of evidence
(audit G51): the same physical quantity in this repo's own `sunpos.cpp` read 0.993133 rev =
357.52788°, i.e. the two files disagreed by 0.202°; astronomy-engine's lunar code, same
ILE/M&P lineage, reads `Frac(0.99312619 + 99.99735956·T − 0.00000044·T²)` = 357.5254284°, whose
linear rate is our digits exactly (99.99735956 rev/cy = 35999.04944°/cy) and whose T² term agrees
with ours to 0.01″ — only the epoch differed; and the −0.2° mis-phasing of every l′-bearing term
measured ≤4.47″ in λ (RMS 1.83″, annual signature), against a 4.53″ analytic bound. It hid inside
the truncation's own 74″ RMS.

The claim died with the series it certified — the whole table was replaced by the engine on
2026-09-02 — but the lesson is kept: a hand-transcribed coefficient table is only as good as the
last person who read it aloud, and this page's job is now to point at a checksummed upstream
rather than to vouch for digits.

Two smaller corrections from the same pass: this page previously listed "ΔT as a function of date"
merely as *missing*; ΔT is now applied inside the engine, and has its own measured divergence
(§4). And the equation-of-time entry described a formula that no longer exists (§2).

## 6. The astro module (`mdc_astro.h`, 3.2.0)

Since 2026-10-20 the rule for this module is the owner's: references are the authorities the world
uses (IAU SOFA / IERS, USNO, JPL, NASA, the national almanac offices), taken at full detail. Another
library's output is never evidence. Coefficient tables are extracted mechanically from the source
named, never retyped. Design and measurements: [_analysis/16](../_analysis/16-astrology-extension.md).

| where | model | source, and how it was identified |
|---|---|---|
| `math/nutation2000b.cpp` (shared by the astro and planets modules; no core function calls it) | IAU 2000B nutation, 77 lunisolar terms + fixed planetary bias | McCarthy, D. D. & Luzum, B. J. (2003), *An abridged model of the precession-nutation of the celestial pole*, Celest. Mech. Dyn. Astr. 85, 37. Coefficients extracted from **USNO NOVAS C 3.1** `iau2000b` (U.S. Naval Observatory, Astronomical Applications Department; acknowledgement in [LICENSE](../LICENSE)). Verified against SOFA `iauNut00b`: rounding-level agreement over the whole domain |
| `astro/sidereal.cpp: EarthRotationAngle` | ERA = 2π(0.7790572732640 + 1.00273781191135448 Tu) | IERS Conventions 2010 (Technical Note 36), eq. 5.15; SOFA's `t_sofa_c` `iauEra00` case reproduced within 1e−12 rad |
| `astro/sidereal.cpp: EquationOfOrigins`, `Gast2006` | GAST = ERA − EO; EO from the classical NPB matrix | Wallace, P. T. & Capitaine, N. (2006), *Precession-nutation procedures consistent with IAU 2006 resolutions*, A&A 459, 981, eqs. 13–17; IERS 2010 eq. 5.30. Fukushima-Williams angles: IERS 2010 eq. 5.40. Mean obliquity: the core's existing IAU 2006 polynomial |
| `astro/sidereal.cpp: kSTerms`, `SPlusXYHalf` | the CIO locator s, via s + XY/2 | IERS Conventions 2010, Table 5.2d (66 terms + polynomial), extracted mechanically; fundamental arguments IERS 2010 eqs. 5.43–5.44 |
| `astro/ayanamsa.cpp` | Lahiri: 23°51′25.53″ at J2000.0 + p_A; true = + Δψ | the **Indian Astronomical Ephemeris 2026** (Positional Astronomy Centre, India Meteorological Department), p. 419 and its definition page, read from the official `IAE2026.zip`. p_A: Capitaine, Wallace & Chapront (2003), A&A 412, 567, with SOFA `iauP06e`'s coefficients — the IAE prints the t⁴ term ten times too large, a misprint |
| `astro/lunar_node.cpp: MeanNodeLongitude` | Ω, mean longitude of the Moon's ascending node | IERS Conventions 2010 eq. 5.43 (Simon et al. 1994); bit-identical to SOFA `iauFaom03` |
| `astro/lunar_node.cpp: OsculatingNode` | node of h = r × v; rate from ḣ = r × a | the definition of the osculating node; verified against JPL DE441 state vectors |
| `astro/crossings.h` | next crossing of a non-retrograde longitude | the core's `NextMoonLongitudeAfter` (3.1.0, _analysis/15), generalised; the Sun's rate envelope measured over the domain |
| `astro/eclipses.cpp` | greatest eclipse; Danjon's lunar shadow; solar umbra/penumbra cones, central / non-central, hybrid along the path | NASA's definitions and constants (Five Millennium Canons: k = 0.2724880 for the lunar canon and the solar canon's penumbral contacts, 0.272281 for the solar canon's umbral contacts, Sun 959.63″ at 1 au, Danjon 1.01). The lunar eclipse kinds use 0.2725076, the IAU 1982 value the solar canon also names, instead of the lunar canon's 0.2724880: a difference of 2e−5 Earth radii (about 0.13 km); mean lunations Meeus eq. 49.1 as the search seed |
| `astro/aspects.cpp` | \|separation − angle\| ≤ orb, separation the shorter arc of ecliptic longitude | the definition of an orb (owner 2026-10-20: the published definition over a whole-degree variant); default rule set: the owner's (_analysis/16 §12) |
| `astro/chart.cpp: MidheavenLongitude` | tan λ = tan RAMC / cos ε, same quadrant as RAMC | spherical astronomy (the ecliptic point at the meridian's right ascension); verified as hour angle 0 |
| `astro/chart.cpp: AscendantLongitude` | the east-pointing end of the horizon-plane ∩ ecliptic-plane line | the definition (the ecliptic point rising on the eastern horizon). Equals the textbook tan λ = −cos θ / (sin ε tan φ + cos ε sin θ) outside the polar circles (Meeus, *Astronomical Algorithms*, ch. 14; not re-fetched); verified as altitude 0, eastern half, at every latitude |
| `astro/chart.cpp: HouseCusps` | Placidus (semi-arc trisection), Porphyry (quadrant trisection), Whole Sign | the systems' definitions, stated in `chart.h` and verified as properties; the polar rule (Placidus → Porphyry for \|φ\| ≥ 90° − ε) and the eastern Ascendant are the community standard settled in _analysis/16 §12 |
| `astro/constellation_data.cpp` (generated) | the IAU constellation boundaries, equinox B1875.0, as 357 search bands | Delporte, E. (1930), *Délimitation scientifique des constellations* (Cambridge), the IAU's 1928 boundaries; tabulated by Roman, N. G. (1987), *Identification of a Constellation From a Position*, PASP 99, 695, CDS catalogue **VI/42** `data.dat`. Generated mechanically by `tools/constellations/gen_constellations.py`, which restores each value to Delporte's whole second or arcminute and checks it against Davenhall, A. C. & Leggett, S. K. (1989), CDS **VI/49** `bound_18.dat` (SHA-256s pinned in the generator) |
| `astro/constellations.cpp` | Roman's search; the frame chain mean ecliptic of date → B1875.0; the 13 zodiac starts in closed form | the search as in Roman's reference program (VI/42 `program.c`), with the library's IAU 2006 precession in place of its Newcomb-based one (chosen by agreement with VI/49's year-2000 boundaries, _analysis/22 §9). B1875.0 = JD 2405889.258550475 TT (Besselian epoch). The boundary under each zodiac start: measured over the whole domain, checked by the tests against the search |

Oracles — fetched, checksummed, values stored as goldens:
- **IAU SOFA 2023-10-11** (`sofa_c-20231011.tar.gz`, SHA-256 in `tests/gen_sofa_goldens.sh`): built
  test-side only, never shipped; its own `t_sofa_c` passes before any golden is written. 731 epochs
  of `iauGst06a`, `iauEo06a`, `iauNut00b` in [`tests/goldens/sofa_astro.h`](../tests/goldens/sofa_astro.h),
  with SOFA's required acknowledgement.
- **Indian Astronomical Ephemeris 2026** (`IAE2026.zip`, SHA-256 in `tests/gen_iae_ayanamsa.sh`): the
  p. 419 true-ayanamsa table (136 of its 161 dates — the print repeats three at column boundaries;
  the tail from 2027-02-13 contradicts the IAE's own definition and is left out) and the printed
  means, in
  [`tests/goldens/iae_ayanamsa.h`](../tests/goldens/iae_ayanamsa.h).
- **JPL Horizons, DE441**: geocentric Moon state vectors at TT over 2020–2030, 1700–2300 and the whole
  domain (queries and checksums in `tests/gen_de441_node.sh`), reduced with SOFA to the osculating node
  in the ecliptic of date: [`tests/goldens/de441_moon_node.h`](../tests/goldens/de441_moon_node.h).
- **JPL Horizons, DE441**, for the core's Moon: the same geocentric vectors. The whole-domain set fits
  the Moon's correction; 2 442 epochs of all three sets (1 442 of them never fitted) test it:
  [`tests/goldens/de441_moon.h`](../tests/goldens/de441_moon.h) by `tests/gen_de441_moon.sh`.
- **JPL Horizons, DE441**, for the core: the heliocentric Earth every 10 days over the whole domain
  (query and checksums in `tests/gen_de441_earth.py`), which fits the core Sun's corrections and,
  2 191 of its epochs, tests it: [`tests/goldens/de441_earth.h`](../tests/goldens/de441_earth.h).
- **NASA Five Millennium Canons** of solar and lunar eclipses (Espenak & Meeus; `5MCSEcatalog.txt`,
  `5MKLEcatalog.txt` from eclipse.gsfc.nasa.gov, checksums in `tests/gen_nasa_eclipses.py`): complete
  lists in 1900–2100 and seven 20-year windows, in
  [`tests/goldens/nasa_eclipses.h`](../tests/goldens/nasa_eclipses.h); the whole canons through
  `_analysis/16-probes/compare_eclipse_search.py`.
- **Swiss Ephemeris 2.10.03** (Astrodienst AG; pyswisseph 2.10.3.2, installed in a scratch environment,
  never in the repo): house cusps and chart angles for 576 charts as a cross-check of the house math,
  [`tests/goldens/swe_houses.h`](../tests/goldens/swe_houses.h) by `tests/gen_swe_houses.py`. Values only.
  Not an authority for sidereal time: its long-term model departs from IAU 2006 far from 2000.
- **USNO seasons service** (`aa.usno.navy.mil/api/seasons`): every equinox and solstice 1700–2100,
  [`tests/goldens/usno_seasons.h`](../tests/goldens/usno_seasons.h), generated by `tests/gen_usno_seasons.py`.
- **USNO sidereal-time service** (`aa.usno.navy.mil/api/siderealtime`): 41 instants 1800–2050,
  [`tests/goldens/usno_sidereal.h`](../tests/goldens/usno_sidereal.h), generated by
  `tests/gen_usno_sidereal.py`.
- **CDS VI/42 and VI/49** (from the CDS mirror `vizier.cfa.harvard.edu`, 2026-12-16; files and SHA-256s
  in [`tools/constellations/README.md`](../tools/constellations/README.md)): Roman's eight worked
  examples and the 13 J2000 zodiac starts from Davenhall and Leggett's year-2000 boundaries, as
  constants in `tests/astro_constellations_tests.cpp`.


## 7. The planets module (`mdc_planets.h`, 3.2.0)

The same rule as §6. Design and measurements: [_analysis/16](../_analysis/16-astrology-extension.md)
§10 and §22.

| where | model | source, and how it was identified |
|---|---|---|
| `planets/planet_data.cpp` | Chebyshev fits of each body's barycentric ICRF position per fixed segment, rounded and bit-packed | **JPL DE441**: Park, R. S., Folkner, W. M., Williams, J. G. & Boggs, D. H. (2021), *The JPL Planetary and Lunar Ephemerides DE440 and DE441*, AJ 161, 105. Read from JPL's own binary file (`linux_m13000p17000.441`, layout from its `header.441`); the reader reproduces JPL's `testpo.441` values to 3e−14 au. Generated by `tools/planets/gen_planets.py`; acknowledgement in [LICENSE](../LICENSE) |
| `planets/chiron_data.cpp` | 2060 Chiron, the same packed Chebyshev form, fitted by least squares to daily samples | **JPL Horizons**, small-body solution **JPL#171** (2026-06-05; observations 1895–2026; perturbers SB441-N16, consistent with DE441): daily barycentric ICRF positions over JPL's span 1600–2500 (`_analysis/16-probes/fetch_horizons_chiron.sh`). Generated by `tools/planets/gen_planets.py chiron` |
| `planets/ephemeris.cpp: KeplerIcrf` | the inner planets' mean orbits, which their fits are relative to | E. M. Standish, *Keplerian Elements for Approximate Positions of the Major Planets*, JPL Solar System Dynamics, Table 2a (3000 BC–3000 AD), rotated to the ICRF by JPL's obliquity 23.43928° |
| `planets/apparent.cpp` | light time; light deflection by the Sun; annual aberration; the frame of date | the IAU order of the apparent place; deflection and aberration as IAU SOFA `iauLd` (bm = 1, limiter 6e−6) and `iauAb`. Earth = DE441's Earth–Moon barycentre minus the core Moon / (1 + EMRAT), EMRAT from `header.441`; its velocity likewise. the IAU 2006 frame bias (ξ0, η0, dα0 of SOFA `iauBp06`), IAU 2006 precession (the core's) with the full IAU 2000B nutation (above) |
| `planets/stations.cpp` | stations by the apparent ecliptic longitude's rate; shadow crossings; sign changes (3.3.0) | the definitions settled in _analysis/16 §12 and, for sign changes, the same longitude (_analysis/17); validated on NAOJ's right-ascension stations (the almanac's definition) and on JPL Horizons' sign changes |

Oracles — fetched, checksummed, values stored as goldens:
- **JPL DE441** itself, through the module's own solvers on the raw records (`tools/planets/ephemeris_raw.cpp`):
  [`tests/goldens/de441_planets.h`](../tests/goldens/de441_planets.h) (positions) and
  [`tests/goldens/de441_stations.h`](../tests/goldens/de441_stations.h) (stations and cycles in eleven
  windows from −1999 to 2999).
- **JPL Horizons**: apparent ecliptic of date (quantity 31) 1962–2026 and astrometric ICRF (quantity 1)
  over the whole domain, eight barycentres, in
  [`tests/goldens/horizons_planets.h`](../tests/goldens/horizons_planets.h) by
  `tests/gen_horizons_planets.py`. Horizons' frame of date is IAU 1976/1980 (its manual), so the
  apparent comparison carries a frame term that the astrometric one does not ([accuracy.md](accuracy.md) §12).
- **JPL Horizons, Chiron**: its source vectors, astrometric (1600–2500) and apparent (1962–2026) places,
  and 46 stations from hourly longitudes in 1600–1607, 2019–2026 and 2492–2499:
  [`tests/goldens/horizons_chiron.h`](../tests/goldens/horizons_chiron.h) by `tests/gen_horizons_chiron.py`.
- **JPL Horizons, stations**: hourly apparent ecliptic longitudes of date 2019–2026, eight barycentres,
  reduced to 137 station instants by `tests/gen_horizons_stations.py`:
  [`tests/goldens/horizons_stations.h`](../tests/goldens/horizons_stations.h).
- **JPL Horizons, sign changes**: hourly apparent ecliptic longitudes of date 1990–2050, eight
  barycentres and Chiron (81 tables, `_analysis/17-probes/fetch_horizons_ingress.sh`), reduced to 2 276
  crossings by `tests/gen_horizons_ingress.py`:
  [`tests/goldens/horizons_ingress.h`](../tests/goldens/horizons_ingress.h). Its frame is IAU 1976/1980,
  corrected by measured Earth orientation to the present and about 78 days of predictions, as the Horizons manual
  states ([accuracy.md](accuracy.md) §12).
- **JPL DE441, sign changes**: every crossing in the station windows and two tangent windows, from the
  module's own solver on JPL's file (`tools/planets/gen_ingresses.cpp`):
  [`tests/goldens/de441_ingress.h`](../tests/goldens/de441_ingress.h).
- **NAOJ** (National Astronomical Observatory of Japan), Ephemeris Computation Office: Mercury's six
  2026 stations, to the minute, written into `tests/planets_tests.cpp`. NAOJ's data is free to re-use
  with the credit "(c) NAOJ".
