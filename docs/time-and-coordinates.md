# Time scale, sidereal time, and coordinate transforms

## 1. The time argument and its epoch

`mcSetTime(obj, timeInSecondsSinceJ2000, tzHours)` takes **seconds since the J2000 epoch**.
Internally ([mcobject.cpp:110](../src/mcobject.cpp)) it is stored as Julian centuries:
`time = seconds / (86400 · 36525)`. The engine itself defines **no epoch constant** — the epoch is a
**caller convention**: callers subtract `946727936000` ms
(= 2000-01-01T**11:58:56**Z) from Unix time. `demo.cpp` uses the same constant.

That epoch is J2000.0 in **Terrestrial Time** (2000-01-01 12:00:00 TT = 11:58:55.816 UTC, rounded
to :56). Consequences:

- Positions are effectively evaluated at TT ≈ UTC + 64.184 s — the *correct* convention for
  ephemerides, but frozen at the year-2000 value. True TT−UTC drifts (69.2 s in 2026), leaving a
  ~5 s residual today (handoff §4.3). Negligible against the series errors.
- Sidereal time, however, must be driven by **UT**, and `GlobalStellarTime` feeds it this
  TT-flavoured value unchanged → a constant **+64.18 s sidereal-time bias** (measured; defect D5).
  In angle: +0.267° of hour angle; in rise/set times: everything shifts ~64 s early.
- The engine's day origin is **noon**: t = 0 is 11:58:56Z ≈ 12:00. Day-boundary arithmetic
  (`GetLocalMidnight`, `GetUTC`) floors at noon boundaries — the root of the noon-anchored day
  window quirk (D4, see [rise-set.md](rise-set.md)).

`tzHours` (e.g. +3 for Minsk) is **only** used for day-window anchoring in rise/set-style
computations; positions and phase instants are timezone-independent.

There is **no ΔT model** and no leap-second handling anywhere; the library lives entirely on this
fixed-offset timeline.

## 2. Sidereal time — `GlobalStellarTime` / `LocalStellarTime` ([transform.cpp](../src/math/transform.cpp))

Returns Greenwich mean sidereal time **in seconds of sidereal time ∈ [0, 86400)**:

```
t    = time·36525 (days since epoch);  T0 = floor(t)/36525;  UT = frac-of-day · 86400
GMST = norm(43200 + 24110.54841 + 8640184.812866·T0 + 1.0027379093·UT
            + 0.093104·T² − 6.2e-6·T³, 86400)
```

This is the IAU 1982 GMST polynomial; the +43200 s adjusts for the noon-based day origin.
Two deliberate simplifications: the quadratic/cubic terms use full `T` instead of midnight-`T0`
(effect < 10⁻⁵ s), and the input is the TT-flavoured time (the +64.18 s bias above — verified:
engine gives 18:42:54.72 for 2000-01-01 12:00 UTC where the published GMST is 18:41:50.55).

`LocalStellarTime = GMST + longitudeRad/(2π)·86400` — the longitude offset in sidereal seconds
(verified +7200.000 s at 30°E). Hour angle is then formed as
`τ = LMST/86400·2π − α` in [mcobject.cpp:232](../src/mcobject.cpp).

## 3. Obliquity — `EclipticInclination`

IAU 1980 mean obliquity: ε = 23.43929111° + sec(−46.8150·T − 0.00059·T² − 0.001813·T³).
The T³ sign is flipped vs IAU (+0.001813); effect ≤ 0.002″/century — negligible, noted as D11.
No nutation in obliquity.

## 4. Rotations — `e2q`, `q2e`, `q2h`, `h2q`

Standard spherical rotations, all angles radians:

- `e2q(λ, β, ε) → (α, δ)` — ecliptic → equatorial. `q2e` is its inverse. (`q2e` and `h2q` are
  currently **dead code** — implemented, never called.)
- `q2h(τ, δ, φ, λ_geo) → (azimuth, altitude)` — hour angle/declination → horizontal. The raw
  formula yields azimuth from **South**; the code subtracts 180° and normalizes so the public
  convention is **azimuth from North, [0, 2π), increasing eastward**. The `λ_geo` parameter is
  unused (longitude already entered via LMST). Altitude is geometric — no refraction anywhere in
  the library.
- Two `(void)tmp` leftovers compute the quadrance for debugging; harmless.

## 5. Angle utilities — `math/utils.cpp`

- `Deg()` = π/180 (radians per degree; note the name reads backwards — `x * Deg()` converts x in
  degrees TO radians; `360*Deg()` = 2π is the ubiquitous full-circle idiom in this codebase).
- `norm(v, range)` = v − floor(v/range)·range → [0, range) for any sign of v.
- `DMS(d, m, s)` / `HMS(h, m, s)` → radians; the sign of `d`/`h` propagates to minutes/seconds
  (`DMS(-1, 30)` = −1.5°). Beware `HMS(h,m,s) = DMS(15·h, m, s)`: hours are scaled by 15 but
  minutes/seconds are **not**, so `HMS(0, 7.7)` is 7.7 *arcminutes*, not 7.7 minutes of time
  (which would be 1.925°). Only safe for whole-hour arguments.
- `sec(x)` = x arcseconds → radians.

## 6. Equation of time — `TimeEquationRad`

Intended as the standard 2-term approximation, EoT ≈ 7.7min·sin(L+78°) − 9.5min·sin(2L), but
written as `HMS(0, 7.7)·…` — which, per the `HMS` trap above, makes both amplitudes **15× too
small**. Doubly harmless because the function is **never called** (D13), but do not revive it
as-is.
