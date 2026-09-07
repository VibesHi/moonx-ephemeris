# Sun position — `src/sun/sunpos.cpp`

`SunPos(T, longitude, distance)` returns the Sun's **apparent geocentric ecliptic longitude**
(radians, [0, 2π), **true equinox of date**) and its **distance in AU**. `T` is Julian centuries
since the engine epoch ([time-and-coordinates.md](time-and-coordinates.md) §1). Signature, units
and call sites are unchanged from before 2026-09-02; only the body changed.

"Apparent" is the word that changed. The old MiniSun series returned *geometric* longitude with no
aberration at all, which is what made every phase instant systematically late — see §6.

Provenance: [`src/sun/solar_series.cpp`](../src/sun/solar_series.cpp) — this repo's own code since
2026-09-03, transcribed from [astronomy-engine](../tests/third_party/astronomy/README.md) v2.1.19
(MIT, Don Cross) and verified against it. The solar position is the geocentric inverse of a
**VSOP87-derived** heliocentric Earth series, truncated to 51 terms, which upstream states is
calibrated against JPL DE405 — a claim this repo has not re-derived. The transcription itself *is*
re-checked, on every test run, by [`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp).
See [references.md](references.md).

## 1. What computes it

```c++
const double ut = (time * (86400.0 * 36525.0) - kEngineEpochToUtSeconds) / 86400.0;
const astro_ecliptic_t sun = Astronomy_SunPosition(Astronomy_TimeFromDays(ut));
```

`Astronomy_SunPosition` (read in `astronomy.c`, 2026-09-02) does, in order:

1. steps back one light travel time — `AddDays(time, −1/C_AUDAY)`, ≈499 s — before evaluating the
   Earth's position, which is how the *apparent* direction is obtained (the engine's own comment
   notes that without it season instants come out ~8 minutes early);
2. evaluates the VSOP-derived Earth series and negates it to get the geocentric Sun;
3. applies **precession** and **nutation** to reach the true equator of date;
4. rotates to ecliptic coordinates with the **true** obliquity.

Measured size of the apparent-vs-geometric shift, using the engine's own `ABERRATION` /
`NO_ABERRATION` switch on a geocentric Sun vector, 2000–2050 at 6 h steps: **−20.85″ … −20.14″** —
the annual aberration the old series was missing.

Our wrapper normalizes to [0, 2π) and takes the distance as the length of the returned vector.
Because the vector is the light-time-retarded one, that distance is likewise retarded; measured,
the retardation moves |r| by at most **1.7·10⁻⁶ AU (254 km)**.

Cost: a single ephemeris evaluation, hundreds of nanoseconds — the current figure lives only in
[performance.md](performance.md) (an earlier copy here went stale within a re-run).

## 2. Units and measured ranges

Measured here 2026-09-02, 6-hourly over 2000–2050:

| output | unit | measured range |
|---|---|---|
| longitude | rad, [0, 2π) | full circle |
| distance | AU | 0.983247 … 1.016757 |

`mdcSunEcliptic` converts to km with the IAU-2012 astronomical unit
(149 597 870.7 km) — [api.md](api.md).

Since 3.1.0 the surface also publishes the **geocentric semidiameter**, `mdcSunSemidiameter` =
asin(695 700 km / distance) on this same (apparent, light-time-retarded) distance, with the IAU
2015 B3 nominal solar radius ([references.md](references.md)) — 15.7′–16.3′ over the year,
verified against JPL Horizons' angular diameter with the same radius constant on both sides
(figures: [accuracy.md](accuracy.md) §1). The rise/set condition keeps its **fixed 16′** by
USNO's published definition; the two deliberately do not track each other.

## 3. Ecliptic latitude is discarded

`SunPos` returns longitude only, and every consumer feeds `e2q` with β = 0. That is not free but
it is small: measured, the engine's own solar ecliptic latitude peaks at **0.285″** over 2020–2030
— about 30× below the equatorial frame difference this library already carries
([time-and-coordinates.md](time-and-coordinates.md) §3), so it is left as is.

## 4. Accuracy, and what is still not modelled

- **Measured against USNO's 2026 equinox and solstice instants: worst 1.57″** (was −15″…+75″ with
  the old series). About 1″ of that residual is the oracle's own minute rounding — the Sun moves
  ~2.5″ per minute of time. Details in [accuracy.md](accuracy.md).
- **Solar parallax is not applied.** Sun positions are geocentric; the topocentric shift, up to
  8.8″, is not modelled anywhere in the library. Accepted and documented.
- **The equatorial conversion downstream uses MEAN obliquity** against this true-of-date longitude:
  up to 8.88″ in δ, 2.54″ in α (measured) — [time-and-coordinates.md](time-and-coordinates.md) §3.
- **ΔT drift** (+5.87 s in 2026 and growing) applies here exactly as it does to the Moon —
  [time-and-coordinates.md](time-and-coordinates.md) §1. At the Sun's ~2.5″/min that is ~0.24″
  today.
- **Measured against JPL Horizons since 2026-09-03**: longitude ≤1.08″ RMS in every century
  1700–2300 — [accuracy.md](accuracy.md) §1, [_analysis/11](../_analysis/11-jpl-horizons.md).
  (An earlier revision of this bullet said "outstanding".)

## 5. Where it is used

- v2 / core: `SunEclipticAt`, `SunHorizontalAt`, `PhaseAngleAt`, `ElongationAt`,
  `ElongationPreciseAt` and the rise/set scans in [`core.cpp`](../src/core.cpp).
- v1 (removed 2026-09-03): `MCObject::Data::RequireSunPosition` → `e2q` with
  β = 0, cached behind `StatusSunPosition`.

Sun horizontal position, sunrise/set, elongation, phase angle and everything downstream flow
through this single call site.

## 6. History — the MiniSun series this file carried until 2026-09-02

Kept for anyone diffing against an older copy. **Not current behaviour**; replaced in commit
`60e6137`. It was Montenbruck & Pfleger's low-precision *MiniSun*, verbatim:

```
M        = 2π · frac(0.993133 + 99.997361·T)                 // mean anomaly, = 357.528° + 35999.050°·T
L        = M + 282.9403° + (6893″·sin M + 72″·sin 2M + 6191.2″·T) / 3600
distance = 1.00014 − 0.01673·cos M − 0.00014·cos 2M          // AU
```

— a two-term equation of centre, a linear precession/perihelion drift term, a two-term ellipse for
the distance, **geometric** longitude, no aberration, no planetary or lunar perturbations, no
nutation.

Measured error against JPL DE441 apparent longitude, 2024–2029 (2026-09-01 investigation):
**+29.8″ constant bias** (about two thirds of it the missing aberration) plus a ~12.8″ annual
oscillation; RMS 33.1″; range −4…+64″. Re-measured at the swap against USNO's 2026 equinox and
solstice instants: **−15″…+75″**, against 1.57″ worst for the code that replaced it (§4).

That constant bias is why the phase solver — which works on the elongation λ_moon − λ_sun — ran
systematically **late** (+1.64 min mean over 545 USNO phases), while the Moon's truncation
supplied the scatter. Fixing both bodies together took the same 545-phase comparison from 12.8 %
to 92.8 % minute-exact.
