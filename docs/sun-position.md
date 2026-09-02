# Sun position — `src/sun/sunpos.cpp`

`SunPos(T, longitude, distance)` returns the Sun's **geometric geocentric ecliptic longitude**
(radians, [0, 2π), equinox of date) and **distance in AU**. `T` is Julian centuries since J2000.
This is Montenbruck & Pfleger's low-precision **MiniSun** routine, verbatim
(see [references.md](references.md)).

## 1. The formula

```
M = 2π · frac(0.993133 + 99.997361·T)                    // mean anomaly, = 357.528° + 35999.050°·T
L = M + 282.9403° + (6893″·sin M + 72″·sin 2M + 6191.2″·T) / 3600
distance = 1.00014 − 0.01673·cos M − 0.00014·cos 2M      // AU
```

Reading it:
- **282.9403°** (0.7859453 rev) is the longitude of perihelion at J2000, so M + 282.94° is the mean
  longitude reckoned via the anomaly.
- **6893″·sin M + 72″·sin 2M** is a two-term equation of centre (2e·sin M + 1.25e²·sin 2M with
  e = 0.016709 → 6892″ + 72″).
- **6191.2″·T** (≈1.72°/century) converts the anomalistic rate to the tropical mean-longitude rate —
  it accounts for perihelion drift plus precession of the equinox, keeping L tied to the equinox of
  date.
- The distance series is the standard 2-term ellipse expansion (1 − e·cos E ≈ …) in the mean anomaly.

## 2. What is NOT modeled — and what that costs

- **No stellar aberration.** Almanacs (USNO, Meeus) publish *apparent* longitude, which includes
  −20.5″ of aberration. This engine returns geometric longitude.
- **No higher equation-of-centre terms** (the e³ term is ~1″), no perturbations by the Moon/planets
  (up to ~7″), no nutation (±17″).

Measured error vs JPL DE441 apparent longitude, 2024–2029 (handoff §3): **+29.8″ constant bias
(~⅔ of it the missing aberration) + ~12.8″ annual oscillation; RMS 33.1″; range −4…+64″.**
Spot-checked in this repo against USNO 2026 equinox/solstice instants: +2.8″ … +48.8″ (see
[accuracy.md](accuracy.md)).

Because the phase solver works on elongation = λ_moon − λ_sun, this constant solar bias is what
makes the engine's phase instants systematically **late** (+1.6 min mean), while the Moon truncation
contributes the ±scatter.

## 3. Where it is used

`MCObject::Data::RequireSunPosition` ([mcobject.cpp:21](../src/mcobject.cpp)) → `e2q` with β = 0
(the Sun's ecliptic latitude, ≤1.2″, is treated as zero — fine at this precision level).
Sun horizontal position, sunrise/set, elongation and everything downstream flow through this single
call site.
