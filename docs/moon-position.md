# Moon position — `src/moon/moonpos.cpp`

`MoonPos(T, λ, β, distance)` returns the Moon's **geocentric ecliptic longitude λ** (radians,
[0, 2π), equinox of date), **latitude β** (radians), and **distance** (units of the mean distance;
multiply by 384 400 km). `T` is Julian centuries since the J2000 epoch (see
[time-and-coordinates.md](time-and-coordinates.md)).

Provenance: Brown's lunar theory as adapted in Montenbruck & Pfleger, with the periodic series
truncated to the low-precision "MiniMoon" term set. See [references.md](references.md).

## 1. Fundamental arguments

Five mean elements, degrees converted to radians, each normalized to [0°, 360°):

| symbol | meaning | polynomial (deg, deg/cy, ″/cy²) |
|---|---|---|
| L₀ | mean longitude of the Moon | 218.31617 + 481267.88088·T − 4.06″·T² |
| l  | mean anomaly of the Moon   | 134.96292 + 477198.86753·T + 33.25″·T² |
| l′ | mean anomaly of the Sun    | 357.32543 + 35999.04944·T − 0.58″·T² |
| F  | mean argument of latitude  | 93.27283 + 483202.01873·T − 11.53″·T² |
| D  | mean elongation Moon−Sun   | 297.85027 + 445267.11135·T − 5.15″·T² |

These are the *full* M&P MOON-routine (ILE) arguments — including the T² terms — even though the
periodic series below is the truncated set. (Rationale unknown; harmless.)

## 2. Longitude

λ = L₀ + dL, with dL in arcseconds:

```
dL =  22640·sin(l)        − 4586·sin(l−2D)      + 2370·sin(2D)
    +   769·sin(2l)       −  668·sin(l′)        −  412·sin(2F)
    −   212·sin(2l−2D)    −  206·sin(l+l′−2D)   +  192·sin(l+2D)
    −   165·sin(l′−2D)    +  148·sin(l−l′)      −  125·sin(D)
    −   110·sin(l+l′)     −   55·sin(2F−2D)
```

**These are the 14 largest terms of a ~60-term theory. Rows 15–60 are absent, and there is no E
eccentricity damping on the solar-argument terms.** The largest dropped terms are ~40″ each
(l±2F, l−4D, 3l, 2l−4D, …). Measured against JPL DE441 over 2024–2029 (7 309 samples): error
mean −15″, RMS 74″, extremes ±4.5′ (handoff §3). This single truncation is the dominant error
source of the whole library — every derived quantity that *solves for a time* inherits it
(see [accuracy.md](accuracy.md)).

## 3. Latitude

β (arcseconds) — the six leading Brown/ILE latitude terms:

```
β = 18461·sin(F) + 1010·sin(l+F) + 1000·sin(l−F)
  −   624·sin(F−2D) − 199·sin(l−F−2D) − 167·sin(l+F−2D)
```

Leading term 18461″ ≈ 5.13° = the Moon's orbital inclination. Truncated similarly to longitude
(the full series has ~45 rows plus latitude-of-latitude cross terms); expected accuracy a few
arcminutes. β is **not** normalized — it is a small signed angle.

## 4. Distance

Computed as the reciprocal of a normalized parallax series:

```
distance = 1 / (1 + 0.0545·cos(l) + 0.0100·cos(l−2D) + 0.0082·cos(2D) + 0.0030·cos(2l)
             + 0.0009·cos(l+2D) + 0.0006·cos(l′−2D) + 0.0004·cos(l+l′−2D) + 0.0003·cos(l−l′))
```

Each coefficient is a leading ILE parallax term divided by the mean parallax 3422.6″
(186.54″/3422.6 = 0.0545, 34.31″/3422.6 = 0.0100, …), so `distance` ≈ r/384400 km ∈ ~[0.94, 1.06].
Note the last four coefficients are rounded to one significant digit (0.00090→0.0009 etc.), adding
~10⁻⁴ relative error (~40 km) on top of the truncation error (~540 km RMS per earlier
measurements). The horizontal-parallax correction in
[`GetMoonHorizontalPosition`](rise-set.md) consumes this value as `asin(6378/(384400·distance))`.

## 5. What is NOT modeled

- Nutation (±17″ in λ), aberration, light-time.
- Topocentric conversion is done downstream only as an altitude-parallax subtraction, not a full
  topocentric position.
- No terms beyond the sets above; no E factor.

## 6. Where it is used

`MCObject::Data::RequireMoonPosition` ([mcobject.cpp:36](../src/mcobject.cpp)) calls `MoonPos`,
then `e2q` for equatorial coordinates. All Moon-related API flows through this one call site — which
is why the planned fix (swap to astronomy-engine's `Astronomy_EclipticGeoMoon`) upgrades every
consumer at once (handoff §5.2).
