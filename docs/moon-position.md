# Moon position — `src/moon/moonpos.cpp`

`MoonPos(T, λ, β, distance)` returns the Moon's **geocentric ecliptic longitude λ** (radians,
[0, 2π)), **latitude β** (radians, signed) and **distance** in units of the mean distance
384 400 km. `T` is Julian centuries since the engine epoch (see
[time-and-coordinates.md](time-and-coordinates.md) §1). Signature, units and call sites are exactly
what they were before 2026-09-02; only the body changed.

The frame is the **true ecliptic and equinox of date** (the engine's "ECT"): precession *and*
nutation applied, obliquity drift included. That is a change of frame from the old series, which
were mean-of-date with no nutation — see §6.

Provenance: [`src/moon/lunar_series.cpp`](../src/moon/lunar_series.cpp) — this repo's own code
since 2026-09-03, transcribed from [astronomy-engine](../tests/third_party/astronomy/README.md)
v2.1.19 (MIT, Don Cross) and verified **bit-identical** to it by
[`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp) on every test run. The model is the Nautical
Almanac Office's *Improved Lunar Ephemeris* of 1954 (E. W. Brown's theory), adapted from
Montenbruck & Pfleger — the **unabridged** form of the very series this file used to carry
truncated. Since 3.2.0 its mean arguments carry offsets fitted to **JPL DE441** for the drift its
1954 polynomials have far from J2000 (§7); with zero offsets it is still the bit-identical
transcription. See [references.md](references.md).

## 1. What computes it

```c++
const double ut = (time * kJulianCenturySeconds - kEngineEpochToUtSeconds) / 86400.0;
const MoonEcliptic moon = EclipticGeoMoon(TerrestrialTimeDays(ut));
```

Everything else in the file is unit plumbing. Inside the series
([`src/moon/lunar_series.cpp`](../src/moon/lunar_series.cpp), transcribed from astronomy-engine's
`CalcMoon`):

| step | what happens |
|---|---|
| `CalcLunarSeries` | the ILE/Brown series: **104 `AddSol` rows** (λ, β, parallax coefficients together), 10 `SolarN` rows, a `Planetary()` perturbation block, and the eccentricity factor `E = 0.997504612 − 0.002495388·T` (plus, since 3.2.0, a fitted T² term, §7) applied to every solar-argument term |
| ECM → EQM | rotate to equatorial, **mean** obliquity of date |
| + nutation | to true equator of date (EQD) |
| EQD → ECT | back to ecliptic, **true** obliquity → the returned λ, β |
| distance | `(ARC · EARTH_EQUATORIAL_RADIUS_AU) / (0.999953253 · SINPI)` — i.e. from the parallax series, in AU |

The fundamental arguments are the same five mean elements as before, but with the **correct**
solar mean-anomaly epoch: `LS = 2π·frac(0.99312619 + 99.99735956·T − 0.00000044·T²)` =
357.52543°, where the old in-house copy had 357.32543° (§6).

Our wrapper does three things to the series' output: degrees → radians; `norm()` to the
documented half-open [0, 2π) (the rotation reports [0, 360] **inclusive**, and the zodiac boundary
arithmetic depends on the half-open range); and AU → mean-distance ratio using
`kKmPerAu = 1.4959787069098932e8` (`math/utils.h`, astronomy-engine's `KM_PER_AU`). That choice is
deliberate: the series' Moon distance is *defined* through that constant (the sine parallax is
converted with the Earth's equatorial radius, 6378.1366 km, divided by it), so the round trip is
exact. `mdc.cpp`'s IAU-2012 `kAstronomicalUnitKm` differs by 9 m
and is used only for the Sun's public distance.

Cost: a single ephemeris evaluation, hundreds of nanoseconds — the current figure, like every
performance number, lives only in [performance.md](performance.md) (an earlier revision copied
it here and it went stale within a re-run). The heaviest scan in the library (lunar-day
counting, ~700 grid points, ~55 % evaluated) is on the same page.

## 2. Units and measured ranges

Measured here 2026-09-02, evaluating this file's own expressions hourly over 2000–2050
(≈438 000 samples):

| output | unit | measured range |
|---|---|---|
| λ | rad, [0, 2π) | full circle; the engine's own output is degrees in [0, 360] **inclusive**, which `norm()` closes to the half-open range |
| β | rad, signed | −5.3020° … +5.3033° |
| distance | mean-distance ratio | 0.92725 … 1.05800, i.e. 356 436 km … 406 695 km |

β is **not** normalized — it is a small signed angle. Multiply `distance` by 384 400 km for
kilometres; the v2 surface (`mdcMoonEcliptic`, `mdcMoonEquatorial`) does that for you and returns
km directly ([api.md](api.md)).

Since 3.1.0 the surface also publishes the **geocentric semidiameter**, `mdcMoonSemidiameter` =
asin(1737.4 km / distance) on this same true-of-date, no-light-time distance (G11; one shared
expression with the rise/set limb condition) — 14.7′–16.8′ over the range above, verified
against JPL Horizons' angular diameter with an identical radius constant on both sides; the
residual is the known distance error at its predicted size, and the figures live in
[accuracy.md](accuracy.md) §1.

## 3. The time bridge

`MoonPos` converts engine time to **UT days** and hands that to the engine, which applies ΔT
itself:

```
ut = (t_seconds − 64) / 86400
```

The 64 s is `kEngineEpochToUtSeconds`: this library's t = 0 is the consumer epoch
2000-01-01T11:58:56Z, exactly 64 s before the 2000-01-01T12:00:00 UT origin
the ephemeris's day count expects. The constant was **settled by measurement**, not derivation —
over the 545 USNO phase goldens 2020–2030 (minute-exact is the **ROUNDED** statistic: the engine
instant rounded to the nearest minute in absolute UT matching USNO's published minute; measured on
the v2 surface, 2026-09-02, before 3.2.0):

| bridge offset | minute-exact phases |
|---|---|
| 0 s | 2.4 % |
| **64 s** | **92.8 %** |
| 64.184 s | 92.5 % |
| 69.184 s (pre-applying today's ΔT) | 85.9 % |

So ΔT must **not** be pre-applied here: `TerrestrialTimeDays` adds it (Espenak/Meeus). Full
discussion, including ΔT's own measured drift, in [time-and-coordinates.md](time-and-coordinates.md)
§1–§2.

## 4. Accuracy, and what is still not modelled

What the transcribed series gives us that the old one did not: the complete periodic series with
the E factor, precession, nutation, and the true ecliptic of date. The measured outcome across the
library (phase instants 93.0 % minute-exact 2020–2030 since 3.2.0, 92.8 % before it — minute-exact
is the **ROUNDED** statistic, and the removed v1 surface read 94.5 % on the same rows — Moon–Sun elongation
worst 0.00492° at USNO new moons, itself oracle-limited) is in [accuracy.md](accuracy.md).

Still not modelled, each measured rather than asserted:

- **No light-time / aberration for the Moon.** The ephemeris retards the *Sun* by one light time but
  returns the Moon geometrically. One light time at mean distance is 1.282 s; measured, evaluating
  λ one light time earlier moves it by at most **0.762″** (2020–2030, 3-hourly).
- **Not topocentric.** λ, β, distance are geocentric. Consumers that need altitude subtract an
  altitude-only, spherical-Earth parallax term ([rise-set.md](rise-set.md)); measured against the
  engine's rigorous topocentric chain that approximation errs **≤ 0.58′** above the horizon (the
  rigorous parallax itself reaches 60.7′), and the topocentric **azimuth** shift, which this library
  ignores entirely, is **≤ 0.21′** on-sky.
- **The equatorial conversion downstream uses MEAN obliquity.** `e2q(λ, β, EclipticInclination(T))`
  receives an ECT longitude but a mean obliquity, so equatorial outputs carry up to **8.88″** in δ
  and 2.54″ in α of pure frame difference (measured against astronomy-engine's rigorous chain on the
  same positions, 1068 samples). Against JPL Horizons' apparent RA/Dec, position error included, δ
  is RMS 4.3″, worst 9.8″ ([accuracy.md](accuracy.md) §5.2). Ecliptic outputs are arcsecond-class;
  equatorial ones are not. Kept deliberately —
  the reasoning and the numbers are in [time-and-coordinates.md](time-and-coordinates.md) §3.
- **ΔT drift.** The ephemeris's Espenak/Meeus ΔT model reads 75.05 s for 2026 where the true
  TT−UTC is 69.184 s (+5.87 s, growing). This is the dominant *long-term* error term of the whole
  library — [time-and-coordinates.md](time-and-coordinates.md) §1.
- **Measured against JPL Horizons since 2026-09-03** (TT-pinned; an earlier revision of this
  bullet said "outstanding"): longitude RMS 0.84″ over 2020–2030, a parabola by era — the full
  per-century table and method are in [accuracy.md](accuracy.md) §1 and
  [_analysis/11](../_analysis/11-jpl-horizons.md). Since 3.2.0 the parabola is gone (§7): 0.81″
  over 2020–2030 and ≤ 1.3″ in every century 1700–2300.

## 5. Where it is used

Two funnels, one implementation:

- v2 / core: `MoonEclipticAt`, `MoonEquatorialAt`, `MoonHorizontalGeometric`, `PhaseAngleAt`,
  `ElongationAt`, `ElongationPreciseAt` and the zodiac scan in
  [`core.cpp`](../src/core.cpp).
- v1 (removed 2026-09-03): `MCObject::Data::RequireMoonPosition`, which cached
  the result behind `StatusMoonPosition` and then calls `e2q`.

Every Moon-derived quantity on both surfaces — phase instants, rise/set, zodiac ingresses, lunar
days, distances, horizontal positions — comes through here, which is why swapping this one body
upgraded all of them at once.

## 6. History — the truncated series this file carried until 2026-09-02

Kept for anyone reading or diffing against an older checkout of this library. **None of this is
current behaviour**; it was replaced wholesale in commit `60e6137` ("Swap both position funnels to
astronomy-engine").

The file computed five mean elements and then a hand-truncated periodic series:

| symbol | meaning | polynomial as carried (deg, deg/cy, ″/cy²) |
|---|---|---|
| L₀ | mean longitude of the Moon | 218.31617 + 481267.88088·T − 4.06″·T² |
| l  | mean anomaly of the Moon   | 134.96292 + 477198.86753·T + 33.25″·T² |
| l′ | mean anomaly of the Sun    | **357.32543** + 35999.04944·T − 0.58″·T² |
| F  | mean argument of latitude  | 93.27283 + 483202.01873·T − 11.53″·T² |
| D  | mean elongation Moon−Sun   | 297.85027 + 445267.11135·T − 5.15″·T² |

```
dL (arcsec) =  22640·sin(l) − 4586·sin(l−2D) + 2370·sin(2D) + 769·sin(2l) − 668·sin(l′)
             −   412·sin(2F) − 212·sin(2l−2D) − 206·sin(l+l′−2D) + 192·sin(l+2D)
             −   165·sin(l′−2D) + 148·sin(l−l′) − 125·sin(D) − 110·sin(l+l′) − 55·sin(2F−2D)
β  (arcsec) =  18461·sin(F) + 1010·sin(l+F) + 1000·sin(l−F) − 624·sin(F−2D)
             −   199·sin(l−F−2D) − 167·sin(l+F−2D)
distance    = 1 / (1 + 0.0545·cos(l) + 0.0100·cos(l−2D) + 0.0082·cos(2D) + 0.0030·cos(2l)
                     + 0.0009·cos(l+2D) + 0.0006·cos(l′−2D) + 0.0004·cos(l+l′−2D)
                     + 0.0003·cos(l−l′))
```

Those 14 longitude rows are the largest rows of the same ILE table the engine now evaluates in
full — its rows for sin(l) and sin(l−2D) read `AddSol(22639.5000, 22609.0700, …)` and
`AddSol(−4586.4650, −4578.1300, …)`, which the old file carried rounded to whole arcseconds. Rows
15–~60 were absent, as was the E eccentricity factor; the last four parallax coefficients were
rounded to one significant digit (~40 km of extra error).

Measured cost of that truncation, against JPL DE441 over 2024–2029 (7 309 samples, from the
2026-09-01 investigation): longitude mean −15″, RMS 74″, extremes ±4.5′; distance ~540 km RMS. It
was the dominant error source of the entire library, because every quantity that *solves for a
time* inherited it.

**The l′ transcription error.** The published epoch is 357.52543°; the file carried 357.32543° — a
5→3 digit slip, exactly −0.200°. It mis-phased every l′-bearing term (measured bound ≤4.53″ in λ,
probe measured ≤4.47″, RMS 1.83″, with an annual signature), and it hid inside the 74″ RMS of the
truncation. It matters here for two reasons: it is why the v1-era documentation's claim that
"every coefficient was compared" was false (see [references.md](references.md)), and it is a
worked example of why a coefficient table transcribed by hand is a liability that vendoring
removes.

## 7. The DE441 correction (since 3.2.0)

The series' mean arguments are 1950s polynomials. Away from J2000 they drift, and the error grows as
a parabola: 14.1″ RMS in longitude at 1700 against JPL Horizons, **3 089″ at −2000…−1500** against
DE441, which put eclipses hours off there. Since 3.2.0, `EclipticGeoMoon` passes
`LunarArgumentCorrection(T)` to the series ([`lunar_series.h`](../src/moon/lunar_series.h)):

| what | form | carries |
|---|---|---|
| offsets to l0, l, F and D | c₁T + c₂T² + c₃T³ + c₄T⁴ arcseconds (T in Julian centuries of TT) | the mean motions and secular accelerations the 1954 polynomials miss. The T² terms are −1.66″ to −1.80″, the tidal-acceleration difference |
| a T² term on the eccentricity factor of the Sun's anomaly | −7.545·10⁻⁶ T² | the series carries the factor as linear only; the Earth's own eccentricity polynomial implies −7.6·10⁻⁶ |

- **Fit:** 17 numbers by Gauss–Newton, from zero, to DE441's geocentric Moon at 19 987 epochs over
  years −2000…+2997. DE441 positions are carried into the library's own frame of date, so the fit
  matches what the library publishes. Nothing else in the series changes.
- **Generator:** [`tests/gen_de441_moon.sh`](../tests/gen_de441_moon.sh), which pins the JPL files.
- **Test:** [`tests/moon_jpl_tests.cpp`](../tests/moon_jpl_tests.cpp), per era, bands that may only
  tighten, on 2 442 DE441 epochs: 1 000 of the fitted ones (every 20th of the whole-domain set) and
  1 442 the fit never saw (every 6th of 2020–2030, every 20th of 1700–2300). A further independent
  check is the Horizons comparison below, on its own epochs.
- **The transcription gate is untouched:** with zero offsets the series is still bit-identical to the
  engine ([`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp)).

Against DE441 (geometric, TT; longitude × cos β, arcsec RMS / worst):

| years | longitude before | longitude now | latitude before | latitude now |
|---|---|---|---|---|
| −2000…−1500 | 3 089 / 4 289 | **2.27 / 6.30** | 152.9 / 298.7 | **3.98 / 7.31** |
| −1000…−500 | 1 561 / 2 203 | **1.39 / 4.15** | 77.9 / 141.4 | **0.98 / 2.01** |
| 0…500 | 603 / 889 | **1.14 / 4.47** | 29.4 / 59.7 | **0.50 / 1.08** |
| 1000…1500 | 115 / 213 | **1.60 / 3.89** | 4.65 / 14.3 | **0.34 / 0.78** |
| 1500…2000 | 21.2 / 53.1 | **1.14 / 2.75** | 0.61 / 2.25 | **0.34 / 1.16** |
| 2000…2500 | 14.7 / 38.8 | **1.24 / 3.21** | 2.18 / 6.00 | **0.34 / 0.94** |
| 2500…3000 | 89.7 / 157.9 | **0.99 / 3.21** | 8.72 / 20.0 | **0.22 / 0.63** |
| 2020…2030 | 1.29 / 3.82 | **1.19 / 3.71** | 0.35 / 1.08 | **0.29 / 0.96** |

Against JPL Horizons' apparent positions (the rig of [_analysis/11](../_analysis/11-jpl-horizons.md),
re-run 2026-10-20), longitude RMS by century:

| century | 1700 | 1800 | 1900 | 2000 | 2100 | 2200 |
|---|---|---|---|---|---|---|
| before | 14.116″ | 5.997″ | 1.474″ | 0.823″ | 2.095″ | 7.328″ |
| now | **1.063″** | **0.854″** | **0.778″** | **0.812″** | **1.099″** | **1.252″** |

- **About 0.85″ of the modern geometric residual is a near-constant offset** of the series. It
  stands in for the light time this library does not apply (audit G11), which is why the apparent
  comparison reads 0.81″.
- **The latitude left at −2000 is the frame's.** 78 % of it is a single 5.5″ tilt of the ecliptic of
  date, as the Sun shows ([sun-position.md](sun-position.md) §7).
- **Distance:** mean −10.5 km, RMS 10.6 km against DE441's geometric range, in every era (before
  3.2.0 it grew to 429 km RMS at −2000; the offsets to l and D move every parallax term). Horizons'
  observer "delta" reads 29.2 km RMS, but delta is the light-time-aberrated range, ~27 km RMS from
  the geometric one: a convention, not an error of the series.

**What it changes in published numbers** (`MoonPos` on a 1.37-day grid, worst change):

| years | longitude | latitude | distance |
|---|---|---|---|
| 2020–2030 | 0.16″ (0.3 s of the Moon's motion) | 0.14″ | 0.03 km |
| 1500–2000 | 55″ | 2.6″ | 6.7 km |
| 0–500 | 948″ | 71″ | 145 km |
| −2000…−1500 | 4 432″ (1.23°) | 335″ | 810 km |

In the characterization golden (1970–2126):
- the Moon's longitude moves by at most 1.09″ (at 2126);
- phase, octant and zodiac instants by at most 0.33 s;
- one new moon in 2126 by 2.6 s;
- eclipse peaks by at most 0.39 s.

Against USNO's 2020–2030 phases, minute-exact goes from 506 to 507 of 545 (93.0 %).

**What it does for eclipses** (NASA's canons, whole domain;
[_analysis/16](../_analysis/16-astrology-extension.md) §21):

| | before | now |
|---|---|---|
| type agreement, solar / lunar (eclipses both list) | 99.43 % / 99.09 % | **99.94 % / 99.96 %** |
| greatest-eclipse timing at −2000…−1500, RMS | 5 700 s | **279 s** |

NASA's canon is not the reference at −2000. On two −1990s lunar eclipses, DE441's own greatest
eclipse is 5.6 s and 9.1 s from ours, and 351 s and 338 s from NASA's. The true node now agrees with
DE441 to about 5″ RMS in every era (882″ worst at −2000 before).

**Cost:** four Horner polynomials and one multiply per position, below the harness's noise
([performance.md](performance.md)).
