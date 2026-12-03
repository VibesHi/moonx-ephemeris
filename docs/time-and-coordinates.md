# Time scale, sidereal time, and coordinate transforms

## 1. The time argument and its epoch

Every entry point takes **seconds since the J2000 epoch**: `mdc*(t, …)`. (The removed v1 surface
took the same scale, via `mcSetTime(obj, t, tzHours)` on its object.) Internally it is converted to
Julian centuries, `time = seconds / (86400 · 36525)`. This library defines no epoch constant of its own — the epoch is a **caller convention**:
callers subtract `946727936000` ms
(= 2000-01-01T**11:58:56**Z) from Unix time, and `demo.cpp` uses the same constant.

That instant is J2000.0 in **Terrestrial Time** (2000-01-01 12:00:00 TT = 11:58:55.816 UTC, rounded
to :56), so it sits exactly **64 s before 2000-01-01T12:00:00 UT**. Since 2026-09-02 that 64 s is a
named constant, `kEngineEpochToUtSeconds` in [`math/utils.h`](../src/math/utils.h), and everything
that needs a UT-based scale subtracts it:

| consumer | conversion |
|---|---|
| the ephemeris (`MoonPos` / `SunPos`, which count days since 2000-01-01 12:00 **UT**) | `ut = (t − 64) / 86400` — [moon-position.md](moon-position.md) §3 |
| the IAU-1982 GMST polynomial (§2) | same 64 s shift, applied in `GlobalStellarTime` |
| the local-civil-day anchor (below) | `kEpochFromUtcMidnight = 12·3600 − 64 = 43136 s` |

The value **64 s, not 64.184** was settled by measurement over the 545 USNO phase goldens
2020–2030 (2026-09-02, before 3.2.0): 0 s → 2.4 % minute-exact, **64 s → 92.8 %**, 64.184 s → 92.5 %, 69.184 s → 85.9 %.
(Minute-exact is the **ROUNDED** statistic — the engine instant rounded to the nearest minute in
absolute UT matching USNO's published minute — measured here on the v2 surface; v1 reads 94.5 % at
the 64 s offset this library ships. See the README for the RAW/ROUNDED distinction.)

*(Terminology, since this page now talks about two things at once: "engine time" is **this
library's** scale, the one `kEngineEpochToUtSeconds` is named after; "the ephemeris" is the series
under `src/math/`, `src/moon/` and `src/sun/` that compute positions from it. Those were
transcribed from astronomy-engine, which since 2026-09-03 lives under
`tests/third_party/astronomy/` as a test-only oracle and is referred to here by name when the
distinction matters.)*

### ΔT — applied by the ephemeris, and drifting

The bridge hands the ephemeris **UT**; it converts to TT itself by adding
ΔT from `DeltaTSeconds` in `src/math/deltat.cpp` (the Espenak/Meeus piecewise polynomials,
transcribed from astronomy-engine's `Astronomy_DeltaT_EspenakMeeus`). ΔT must therefore
**not** be pre-applied at the bridge — the 69.184 s row above is exactly that mistake, and it costs
7 percentage points of minute-exact phase agreement.

The model is honest about the past and wrong about the present, because it extrapolates a rotation
slowdown that stalled after ~2005 while UTC has needed no leap second since 2017-01-01. Measured
here 2026-09-02 by calling the model directly, **sampled at (year − 2000) × 365.25 days
from the epoch**, and compared against the TT−UTC actually in force today — **69.184 s**
(TAI−UTC 37 s from the leap-second table, +32.184 s):

| year | model ΔT | model − 69.184 s |
|---|---|---|
| 2000 | 63.85 s | −5.34 s |
| 2010 | 66.68 s | −2.50 s |
| 2017 | 69.99 s | +0.81 s |
| 2020 | 71.58 s | +2.39 s |
| **2026** | **75.05 s** | **+5.87 s** |
| 2030 | 77.59 s | +8.41 s |
| 2040 | 84.72 s | +15.54 s |
| 2050 | 92.97 s | +23.78 s |

Figures are quoted to two decimals; that is the precision this measurement is published at, and a
third or fourth digit changes with the sampling above, so do not re-quote one without re-measuring.

Two readings of the same column, kept apart: the table compares against **today's** clock, which is
the term that matters for a build running now. Compared instead against the TT−UTC in force at each
past epoch (64.184 s in 2000, 66.184 s in 2010) the first two rows read −0.34 s and +0.50 s — the
model is faithful to the past and diverges only going forward. (TT−UTC is TAI−UTC + 32.184 s, and
TAI−UTC has stood at 37 s since 2017-01-01. The rows past 2026 therefore assume no further leap
second — an unknowable, so read them as "if the clocks stay as they are", which is the direction the
last two decades point.)

The model tracked reality to within ±0.75 s from 1999 through 2010, crossed +1 s in 2012, and has
been separating since at roughly 0.62 s/year. Today's +5.87 s is comfortably inside the library's measured accuracy — at
the Moon's ~0.55″/s (13.176°/day, read off the ephemeris's own mean-longitude rate) it is ~3″ of
longitude, ~0.1 min of phase time — but it **grows**, and nothing in this library corrects it: the
same term is +23.78 s by 2050, four times today's. It is the dominant **long-term** error term of
the library, and the one reason a build of this code ages.

astronomy-engine also carries a second model, `Astronomy_DeltaT_JplHorizons`: the same polynomial
**clamped at the year 2017** — its own comment says JPL "stop extrapolating the Earth's
deceleration after the year 2017". Measured: it returns 69.99 s for every date from 2017 onward,
i.e. +0.81 s against today's true TT−UTC where the default model gives +5.87 s. The port carries
only the default model. This library deliberately does **not** switch: whether it
would improve the phase agreement has not been measured — the 92.8 % minute-exact figure was
measured with the default model — and changing ΔT silently would move every instant the library
has ever published. Recorded here so the option is known, not recommended.

### Supported time domain

Times outside **−40 … +10 Julian centuries** from the epoch — measured endpoints
**−2001-12-02 … +3000-01-08**, roughly the years −2000 to +3000 — are rejected: every entry point
on both surfaces returns `ArgumentRange` (5), and the same predicate rejects NaN and ±inf because
they fail the comparison ([`TimeSupported`](../src/math/utils.h), defect D16 / audit G47).

The rationale is sourced, not chosen: the ephemeris's accuracy statement is bounded by its ΔT
model, whose published coverage is the *Five Millennium Canon of Solar Eclipses* (−1999…+3000).
Outside that, the model extrapolates and no accuracy claim holds. This matters because the
ephemeris will **not** self-report the limit: verified here, it returns success with plausible
values from year −3000 to +10000, and finite garbage at t = 10³⁰. A bounded domain also puts every
internal search loop on a finite interval (audit G53).

### Time zone and the day window

`tzHours` (e.g. +3 for Minsk) is used **only** to anchor the day window of rise/set-style
computations; positions and phase instants are timezone-independent.

Since 2026-09-02 that window is the **local civil day**: `GetLocalMidnight` floors on the preceding UTC midnight plus the offset, so
boundaries fall at local 00:00. It used to floor on engine time's own origin — 11:58:56Z, nearly
local **noon** at Greenwich — so boundaries fell at local noon and any query between local 00:00
and 11:59 returned the *previous* calendar day's events (defect D4). This is a **breaking change** for callers who relied on the old
anchoring; see [rise-set.md](rise-set.md).

## 2. Sidereal time — `GlobalStellarTime` / `LocalStellarTime` ([transform.cpp](../src/math/transform.cpp))

Returns Greenwich **mean** sidereal time in seconds of sidereal time ∈ [0, 86400):

```
time −= 64 s (expressed in centuries)         // engine time -> UT (kEngineEpochToUtSeconds)
t     = time·36525 (days since epoch);  T0 = floor(t)/36525;  UT = frac-of-day · 86400
GMST  = norm(43200 + 24110.54841 + 8640184.812866·T0 + 1.0027379093·UT
             + 0.093104·T² − 6.2e-6·T³, 86400)
```

This is the IAU 1982 GMST polynomial; the +43200 s adjusts for the noon-based day origin.

The shift on the first line is the fix for defect **D5** (2026-09-02). Without it the polynomial
was fed the TT-flavoured engine time unchanged, producing a constant **+64.18 s** sidereal bias
(64 s of UT × the 1.0027379 sidereal/solar ratio) = **+0.267° of hour angle** on every horizontal
position and every rise/set scan. Verified after the fix, and re-measured live for this page:
**GMST(2000-01-01 12:00:00 UTC) = 67310.548 s = 18:41:50.548**, the published value exactly (it was
67374.728 s = 18:42:54.728). The test `transform_gmst_matches_published_j2000_value` pins it at
±0.005 s and is marked as a truth assertion that may never be loosened.

One deliberate simplification remains: the quadratic/cubic terms use full `T` instead of
midnight-`T0` (effect < 10⁻⁵ s).

`LocalStellarTime = GMST + longitudeRad/(2π)·86400` — the longitude offset in sidereal seconds,
exact by definition (verified +7200.000 s at 30°E). Hour angle is then formed as
`τ = LMST/86400·2π − α` ([core.cpp](../src/core.cpp); v1's copy in `mcobject.cpp` was removed at
3.0.0).

**Mean, not apparent.** `mdcGmst` returns GMST and stays that way by owner decision (audit G3);
since 3.2.0 the astro module's `mdcGast` is the apparent value. Measured against astronomy-engine's
GAST over 1068 samples (2026), our GMST differs by **0.65 s** — which is the equation of the
equinoxes, i.e. exactly the mean-vs-apparent difference that *should* remain. (Before D5 that same
comparison read 63.84 s.) Against **USNO's sidereal-time service** at 8 dates 1800–2050, `mdcGmst`
reads −0.036 s (1800) … +0.0001 s (2006) … +0.0085 s (2050): the IAU 1982 formula drifts from the
IAU 2006 one USNO uses by ≈ 0.018 s per century ([_analysis/16](../_analysis/16-astrology-extension.md)
§0.4).

## 3. Obliquity — `EclipticInclination`

IAU 1980 mean obliquity: ε = 23.43929111° (= 23°26′21.448″) + sec(−46.8150·T − 0.00059·T²
**+** 0.001813·T³). Measured live for this page: 23.439291110° at T = 0, 23.426287283° at
T = +1 century.

The cubic sign was negative until 2026-09-02 (defect **D11**; effect ≤0.002″/century), corrected
and corroborated against astronomy-engine's polynomial, whose cubic term is likewise
positive. There is still **no nutation in obliquity** here, and that is now a deliberate,
measured choice rather than an oversight:

| difference against the engine's rigorous chain (1068 samples, 2026, φ = 0/45/53.9/66.5) | measured |
|---|---|
| right ascension α | 2.54″ |
| declination δ | 8.88″ — the nutation-in-obliquity term, since `e2q` uses **mean** obliquity |
| geometric altitude | 42.5″ (0.71′), worth ~7 s of rise/set time |
| our GMST − its GAST | 0.65 s (the equation of the equinoxes) |

Against JPL Horizons' apparent RA/Dec, the Moon's equatorial position reads δ RMS 4.3″, worst 9.8″
and RA·cos δ RMS 1.4″, worst 4.7″, position error included ([accuracy.md](accuracy.md) §5.2).

Decision, by measurement (audit G5): keep the mean-obliquity + mean-sidereal pairing. It is
internally consistent — the two mean-vs-true terms are of the same family — and upgrading the
chain to true obliquity + GAST would move rise/set by ~7 s against a measured worst case of 32 s.
The honest per-output statement is therefore: **ecliptic positions are arcsecond-class; equatorial
and horizontal outputs carry up to ~10″ of pure frame difference on top**, because the ephemeris
hands us true-of-date longitudes ([moon-position.md](moon-position.md) §1) which this transform
then pairs with a mean obliquity. A related, smaller mismatch: our IAU-1980 epoch constant is
84 381.448″ where the engine's internal chain uses the IAU-2006 value 84 381.406″ — 0.042″.

## 4. Rotations — `e2q`, `q2e`, `q2h`, `h2q`

Standard spherical rotations, all angles radians, unchanged in form by the accuracy phase:

- `e2q(λ, β, ε) → (α, δ)` — ecliptic → equatorial; `q2e` is its inverse. (`q2e` and `h2q` are not
  used by the library itself — only `tests/transform_tests.cpp` calls them — and are kept
  deliberately as the tested inverse transforms of the math layer.)
- `q2h(τ, δ, φ) → (azimuth, altitude)` — hour angle/declination → horizontal. The raw formula
  yields azimuth from **South**; the code subtracts 180° and normalizes, so the public convention is
  **azimuth from North, [0, 2π), increasing eastward**. Altitude is **geometric** — no refraction is
  applied anywhere in the library except inside the rise/set event condition, which uses the USNO
  upper-limb convention ([rise-set.md](rise-set.md)).

Two robustness fixes landed here in 2026-09: every `asin` goes through `SafeAsin`, which clamps the
domain (a sum of products can exceed 1 by an ulp at a near-exact zenith passage; the resulting NaN
would have silently disabled sign-change detection in the rise/set scans — audit G55), and `q2h`
now normalizes its azimuth into [0, 2π) (audit G54).

## 5. Angle utilities — `math/utils.cpp`

- `Deg()` = π/180 (radians per degree; the name reads backwards — `x * Deg()` converts x in degrees
  TO radians; `360*Deg()` = 2π is the ubiquitous full-circle idiom in this codebase).
- `norm(v, range)` = v − floor(v/range)·range → **guaranteed** [0, range) for any sign of v. The
  clamp is load-bearing, not defensive: for an inexact range like 2π, a value an ulp below an exact
  multiple could round to a tiny *negative* result (measured: −1.4·10⁻¹⁴), which downstream turned
  a longitude a hair before 0° Aries into "360°" and made the zodiac search skip the imminent
  ingress by ~2.3 days (audit G54).
- `DMS(d, m, s)` / `HMS(h, m, s)` → radians; the sign of `d`/`h` propagates to minutes/seconds
  (`DMS(-1, 30)` = −1.5°). Two traps, both pinned by tests:
  - a **negative zero** degree part cannot carry its sign — `DMS(-0.0, 30)` is +0.5°, not −0.5°;
  - `HMS(h,m,s) = DMS(15·h, m, s)`: hours are scaled by 15 but minutes/seconds are **not**, so
    `HMS(0, 7.7)` is 7.7 *arcminutes*, not 7.7 minutes of time (which would be 1.925°). Only safe
    for whole-hour arguments.
- `sec(x)` = x arcseconds → radians.
- `TimeSupported(t)` — the domain predicate of §1; `constexpr`, and false for NaN and ±inf.

## 6. Equation of time — removed

`TimeEquationRad` — intended as the standard 2-term approximation but, per the `HMS` trap above,
15× too small in amplitude — was dead code (D13) and was **deleted in the 2026-09 refactor (A9)**.
If an equation of time is ever needed, write it fresh against a source.
