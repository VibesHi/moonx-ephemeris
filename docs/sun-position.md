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
Since 3.2.0 the Earth also carries **seven latitude rows fitted to JPL DE441** that the truncation
lacks (§7). See [references.md](references.md).

## 1. What computes it

```c++
const double ut = (time * (86400.0 * 36525.0) - kEngineEpochToUtSeconds) / 86400.0;
const astro_ecliptic_t sun = Astronomy_SunPosition(Astronomy_TimeFromDays(ut));
```

`Astronomy_SunPosition` (read in `astronomy.c`, 2026-09-02) does, in order:

1. steps back one light travel time — `AddDays(time, −1/C_AUDAY)`, ≈499 s — before evaluating the
   Earth's position, which is how the *apparent* direction is obtained (the engine's own comment
   notes that without it season instants come out ~8 minutes early);
2. evaluates the VSOP-derived Earth series and negates it to get the geocentric Sun (this repo's
   port adds the DE441 latitude correction to the series first, §7 — the engine has none);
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

`SunPos` returns longitude only, and every core consumer feeds `e2q` with β = 0. That is not free
but it is small: measured, the solar ecliptic latitude peaks at **0.618″** over 2020–2030 (6-hourly;
0.275″ before 3.2.0, whose Earth lacked the Moon-induced wobble, §7) — about 14× below the
equatorial frame difference this library already carries
([time-and-coordinates.md](time-and-coordinates.md) §3), so it is left as is. The astro module's
eclipses do use it: they take the whole solar vector.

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

## 7. The latitude correction (since 3.2.0)

The truncation keeps only two latitude terms, both t¹, so far from J2000 its Earth leaves the
ecliptic: **+288″ at −2000** against JPL DE441 ([_analysis/16](../_analysis/16-astrology-extension.md)
§0.5). Since 3.2.0 `EarthHeliocentricEqj` adds `EarthLatitudeCorrection`
([`solar_series.h`](../src/sun/solar_series.h)): seven rows of the series' own form
A·tˢ·cos(B + C·t), in its own frame.

| power of t | frequency C | what it carries |
|---|---|---|
| 0 | F, the Moon's argument of latitude (IERS Conventions 2010, eq. 5.43) | the Earth's monthly wobble about the Earth–Moon barycentre, 0.58″ |
| 1, 2, 3 | 0 | slow terms |
| 2, 3 | n, the Earth's mean motion (the series' own value) | the ecliptic's motion beyond t¹ |
| 2 | 2n | its coupling with the eccentricity |

- **Fit:** amplitudes and phases by linear least squares to DE441's heliocentric Earth every 10 days
  over years −2000…+3002 (182 701 epochs); the frequencies were fixed in advance, nothing else is
  tuned.
- **Generator:** [`tests/gen_de441_earth.py`](../tests/gen_de441_earth.py), which pins the JPL
  files' checksums and prints the rows.
- **Test:** [`tests/sun_jpl_tests.cpp`](../tests/sun_jpl_tests.cpp), 2 191 of those epochs, with
  per-era bands that may only tighten.

Against DE441, in Terrestrial Time (RMS / worst, arcsec). Latitude is in the series' ecliptic of
J2000; direction is the whole angle between the two vectors:

| years | latitude before | latitude now | direction now |
|---|---|---|---|
| −2000…−1000 | 182.35 / 362.71 | **0.505 / 1.167** | 33.52 / 77.18 |
| −1000…0 | 95.43 / 207.45 | **0.381 / 0.930** | 16.64 / 34.30 |
| 0…1000 | 37.72 / 95.45 | **0.279 / 0.779** | 5.44 / 15.64 |
| 1000…1500 | 10.82 / 26.81 | **0.235 / 0.630** | 1.74 / 4.77 |
| 1500…2500 | 1.98 / 8.14 | **0.204 / 0.678** | 0.69 / 2.30 |
| 2500…3003 | 10.48 / 26.47 | **0.242 / 0.717** | 1.86 / 3.87 |
| 2020…2030 | 0.48 / 1.12 | **0.186 / 0.527** | 0.66 / 1.86 |

- **The direction column far from J2000 is the truncation's longitude**, which this change does not
  touch. It is documented per era since 2026-09-03
  ([_analysis/11](../_analysis/11-jpl-horizons.md) §7).
- **Latitude of date at −2000 reaches 8.1″** (368″ before). That is the frame, not this Earth:
  DE441's own Earth, run through the same precession, nutation and obliquity, shows 7.3″ there.

**What it changes in published numbers.** `mdcSunEcliptic` publishes longitude only, which the
correction reaches only through the rotation to the ecliptic of date:

| years | published longitude, worst change | Sun-crossing instants, worst change |
|---|---|---|
| 1500…2500 | 0.011″ | 0.3 s |
| 1000…1500 | 0.065″ | 1.6 s |
| 0…500 | 0.45″ | 11 s |
| −2000…−1500 | 3.34″ | 81 s |

In the characterization golden (1970–2126), the largest moves are:
- the Sun's longitude, by 2.3·10⁻¹⁰ rad;
- phase, octant and crossing instants, by 0.9 ms;
- one eclipse peak, by 0.15 s.

The astro module's eclipses take the whole solar vector, and the correction improves them over
NASA's canons ([_analysis/16](../_analysis/16-astrology-extension.md) §19):
- type agreement rises from 98.8 to 99.4 % (solar) and from 98.1 to 99.1 % (lunar);
- missing plus extra eclipses fall from 133 to 56 (solar) and from 163 to 74 (lunar);
- timing does not change, because it is set by the Moon.

**Cost:** seven more cosines per Sun position (figures in [performance.md](performance.md)).
