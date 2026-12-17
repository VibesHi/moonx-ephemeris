# R — Apparent geocentric positions against DE441 and SOFA

17 December 2026 · library 3.3.0 · [reference and probes](../23-probes/R/) · [conventions](../../docs/conventions.md)

## What this means

- **The reference is ready for event timing.** Its largest difference from JPL Horizons in apparent direction was **0.204 milliarcseconds** in 191,140 comparisons across ten bodies. Both calculations start from JPL’s orbits. This checks how we turn those orbits into positions. The orbits themselves still carry uncertainty, especially thousands of years ago.
- Across the library’s full range, the Sun’s longitude differs by **1.58″ RMS** and the Moon’s by **1.52″ RMS** against the apparent sky. The Moon’s own published convention gives **1.49″ RMS**. It uses the Moon’s position at the instant of observation. During the time light takes to reach us, the Moon moves about **0.70″** eastward.
- **The clearest improvement for the Moon is the tilt used to calculate declination.** Changing only that rotation in the probe reduced the full-range declination error from **4.82″ to 0.58″ RMS**. The library was left unchanged.
- In the two centuries around 2000, planet longitude errors range from 0.002″ to 0.038″ RMS. For ancient dates, two ways of computing the moving coordinate axes give different answers. That accounts for most of the roughly **8½″** peak latitude differences. Refining the stored orbits alone would leave those differences in place.

Jump to [use in A](#using-the-reference), [Horizons checks](#horizons-checks), [Chiron](#chiron-by-civil-century), [full-range results](#library-results-for-the-full-domain), [century tables](#library-results-by-julian-century) or the [download manifest](#horizons-response-manifest).

## Using the reference

Compile [refchain.cpp](../23-probes/R/refchain.cpp) as C++17 with the directory containing `sofa.h` and `sofam.h` on the include path. Link `libsofa_c.a`. The [reference API](../23-probes/R/refchain.h) has no dependency on MDC code or coefficients. Open the headerless data slice once. Pass a **full Julian date in TT**, including the fraction of the day.

```cpp
#include "refchain.h"
#include <cmath>

refchain::Chain de(slicePath);
auto mars = de.apparent(4, jdTT);
auto at = de.at(jdTT);
auto moon = at.apparent(301);
auto sun = at.apparent(10);
double phase = std::atan2(std::sin(moon.lon - sun.lon), std::cos(moon.lon - sun.lon));
```

`lon`, `lat`, `ra` and `dec` are radians, with longitude and RA in [0, 2π). `distKm` is the length of the light-time vector. `astrometric` and `apparent` are unit vectors on ICRF axes. `behindSun` marks a ray blocked by the Sun. Keep the chain alive for the lifetime of the epoch. For A, use **apparent** for both luminaries and unwrap the angle around the crossing. `geometricMoon()` is a separate instantaneous control, with both vector fields set to the geometric direction. `Disk::KeepBending` selects the library’s continuous planet convention through superior conjunction. The default models the Horizons disk behavior found below. Unsupported IDs and dates outside the records, including retarded dates, throw.

[The standalone test](../23-probes/R/test.cpp) checks five cached Horizons rows, including a hidden Jupiter, and brackets the January 2000 new moon at JD TT 2451550.2602117732–2451550.2602117751. The bracket checks numerical resolution. It does not establish sub-millisecond accuracy against nature.

## Exactly what the public calls return

All are geocentric. Angles are in radians and distances in kilometres. The ecliptic of date here is obtained from the true equator and equinox of date by rotating through the **true** obliquity. Equivalently, start on the mean ecliptic of date and advance longitude by Δψ, leaving latitude fixed. The word “true” in the name of the frame does not imply any correction for light propagation. See [conventions §§1–4](../../docs/conventions.md), the [public entry points](../../src/mdc.cpp) and [core dispatch](../../src/core.cpp).

| Call | Direction and range | Frame and corrections |
|---|---|---|
| `mdcMoonEcliptic` | Instantaneous geometric λ, β and centre distance. No light time, annual aberration or deflection. | The [lunar series](../../src/moon/lunar_series.cpp) starts on the mean ecliptic of date. IAU 2006 mean obliquity, nutation and true obliquity carry it to the true equinox of date. The core takes five lunisolar terms of IAU 2000B and its two fixed offsets. |
| `mdcMoonEquatorial` | The same geometric Moon and identical distance. RA and declination inherit the five-term longitude correction. | [MoonEquatorialAt](../../src/core.cpp) calls [e2q and EclipticInclination](../../src/math/transform.cpp). It keeps the true equinox direction but uses the **IAU 1980 mean** tilt at engine centuries T, 23.43929111° plus (−46.8150 T − 0.00059 T² + 0.001813 T³) arcseconds. Δε is omitted. This mixes a true equinox with a mean tilt. The comparisons use the true equator and equinox of date. |
| `mdcSunEcliptic` | Approximate apparent λ and retarded distance. **No public β**. The table’s β comes from the same internal solar calculation. | [ApparentSunEcliptic](../../src/sun/solar_series.cpp) subtracts a fixed one-au light time (about 499 s) in UT, recomputes TT, then evaluates the negated fitted heliocentric Earth and the date rotations at that earlier time. This approximates annual aberration. There is no separate velocity correction, iterative barycentric light time or solar self-deflection. P03 precession and the core five-term nutation give the true ecliptic and equinox of the shifted date. |
| `mdcPlanetEcliptic` | Apparent λ, β and light-time range. Three target evaluations starting with zero delay, Earth held at reception. | [Planet reduction](../../src/planets/apparent.cpp) treats TT as TDB, uses the compressed Earth–Moon barycentre minus the core Moon’s share, and applies finite-distance solar bending even behind the disk (limiter 6×10⁻⁶), then relativistic aberration with Earth’s barycentric velocity. The Sun for bending is reconstructed from the core Earth series at reception. Explicit frame bias, [classical P03 angles](../../src/math/frames.cpp), [full IAU 2000B](../../src/math/nutation2000b.cpp) (77 terms plus fixed offsets) and true obliquity give the true ecliptic and equinox of date. |

[NAIF IDs](../../src/planets/mdc_planets.cpp) 1 and 2 give Mercury and Venus. **4, 5, 6, 7, 8 and 9** give the **system barycentres** of Mars, Jupiter, Saturn, Uranus, Neptune and Pluto respectively. Satellite offsets to the planet centres are outside the definition. 2002060 is Chiron. The reference additionally accepts 301 for the Moon and 10 for the Sun. Only the Moon has a public equatorial position here.

## How the independent calculation works

1. At the geocentre SOFA `iauDtdb` with zero station coordinates supplies TDB−TT. Carry this offset and the light time separately from the large input JD to avoid rounding the lunar emission time. Use TDB for the ephemeris and TT for the frame. The SOFA model’s nanosecond validation interval is 1950–2050. The comparison below tests the entire available slice without assuming that bound elsewhere.
2. Interpolate JPL’s 32-day records by Clenshaw recurrence, differentiating the polynomials analytically. With geocentric Moon vector M, Earth–Moon barycentre B and mass ratio 81.3005682214972154, Earth is E = B − M/(1 + ratio). Its velocity uses the same combination. The barycentric Moon is E + M, evaluated at the target epoch. The other targets are barycentric already.
3. Starting at zero, update τ = |P(t − τ) − E(t)| / c until the change is below 10⁻¹⁴ day, using c = 299792.458 km/s converted to km/day. The length of P(t − τ) − E(t) gives range. Normalizing this vector gives the astrometric direction. This is the one-way Euclidean light-time equation. No fitted time shift, gravitational propagation delay or distance rescaling was introduced.
4. Use SOFA `iauLd` for the Sun’s deflection of a **finite-distance** source. Pass the observer-to-source, Sun-to-source and Sun-to-observer directions separately. Evaluate the deflector at the estimated nearest point on the incoming ray, with the travel distance clamped to the path. Use one solar mass and the SOFA solar limiter 6×10⁻⁶. Skip self-deflection. For the Horizons convention skip bending when the ray passes inside 695700 km of the Sun before it reaches the target. For a foreground transit the path ends first. Apply `iauAb` with E′/c, the reciprocal Lorentz factor and the Sun–Earth distance in au.
5. Apply `iauPn06a` (Fukushima–Williams bias and precession, IAU 2006-adjusted 2000A nutation) at reception for equinox-based RA and declination. Rotate by εA + Δε about the equinox axis for λ and β. The geometric lunar control passes the instantaneous DE441 vector through precisely these rotations.

## What Horizons supplies and how it was checked

The [JPL Horizons manual, specific quantities](https://ssd.jpl.nasa.gov/horizons/manual.html#specific-quantities) and each response’s column definitions agree. The observer is `500@399`, with `TIME_TYPE='TT'`, ICRF, airless, decimal degrees and extra precision. Horizons names DE441 for Earth and the ten major-body targets, and the Sun as deflector. All comparisons use the actual JDTT column. No UT, Earth rotation or topocentric conversion is involved.

| Quantity | JPL’s wording | Test |
|---|---|---|
| 1, astrometric RA/Dec | “light-time aberration only” | Compare the retarded, undeflected direction on ICRF axes. |
| 20, delta | “Target apparent range” and “light-time aberrated” | Convert au with 149597870.7 km/au and subtract from the norm before direction corrections. The accompanying range rate is unused. |
| 45, inertial apparent RA/Dec | “down-leg light-time, gravitational deflection of light, stellar aberration” | Compare directly on ICRF axes after all light corrections. Independently transform Horizons with `iauEqec06` plus `iauNut06a`’s Δψ to check λ and β against the true-equator path. |

This choice avoids folding JPL’s **“IAU76/80 ecliptic-of-date”** (31) or its **“EOP-corrected IAU76/80”** Earth pole (2) into an IAU 2006 test. Those two quantities were not requested. An EOP file in the response header does not make Q45 an equator-of-date output. The date rotation is checked by two SOFA paths. Horizons independently checks the inertial light corrections, without independently validating the IAU 2006 model itself.

- Each of ten bodies has 7,342 observations every 10 days from 1900-01-01 through 2100-12-28 and 11,772 every 157 days across the slice, JD TT 979985.5–2828032.5 (−2029-01-04 to 3030-10-16). The wide request starts one day inside the records to allow light time, and ends within one step of the upper edge. The grids overlap in era and are reported separately.
- **No angular difference reached 1 mas** in the default reduction. The worst apparent difference was 0.0253 mas on the modern grid and 0.20353 mas on the wide grid, both lunar. The latter was already 0.20518 mas at the astrometric step. It precedes the frame and deflection operations. The exact source of these sub-mas differences was not isolated. Ranges agreed within 8.40 m. Horizons prints angles to 10⁻⁹ degree (0.0036 mas steps).
- **The disk exception is measured.** The manual describes solar bending but does not specify a cutoff here. Keeping bending produced 34 major-body differences above 3 mas, all on the 34 hidden rays. They ranged from 0.254″ to 2.335″. For Jupiter on 2044-01-06 the two reductions give 2334.59 and 0.00065 mas separation from Q45. Suppressing bending on these paths brought every hidden ray below 0.008 mas. No row was removed. The matches support the rule on these samples, without locating JPL’s exact limb threshold.

## Library measurement and interpretation

The [driver](../23-probes/R/measure.cpp) calls the public API at **six-hour intervals in engine seconds**, including both supported endpoints. For each engine instant t, the reference receives JD TT = 2451545 + `TerrestrialTimeDays((t − 64)/86400)` using the library’s own bridge. This aligns the epochs without testing the physical accuracy of ΔT. The fixed UT shift inside the solar calculation remains part of what is measured. At each epoch the internal call that supplies solar latitude must reproduce the public longitude. Both Moon calls must return identical distances. The driver checks return codes and rejects nonfinite residuals.

The exact engine domain is −40 to +10 **Julian centuries** of 36525 days, nominally −2000…+3000. That gives JD TT 990545.539522–2816795.050597, or −2001-12-03 00:57 to 3000-01-08 13:13. Bins follow the API’s Julian centuries, with 146,100 epochs each and one extra final endpoint. This covers all 7,305,001 epochs per body without extrapolating to the rest of civil 3000. Dates everywhere use the **proleptic Gregorian calendar in TT** with astronomical numbering (0000 = 1 BC). Before 1582 the mixed calendar in a Horizons header may label the same JD differently.

Residuals are **library minus reference** unless a check says otherwise. Longitudes and RA use shortest signed differences. RA is an angle, without cos δ or conversion to seconds of time. RMS is the square root of the mean square including bias. The worst case is the signed residual of greatest magnitude, with its own date for each column. A larger error can occur between samples. Counts and summed squares are pooled for combined rows. All primary planetary tables retain bending through the disk to match the public definition. Each planet’s expandable table also compares with the default reference using the Horizons disk convention. Distances are identical under either choice.

### Why some differences grow

- **Moon.** The mean geometric minus apparent longitude is +0.703″. In the two Julian centuries starting 1900 and 2000 this partly cancels the series’ −0.830″ geometric bias. An apparent-only comparison would hide that. For event checks use the apparent residual. For an orbit-series check use the geometric one. The declination control rotates the published λ and β with SOFA’s true obliquity, changing nothing else.
- **Planets.** SOFA `iauP06e` notes 4–6 allow several parameterizations of IAU 2006 and discuss agreement near the present. The library’s ψA, ωA and χA polynomials and the default SOFA Fukushima–Williams angles diverge thousands of years away. To isolate that difference, the probe rotates the same apparent ray using SOFA’s J2000 bias, `iauP06e` classical angles, mean obliquity and `iauNut00b`. Nutation in longitude cannot change β in this construction. For Jupiter the full-span β RMS falls from 1.500″ to 0.001504″. All eight classical-frame β RMS values are below 0.009″. The effect belongs to the frame comparison. A test that shares the library’s frame on both sides will largely miss it.
- **Longitude.** The separate SOFA 2000B minus 2006/2000A Δψ comparison grows from 0.000639″ RMS in the two modern centuries to 0.261″ over the domain. The planet control changes precession and nutation together, so its remaining longitude residual includes the packed positions and other implementation differences. It is not a measurement of compression alone.
- **Chiron.** The [Horizons manual](https://ssd.jpl.nasa.gov/horizons/manual.html) gives 1600–2500 for asteroid integration. The [library input](../../src/planets/chiron_data.cpp) spans JD TDB 2305447.5–2634166.5 (1600-01-01 to 2500-01-01). The fresh `2060;` responses and stored series both identify **JPL#171**. The public ID is 2002060. Since the object is absent from DE441, use Q45 and Q20 directly, with the same SOFA date rotation. Invert the library time bridge by four fixed-point steps and require a forward mismatch below 10⁻⁹ day. The five-day grid starts 1600-01-02. Four extra samples cover 1600-01-01 06:00 and the last three midnights through 2500-01-01. The first six hours allow for the emission time at the lower integration edge.
- **Seven hidden Chiron samples** drive the two-arcsecond extremes. Sending Q1 and Q20 through the reference’s bending and aberration reproduces Q45 within 0.0112 mas. Keeping bending on all paths instead brings the library’s longitude discrepancy to 4.44 mas RMS, worst 20.04 mas. Also substituting SOFA 2000B Δψ brings that RMS to 1.09 mas. The direct and control tables retain all 65,748 samples.

## Inputs and reproduction

- [JPL DE441 Linux binary](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), byte range 1019848688–1490189119, records 125225–182977. The supplied slice was created locally 2026-12-16 and matches the [2026-10-20 download record](../16-probes/DOWNLOADS.sha256). 470,340,432 bytes, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. Full DE441 runs from JD TDB −3100015.5 to 8000016.5. The supplied range is JD TDB 979984.5–2828080.5. The local records set the common reference span and cover the entire API domain with margins.
- [JPL header.441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/header.441), groups 1030, 1041 and 1050, [2026-12-03 archived copy with provenance line](../19-data-provenance/data-provenance-src/sources/planets/jpl-de441-header.441.txt), 22,883 bytes, SHA-256 `7b5b0a8cead72ee43ad54d1159b2e9a44d46634b4bde4b0ece02269bf36bb4d0`.
- [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), `sofa_c-20231011.zip` fetched 2026-12-17, 3,686,708 bytes, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. Local `libsofa_c.a`, 549,520 bytes, SHA-256 `26911b3abdd12ad16045cef0d9af4a8b726980cda53bdbd359676536146d50c2`. `t_sofa_c` passed before use. Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical Union Standards of Fundamental Astronomy.
- [Horizons API](https://ssd.jpl.nasa.gov/api/horizons.api), 23 data responses on 2026-12-17. [Exact URLs, sizes and hashes](#horizons-response-manifest) follow the tables. One discarded Chiron request with an oversized step returned only a parameter error. Its response is cached separately and contributes no data.

Run from the root with the supplied layout, clang++, Python 3 and NumPy. [run.sh](../23-probes/R/run.sh) runs the standalone tests, reuses cached responses, builds the two comparison programs with `tests/sources.sh` and produces the numerical section from the next heading onward. [fetch.py](../23-probes/R/fetch.py) spaces missing requests by at least 1.2 s, stores the unmodified text and URL, and never redownloads a cached table.

```bash
p="$TMPDIR/p23"  # The shared scratch root $TMPDIR contains p23/ and de441/.
bash _analysis/23-probes/R/run.sh "$p"
# Generated tables and all intermediate files are in "$p/R/".
```

## Horizons checks

Every cell reads **mean / RMS / worst @ TT date**. Q1 and Q45 are unsigned sky separations in mas. Δλ and Δβ are signed mas after rotating Q45. Δr is in metres. These rows use chain minus Horizons. ‘Disk’ counts hidden rays included in N.

### 1900 through 2100, every 10 days

| Target | N | Disk | Q1 (mas) | Q45 (mas) | Δr (m) |
| --- | --- | --- | --- | --- | --- |
| Moon | 7342 | 0 | 0.008333 / 0.009541 / 0.02427 @ 1901-10-03 | 0.008326 / 0.009537 / 0.0253 @ 1901-10-03 | 1.114e-05 / 0.002039 / -0.008893 @ 1918-10-14 |
| Sun | 7342 | 0 | 0.001476 / 0.001605 / 0.003451 @ 1901-09-13 | 0.00152 / 0.001664 / 0.004215 @ 1900-09-28 | -9.988e-05 / 0.006031 / 0.01994 @ 1901-10-03 |
| Mercury | 7342 | 1 | 0.001579 / 0.001736 / 0.00476 @ 1900-09-08 | 0.001608 / 0.00178 / 0.004734 @ 2077-09-19 | 0.0004349 / 0.4414 / -1.655 @ 1996-10-04 |
| Venus | 7342 | 0 | 0.001506 / 0.001644 / 0.003737 @ 1961-10-18 | 0.001537 / 0.001681 / 0.004088 @ 1901-10-23 | 0.003206 / 0.1617 / -0.5062 @ 1900-09-18 |
| Mars | 7342 | 0 | 0.001395 / 0.001502 / 0.003017 @ 1981-02-05 | 0.001415 / 0.001533 / 0.003831 @ 1959-10-29 | 0.0001596 / 0.1681 / 0.6263 @ 1999-01-12 |
| Jupiter | 7342 | 2 | 0.001352 / 0.001442 / 0.002609 @ 1923-09-18 | 0.001382 / 0.001505 / 0.01449 @ 1985-01-15 | -0.3027 / 0.3868 / -1.056 @ 1901-10-03 |
| Saturn | 7342 | 1 | 0.001357 / 0.001446 / 0.002517 @ 2096-08-30 | 0.001385 / 0.001484 / 0.002792 @ 1967-03-21 | -0.07088 / 0.3477 / -1.143 @ 1901-10-03 |
| Uranus | 7342 | 6 | 0.001343 / 0.001436 / 0.002548 @ 2093-08-16 | 0.001381 / 0.001479 / 0.003685 @ 1927-03-21 | -0.004125 / 0.3537 / -1.082 @ 1900-09-18 |
| Neptune | 7342 | 3 | 0.001347 / 0.001438 / 0.002531 @ 2012-08-21 | 0.001377 / 0.001486 / 0.01502 @ 2080-07-25 | -0.01284 / 0.3566 / 1.163 @ 1901-10-03 |
| Pluto | 7342 | 0 | 0.00135 / 0.001441 / 0.002518 @ 2092-02-13 | 0.001353 / 0.001454 / 0.002873 @ 1982-04-01 | 0.01336 / 0.3513 / 1.152 @ 1936-10-09 |

<details>
<summary>Apparent ecliptic components and the effect of keeping deflection inside the disk</summary>

| Target | N | Δλ (mas) | Δβ (mas) | Q45 separation if bending kept everywhere (mas) |
| --- | --- | --- | --- | --- |
| Moon | 7342 | -0.0008286 / 0.00948 / -0.02529 @ 1901-10-03 | 2.033e-05 / 0.001203 / -0.003566 @ 1938-11-18 | 0.008326 / 0.009537 / 0.0253 @ 1901-10-03 |
| Sun | 7342 | -0.0004813 / 0.001305 / -0.004101 @ 1900-09-28 | -1.583e-05 / 0.001033 / -0.00236 @ 2067-03-16 | 0.00152 / 0.001664 / 0.004215 @ 1900-09-28 |
| Mercury | 7342 | -0.0004547 / 0.001445 / -0.00465 @ 2077-09-19 | -1.599e-05 / 0.00104 / -0.002437 @ 1924-09-12 | 0.1585 / 13.45 / 1152 @ 1956-11-13 |
| Venus | 7342 | -0.00042 / 0.001318 / -0.003928 @ 2078-10-04 | 4.413e-06 / 0.001044 / 0.002365 @ 2074-11-04 | 0.001537 / 0.001681 / 0.004088 @ 1901-10-23 |
| Mars | 7342 | -0.0001965 / 0.001132 / -0.003207 @ 2060-02-01 | 1.554e-05 / 0.001035 / 0.003542 @ 1959-10-29 | 0.001415 / 0.001533 / 0.003831 @ 1959-10-29 |
| Jupiter | 7342 | -5.483e-05 / 0.00109 / -0.01406 @ 1985-01-15 | -1.097e-05 / 0.001038 / 0.005154 @ 1918-06-16 | 0.5239 / 32.4 / 2335 @ 2044-01-06 |
| Saturn | 7342 | -2.607e-05 / 0.001054 / -0.002688 @ 2080-01-27 | -1.562e-05 / 0.001046 / 0.002304 @ 1980-10-08 | 0.2347 / 19.99 / 1713 @ 1961-01-11 |
| Uranus | 7342 | -9.45e-06 / 0.001044 / -0.003488 @ 1927-03-21 | -4.319e-06 / 0.001048 / 0.003131 @ 1948-06-18 | 1.434 / 52.4 / 2133 @ 1947-06-14 |
| Neptune | 7342 | -1.115e-05 / 0.001063 / 0.01491 @ 2080-07-25 | 4.464e-06 / 0.001039 / -0.002327 @ 2028-10-06 | 0.3709 / 24.01 / 1986 @ 2084-08-03 |
| Pluto | 7342 | -8.507e-06 / 0.001053 / 0.002802 @ 1982-04-01 | -1.832e-05 / 0.001026 / 0.002352 @ 1978-08-30 | 0.001353 / 0.001454 / 0.002873 @ 1982-04-01 |

</details>

### Full local slice, every 157 days

| Target | N | Disk | Q1 (mas) | Q45 (mas) | Δr (m) |
| --- | --- | --- | --- | --- | --- |
| Moon | 11772 | 0 | 0.03224 / 0.04571 / 0.2052 @ -1691-09-25 | 0.03226 / 0.04572 / 0.2035 @ -1691-09-25 | -0.0005019 / 0.06139 / 0.2313 @ -1914-08-21 |
| Sun | 11772 | 0 | 0.002379 / 0.002803 / 0.008936 @ -1990-07-22 | 0.002413 / 0.002849 / 0.009385 @ -1647-07-30 | 0.01501 / 0.02643 / 0.09957 @ -1932-08-01 |
| Mercury | 11772 | 5 | 0.002854 / 0.003616 / 0.01457 @ -1598-07-31 | 0.002862 / 0.003618 / 0.01419 @ -1598-07-31 | -0.07674 / 1.522 / -8.398 @ -1895-07-21 |
| Venus | 11772 | 7 | 0.002516 / 0.003036 / 0.01048 @ -1479-08-25 | 0.002533 / 0.003059 / 0.01056 @ -1776-08-15 | 0.01147 / 0.559 / 2.481 @ -1966-08-17 |
| Mars | 11772 | 1 | 0.001805 / 0.002058 / 0.006907 @ -2014-01-20 | 0.001823 / 0.002079 / 0.006896 @ -1846-07-22 | 0.05612 / 0.5881 / 2.535 @ -1432-01-27 |
| Jupiter | 11772 | 5 | 0.001384 / 0.001486 / 0.003382 @ -0367-09-03 | 0.001411 / 0.001527 / 0.008488 @ -0626-11-26 | -0.3027 / 1.148 / -4.851 @ -1871-08-16 |
| Saturn | 11772 | 1 | 0.001363 / 0.001456 / 0.00286 @ -1447-01-10 | 0.00138 / 0.001482 / 0.003844 @ 0137-01-11 | -0.118 / 1.194 / -4.962 @ -2015-08-16 |
| Uranus | 11772 | 2 | 0.001353 / 0.001442 / 0.002783 @ -1683-01-15 | 0.001379 / 0.001482 / 0.008015 @ -1070-06-09 | -0.01146 / 1.218 / -5.405 @ -1871-08-16 |
| Neptune | 11772 | 0 | 0.001345 / 0.001437 / 0.002518 @ -0959-10-08 | 0.001377 / 0.001479 / 0.006697 @ 2986-01-31 | -0.01656 / 1.221 / 5.099 @ -1883-08-03 |
| Pluto | 11772 | 0 | 0.001349 / 0.00144 / 0.002544 @ -1824-01-18 | 0.001378 / 0.001478 / 0.003764 @ 2180-07-17 | 0.1203 / 1.212 / 5.304 @ -2015-08-16 |

<details>
<summary>Apparent ecliptic components and the effect of keeping deflection inside the disk</summary>

| Target | N | Δλ (mas) | Δβ (mas) | Q45 separation if bending kept everywhere (mas) |
| --- | --- | --- | --- | --- |
| Moon | 11772 | -0.0005659 / 0.0457 / -0.2035 @ -1691-09-25 | -1.196e-06 / 0.003139 / 0.01316 @ -0783-02-23 | 0.03226 / 0.04572 / 0.2035 @ -1691-09-25 |
| Sun | 11772 | -0.0004707 / 0.002649 / -0.009347 @ -1647-07-30 | 1.638e-06 / 0.001047 / -0.002337 @ 1343-03-12 | 0.002413 / 0.002849 / 0.009385 @ -1647-07-30 |
| Mercury | 11772 | -0.0004051 / 0.003448 / -0.01417 @ -1598-07-31 | -8.87e-06 / 0.001099 / -0.003664 @ -1939-09-15 | 0.4222 / 21.93 / 1438 @ -0720-10-06 |
| Venus | 11772 | -0.0004424 / 0.002876 / -0.01054 @ -1776-08-15 | 1.489e-05 / 0.001047 / -0.002974 @ -1183-05-21 | 0.5925 / 24.95 / 1516 @ 2729-06-19 |
| Mars | 11772 | -0.0002055 / 0.0018 / -0.006832 @ -1981-08-01 | -1.322e-05 / 0.001041 / -0.002474 @ -1601-02-21 | 0.1148 / 12.26 / 1330 @ 1265-10-26 |
| Jupiter | 11772 | -5.667e-05 / 0.001118 / -0.00719 @ 0287-11-28 | -1.249e-05 / 0.001041 / 0.005225 @ -0626-11-26 | 0.8067 / 39.45 / 2228 @ 2998-07-20 |
| Saturn | 11772 | -4.034e-05 / 0.001061 / -0.003839 @ 0137-01-11 | 8.084e-08 / 0.001036 / 0.002356 @ 1643-03-25 | 0.1743 / 18.76 / 2035 @ -1588-06-19 |
| Uranus | 11772 | -9.02e-06 / 0.001054 / -0.005831 @ -1070-06-09 | 2.762e-06 / 0.001042 / 0.005499 @ -1070-06-09 | 0.3038 / 23.2 / 1809 @ -0117-11-06 |
| Neptune | 11772 | -9.191e-06 / 0.001054 / 0.005073 @ 2986-01-31 | -5.184e-06 / 0.001037 / -0.004372 @ 2986-01-31 | 0.001377 / 0.001479 / 0.006697 @ 2986-01-31 |
| Pluto | 11772 | -1.681e-05 / 0.001074 / -0.003627 @ 2180-07-17 | -1.457e-05 / 0.001042 / 0.002397 @ 2079-07-12 | 0.001378 / 0.001478 / 0.003764 @ 2180-07-17 |

</details>

## Chiron by civil century

Library minus Horizons. Angular cells are in **mas**, distance in **km**. The first table uses Q45 and Q20 directly. The second uses Q1 and Q20 with the library’s disk convention. The 2000B column also substitutes SOFA’s 2000B Δψ. The final column checks the Q1 reduction with the Horizons disk convention against Q45. The last bin includes the upper endpoint.

| Start | N | Disk | Δλ (mas) | Δβ (mas) | Δr (km) |
| --- | --- | --- | --- | --- | --- |
| 1600 | 7306 | 0 | -0.2399 / 5.55 / -15.65 @ 1606-05-25 00:00 | 0.01546 / 0.2423 / 1.422 @ 1699-01-02 00:00 | 0.02257 / 9.041 / 39.07 @ 1644-09-02 00:00 |
| 1700 | 7305 | 2 | -0.527 / 20.42 / -1629 @ 1779-04-18 00:00 | -0.3064 / 25.95 / -2217 @ 1701-10-19 00:00 | 0.1718 / 9.801 / 39.07 @ 1763-02-01 00:00 |
| 1800 | 7305 | 1 | -0.2746 / 16.46 / -1400 @ 1847-10-24 00:00 | 0.2035 / 17.11 / 1462 @ 1847-10-24 00:00 | -0.1668 / 10.14 / -47.38 @ 1807-09-29 00:00 |
| 1900 | 7305 | 0 | -0.4579 / 1.213 / -5.231 @ 1942-02-13 00:00 | 0.008357 / 0.228 / 1.292 @ 1999-08-18 00:00 | 0.06939 / 10.17 / -53.1 @ 1962-10-26 00:00 |
| 2000 | 7305 | 0 | -0.005095 / 1.161 / -5.278 @ 2089-01-27 00:00 | -0.00978 / 0.2408 / 1.553 @ 2045-12-14 00:00 | -0.03847 / 9.972 / -48.84 @ 2046-01-18 00:00 |
| 2100 | 7304 | 1 | -0.02178 / 14.48 / -1230 @ 2147-10-26 00:00 | 0.2742 / 23.11 / 1975 @ 2147-10-26 00:00 | 0.123 / 10.84 / -69.25 @ 2117-11-22 00:00 |
| 2200 | 7305 | 1 | -0.02986 / 9.144 / -732.4 @ 2225-04-20 00:00 | 0.2083 / 18.35 / 1569 @ 2225-04-20 00:00 | 0.04681 / 10.69 / -69.92 @ 2272-12-19 00:00 |
| 2300 | 7305 | 1 | 0.5636 / 21.95 / -1809 @ 2341-10-24 00:00 | 0.03195 / 2.227 / 189.2 @ 2341-10-24 00:00 | 0.01971 / 9.814 / -60.17 @ 2337-01-13 00:00 |
| 2400 | 7308 | 1 | -0.5334 / 26.66 / -2138 @ 2464-04-21 00:00 | -0.08002 / 6.545 / -559.2 @ 2464-04-21 00:00 | -0.004123 / 10.88 / 56.57 @ 2420-02-27 00:00 |
| All | 65748 | 7 | -0.1696 / 15.66 / -2138 @ 2464-04-21 00:00 | 0.03838 / 14.47 / -2217 @ 1701-10-19 00:00 | 0.02709 / 10.16 / -69.92 @ 2272-12-19 00:00 |

| Start | N | Disk | Δλ, bending kept (mas) | Δβ, bending kept (mas) | Δλ, also 2000B (mas) | Q45 check (mas) |
| --- | --- | --- | --- | --- | --- | --- |
| 1600 | 7306 | 0 | -0.2399 / 5.55 / -15.65 @ 1606-05-25 00:00 | 0.01543 / 0.2423 / 1.421 @ 1699-01-02 00:00 | 0.05219 / 1.145 / -9.133 @ 1651-02-28 00:00 | 0.001882 / 0.002088 / 0.004809 @ 1691-03-30 00:00 |
| 1700 | 7305 | 2 | -0.2269 / 3.078 / -9.234 @ 1701-03-18 00:00 | 0.004102 / 0.2385 / -1.723 @ 1743-11-28 00:00 | 0.03398 / 1.044 / -5.96 @ 1798-03-24 00:00 | 0.001884 / 0.002089 / 0.004945 @ 1721-10-19 00:00 |
| 1800 | 7305 | 1 | -0.08324 / 1.606 / -6.226 @ 1897-05-09 00:00 | 0.003246 / 0.2423 / -1.647 @ 1890-12-27 00:00 | 0.02469 / 1.034 / -5.561 @ 1897-05-09 00:00 | 0.001876 / 0.002078 / 0.004706 @ 1868-07-10 00:00 |
| 1900 | 7305 | 0 | -0.4579 / 1.213 / -5.234 @ 1942-02-13 00:00 | 0.008373 / 0.228 / 1.293 @ 1999-08-18 00:00 | -0.03442 / 0.9575 / -4.062 @ 1945-03-04 00:00 | 0.00187 / 0.002076 / 0.004835 @ 1927-04-23 00:00 |
| 2000 | 7305 | 0 | -0.005082 / 1.161 / -5.278 @ 2089-01-27 00:00 | -0.009801 / 0.2409 / 1.551 @ 2045-12-14 00:00 | -0.01192 / 1.009 / -4.633 @ 2053-12-12 00:00 | 0.001863 / 0.002068 / 0.004844 @ 2048-01-23 00:00 |
| 2100 | 7304 | 1 | 0.1465 / 1.601 / 7.2 @ 2194-03-28 00:00 | 0.003982 / 0.2414 / 1.274 @ 2194-03-18 00:00 | 9.676e-05 / 0.9866 / 5.357 @ 2181-11-06 00:00 | 0.001866 / 0.002072 / 0.004745 @ 2158-08-24 00:00 |
| 2200 | 7305 | 1 | 0.07072 / 3.193 / 10.25 @ 2247-06-04 00:00 | -0.006088 / 0.2396 / 2.831 @ 2225-04-20 00:00 | 0.006721 / 1.151 / -6.263 @ 2201-04-01 00:00 | 0.001863 / 0.002068 / 0.004847 @ 2261-08-29 00:00 |
| 2300 | 7305 | 1 | 0.8125 / 5.804 / -13.46 @ 2388-04-20 00:00 | 0.006091 / 0.2464 / -1.954 @ 2337-01-08 00:00 | 0.001041 / 1.187 / 5.899 @ 2344-04-11 00:00 | 0.001883 / 0.002084 / 0.01114 @ 2320-04-17 00:00 |
| 2400 | 7308 | 1 | -0.2421 / 9.239 / 20.04 @ 2492-02-09 00:00 | -0.003442 / 0.2379 / -1.382 @ 2484-02-01 00:00 | 0.01269 / 1.22 / -6.642 @ 2491-12-31 00:00 | 0.001885 / 0.002088 / 0.004743 @ 2407-02-05 00:00 |
| All | 65748 | 7 | -0.02506 / 4.441 / 20.04 @ 2492-02-09 00:00 | 0.002432 / 0.2398 / 2.831 @ 2225-04-20 00:00 | 0.009453 / 1.085 / -9.133 @ 1651-02-28 00:00 | 0.001875 / 0.002079 / 0.01114 @ 2320-04-17 00:00 |

## Library results for the full domain

Angles are in **arcseconds** and distances in **km** from here on. Each cell gives **mean / RMS / signed worst @ TT date and time**. The Moon’s geometric row matches its position convention. The apparent row measures the gap to the direction of arrival. Planet rows keep bending behind the Sun. Solar β is internal.

### All 50 Julian centuries

| Body | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| Moon, geometric | 7305001 | -0.2789 / 1.489 / 9.039 @ -1865-07-16 18:03 | -5.33e-06 / 0.4154 / -1.741 @ -1845-03-20 23:55 | -10.47 / 10.59 / -17.48 @ -1575-12-26 16:13 |
| Moon, apparent | 7305001 | 0.4239 / 1.522 / 9.785 @ -1865-07-16 18:03 | -5.532e-06 / 0.4227 / -1.807 @ -1845-03-20 23:55 | -10.47 / 29.19 / -55.65 @ 1482-03-06 12:03 |
| Sun | 7305001 | 0.09561 / 1.584 / 8.018 @ -1938-05-10 12:32 | 0.01212 / 1.544 / 9.556 @ -1992-03-06 00:54 | -1480 / 4022 / -16638 @ -1940-09-07 12:32 |
| Mercury | 7305001 | 0.03861 / 0.2825 / 1.575 @ -1977-11-05 12:47 | -0.03992 / 1.499 / 8.553 @ -2000-04-01 18:57 | -0.001766 / 20.01 / -147.6 @ 2468-10-28 00:21 |
| Venus | 7305001 | 0.03863 / 0.286 / 1.816 @ -1958-09-24 00:40 | 0.01151 / 1.5 / 8.551 @ -2000-03-31 06:57 | -0.1011 / 12.44 / -71.67 @ 2937-12-15 13:05 |
| Mars | 7305001 | 0.05249 / 0.2908 / 2.047 @ -1958-07-19 00:40 | -0.009725 / 1.494 / -8.546 @ -2000-08-30 06:57 | -0.03984 / 18.3 / -119.1 @ -0802-11-11 18:05 |
| Jupiter | 7305001 | 0.04223 / 0.2799 / 1.448 @ -1940-08-25 12:32 | -0.02982 / 1.5 / 8.523 @ -1998-05-22 00:56 | 0.04853 / 58.88 / 297.4 @ 2924-01-20 13:04 |
| Saturn | 7305001 | 0.03819 / 0.2784 / 1.526 @ -1996-03-03 18:55 | -0.06089 / 1.5 / -8.455 @ -1993-10-01 12:54 | 0.293 / 62.67 / 436.1 @ -0740-10-27 23:48 |
| Uranus | 7305001 | 0.04144 / 0.278 / 1.364 @ -1977-04-01 00:47 | 0.01407 / 1.483 / -8.189 @ -1972-11-04 18:45 | -0.1906 / 98.06 / -403.3 @ -0808-12-20 18:07 |
| Neptune | 7305001 | 0.0347 / 0.275 / 1.369 @ -1996-09-11 00:55 | -0.02598 / 1.522 / -8.45 @ -1993-12-06 06:54 | 0.3734 / 119.4 / -357.8 @ 2418-06-26 00:18 |
| Pluto | 7305001 | 0.08764 / 0.4165 / 2.992 @ -1995-02-21 18:55 | 0.1781 / 1.515 / -8.113 @ -1966-12-09 06:43 | -0.2713 / 63.5 / -335.7 @ 1995-01-04 18:00 |

| Moon | N | RA (″) | Dec (″) |
| --- | --- | --- | --- |
| Geometric | 7305001 | -0.2719 / 1.848 / 10.69 @ -1892-07-14 00:13 | 0.003042 / 4.82 / -17.49 @ -1967-01-03 12:43 |
| Apparent | 7305001 | 0.431 / 1.879 / 11.45 @ -1892-07-14 00:13 | 0.003043 / 4.821 / -17.53 @ -1967-01-03 06:43 |
| True obliquity test, geometric | 7305001 | -0.2717 / 1.499 / 9.853 @ -1849-12-26 17:56 | 0.003223 / 0.5829 / -4.689 @ -1845-04-19 23:55 |

| Isolated angle | N | Δλ (″) |
| --- | --- | --- |
| Geometric − apparent Moon | 7305001 | 0.7028 / 0.7034 / 0.7628 @ -0868-11-18 12:24 |
| 2000B − 2006/2000A Δψ | 7305001 | 0.0003714 / 0.2611 / -0.9581 @ -1987-12-28 00:51 |

<details>
<summary>Planet control using SOFA’s classical P03 angles and 2000B</summary>

| Body | N | λ (″) | β (″) |
| --- | --- | --- | --- |
| Mercury | 7305001 | 0.000173 / 0.02967 / 0.3197 @ 2893-12-01 07:00 | 2.937e-06 / 0.008116 / 0.1001 @ 2967-03-03 01:09 |
| Venus | 7305001 | 0.000149 / 0.03894 / -0.5255 @ 2774-12-28 00:47 | 1.83e-05 / 0.007507 / -0.08891 @ -1313-01-31 14:42 |
| Mars | 7305001 | 5.506e-05 / 0.02393 / -0.3487 @ -0647-08-10 17:23 | 7.582e-06 / 0.003534 / 0.04832 @ 2445-09-06 06:19 |
| Jupiter | 7305001 | 1.588e-05 / 0.01625 / 0.09734 @ 2498-12-26 18:23 | 3.114e-06 / 0.001504 / 0.01622 @ -1183-12-05 13:59 |
| Saturn | 7305001 | 3.288e-05 / 0.008281 / -0.06838 @ -0503-11-18 22:46 | 4.053e-06 / 0.001466 / -0.01697 @ -1235-06-16 02:16 |
| Uranus | 7305001 | 1.072e-05 / 0.004951 / -0.02436 @ -1831-05-05 05:49 | -1.267e-05 / 0.0007764 / -0.01707 @ -0949-11-29 12:47 |
| Neptune | 7305001 | 2.553e-05 / 0.00358 / -0.01896 @ -0133-01-13 03:19 | 1.91e-05 / 0.0009672 / 0.01174 @ -1204-07-05 20:06 |
| Pluto | 7305001 | -3.049e-05 / 0.001924 / 0.01539 @ -1283-05-30 14:32 | 1.098e-05 / 0.0008608 / 0.01389 @ -0949-12-03 00:47 |

</details>

### Julian centuries starting 1900 and 2000

| Body | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| Moon, geometric | 292200 | -0.8299 / 1.142 / -4.846 @ 1936-10-30 05:59 | -0.0005884 / 0.3433 / 1.319 @ 2091-04-03 12:02 | -10.52 / 10.63 / -16.68 @ 1922-09-28 23:59 |
| Moon, apparent | 292200 | -0.1271 / 0.7923 / 4.763 @ 1984-02-16 12:00 | -0.0005773 / 0.3741 / 1.382 @ 2091-04-03 12:02 | -10.53 / 29.21 / -55.19 @ 2057-03-13 00:01 |
| Sun | 292200 | -0.183 / 0.6133 / -2.583 @ 2003-02-16 00:00 | -0.002692 / 0.2252 / -0.7537 @ 2082-11-25 18:02 | -0.1172 / 723.7 / -2192 @ 1912-01-28 17:59 |
| Mercury | 292200 | -5.301e-06 / 0.02813 / -0.1931 @ 1978-12-05 18:00 | -0.0001241 / 0.006561 / -0.04479 @ 1982-02-08 18:00 | -0.08597 / 19.09 / -116.2 @ 1970-06-28 00:00 |
| Venus | 292200 | -0.0002067 / 0.03794 / -0.3969 @ 2053-12-14 12:01 | -7.563e-05 / 0.007432 / -0.07522 @ 1918-02-12 23:59 | -0.11 / 11.57 / 50.34 @ 2097-11-07 12:02 |
| Mars | 292200 | -0.0003915 / 0.02305 / 0.2152 @ 1988-10-16 00:00 | -9.288e-05 / 0.003725 / 0.03219 @ 1986-07-26 18:00 | -0.1175 / 18.06 / -95.75 @ 1962-09-16 00:00 |
| Jupiter | 292200 | -0.0002067 / 0.01794 / 0.08914 @ 2069-10-07 12:01 | -6.22e-05 / 0.00142 / 0.006856 @ 1961-07-24 23:59 | -0.2575 / 65.62 / -246.1 @ 1999-09-13 18:00 |
| Saturn | 292200 | 4.626e-05 / 0.007565 / -0.05558 @ 1999-12-24 06:00 | 0.0001219 / 0.00157 / -0.005853 @ 1905-06-28 23:59 | 0.9505 / 61.09 / 396.4 @ 2001-04-27 18:00 |
| Uranus | 292200 | -0.0002702 / 0.007095 / -0.0191 @ 1982-06-08 12:00 | -9.63e-06 / 0.0007303 / -0.005399 @ 2026-05-22 18:00 | -1.959 / 139.5 / -360.7 @ 1954-12-07 05:59 |
| Neptune | 292200 | 1.291e-05 / 0.00337 / 0.01077 @ 2003-01-31 00:00 | 0.0002617 / 0.0009007 / 0.003342 @ 2086-08-08 12:02 | 5.375 / 113.9 / 283 @ 2012-03-24 12:00 |
| Pluto | 292200 | -0.0002128 / 0.002303 / -0.009873 @ 1972-10-25 06:00 | -2.558e-05 / 0.0009006 / -0.003472 @ 1981-11-05 06:00 | 1.188 / 76.41 / -335.7 @ 1995-01-04 18:00 |

| Moon | N | RA (″) | Dec (″) |
| --- | --- | --- | --- |
| Geometric | 292200 | -0.8411 / 1.568 / -6.262 @ 2080-12-28 06:02 | 0.006083 / 4.485 / -10.11 @ 2015-12-12 18:00 |
| Apparent | 292200 | -0.1383 / 1.329 / 5.739 @ 1987-06-10 18:00 | 0.006101 / 4.482 / -10.09 @ 2015-12-12 12:00 |
| True obliquity test, geometric | 292200 | -0.838 / 1.159 / -5.03 @ 1936-10-30 05:59 | 0.003936 / 0.4421 / -2.009 @ 2095-10-13 06:02 |

| Isolated angle | N | Δλ (″) |
| --- | --- | --- |
| Geometric − apparent Moon | 292200 | 0.7028 / 0.7034 / 0.7627 @ 2098-01-17 06:02 |
| 2000B − 2006/2000A Δψ | 292200 | -0.0002084 / 0.0006393 / -0.002803 @ 1990-11-05 06:00 |

<details>
<summary>Planet control using SOFA’s classical P03 angles and 2000B</summary>

| Body | N | λ (″) | β (″) |
| --- | --- | --- | --- |
| Mercury | 292200 | 0.000203 / 0.02813 / -0.1934 @ 1978-12-05 18:00 | -0.0001241 / 0.006561 / -0.04479 @ 1982-02-08 18:00 |
| Venus | 292200 | 1.607e-06 / 0.03794 / -0.3967 @ 2053-12-14 12:01 | -7.563e-05 / 0.007432 / -0.07522 @ 1918-02-12 23:59 |
| Mars | 292200 | -0.0001831 / 0.02305 / 0.2152 @ 1988-10-16 00:00 | -9.288e-05 / 0.003725 / 0.03219 @ 1986-07-26 18:00 |
| Jupiter | 292200 | 1.648e-06 / 0.01793 / 0.08826 @ 2069-10-12 00:01 | -6.219e-05 / 0.00142 / 0.006856 @ 1961-07-24 23:59 |
| Saturn | 292200 | 0.0002546 / 0.007533 / -0.05526 @ 1999-12-22 18:00 | 0.0001219 / 0.00157 / -0.005853 @ 1905-06-28 23:59 |
| Uranus | 292200 | -6.181e-05 / 0.007064 / 0.01853 @ 2038-12-05 12:00 | -9.636e-06 / 0.0007303 / -0.005399 @ 2026-05-22 18:00 |
| Neptune | 292200 | 0.0002213 / 0.003281 / 0.01104 @ 2003-01-31 00:00 | 0.0002617 / 0.0009007 / 0.003342 @ 2086-08-08 12:02 |
| Pluto | 292200 | -4.447e-06 / 0.002203 / 0.008202 @ 2000-12-27 00:00 | -2.564e-05 / 0.0009006 / -0.003472 @ 1981-11-05 06:00 |

</details>

## Library results by Julian century

The first column is the nominal start year in engine time. The 2900 bin includes the endpoint at +10 centuries. Times are TT rounded to the nearest minute. All cells retain the sign of the largest absolute residual.

Across the 1,850 primary component-by-century comparisons, the largest relative change in RMS from daily to six-hour sampling was 0.137%. This check excludes the alternate disk and frame controls.

### Moon, geometric

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.9715 / 2.069 / 8.152 @ -1905-08-22 06:18 | 0.002129 / 0.6025 / 1.646 @ -1931-09-05 00:29 | -10.39 / 10.52 / -17.19 @ -1956-12-05 18:39 |
| -1900 | 146100 | 2.945 / 3.341 / 9.039 @ -1865-07-16 18:03 | -0.0005983 / 0.5574 / -1.741 @ -1845-03-20 23:55 | -10.39 / 10.52 / -16.67 @ -1807-09-16 11:40 |
| -1800 | 146100 | -1.701 / 2.188 / -7.126 @ -1728-09-11 05:10 | -0.0007311 / 0.4608 / -1.344 @ -1785-06-06 23:32 | -10.41 / 10.54 / -17.46 @ -1789-09-29 05:33 |
| -1700 | 146100 | 0.4878 / 1.605 / 6.03 @ -1610-05-20 10:26 | 0.0002453 / 0.4074 / -1.317 @ -1642-03-28 10:38 | -10.4 / 10.52 / -16.97 @ -1648-08-31 16:40 |
| -1600 | 146100 | 0.2108 / 1.905 / -7.851 @ -1507-02-17 15:49 | -0.0008517 / 0.4111 / -1.325 @ -1600-01-15 10:22 | -10.4 / 10.52 / -17.48 @ -1575-12-26 16:13 |
| -1500 | 146100 | -2.476 / 2.73 / -7.323 @ -1488-09-30 09:42 | 0.001156 / 0.3861 / -1.271 @ -1407-12-04 15:14 | -10.42 / 10.55 / -16.62 @ -1471-08-26 03:36 |
| -1400 | 146100 | 0.6486 / 1.434 / 6.583 @ -1326-01-16 20:46 | -0.001774 / 0.3733 / 1.101 @ -1335-03-30 14:49 | -10.41 / 10.54 / -17.36 @ -1398-12-22 03:11 |
| -1300 | 146100 | -1.062 / 1.868 / -6.449 @ -1219-09-14 08:11 | 0.001311 / 0.3994 / 1.282 @ -1215-02-26 02:10 | -10.42 / 10.54 / -16.56 @ -1211-01-05 02:09 |
| -1200 | 146100 | -1.4 / 1.931 / -7.013 @ -1170-09-26 13:55 | -0.001584 / 0.4134 / -1.457 @ -1160-10-07 01:52 | -10.43 / 10.55 / -17.25 @ -1175-01-27 01:57 |
| -1100 | 146100 | 1.095 / 1.513 / 6.073 @ -1086-08-19 01:29 | 0.0001166 / 0.4388 / -1.353 @ -1043-01-09 19:16 | -10.42 / 10.54 / -16.54 @ -1018-12-22 13:08 |
| -1000 | 146100 | -1.266 / 1.738 / -5.88 @ -0941-02-07 00:45 | 0.001726 / 0.4757 / -1.668 @ -0921-11-06 00:39 | -10.43 / 10.56 / -16.36 @ -0980-02-02 18:57 |
| -900 | 146100 | -0.1248 / 1.418 / -5.864 @ -0886-11-09 06:29 | -0.001816 / 0.467 / -1.302 @ -0849-03-19 18:18 | -10.43 / 10.55 / -17.22 @ -0804-01-08 18:06 |
| -800 | 146100 | 0.746 / 1.296 / 5.855 @ -0790-09-02 18:02 | 0.001039 / 0.4936 / 1.46 @ -0714-09-19 17:41 | -10.43 / 10.55 / -16.67 @ -0710-09-16 11:40 |
| -700 | 146100 | -1.106 / 1.489 / -6.121 @ -0649-08-31 23:24 | -0.0001544 / 0.4942 / 1.528 @ -0660-11-16 05:26 | -10.44 / 10.56 / -16.69 @ -0641-07-12 17:21 |
| -600 | 146100 | 0.9423 / 1.478 / 5.474 @ -0504-07-07 04:47 | 0.001127 / 0.494 / -1.452 @ -0521-01-03 04:51 | -10.44 / 10.56 / -16.77 @ -0515-09-22 10:49 |
| -500 | 146100 | 0.7447 / 1.235 / 5.009 @ -0494-02-06 04:44 | -0.0006454 / 0.5046 / -1.498 @ -0417-10-18 22:22 | -10.44 / 10.56 / -16.45 @ -0459-01-06 16:34 |
| -400 | 146100 | 0.1123 / 1.125 / -5.382 @ -0356-03-23 10:07 | 4.408e-06 / 0.4965 / -1.567 @ -0399-10-29 04:17 | -10.45 / 10.56 / -16.44 @ -0347-09-25 22:04 |
| -300 | 146100 | 1.8 / 2.012 / 6.892 @ -0211-01-27 15:34 | 0.00134 / 0.519 / 1.439 @ -0267-03-23 03:46 | -10.44 / 10.56 / -16.24 @ -0246-01-23 03:42 |
| -200 | 146100 | 0.8862 / 1.329 / 6.543 @ -0175-02-19 03:27 | -0.003098 / 0.5104 / -1.452 @ -0117-10-04 03:16 | -10.46 / 10.58 / -17.05 @ -0152-10-01 21:23 |
| -100 | 146100 | 1.007 / 1.398 / 5.659 @ -0042-09-02 03:02 | 0.001773 / 0.5084 / -1.497 @ -0081-10-27 03:09 | -10.45 / 10.57 / -16.47 @ -0096-01-17 09:12 |
| 0 | 146100 | 1.533 / 1.762 / 5.882 @ 0063-07-13 20:45 | -0.0003722 / 0.5105 / -1.42 @ 0022-06-14 14:52 | -10.45 / 10.57 / -16.89 @ 0043-10-07 14:48 |
| 100 | 146100 | 0.3858 / 0.9485 / 4.549 @ 0106-12-26 08:38 | -0.0003717 / 0.4926 / -1.488 @ 0123-11-21 08:35 | -10.47 / 10.59 / -16.68 @ 0108-08-31 20:37 |
| 200 | 146100 | 0.563 / 1.012 / 4.989 @ 0274-12-29 20:11 | -8.633e-05 / 0.4797 / -1.389 @ 0205-01-22 02:22 | -10.46 / 10.58 / -17.32 @ 0240-01-24 02:17 |
| 300 | 146100 | 0.4281 / 0.9886 / 5.751 @ 0311-01-21 20:05 | -0.0003585 / 0.4678 / 1.346 @ 0329-08-18 20:02 | -10.46 / 10.58 / -15.97 @ 0378-03-08 07:54 |
| 400 | 146100 | -0.2869 / 0.8682 / -4.161 @ 0493-03-02 13:35 | 0.0004178 / 0.4605 / -1.524 @ 0477-11-09 07:38 | -10.48 / 10.59 / -16.61 @ 0462-02-28 19:40 |
| 500 | 146100 | -0.03068 / 0.8064 / 4.95 @ 0550-02-19 07:26 | -0.001906 / 0.444 / -1.391 @ 0534-01-13 13:29 | -10.47 / 10.59 / -16.54 @ 0573-03-13 07:22 |
| 600 | 146100 | -0.3844 / 0.9363 / -5.265 @ 0688-03-08 13:04 | 0.001791 / 0.4482 / -1.552 @ 0680-11-16 01:05 | -10.48 / 10.59 / -16.34 @ 0621-02-13 01:15 |
| 700 | 146100 | -0.6575 / 1.045 / -4.483 @ 0799-11-06 18:48 | 0.0002566 / 0.4306 / 1.286 @ 0736-09-19 00:57 | -10.48 / 10.6 / -16.4 @ 0798-02-07 12:48 |
| 800 | 146100 | -0.5799 / 1.015 / -4.858 @ 0892-10-14 18:36 | -0.0007843 / 0.417 / 1.293 @ 0886-09-11 06:37 | -10.48 / 10.59 / -16.84 @ 0833-02-09 18:44 |
| 900 | 146100 | -1.04 / 1.328 / -5.171 @ 0976-10-31 12:27 | 0.001228 / 0.4129 / -1.298 @ 0948-02-01 18:30 | -10.49 / 10.61 / -16.18 @ 0936-03-22 12:32 |
| 1000 | 146100 | -1.317 / 1.53 / -5.166 @ 1087-10-21 12:18 | -0.0002868 / 0.3745 / -1.373 @ 1034-11-05 18:22 | -10.49 / 10.6 / -16.47 @ 1087-10-23 00:18 |
| 1100 | 146100 | -1.353 / 1.576 / -5.668 @ 1174-02-07 18:13 | 0.000737 / 0.3768 / -1.178 @ 1173-07-17 12:13 | -10.49 / 10.61 / -16.15 @ 1122-10-26 12:16 |
| 1200 | 146100 | -1.497 / 1.716 / -5.921 @ 1281-03-27 06:08 | -0.001467 / 0.3469 / -1.202 @ 1238-12-01 06:09 | -10.5 / 10.62 / -16.41 @ 1259-10-04 00:09 |
| 1300 | 146100 | -1.344 / 1.56 / -5.631 @ 1309-11-27 06:07 | 0.001635 / 0.3455 / -1.209 @ 1356-02-24 06:05 | -10.49 / 10.61 / -16.83 @ 1391-02-25 06:05 |
| 1400 | 146100 | -1.088 / 1.339 / -5.77 @ 1450-10-31 00:03 | -0.0007008 / 0.3511 / 1.288 @ 1432-04-04 06:04 | -10.5 / 10.62 / -16.37 @ 1485-11-04 00:02 |
| 1500 | 146100 | -1.003 / 1.282 / -4.271 @ 1527-07-25 00:02 | -0.001147 / 0.3372 / 1.234 @ 1581-02-13 00:01 | -10.51 / 10.62 / -16 @ 1577-03-12 06:01 |
| 1600 | 146100 | -0.85 / 1.145 / -4.571 @ 1644-04-05 12:00 | 0.001789 / 0.3525 / -1.325 @ 1638-01-29 00:00 | -10.5 / 10.61 / -16.84 @ 1680-11-08 23:59 |
| 1700 | 146100 | -0.6202 / 0.982 / -4.173 @ 1764-11-24 17:59 | -0.001707 / 0.3526 / -1.181 @ 1731-08-01 17:59 | -10.52 / 10.64 / -16.63 @ 1745-10-03 11:59 |
| 1800 | 146100 | -0.7281 / 1.061 / -4.888 @ 1839-04-12 05:59 | 0.0003144 / 0.3465 / -1.287 @ 1842-02-24 11:59 | -10.51 / 10.62 / -16.93 @ 1877-01-26 17:59 |
| 1900 | 146100 | -0.7806 / 1.103 / -4.846 @ 1936-10-30 05:59 | -0.00034 / 0.347 / 1.255 @ 1990-04-19 18:00 | -10.51 / 10.62 / -16.68 @ 1922-09-28 23:59 |
| 2000 | 146100 | -0.8792 / 1.18 / -4.409 @ 2043-11-18 06:00 | -0.0008367 / 0.3397 / 1.319 @ 2091-04-03 12:02 | -10.53 / 10.65 / -16.47 @ 2099-03-04 18:02 |
| 2100 | 146100 | -1.111 / 1.373 / -5.31 @ 2127-12-05 00:03 | 0.0004908 / 0.3195 / 1.347 @ 2193-04-25 12:06 | -10.52 / 10.64 / -16.41 @ 2147-09-17 00:04 |
| 2200 | 146100 | -1.019 / 1.281 / -4.826 @ 2238-11-24 00:08 | -0.0005354 / 0.3202 / -1.099 @ 2280-02-01 00:10 | -10.52 / 10.63 / -16.76 @ 2267-09-27 00:09 |
| 2300 | 146100 | -1.047 / 1.325 / -5.755 @ 2325-04-11 06:12 | 0.001529 / 0.2931 / -1.226 @ 2382-02-28 06:15 | -10.53 / 10.65 / -16.72 @ 2303-10-19 18:11 |
| 2400 | 146100 | -1.07 / 1.328 / -4.999 @ 2460-12-29 18:21 | -0.0008013 / 0.2713 / 1.026 @ 2476-03-20 18:22 | -10.53 / 10.64 / -16.67 @ 2408-08-30 00:17 |
| 2500 | 146100 | -0.8685 / 1.168 / -4.502 @ 2508-12-24 18:24 | 0.0008171 / 0.2602 / 1.185 @ 2577-03-05 12:29 | -10.54 / 10.65 / -15.93 @ 2591-04-07 00:30 |
| 2600 | 146100 | -0.6837 / 1.029 / -4.966 @ 2601-12-03 12:31 | -0.0002394 / 0.2354 / 1.094 @ 2612-03-08 12:32 | -10.54 / 10.65 / -16.46 @ 2633-08-18 18:34 |
| 2700 | 146100 | -0.3962 / 0.8738 / 3.964 @ 2746-11-07 18:44 | -0.0003478 / 0.2365 / 1.003 @ 2745-03-10 00:44 | -10.54 / 10.65 / -16.45 @ 2789-09-19 18:49 |
| 2800 | 146100 | -0.2024 / 0.8386 / -4.097 @ 2822-06-10 18:52 | 0.001357 / 0.246 / 1.018 @ 2884-11-24 18:59 | -10.55 / 10.67 / -16.44 @ 2896-11-04 19:00 |
| 2900 | 146101 | 0.5192 / 0.9551 / 4.549 @ 2992-02-08 07:12 | -0.001055 / 0.2695 / 1.112 @ 2980-10-16 01:10 | -10.54 / 10.65 / -16.42 @ 2966-09-14 07:09 |

#### Moon, geometric equatorial coordinates

| Start | N | RA (″) | Dec (″) |
| --- | --- | --- | --- |
| -2000 | 146100 | 0.8309 / 2.443 / 8.679 @ -1910-07-02 18:20 | -0.006719 / 6.617 / -17.49 @ -1967-01-03 12:43 |
| -1900 | 146100 | 2.809 / 3.503 / 10.69 @ -1892-07-14 00:13 | -0.004619 / 6.712 / 17.04 @ -1856-07-03 05:59 |
| -1800 | 146100 | -1.764 / 2.582 / -8.988 @ -1747-12-21 23:17 | 0.003527 / 6.399 / -16.41 @ -1801-12-20 17:38 |
| -1700 | 146100 | 0.4278 / 2.003 / -7.908 @ -1689-01-05 10:55 | -0.001666 / 5.898 / -16.17 @ -1652-12-24 10:41 |
| -1600 | 146100 | 0.1587 / 2.262 / -9.401 @ -1504-06-11 21:48 | -0.005454 / 6.104 / 15.69 @ -1577-12-21 10:14 |
| -1500 | 146100 | -2.479 / 2.962 / -9.616 @ -1467-01-12 03:35 | 0.008198 / 5.618 / -15.17 @ -1465-01-07 15:34 |
| -1400 | 146100 | 0.6391 / 1.822 / 7.431 @ -1327-12-18 20:46 | 0.001048 / 5.388 / 14.59 @ -1390-01-04 09:08 |
| -1300 | 146100 | -1.042 / 2.17 / -8.658 @ -1224-01-13 02:13 | 0.002633 / 5.562 / -14.35 @ -1298-12-15 02:37 |
| -1200 | 146100 | -1.365 / 2.195 / -8.172 @ -1169-12-10 19:55 | 0.002618 / 5.077 / 13.78 @ -1149-06-23 19:49 |
| -1100 | 146100 | 1.117 / 1.87 / 6.893 @ -1073-07-11 07:25 | 0.00931 / 5.049 / 13.47 @ -1018-01-03 13:08 |
| -1000 | 146100 | -1.206 / 2.004 / -7.428 @ -0927-12-07 12:41 | 0.003409 / 5.01 / -12.97 @ -0963-12-31 12:51 |
| -900 | 146100 | -0.07615 / 1.764 / -6.996 @ -0886-11-09 06:29 | -0.002771 / 4.75 / 12.68 @ -0870-12-11 18:24 |
| -800 | 146100 | 0.7854 / 1.69 / 6.55 @ -0787-06-13 06:01 | 0.01737 / 4.848 / -12.46 @ -0777-12-17 17:58 |
| -700 | 146100 | -1.046 / 1.775 / -7.267 @ -0611-12-24 11:14 | -0.006179 / 4.632 / -12.04 @ -0684-12-11 17:33 |
| -600 | 146100 | 0.9914 / 1.838 / 7.092 @ -0506-04-04 16:47 | 0.002471 / 4.556 / -11.93 @ -0591-12-31 17:08 |
| -500 | 146100 | 0.8029 / 1.647 / 6.703 @ -0494-02-05 10:44 | 0.004496 / 4.686 / 11.55 @ -0497-01-08 04:45 |
| -400 | 146100 | 0.1671 / 1.547 / 6.479 @ -0301-06-12 09:54 | -0.001647 / 4.501 / -11.1 @ -0312-12-10 21:56 |
| -300 | 146100 | 1.849 / 2.308 / 8.269 @ -0208-04-24 09:34 | -0.0001839 / 4.481 / -11.05 @ -0219-12-30 21:36 |
| -200 | 146100 | 0.9481 / 1.727 / 6.944 @ -0172-06-13 03:26 | 0.00355 / 4.506 / -10.75 @ -0200-12-31 15:32 |
| -100 | 146100 | 1.056 / 1.802 / 6.878 @ -0023-11-26 14:59 | 0.005982 / 4.497 / -10.51 @ -0069-01-04 03:07 |
| 0 | 146100 | 1.57 / 2.087 / 7.693 @ 0063-07-13 20:45 | -0.0008934 / 4.496 / 10.32 @ 0024-05-26 08:51 |
| 100 | 146100 | 0.4268 / 1.439 / 6.006 @ 0110-05-19 02:37 | 0.008708 / 4.413 / -10.17 @ 0135-12-21 14:33 |
| 200 | 146100 | 0.6011 / 1.503 / 6.318 @ 0274-12-29 08:11 | 0.005579 / 4.452 / -10.14 @ 0228-12-15 02:18 |
| 300 | 146100 | 0.4595 / 1.471 / 7.009 @ 0314-05-16 14:05 | 0.003938 / 4.507 / -10.2 @ 0322-01-04 14:03 |
| 400 | 146100 | -0.2586 / 1.395 / -4.988 @ 0499-07-11 01:34 | 0.008618 / 4.465 / 10.11 @ 0462-03-10 19:40 |
| 500 | 146100 | -0.003665 / 1.349 / 5.471 @ 0535-12-11 13:28 | 0.005208 / 4.416 / 10.15 @ 0573-09-22 07:22 |
| 600 | 146100 | -0.3535 / 1.415 / -6.211 @ 0688-03-08 07:04 | -0.00051 / 4.462 / 10.21 @ 0666-03-07 07:08 |
| 700 | 146100 | -0.6343 / 1.53 / -5.556 @ 0795-03-26 12:49 | 0.003198 / 4.532 / -10.45 @ 0759-03-14 18:54 |
| 800 | 146100 | -0.5718 / 1.478 / -5.793 @ 0871-12-21 06:39 | 0.00629 / 4.459 / 10.39 @ 0852-03-20 12:41 |
| 900 | 146100 | -1.026 / 1.707 / -6.208 @ 0982-02-14 06:27 | -0.0003213 / 4.434 / 10.38 @ 0963-10-02 18:29 |
| 1000 | 146100 | -1.308 / 1.886 / -6.078 @ 1038-02-26 00:22 | 0.001274 / 4.505 / 10.45 @ 1019-09-15 00:23 |
| 1100 | 146100 | -1.349 / 1.911 / -6.334 @ 1129-08-09 06:15 | 0.003896 / 4.516 / 10.37 @ 1113-03-19 18:16 |
| 1200 | 146100 | -1.496 / 2.038 / -7.147 @ 1262-01-01 00:09 | -0.003291 / 4.488 / -10.29 @ 1299-03-17 06:07 |
| 1300 | 146100 | -1.344 / 1.901 / -6.483 @ 1309-11-27 00:07 | 0.008271 / 4.442 / 10.29 @ 1392-03-23 18:04 |
| 1400 | 146100 | -1.076 / 1.705 / -7.102 @ 1447-07-08 12:03 | 0.007113 / 4.485 / 10.27 @ 1466-09-26 06:03 |
| 1500 | 146100 | -1.007 / 1.703 / -5.874 @ 1522-12-15 06:02 | 0.001584 / 4.533 / 10.27 @ 1559-09-18 18:01 |
| 1600 | 146100 | -0.8572 / 1.563 / -6.384 @ 1615-07-11 18:01 | 0.006624 / 4.452 / 10.26 @ 1653-03-22 12:00 |
| 1700 | 146100 | -0.6207 / 1.452 / -5.203 @ 1708-04-27 05:59 | 0.009345 / 4.431 / -10.03 @ 1764-09-18 17:59 |
| 1800 | 146100 | -0.7391 / 1.525 / -5.719 @ 1820-01-16 17:59 | 0.004939 / 4.496 / 10.06 @ 1820-09-16 05:59 |
| 1900 | 146100 | -0.7877 / 1.537 / -5.852 @ 1969-07-01 06:00 | 0.006576 / 4.515 / -10.01 @ 1913-09-23 11:59 |
| 2000 | 146100 | -0.8946 / 1.598 / -6.262 @ 2080-12-28 06:02 | 0.005589 / 4.456 / -10.11 @ 2015-12-12 18:00 |
| 2100 | 146100 | -1.121 / 1.742 / -6.146 @ 2136-07-14 18:04 | 0.001825 / 4.434 / -10.04 @ 2164-12-15 00:05 |
| 2200 | 146100 | -1.014 / 1.648 / -6.11 @ 2237-04-26 06:08 | -0.00135 / 4.518 / -10.09 @ 2219-12-09 18:07 |
| 2300 | 146100 | -1.06 / 1.722 / -6.692 @ 2325-03-13 06:12 | 0.008361 / 4.511 / -10.06 @ 2387-12-13 00:16 |
| 2400 | 146100 | -1.078 / 1.687 / -6.063 @ 2405-04-29 06:17 | -0.001369 / 4.458 / 10.21 @ 2462-12-08 12:21 |
| 2500 | 146100 | -0.8698 / 1.566 / -6.582 @ 2508-12-25 00:24 | 0.00136 / 4.45 / -10.12 @ 2518-12-05 18:25 |
| 2600 | 146100 | -0.6905 / 1.481 / -6.174 @ 2602-01-01 18:31 | 0.004764 / 4.491 / -10.16 @ 2630-01-04 06:34 |
| 2700 | 146100 | -0.4045 / 1.36 / -5.643 @ 2712-12-22 06:41 | 0.001124 / 4.528 / -10.24 @ 2722-12-02 06:42 |
| 2800 | 146100 | -0.2106 / 1.335 / -5.617 @ 2824-01-09 06:52 | 0.0006465 / 4.439 / 10.2 @ 2815-12-08 18:51 |
| 2900 | 146101 | 0.5202 / 1.414 / 5.755 @ 2993-03-31 13:12 | 0.009643 / 4.441 / -10.35 @ 2908-12-15 07:02 |

### Moon, apparent

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 1.674 / 2.479 / 8.882 @ -1905-08-22 06:18 | 0.002112 / 0.6073 / 1.607 @ -1993-09-28 12:54 | -10.4 / 29.17 / -55.42 @ -1969-02-03 00:44 |
| -1900 | 146100 | 3.648 / 3.976 / 9.785 @ -1865-07-16 18:03 | -0.0006223 / 0.5753 / -1.807 @ -1845-03-20 23:55 | -10.39 / 29.17 / -54.4 @ -1810-01-17 05:41 |
| -1800 | 146100 | -0.9981 / 1.698 / -6.368 @ -1728-09-11 05:10 | -0.0007053 / 0.4547 / -1.364 @ -1785-06-06 17:32 | -10.41 / 29.17 / -55.07 @ -1774-02-08 23:27 |
| -1700 | 146100 | 1.191 / 1.937 / 6.781 @ -1610-05-20 10:26 | 0.000244 / 0.4185 / -1.385 @ -1642-03-28 10:38 | -10.4 / 29.16 / -54.4 @ -1606-02-12 10:25 |
| -1600 | 146100 | 0.9136 / 2.101 / -7.103 @ -1507-02-17 15:49 | -0.0008659 / 0.4232 / -1.392 @ -1600-01-15 10:22 | -10.4 / 29.16 / -54.48 @ -1588-02-23 22:18 |
| -1500 | 146100 | -1.773 / 2.11 / -6.562 @ -1488-09-30 09:42 | 0.001177 / 0.3737 / -1.21 @ -1407-12-04 15:14 | -10.43 / 29.17 / -54.91 @ -1411-02-17 03:15 |
| -1400 | 146100 | 1.352 / 1.862 / 7.344 @ -1326-01-16 20:46 | -0.001787 / 0.3875 / 1.14 @ -1335-03-30 14:49 | -10.43 / 29.17 / -55 @ -1307-12-30 08:40 |
| -1300 | 146100 | -0.3587 / 1.578 / -5.705 @ -1224-01-13 02:13 | 0.001293 / 0.3983 / -1.258 @ -1283-12-13 14:32 | -10.42 / 29.18 / -54.77 @ -1217-02-05 02:10 |
| -1200 | 146100 | -0.6976 / 1.502 / -6.253 @ -1170-09-26 13:55 | -0.001549 / 0.4039 / -1.388 @ -1160-10-07 01:52 | -10.43 / 29.18 / -54.63 @ -1199-02-15 08:05 |
| -1100 | 146100 | 1.798 / 2.083 / 6.817 @ -1086-08-19 01:29 | 0.0001142 / 0.4505 / -1.416 @ -1043-01-09 19:16 | -10.42 / 29.17 / -54.95 @ -1013-03-02 07:07 |
| -1000 | 146100 | -0.5629 / 1.317 / -5.128 @ -0941-02-07 00:45 | 0.00169 / 0.4679 / -1.604 @ -0921-11-05 18:39 | -10.43 / 29.18 / -54.79 @ -0925-01-20 00:40 |
| -900 | 146100 | 0.578 / 1.526 / 6.213 @ -0804-01-10 12:06 | -0.001793 / 0.4672 / -1.309 @ -0839-02-05 00:16 | -10.43 / 29.17 / -55.33 @ -0818-03-08 06:10 |
| -800 | 146100 | 1.449 / 1.796 / 6.586 @ -0790-09-02 18:02 | 0.001055 / 0.5006 / 1.408 @ -0714-09-19 17:41 | -10.44 / 29.17 / -55.06 @ -0731-01-05 17:46 |
| -700 | 146100 | -0.4029 / 1.07 / -5.362 @ -0649-08-31 23:24 | -0.0001804 / 0.4867 / 1.459 @ -0660-11-16 05:26 | -10.45 / 29.18 / -54.21 @ -0695-01-28 17:36 |
| -600 | 146100 | 1.645 / 2 / 6.225 @ -0504-07-07 04:47 | 0.001136 / 0.5013 / -1.519 @ -0521-01-03 10:51 | -10.44 / 29.18 / -54.66 @ -0527-01-31 22:52 |
| -500 | 146100 | 1.448 / 1.751 / 5.76 @ -0494-02-06 04:44 | -0.0006389 / 0.5087 / -1.432 @ -0417-10-18 22:22 | -10.45 / 29.19 / -54.36 @ -0491-02-23 22:43 |
| -400 | 146100 | 0.8151 / 1.383 / 5.08 @ -0304-01-20 09:54 | -1.634e-05 / 0.4938 / -1.502 @ -0399-10-29 04:17 | -10.45 / 29.19 / -55.47 @ -0332-02-06 22:01 |
| -300 | 146100 | 2.503 / 2.661 / 7.654 @ -0211-01-27 15:34 | 0.001361 / 0.5278 / -1.456 @ -0204-12-29 21:33 | -10.44 / 29.18 / -54.31 @ -0296-02-29 15:53 |
| -200 | 146100 | 1.589 / 1.874 / 7.304 @ -0175-02-19 03:27 | -0.003087 / 0.5117 / -1.383 @ -0117-10-04 03:16 | -10.46 / 29.19 / -54.68 @ -0155-02-01 09:23 |
| -100 | 146100 | 1.71 / 1.967 / 6.409 @ -0042-09-02 03:02 | 0.001735 / 0.5093 / -1.429 @ -0081-10-27 03:09 | -10.47 / 29.18 / -54.15 @ -0032-03-23 21:01 |
| 0 | 146100 | 2.236 / 2.4 / 6.634 @ 0063-07-13 20:45 | -0.0003594 / 0.5182 / -1.471 @ 0022-06-14 14:52 | -10.46 / 29.18 / -54.63 @ 0031-02-16 08:50 |
| 100 | 146100 | 1.089 / 1.392 / 5.309 @ 0106-12-26 08:38 | -0.0003418 / 0.4909 / -1.425 @ 0123-11-21 08:35 | -10.47 / 29.19 / -54.49 @ 0138-04-04 08:33 |
| 200 | 146100 | 1.266 / 1.519 / 5.75 @ 0274-12-29 20:11 | -0.0001137 / 0.4816 / -1.458 @ 0205-01-22 02:22 | -10.47 / 29.19 / -55.11 @ 0225-02-03 02:19 |
| 300 | 146100 | 1.131 / 1.44 / 6.512 @ 0311-01-21 20:05 | -0.0003652 / 0.4721 / -1.351 @ 0355-01-15 07:58 | -10.46 / 29.19 / -54.98 @ 0331-02-02 08:02 |
| 400 | 146100 | 0.4159 / 0.9177 / 4.828 @ 0444-08-02 01:43 | 0.0004402 / 0.4556 / -1.458 @ 0477-11-09 07:38 | -10.47 / 29.19 / -54.91 @ 0420-02-09 01:47 |
| 500 | 146100 | 0.6722 / 1.05 / 5.707 @ 0550-02-19 07:26 | -0.001922 / 0.4464 / -1.334 @ 0534-01-13 13:29 | -10.48 / 29.2 / -54.57 @ 0526-02-07 07:30 |
| 600 | 146100 | 0.3184 / 0.914 / 4.7 @ 0647-08-11 07:10 | 0.001794 / 0.4472 / -1.484 @ 0680-11-16 01:05 | -10.49 / 29.2 / -54.93 @ 0624-03-06 01:14 |
| 700 | 146100 | 0.04531 / 0.8165 / 3.904 @ 0728-09-15 06:58 | 0.0002748 / 0.4264 / -1.279 @ 0745-01-26 00:56 | -10.48 / 29.19 / -54.83 @ 0712-02-23 07:01 |
| 800 | 146100 | 0.123 / 0.8455 / 4.622 @ 0868-01-17 06:39 | -0.0008129 / 0.4207 / 1.231 @ 0886-09-11 06:37 | -10.48 / 29.19 / -55.17 @ 0819-04-10 06:46 |
| 900 | 146100 | -0.3373 / 0.8931 / -4.413 @ 0976-10-31 12:27 | 0.001227 / 0.4112 / -1.366 @ 0948-02-01 18:30 | -10.5 / 29.2 / -54.61 @ 0907-02-28 00:35 |
| 1000 | 146100 | -0.6144 / 0.9892 / -4.406 @ 1087-10-21 12:18 | -0.0002497 / 0.3779 / 1.427 @ 1042-03-24 06:21 | -10.48 / 29.19 / -54.6 @ 1083-02-03 06:18 |
| 1100 | 146100 | -0.6501 / 1.034 / -4.929 @ 1174-02-07 18:13 | 0.0007148 / 0.3841 / -1.238 @ 1173-07-17 12:13 | -10.49 / 29.2 / -54.55 @ 1119-02-26 06:16 |
| 1200 | 146100 | -0.7943 / 1.15 / -5.169 @ 1281-03-27 06:08 | -0.001488 / 0.354 / 1.146 @ 1264-03-31 00:08 | -10.51 / 29.21 / -54.68 @ 1287-02-28 12:08 |
| 1300 | 146100 | -0.6416 / 1.015 / -4.871 @ 1309-11-27 06:07 | 0.001665 / 0.3608 / -1.278 @ 1356-02-24 06:05 | -10.5 / 29.2 / -54.9 @ 1305-03-12 00:07 |
| 1400 | 146100 | -0.3847 / 0.8686 / -5.01 @ 1450-10-31 00:03 | -0.0007053 / 0.3679 / 1.349 @ 1432-04-04 06:04 | -10.5 / 29.19 / -55.65 @ 1482-03-06 12:03 |
| 1500 | 146100 | -0.3002 / 0.8514 / 4.603 @ 1595-09-06 00:01 | -0.001161 / 0.358 / 1.303 @ 1581-02-13 00:01 | -10.51 / 29.2 / -54.98 @ 1500-03-18 00:02 |
| 1600 | 146100 | -0.1472 / 0.7822 / 3.921 @ 1691-07-25 23:59 | 0.001808 / 0.3758 / -1.394 @ 1638-01-29 00:00 | -10.5 / 29.19 / -54.67 @ 1677-03-11 11:59 |
| 1700 | 146100 | 0.0827 / 0.7677 / 4.035 @ 1736-02-25 17:59 | -0.001721 / 0.3793 / -1.239 @ 1731-08-01 17:59 | -10.51 / 29.2 / -55.09 @ 1745-10-03 05:59 |
| 1800 | 146100 | -0.02524 / 0.7711 / -4.139 @ 1839-04-12 05:59 | 0.0003022 / 0.3753 / -1.348 @ 1842-02-24 11:59 | -10.51 / 29.21 / -55.63 @ 1863-03-27 05:59 |
| 1900 | 146100 | -0.0778 / 0.7819 / 4.763 @ 1984-02-16 12:00 | -0.0003059 / 0.3765 / 1.317 @ 1990-04-19 18:00 | -10.52 / 29.21 / -54.88 @ 1970-05-13 06:00 |
| 2000 | 146100 | -0.1764 / 0.8026 / 4.41 @ 2020-03-09 12:00 | -0.0008486 / 0.3717 / 1.382 @ 2091-04-03 12:02 | -10.53 / 29.21 / -55.19 @ 2057-03-13 00:01 |
| 2100 | 146100 | -0.4086 / 0.8985 / -4.552 @ 2127-12-05 00:03 | 0.0004599 / 0.3497 / 1.401 @ 2193-04-25 12:06 | -10.52 / 29.2 / -54.55 @ 2195-11-10 00:06 |
| 2200 | 146100 | -0.3159 / 0.8335 / -4.068 @ 2238-11-24 00:08 | -0.0005058 / 0.3518 / -1.166 @ 2280-02-01 00:10 | -10.53 / 29.21 / -54.86 @ 2234-03-08 12:08 |
| 2300 | 146100 | -0.3444 / 0.878 / -5.01 @ 2325-04-11 06:12 | 0.001539 / 0.3219 / -1.283 @ 2382-02-28 06:15 | -10.53 / 29.21 / -54.7 @ 2303-10-19 12:11 |
| 2400 | 146100 | -0.3669 / 0.8664 / -4.241 @ 2460-12-29 18:21 | -0.000829 / 0.2968 / 1.085 @ 2476-03-20 18:22 | -10.52 / 29.2 / -55.41 @ 2456-04-13 00:20 |
| 2500 | 146100 | -0.1656 / 0.798 / 4.321 @ 2506-03-09 18:24 | 0.0008319 / 0.2832 / 1.242 @ 2541-02-11 06:26 | -10.54 / 29.22 / -55.01 @ 2597-03-16 18:31 |
| 2600 | 146100 | 0.0192 / 0.7687 / -4.208 @ 2601-12-03 12:31 | -0.0002364 / 0.249 / 1.162 @ 2612-03-08 12:32 | -10.55 / 29.22 / -55.52 @ 2633-04-08 12:34 |
| 2700 | 146100 | 0.3066 / 0.8387 / 4.71 @ 2746-11-07 18:44 | -0.0003656 / 0.2456 / 1.047 @ 2745-03-10 00:44 | -10.54 / 29.22 / -54.67 @ 2788-11-28 00:49 |
| 2800 | 146100 | 0.5004 / 0.9553 / 4.48 @ 2842-08-29 00:54 | 0.001381 / 0.2408 / 0.963 @ 2884-11-24 18:59 | -10.56 / 29.22 / -55.19 @ 2819-04-23 06:52 |
| 2900 | 146101 | 1.222 / 1.462 / 5.308 @ 2992-02-08 07:12 | -0.001055 / 0.2567 / 1.047 @ 2980-10-16 01:10 | -10.55 / 29.21 / -54.65 @ 2996-04-17 01:12 |

#### Moon, apparent equatorial coordinates

| Start | N | RA (″) | Dec (″) |
| --- | --- | --- | --- |
| -2000 | 146100 | 1.534 / 2.767 / 9.455 @ -1910-07-02 18:20 | -0.006735 / 6.646 / -17.53 @ -1967-01-03 06:43 |
| -1900 | 146100 | 3.512 / 4.093 / 11.45 @ -1892-07-14 00:13 | -0.004466 / 6.753 / 17.06 @ -1856-07-03 05:59 |
| -1800 | 146100 | -1.062 / 2.162 / -8.244 @ -1708-12-24 05:02 | 0.003428 / 6.398 / -16.44 @ -1801-12-20 17:38 |
| -1700 | 146100 | 1.131 / 2.262 / 8.215 @ -1610-06-19 04:26 | -0.001801 / 5.915 / -16.17 @ -1652-12-24 10:41 |
| -1600 | 146100 | 0.8616 / 2.416 / 9.069 @ -1574-07-10 10:13 | -0.005286 / 6.115 / 15.69 @ -1577-12-21 10:14 |
| -1500 | 146100 | -1.776 / 2.4 / -8.844 @ -1467-01-12 03:35 | 0.008246 / 5.598 / -15.15 @ -1465-01-07 15:34 |
| -1400 | 146100 | 1.342 / 2.174 / 8.284 @ -1327-12-18 20:46 | 0.0008917 / 5.401 / -14.59 @ -1372-07-10 15:02 |
| -1300 | 146100 | -0.3394 / 1.933 / -7.893 @ -1224-01-13 02:13 | 0.002756 / 5.554 / -14.36 @ -1298-12-14 20:37 |
| -1200 | 146100 | -0.6622 / 1.841 / -7.429 @ -1169-12-10 19:55 | 0.002735 / 5.061 / 13.78 @ -1149-06-23 13:49 |
| -1100 | 146100 | 1.82 / 2.363 / 7.649 @ -1073-07-11 07:25 | 0.009095 / 5.062 / 13.46 @ -1018-01-03 13:08 |
| -1000 | 146100 | -0.5031 / 1.676 / -6.74 @ -0927-12-07 12:41 | 0.003388 / 4.995 / -12.97 @ -0963-12-31 12:51 |
| -900 | 146100 | 0.6267 / 1.871 / 7.276 @ -0813-07-04 06:08 | -0.002579 / 4.747 / 12.67 @ -0870-12-11 18:24 |
| -800 | 146100 | 1.488 / 2.112 / 7.369 @ -0787-06-13 06:01 | 0.01727 / 4.855 / -12.48 @ -0777-12-17 17:58 |
| -700 | 146100 | -0.343 / 1.469 / -6.519 @ -0611-12-24 11:14 | -0.006243 / 4.616 / -12.02 @ -0684-12-11 17:33 |
| -600 | 146100 | 1.694 / 2.295 / 7.86 @ -0506-04-04 16:47 | 0.002678 / 4.568 / -11.93 @ -0591-12-31 17:08 |
| -500 | 146100 | 1.506 / 2.083 / 7.466 @ -0494-02-05 10:44 | 0.004436 / 4.693 / 11.55 @ -0497-01-08 04:45 |
| -400 | 146100 | 0.87 / 1.766 / 7.27 @ -0301-06-12 09:54 | -0.001847 / 4.5 / -11.08 @ -0312-12-10 15:56 |
| -300 | 146100 | 2.552 / 2.905 / 9.026 @ -0208-04-24 09:34 | -2.487e-05 / 4.503 / -11.06 @ -0219-12-30 15:36 |
| -200 | 146100 | 1.651 / 2.196 / 7.743 @ -0172-06-13 03:26 | 0.003619 / 4.516 / -10.78 @ -0200-12-31 09:32 |
| -100 | 146100 | 1.759 / 2.289 / 7.652 @ -0023-11-26 14:59 | 0.005788 / 4.509 / -10.53 @ -0069-01-04 03:07 |
| 0 | 146100 | 2.273 / 2.66 / 8.471 @ 0063-07-13 20:45 | -0.0007739 / 4.515 / -10.33 @ 0042-12-01 02:48 |
| 100 | 146100 | 1.13 / 1.78 / 6.753 @ 0110-05-19 02:37 | 0.00888 / 4.418 / -10.17 @ 0135-12-21 14:33 |
| 200 | 146100 | 1.304 / 1.897 / 7.165 @ 0274-12-29 08:11 | 0.005369 / 4.461 / -10.13 @ 0228-12-15 02:18 |
| 300 | 146100 | 1.162 / 1.819 / 7.766 @ 0314-05-16 14:05 | 0.003878 / 4.514 / -10.19 @ 0322-01-04 14:03 |
| 400 | 146100 | 0.4442 / 1.44 / 5.805 @ 0443-01-01 13:43 | 0.008804 / 4.461 / 10.13 @ 0462-03-11 01:40 |
| 500 | 146100 | 0.6992 / 1.52 / 6.275 @ 0535-12-11 13:28 | 0.005111 / 4.417 / 10.16 @ 0573-09-22 13:22 |
| 600 | 146100 | 0.3494 / 1.415 / 5.483 @ 0647-06-10 07:10 | -0.000602 / 4.459 / 10.19 @ 0666-03-07 13:08 |
| 700 | 146100 | 0.06858 / 1.394 / 5.566 @ 0741-04-25 18:56 | 0.003418 / 4.525 / 10.43 @ 0759-03-30 00:54 |
| 800 | 146100 | 0.1311 / 1.37 / 6.35 @ 0871-05-12 06:39 | 0.006272 / 4.454 / 10.39 @ 0852-03-20 12:41 |
| 900 | 146100 | -0.3233 / 1.401 / -5.438 @ 0982-02-14 06:27 | -0.0005224 / 4.423 / 10.37 @ 0963-10-03 00:29 |
| 1000 | 146100 | -0.6048 / 1.484 / -5.312 @ 1038-02-26 00:22 | 0.001394 / 4.493 / 10.41 @ 1019-09-15 06:23 |
| 1100 | 146100 | -0.6466 / 1.496 / -5.586 @ 1129-08-09 12:15 | 0.003962 / 4.503 / 10.38 @ 1113-03-19 18:16 |
| 1200 | 146100 | -0.7936 / 1.59 / -6.438 @ 1281-03-26 00:08 | -0.003475 / 4.472 / -10.28 @ 1299-03-17 12:07 |
| 1300 | 146100 | -0.641 / 1.485 / -5.694 @ 1309-11-27 00:07 | 0.008341 / 4.43 / 10.27 @ 1392-03-23 18:04 |
| 1400 | 146100 | -0.3733 / 1.372 / -6.306 @ 1447-07-08 12:03 | 0.007303 / 4.476 / 10.28 @ 1466-09-26 12:03 |
| 1500 | 146100 | -0.3042 / 1.405 / 5.929 @ 1595-10-05 18:01 | 0.001448 / 4.526 / 10.25 @ 1559-09-18 18:01 |
| 1600 | 146100 | -0.1543 / 1.316 / -5.592 @ 1615-07-11 18:01 | 0.006527 / 4.447 / 10.3 @ 1653-03-22 12:00 |
| 1700 | 146100 | 0.08215 / 1.317 / 5.322 @ 1736-02-25 11:59 | 0.009488 / 4.43 / -10.03 @ 1764-09-18 17:59 |
| 1800 | 146100 | -0.03626 / 1.334 / -4.955 @ 1820-01-16 23:59 | 0.00488 / 4.496 / 10.08 @ 1820-09-16 05:59 |
| 1900 | 146100 | -0.08483 / 1.322 / 5.739 @ 1987-06-10 18:00 | 0.006459 / 4.512 / -10.02 @ 1913-09-23 17:59 |
| 2000 | 146100 | -0.1918 / 1.336 / -5.464 @ 2080-12-28 06:02 | 0.005742 / 4.452 / -10.09 @ 2015-12-12 12:00 |
| 2100 | 146100 | -0.4178 / 1.394 / -5.394 @ 2136-07-14 18:04 | 0.001888 / 4.428 / 10.03 @ 2193-03-26 06:06 |
| 2200 | 146100 | -0.3113 / 1.333 / -5.349 @ 2237-04-26 06:08 | -0.001507 / 4.512 / -10.07 @ 2201-12-26 06:06 |
| 2300 | 146100 | -0.3576 / 1.399 / -5.977 @ 2325-03-13 06:12 | 0.008386 / 4.504 / -10.03 @ 2350-12-02 06:14 |
| 2400 | 146100 | -0.3746 / 1.348 / -5.311 @ 2405-04-29 06:17 | -0.001271 / 4.45 / 10.21 @ 2462-12-08 12:21 |
| 2500 | 146100 | -0.167 / 1.312 / -5.761 @ 2508-12-25 00:24 | 0.001216 / 4.445 / -10.13 @ 2518-12-05 12:25 |
| 2600 | 146100 | 0.01236 / 1.31 / 5.501 @ 2658-12-14 18:36 | 0.004719 / 4.49 / -10.18 @ 2630-01-04 00:34 |
| 2700 | 146100 | 0.2984 / 1.333 / 5.16 @ 2746-11-07 18:44 | 0.001319 / 4.528 / -10.25 @ 2722-12-02 06:42 |
| 2800 | 146100 | 0.4922 / 1.408 / 5.549 @ 2899-06-12 19:01 | 0.0006274 / 4.441 / 10.2 @ 2815-12-08 18:51 |
| 2900 | 146101 | 1.223 / 1.797 / 6.495 @ 2993-03-31 19:12 | 0.009493 / 4.452 / -10.35 @ 2908-12-15 07:02 |

### Sun

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 2.81 / 3.212 / 8.018 @ -1938-05-10 12:32 | 0.1181 / 5.617 / 9.556 @ -1992-03-06 00:54 | -3787 / 10416 / -16638 @ -1940-09-07 12:32 |
| -1900 | 146100 | 2.628 / 3.006 / 7.551 @ -1810-01-05 23:41 | 0.09298 / 4.832 / 8.247 @ -1879-03-12 00:08 | -3703 / 9747 / -15513 @ -1834-09-06 05:50 |
| -1800 | 146100 | 1.112 / 1.954 / 6.148 @ -1791-05-13 17:34 | 0.07479 / 4.172 / 7.347 @ -1791-03-05 23:34 | -3613 / 9103 / -14682 @ -1728-09-03 17:10 |
| -1700 | 146100 | 0.1167 / 1.42 / 5.012 @ -1679-02-03 22:52 | 0.06328 / 3.558 / -6.412 @ -1678-09-10 22:51 | -3530 / 8427 / -14052 @ -1656-09-18 04:43 |
| -1600 | 146100 | -0.9224 / 1.737 / -5.492 @ -1502-07-27 15:47 | 0.0448 / 3.059 / -5.603 @ -1595-09-10 10:20 | -3446 / 7829 / -13098 @ -1585-09-14 10:17 |
| -1500 | 146100 | -2.171 / 2.568 / -6.461 @ -1423-11-28 03:19 | 0.03861 / 2.593 / 4.928 @ -1500-03-04 03:46 | -3346 / 7254 / -12694 @ -1478-10-01 03:38 |
| -1400 | 146100 | -2.09 / 2.485 / -7.829 @ -1390-04-06 09:08 | 0.02867 / 2.19 / 4.362 @ -1393-03-12 21:09 | -3272 / 6735 / -11408 @ -1347-10-23 02:53 |
| -1300 | 146100 | -2.81 / 3.076 / -7.444 @ -1280-12-10 08:31 | 0.02034 / 1.844 / -3.754 @ -1287-09-11 20:33 | -3170 / 6265 / -10756 @ -1276-09-21 20:30 |
| -1200 | 146100 | -2.147 / 2.525 / -6.686 @ -1186-11-19 14:00 | 0.01396 / 1.533 / -3.434 @ -1192-09-10 02:02 | -3083 / 5816 / -10157 @ -1170-08-21 19:55 |
| -1100 | 146100 | -1.698 / 2.079 / -6.606 @ -1092-11-26 01:31 | 0.01094 / 1.288 / 2.821 @ -1078-03-17 07:26 | -3001 / 5428 / -9999 @ -1063-10-06 01:22 |
| -1000 | 146100 | -1.36 / 1.858 / -6.013 @ -0949-12-08 00:47 | 0.005138 / 1.062 / -2.514 @ -0989-09-17 18:59 | -2900 / 4999 / -9231 @ -0992-10-02 01:00 |
| -900 | 146100 | -0.02188 / 1.252 / 4.186 @ -0862-02-01 06:22 | 0.002938 / 0.9028 / 2.233 @ -0883-03-18 12:28 | -2817 / 4623 / -8995 @ -0861-10-25 12:22 |
| -800 | 146100 | -0.03031 / 1.275 / 4.066 @ -0707-02-03 17:39 | 0.005242 / 0.7583 / 1.903 @ -0787-03-16 06:01 | -2723 / 4268 / -8447 @ -0789-11-07 18:01 |
| -700 | 146100 | 1.172 / 1.756 / 5.005 @ -0635-02-19 05:20 | 0.0006302 / 0.6408 / -1.815 @ -0682-09-16 23:32 | -2632 / 3900 / -7551 @ -0682-11-25 11:32 |
| -600 | 146100 | 1.409 / 1.9 / 5.105 @ -0527-05-26 04:52 | 0.002035 / 0.5686 / -1.585 @ -0599-09-27 11:11 | -2534 / 3636 / -7121 @ -0577-09-09 17:05 |
| -500 | 146100 | 1.801 / 2.179 / 5.648 @ -0432-05-23 04:26 | 0.002354 / 0.4725 / -1.328 @ -0479-09-24 04:39 | -2450 / 3360 / -6545 @ -0482-09-10 22:40 |
| -400 | 146100 | 2.346 / 2.585 / 5.455 @ -0400-01-30 04:18 | 9.857e-05 / 0.4396 / 1.411 @ -0373-03-27 10:11 | -2351 / 3143 / -6192 @ -0374-11-13 16:11 |
| -300 | 146100 | 1.904 / 2.153 / 4.973 @ -0245-03-02 21:41 | 0.001173 / 0.3908 / -1.211 @ -0284-09-24 15:50 | -2250 / 2947 / -6298 @ -0267-12-01 03:46 |
| -200 | 146100 | 2.284 / 2.482 / 5.75 @ -0149-02-19 15:22 | 0.002282 / 0.3669 / -1.124 @ -0196-09-16 15:31 | -2174 / 2769 / -6084 @ -0196-11-27 09:31 |
| -100 | 146100 | 1.398 / 1.689 / 4.889 @ -0042-03-10 09:03 | 0.001312 / 0.3507 / -1.121 @ -0065-10-03 21:06 | -2057 / 2576 / -5442 @ -0091-09-09 21:11 |
| 0 | 146100 | 1.078 / 1.405 / 4.542 @ 0054-02-25 08:46 | 0.003146 / 0.3375 / -0.9746 @ 0007-10-06 20:54 | -1971 / 2425 / -5334 @ 0088-11-07 08:41 |
| 100 | 146100 | 0.3713 / 1.057 / 3.775 @ 0110-02-10 14:37 | 0.004258 / 0.3196 / 1.03 @ 0113-03-27 14:37 | -1877 / 2242 / -5096 @ 0112-11-13 20:37 |
| 200 | 146100 | -0.5756 / 1.035 / -3.673 @ 0234-12-12 20:17 | 0.004218 / 0.3127 / -0.8914 @ 0290-10-09 20:08 | -1769 / 2072 / -4692 @ 0290-11-27 20:08 |
| 300 | 146100 | -0.6763 / 1.109 / -3.943 @ 0378-11-17 07:54 | 0.005067 / 0.2992 / -0.9071 @ 0314-09-24 14:05 | -1679 / 1960 / -4218 @ 0326-12-20 08:03 |
| 400 | 146100 | -1.459 / 1.688 / -4.434 @ 0469-12-03 07:39 | 0.005697 / 0.2846 / 0.9433 @ 0419-12-07 19:47 | -1578 / 1819 / -4470 @ 0469-12-30 07:39 |
| 500 | 146100 | -1.131 / 1.395 / -4.081 @ 0583-01-10 19:21 | 0.005185 / 0.2783 / 0.7853 @ 0599-04-05 19:18 | -1482 / 1690 / -3708 @ 0574-10-23 01:22 |
| 600 | 146100 | -1.11 / 1.351 / -4.17 @ 0676-12-18 01:06 | 0.005406 / 0.2706 / 0.7663 @ 0638-12-15 07:12 | -1374 / 1609 / -3766 @ 0645-10-19 01:11 |
| 700 | 146100 | -0.8261 / 1.155 / -4.219 @ 0709-05-07 19:01 | 0.006235 / 0.2601 / 0.7583 @ 0778-04-29 18:51 | -1286 / 1503 / -3484 @ 0757-07-03 06:54 |
| 800 | 146100 | -0.2312 / 0.7705 / -3.023 @ 0820-01-11 12:46 | 0.004394 / 0.2558 / 0.7746 @ 0881-12-07 00:38 | -1176 / 1380 / -3830 @ 0885-01-03 06:37 |
| 900 | 146100 | -0.2274 / 0.8012 / -3.217 @ 0914-01-03 18:34 | 0.00571 / 0.2535 / -0.8416 @ 0979-10-17 12:27 | -1075 / 1330 / -3568 @ 0956-01-01 00:29 |
| 1000 | 146100 | 0.3515 / 0.8588 / -2.773 @ 1072-01-10 18:19 | 0.003459 / 0.2397 / 0.728 @ 1084-12-29 06:18 | -987.1 / 1244 / -3364 @ 1028-01-15 12:23 |
| 1100 | 146100 | 0.178 / 0.8323 / -2.949 @ 1119-01-06 12:16 | 0.00472 / 0.2441 / 0.7116 @ 1196-12-05 00:11 | -869.6 / 1126 / -2753 @ 1152-01-23 18:14 |
| 1200 | 146100 | 0.4076 / 0.9149 / 2.89 @ 1205-06-24 00:11 | 0.003378 / 0.2332 / 0.7542 @ 1264-04-28 18:08 | -785.7 / 1107 / -3152 @ 1243-06-16 00:09 |
| 1300 | 146100 | 0.3186 / 0.8284 / 2.736 @ 1301-07-10 18:07 | 0.002994 / 0.2329 / -0.6871 @ 1393-10-23 18:04 | -674.3 / 1024 / -2809 @ 1331-05-07 12:06 |
| 1400 | 146100 | 0.2616 / 0.7678 / 2.502 @ 1418-06-14 06:04 | 0.003026 / 0.2234 / -0.7363 @ 1465-10-16 12:03 | -571.8 / 913 / -2617 @ 1441-12-31 18:03 |
| 1500 | 146100 | 0.2882 / 0.7175 / -2.293 @ 1593-02-13 00:01 | 0.0005105 / 0.2336 / -0.7072 @ 1596-11-14 12:01 | -474.6 / 906.7 / -2587 @ 1534-05-14 06:02 |
| 1600 | 146100 | 0.1762 / 0.6219 / 2.414 @ 1656-01-16 06:00 | 0.0008798 / 0.2167 / -0.6475 @ 1644-11-20 00:00 | -362.7 / 835.8 / -2909 @ 1621-02-13 06:00 |
| 1700 | 146100 | 0.124 / 0.5873 / -2.119 @ 1798-02-28 05:59 | -0.00175 / 0.2305 / -0.6727 @ 1772-06-29 05:59 | -262.7 / 735.7 / -2540 @ 1729-06-06 11:59 |
| 1800 | 146100 | 0.03455 / 0.5794 / -2.03 @ 1868-10-17 23:59 | -0.0008661 / 0.2255 / 0.6842 @ 1822-04-28 17:59 | -155.6 / 759.2 / -2403 @ 1833-01-11 23:59 |
| 1900 | 146100 | -0.1312 / 0.5872 / -2.19 @ 1962-09-26 00:00 | -0.004233 / 0.229 / -0.6852 @ 1927-10-16 11:59 | -59.79 / 776.2 / -2192 @ 1912-01-28 17:59 |
| 2000 | 146100 | -0.2348 / 0.6383 / -2.583 @ 2003-02-16 00:00 | -0.00115 / 0.2214 / -0.7537 @ 2082-11-25 18:02 | 59.56 / 667.1 / -2114 @ 2000-01-15 06:00 |
| 2100 | 146100 | -0.2544 / 0.6547 / -2.466 @ 2117-10-29 06:03 | -0.002046 / 0.2292 / -0.7414 @ 2130-11-20 06:04 | 152.2 / 814.3 / 2554 @ 2125-10-03 00:03 |
| 2200 | 146100 | -0.2807 / 0.6825 / -2.766 @ 2240-03-06 00:08 | -0.003107 / 0.214 / -0.6446 @ 2238-01-07 06:08 | 259.8 / 789.3 / 2228 @ 2268-10-13 12:09 |
| 2300 | 146100 | 0.03261 / 0.6159 / -2.432 @ 2304-12-02 00:11 | 0.0002434 / 0.2255 / 0.6424 @ 2308-05-25 00:11 | 383.3 / 798.7 / 2436 @ 2304-11-05 00:11 |
| 2400 | 146100 | 0.2075 / 0.6532 / 2.499 @ 2461-01-01 06:21 | -0.00252 / 0.221 / 0.6671 @ 2415-06-14 18:18 | 467.2 / 897.7 / 2960 @ 2480-09-10 06:22 |
| 2500 | 146100 | 0.4568 / 0.781 / 2.856 @ 2540-02-09 18:26 | -0.0002645 / 0.226 / -0.6962 @ 2592-12-17 06:30 | 590.5 / 971.4 / 2615 @ 2504-08-23 12:24 |
| 2600 | 146100 | 0.7386 / 0.9725 / 3.237 @ 2619-04-05 18:33 | 0.001204 / 0.2215 / -0.6787 @ 2616-12-17 06:32 | 694.3 / 979.4 / 3014 @ 2683-10-06 06:38 |
| 2700 | 146100 | 0.5109 / 0.8396 / 2.741 @ 2777-03-28 06:47 | 0.004381 / 0.2396 / -0.8089 @ 2748-01-16 00:45 | 797.3 / 1129 / 3487 @ 2790-11-05 00:49 |
| 2800 | 146100 | 0.6213 / 0.9443 / 2.994 @ 2824-04-21 12:52 | 0.005665 / 0.2319 / 0.665 @ 2877-06-29 18:58 | 906 / 1202 / 3372 @ 2861-10-31 00:56 |
| 2900 | 146101 | 0.02929 / 0.7755 / -2.825 @ 2970-01-03 07:09 | 0.01252 / 0.2604 / 0.844 @ 2973-07-14 19:10 | 1015 / 1272 / 3327 @ 2985-11-27 01:11 |

### Mercury

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.3793 / 0.7618 / 1.575 @ -1977-11-05 12:47 | -0.3378 / 5.618 / 8.553 @ -2000-04-01 18:57 | 0.02817 / 18.75 / 109.8 @ -1941-10-02 12:33 |
| -1900 | 146100 | 0.2675 / 0.6715 / 1.39 @ -1866-11-22 06:03 | -0.2864 / 4.815 / -7.347 @ -1900-08-23 00:16 | 0.01172 / 18.87 / -103.3 @ -1895-04-28 18:15 |
| -1800 | 146100 | 0.2186 / 0.6244 / 1.303 @ -1792-11-01 05:34 | -0.2424 / 4.111 / 6.282 @ -1800-03-12 11:37 | -0.1039 / 18.98 / -129.2 @ -1788-12-20 05:33 |
| -1700 | 146100 | 0.2369 / 0.6051 / 1.214 @ -1680-11-07 10:52 | -0.2057 / 3.496 / 5.349 @ -1700-03-01 10:59 | 0.03698 / 19.14 / -98.49 @ -1652-08-05 16:41 |
| -1600 | 146100 | 0.1295 / 0.5409 / 1.084 @ -1568-08-24 22:11 | -0.1733 / 2.96 / 4.551 @ -1600-04-07 22:22 | 0.1151 / 19.86 / 127.3 @ -1561-05-11 22:08 |
| -1500 | 146100 | 0.147 / 0.5105 / 1.041 @ -1493-05-06 15:44 | -0.1444 / 2.493 / 3.837 @ -1500-04-03 03:46 | -0.04933 / 18.38 / -108.8 @ -1402-02-04 21:12 |
| -1400 | 146100 | 0.1293 / 0.4797 / 0.9156 @ -1400-04-28 09:11 | -0.1192 / 2.088 / 3.224 @ -1396-03-16 03:10 | 0.06299 / 18.8 / -109 @ -1312-03-06 14:42 |
| -1300 | 146100 | 0.05927 / 0.4447 / 0.8499 @ -1289-09-29 20:34 | -0.09816 / 1.741 / 2.692 @ -1300-03-14 08:38 | 0.06376 / 18.85 / -119.9 @ -1289-04-23 14:34 |
| -1200 | 146100 | 0.1013 / 0.4241 / 0.8137 @ -1177-09-29 07:57 | -0.08132 / 1.443 / 2.243 @ -1199-04-03 20:05 | -0.0119 / 19.62 / -108.4 @ -1159-05-13 01:52 |
| -1100 | 146100 | 0.05338 / 0.386 / 0.725 @ -1046-07-24 01:17 | -0.06653 / 1.189 / 1.859 @ -1099-04-06 19:33 | 0.09213 / 19.86 / -128.3 @ -1040-02-05 07:15 |
| -1000 | 146100 | 0.03339 / 0.3619 / 0.7182 @ -0916-03-09 06:38 | -0.05351 / 0.973 / 1.525 @ -0995-04-01 19:01 | -0.1265 / 18.74 / -115.9 @ -0922-08-13 18:39 |
| -900 | 146100 | 0.06321 / 0.346 / 0.6214 @ -0897-03-16 06:32 | -0.04269 / 0.7908 / -1.264 @ -0899-09-07 12:33 | -0.05327 / 19.91 / -132.7 @ -0803-05-08 00:05 |
| -800 | 146100 | 0.009433 / 0.3163 / 0.6156 @ -0786-03-29 18:01 | -0.03394 / 0.6378 / 1.013 @ -0797-04-14 06:04 | -0.05003 / 18.86 / 133.3 @ -0791-08-13 06:02 |
| -700 | 146100 | 0.02741 / 0.292 / 0.5851 @ -0638-10-06 23:21 | -0.02704 / 0.5107 / 0.8151 @ -0699-04-12 23:37 | 0.01469 / 20.16 / 136.3 @ -0661-09-03 23:27 |
| -600 | 146100 | 0.02991 / 0.2733 / 0.5493 @ -0508-11-16 04:47 | -0.02091 / 0.4055 / 0.6625 @ -0600-03-29 11:11 | 0.007115 / 20.57 / -125.4 @ -0542-06-08 10:56 |
| -500 | 146100 | -0.005489 / 0.2548 / -0.5953 @ -0424-12-02 10:24 | -0.01615 / 0.3188 / 0.5244 @ -0494-02-27 16:44 | 0.06354 / 18.97 / 120 @ -0424-12-06 04:24 |
| -400 | 146100 | 0.02493 / 0.2338 / -0.4942 @ -0366-09-14 16:09 | -0.01252 / 0.2483 / -0.4188 @ -0400-08-31 04:18 | -0.05756 / 20.02 / 121.8 @ -0384-11-27 16:13 |
| -300 | 146100 | 0.005952 / 0.213 / -0.506 @ -0293-12-12 09:52 | -0.009376 / 0.1912 / -0.3191 @ -0300-10-07 15:53 | -0.09847 / 19.25 / -133.4 @ -0293-12-07 09:52 |
| -200 | 146100 | -0.003083 / 0.1964 / -0.4826 @ -0162-01-03 15:25 | -0.006898 / 0.1454 / -0.2644 @ -0175-09-07 03:27 | 0.1031 / 20.72 / -124.8 @ -0145-08-07 21:21 |
| -100 | 146100 | 0.01776 / 0.1819 / 0.4566 @ -0062-12-11 15:06 | -0.005034 / 0.1097 / 0.2155 @ -0099-02-25 09:13 | 0.01463 / 19.99 / -113.1 @ -0066-05-10 09:07 |
| 0 | 146100 | -0.006491 / 0.1634 / 0.3752 @ 0052-03-01 02:47 | -0.003623 / 0.08153 / -0.169 @ 0002-09-15 14:55 | 0.02489 / 19.28 / -122.3 @ 0087-07-16 08:41 |
| 100 | 146100 | 0.003086 / 0.1464 / -0.3596 @ 0193-01-08 14:24 | -0.002702 / 0.05937 / -0.1246 @ 0133-09-25 02:33 | 0.06429 / 20.06 / -114.3 @ 0109-11-27 20:37 |
| 200 | 146100 | 0.00789 / 0.1333 / -0.3571 @ 0210-11-01 08:21 | -0.001769 / 0.04303 / 0.1083 @ 0228-04-18 08:18 | -0.07521 / 18.84 / 107.5 @ 0223-02-04 08:19 |
| 300 | 146100 | -0.00805 / 0.1211 / 0.3445 @ 0313-12-14 08:05 | -0.00113 / 0.03089 / 0.08426 @ 0347-03-21 13:59 | 0.01677 / 20.68 / 128.8 @ 0341-08-13 02:00 |
| 400 | 146100 | 0.006643 / 0.1065 / -0.3421 @ 0454-10-23 19:42 | -0.0007938 / 0.02199 / 0.06634 @ 0427-03-05 19:46 | -0.1536 / 19.61 / -104.9 @ 0467-02-07 01:39 |
| 500 | 146100 | 0.0006128 / 0.09357 / -0.2768 @ 0562-09-16 19:24 | -0.0006479 / 0.01573 / -0.06326 @ 0562-09-09 07:24 | 0.09422 / 19.04 / -120.9 @ 0590-06-07 13:19 |
| 600 | 146100 | -0.003506 / 0.08275 / -0.2431 @ 0602-09-07 19:18 | -0.0004864 / 0.01203 / -0.07021 @ 0602-09-02 13:18 | 0.002852 / 19.21 / 129.7 @ 0602-09-14 01:17 |
| 700 | 146100 | 0.005323 / 0.07408 / 0.2905 @ 0739-01-22 06:57 | -8.863e-05 / 0.009419 / -0.05537 @ 0739-01-18 12:57 | -0.02205 / 18.58 / -104 @ 0739-01-08 00:57 |
| 800 | 146100 | -0.002961 / 0.06336 / -0.2627 @ 0839-12-11 18:43 | -0.0002253 / 0.008281 / -0.04909 @ 0874-07-14 06:39 | 0.07095 / 20.25 / 130.6 @ 0839-12-16 00:43 |
| 900 | 146100 | -0.0003438 / 0.05533 / -0.2301 @ 0953-02-26 18:30 | -0.000307 / 0.007676 / -0.04517 @ 0970-12-27 06:28 | -0.02868 / 18.76 / -108.4 @ 0953-02-22 18:30 |
| 1000 | 146100 | 0.001796 / 0.04798 / -0.267 @ 1010-12-12 12:24 | 9.638e-05 / 0.00714 / 0.04499 @ 1078-07-24 00:19 | -0.01752 / 18.61 / -106.1 @ 1092-08-04 06:18 |
| 1100 | 146100 | -0.002572 / 0.04135 / -0.2197 @ 1179-06-17 00:12 | -0.0002657 / 0.00669 / -0.05117 @ 1101-01-18 06:17 | -0.02213 / 18.33 / 112.6 @ 1111-11-16 00:16 |
| 1200 | 146100 | 0.001173 / 0.0376 / 0.2134 @ 1205-10-16 00:11 | -0.0001518 / 0.006421 / 0.04065 @ 1242-11-18 18:09 | -0.008027 / 18.4 / -108.6 @ 1245-10-11 12:09 |
| 1300 | 146100 | 0.0002597 / 0.03306 / -0.1903 @ 1382-02-19 06:05 | -2.821e-05 / 0.006352 / -0.03508 @ 1315-03-04 06:07 | 0.01197 / 19.14 / 107.1 @ 1338-03-29 18:06 |
| 1400 | 146100 | -0.0005326 / 0.03145 / 0.1916 @ 1451-04-26 12:03 | -1.09e-05 / 0.006164 / 0.03594 @ 1433-11-18 18:04 | -0.04673 / 18.73 / 112.9 @ 1472-03-06 12:03 |
| 1500 | 146100 | 0.0009532 / 0.02808 / 0.1729 @ 1503-09-08 18:02 | -5.338e-05 / 0.005788 / -0.03334 @ 1536-01-11 00:02 | -0.02675 / 18.16 / 98.68 @ 1564-08-30 18:01 |
| 1600 | 146100 | -0.000129 / 0.02711 / 0.1667 @ 1630-11-23 06:00 | 0.0001081 / 0.006016 / 0.03975 @ 1604-07-31 12:01 | -0.03785 / 17.89 / -114.7 @ 1622-06-26 00:00 |
| 1700 | 146100 | -6.812e-05 / 0.02785 / -0.1935 @ 1717-11-03 05:59 | 5.065e-05 / 0.006022 / -0.04251 @ 1744-02-24 05:59 | -0.1051 / 18.73 / 109.4 @ 1744-02-04 17:59 |
| 1800 | 146100 | 0.0001916 / 0.02906 / 0.1805 @ 1862-10-31 17:59 | -0.0001219 / 0.006114 / -0.03642 @ 1857-05-28 11:59 | -0.04096 / 19.29 / 98.75 @ 1817-05-01 23:59 |
| 1900 | 146100 | -0.0002446 / 0.02823 / -0.1931 @ 1978-12-05 18:00 | -1.179e-05 / 0.006416 / -0.04479 @ 1982-02-08 18:00 | -0.2053 / 19.43 / -116.2 @ 1970-06-28 00:00 |
| 2000 | 146100 | 0.000234 / 0.02804 / -0.1698 @ 2062-12-30 06:01 | -0.0002365 / 0.006702 / 0.04155 @ 2071-08-09 00:01 | 0.03333 / 18.73 / -98.81 @ 2089-03-21 06:02 |
| 2100 | 146100 | 0.0003634 / 0.02945 / 0.2009 @ 2106-10-24 00:03 | -9.799e-05 / 0.007305 / -0.05141 @ 2106-10-25 06:03 | -0.05882 / 19.39 / 103.7 @ 2117-09-05 18:03 |
| 2200 | 146100 | 0.0001206 / 0.02953 / 0.1856 @ 2271-06-18 06:09 | -0.0001148 / 0.007983 / -0.05539 @ 2243-03-12 12:08 | 0.07011 / 20.73 / -134.5 @ 2236-11-20 18:08 |
| 2300 | 146100 | 0.001159 / 0.03325 / 0.226 @ 2360-12-01 06:14 | 3.911e-05 / 0.008638 / 0.05459 @ 2337-10-07 06:13 | -0.1324 / 20.68 / 110 @ 2337-01-22 18:13 |
| 2400 | 146100 | -0.0002208 / 0.03323 / -0.2026 @ 2407-11-25 12:17 | -0.0001123 / 0.00958 / 0.06394 @ 2481-02-14 18:22 | 0.04339 / 22.98 / -147.6 @ 2468-10-28 00:21 |
| 2500 | 146100 | -0.0001981 / 0.03645 / 0.2394 @ 2582-01-10 00:30 | -0.0001797 / 0.01032 / -0.07014 @ 2598-11-15 06:31 | 0.1085 / 21.92 / -119.9 @ 2598-11-18 18:31 |
| 2600 | 146100 | 0.001164 / 0.0392 / 0.2829 @ 2622-01-02 18:33 | 0.0001663 / 0.01126 / 0.06012 @ 2695-04-01 12:39 | -0.06437 / 22.81 / -106 @ 2622-01-06 18:33 |
| 2700 | 146100 | -0.002261 / 0.0442 / -0.2397 @ 2722-12-10 06:42 | 0.0001023 / 0.01256 / 0.07763 @ 2746-01-23 18:44 | 0.1485 / 25.5 / 142.3 @ 2735-03-16 12:43 |
| 2800 | 146100 | 0.0007312 / 0.05191 / 0.298 @ 2893-12-01 07:00 | -5.824e-06 / 0.01358 / 0.07486 @ 2876-02-13 12:58 | 0.08307 / 25.33 / -141.2 @ 2893-12-05 13:00 |
| 2900 | 146101 | 0.001154 / 0.05582 / -0.2926 @ 2984-01-09 19:11 | -2.418e-05 / 0.01485 / 0.1017 @ 2967-03-03 01:09 | 0.1214 / 28.39 / -134.7 @ 2972-06-04 07:09 |

<details>
<summary>Mercury against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 53 | 146100 | 0.3793 / 0.762 / 2.959 @ -1939-03-23 18:32 | -0.3378 / 5.618 / -9.627 @ -1963-09-26 12:42 |
| -1900 | 59 | 146100 | 0.2675 / 0.6717 / 3.222 @ -1884-09-25 18:10 | -0.2864 / 4.815 / -7.856 @ -1838-09-26 23:52 |
| -1800 | 54 | 146100 | 0.2186 / 0.6245 / -2.149 @ -1722-03-26 23:08 | -0.2424 / 4.111 / -7.997 @ -1792-09-28 05:34 |
| -1700 | 57 | 146100 | 0.2369 / 0.6052 / 1.833 @ -1621-09-30 04:30 | -0.2057 / 3.496 / -6.332 @ -1700-09-30 22:59 |
| -1600 | 53 | 146100 | 0.1295 / 0.5411 / -2.016 @ -1575-09-30 04:13 | -0.1733 / 2.96 / -5.573 @ -1529-10-01 15:57 |
| -1500 | 56 | 146100 | 0.147 / 0.5108 / 2.319 @ -1404-10-01 03:13 | -0.1444 / 2.493 / -5.123 @ -1483-10-02 21:40 |
| -1400 | 49 | 146100 | 0.1292 / 0.4798 / 1.969 @ -1325-10-01 08:46 | -0.1192 / 2.088 / 4.814 @ -1367-04-01 21:00 |
| -1300 | 59 | 146100 | 0.05929 / 0.4449 / 2.23 @ -1288-04-01 14:34 | -0.09818 / 1.741 / -3.604 @ -1266-10-05 20:26 |
| -1200 | 58 | 146100 | 0.1013 / 0.4243 / 1.777 @ -1141-10-05 13:46 | -0.08129 / 1.443 / -3.071 @ -1174-10-07 13:56 |
| -1100 | 53 | 146100 | 0.05336 / 0.3862 / -1.909 @ -1095-10-06 13:32 | -0.06655 / 1.189 / 3.341 @ -1025-04-05 01:10 |
| -1000 | 54 | 146100 | 0.03341 / 0.3622 / 2.01 @ -0970-10-07 06:54 | -0.05351 / 0.9731 / -2.623 @ -0924-10-07 12:40 |
| -900 | 55 | 146100 | 0.0632 / 0.3462 / 1.64 @ -0845-10-07 18:17 | -0.04268 / 0.7909 / -3.204 @ -0878-10-09 18:27 |
| -800 | 56 | 146100 | 0.009421 / 0.3166 / -1.94 @ -0775-04-05 17:58 | -0.03393 / 0.638 / 2.841 @ -0762-04-08 11:54 |
| -700 | 56 | 146100 | 0.02744 / 0.2923 / 1.701 @ -0683-04-08 05:33 | -0.02707 / 0.5109 / -2.175 @ -0661-10-11 17:27 |
| -600 | 59 | 146100 | 0.0299 / 0.2735 / 1.328 @ -0582-10-11 05:06 | -0.0209 / 0.4056 / -1.847 @ -0569-10-14 11:03 |
| -500 | 46 | 146100 | -0.005507 / 0.2551 / -1.881 @ -0444-10-13 16:29 | -0.01613 / 0.3191 / 2.049 @ -0420-04-11 16:23 |
| -400 | 57 | 146100 | 0.02494 / 0.2342 / 2.199 @ -0319-10-13 09:58 | -0.01255 / 0.2486 / -2.309 @ -0398-10-15 04:17 |
| -300 | 57 | 146100 | 0.00594 / 0.2133 / -1.743 @ -0273-10-15 09:47 | -0.009366 / 0.1915 / -1.589 @ -0227-10-15 21:38 |
| -200 | 53 | 146100 | -0.003089 / 0.1968 / 1.893 @ -0148-10-15 03:22 | -0.006891 / 0.1461 / 2.458 @ -0157-04-16 03:24 |
| -100 | 56 | 146100 | 0.01778 / 0.1823 / 1.696 @ -0078-04-15 21:09 | -0.00505 / 0.1102 / -1.4 @ -0091-04-13 03:11 |
| 0 | 55 | 146100 | -0.006514 / 0.164 / -2.163 @ 0093-04-15 20:40 | -0.003625 / 0.08245 / 1.626 @ 0069-10-17 02:44 |
| 100 | 54 | 146100 | 0.003103 / 0.1469 / -1.766 @ 0161-10-19 14:29 | -0.002688 / 0.06095 / 1.752 @ 0106-04-19 14:38 |
| 200 | 56 | 146100 | 0.007895 / 0.134 / -1.972 @ 0207-10-21 20:22 | -0.001793 / 0.04515 / -2.195 @ 0299-10-23 14:07 |
| 300 | 53 | 146100 | -0.008082 / 0.1219 / -2.32 @ 0356-04-20 07:58 | -0.00112 / 0.03321 / -1.694 @ 0389-04-18 19:52 |
| 400 | 53 | 146100 | 0.006664 / 0.107 / 1.464 @ 0481-04-20 07:37 | -0.0007915 / 0.02535 / 1.596 @ 0402-04-21 13:50 |
| 500 | 61 | 146100 | 0.0006143 / 0.09445 / 1.526 @ 0503-10-23 07:33 | -0.0006401 / 0.01952 / -1.612 @ 0516-10-25 13:31 |
| 600 | 50 | 146100 | -0.00352 / 0.0838 / -2.002 @ 0687-10-27 07:04 | -0.0004942 / 0.01803 / 2.241 @ 0665-04-25 01:08 |
| 700 | 55 | 146100 | 0.005349 / 0.07497 / -1.426 @ 0733-10-28 12:58 | -8.98e-05 / 0.01674 / 2.325 @ 0720-10-25 06:59 |
| 800 | 53 | 146100 | -0.002985 / 0.0648 / 2.003 @ 0858-10-28 06:41 | -0.0002055 / 0.01406 / 1.566 @ 0891-10-26 00:37 |
| 900 | 48 | 146100 | -0.0003343 / 0.05693 / 1.676 @ 0983-10-28 18:27 | -0.0003365 / 0.01675 / -2.063 @ 0950-10-30 18:30 |
| 1000 | 59 | 146100 | 0.0018 / 0.04954 / 1.843 @ 1029-10-30 00:23 | 0.000106 / 0.01243 / -1.23 @ 1042-11-02 06:21 |
| 1100 | 50 | 146100 | -0.002597 / 0.0428 / -1.416 @ 1132-04-29 00:15 | -0.0002687 / 0.01412 / -1.578 @ 1167-11-02 18:13 |
| 1200 | 55 | 146100 | 0.00121 / 0.03965 / 1.535 @ 1224-04-30 12:10 | -0.0001468 / 0.01422 / -1.785 @ 1211-04-28 18:11 |
| 1300 | 57 | 146100 | 0.0002376 / 0.03582 / -2.072 @ 1395-05-02 12:04 | -3.648e-05 / 0.01325 / 1.902 @ 1371-11-01 12:05 |
| 1400 | 51 | 146100 | -0.0005155 / 0.03351 / 1.858 @ 1474-05-02 06:03 | 2.877e-06 / 0.01644 / 2.138 @ 1417-11-02 18:04 |
| 1500 | 60 | 146100 | 0.0009507 / 0.03151 / -2.189 @ 1509-11-05 06:02 | -4.464e-05 / 0.01239 / 1.526 @ 1588-11-03 12:01 |
| 1600 | 50 | 146100 | -0.0001475 / 0.03 / 1.888 @ 1680-11-05 05:59 | 8.889e-05 / 0.01586 / -2.371 @ 1647-11-08 06:00 |
| 1700 | 56 | 146100 | -4.257e-05 / 0.03035 / 1.654 @ 1726-11-07 11:59 | 5.186e-05 / 0.01252 / -1.233 @ 1724-05-02 23:59 |
| 1800 | 51 | 146100 | 0.0001781 / 0.03167 / -1.575 @ 1875-05-09 05:59 | -0.0001131 / 0.01414 / -1.905 @ 1864-11-10 05:59 |
| 1900 | 53 | 146100 | -0.0002202 / 0.03058 / 2.273 @ 1954-05-08 23:59 | -2.317e-05 / 0.01384 / 1.76 @ 1921-05-10 11:59 |
| 2000 | 58 | 146100 | 0.0002227 / 0.03086 / -1.852 @ 2035-11-12 00:00 | -0.0002516 / 0.01374 / 2.213 @ 2068-11-09 00:01 |
| 2100 | 51 | 146100 | 0.0003593 / 0.03163 / -1.789 @ 2125-05-10 00:03 | -6.94e-05 / 0.01612 / 1.894 @ 2138-05-12 18:04 |
| 2200 | 62 | 146100 | 0.0001303 / 0.03322 / -2.238 @ 2206-11-13 18:07 | -0.0001281 / 0.0143 / -1.858 @ 2298-11-15 12:11 |
| 2300 | 51 | 146100 | 0.001141 / 0.03554 / 2.084 @ 2377-11-14 18:15 | 3.888e-05 / 0.01591 / -1.97 @ 2344-11-16 18:13 |
| 2400 | 56 | 146100 | -0.0001934 / 0.03539 / 1.725 @ 2423-11-16 00:18 | -0.0001197 / 0.01469 / -1.197 @ 2421-05-12 00:18 |
| 2500 | 53 | 146100 | -0.0002171 / 0.0386 / 1.754 @ 2548-11-15 12:27 | -0.000174 / 0.01691 / -1.988 @ 2561-11-18 18:28 |
| 2600 | 53 | 146100 | 0.001184 / 0.04077 / 1.438 @ 2638-05-15 06:34 | 0.0001454 / 0.01642 / -1.527 @ 2638-05-15 06:34 |
| 2700 | 56 | 146100 | -0.002281 / 0.04579 / -1.517 @ 2732-11-20 12:43 | 0.0001144 / 0.01782 / 2.046 @ 2765-11-18 12:46 |
| 2800 | 50 | 146100 | 0.0007375 / 0.05307 / 1.405 @ 2855-05-17 12:56 | -8.78e-07 / 0.01905 / -1.798 @ 2855-05-17 12:56 |
| 2900 | 60 | 146101 | 0.001131 / 0.05774 / -2.15 @ 2903-11-22 07:01 | -2.921e-05 / 0.01871 / 1.768 @ 2982-11-20 13:11 |
| All | 2730 | 7305001 | 0.03861 / 0.2828 / 3.222 @ -1884-09-25 18:10 | -0.03992 / 1.499 / -9.627 @ -1963-09-26 12:42 |

</details>

### Venus

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.3803 / 0.7752 / 1.816 @ -1958-09-24 00:40 | 0.1006 / 5.623 / 8.551 @ -2000-03-31 06:57 | -0.04585 / 11.95 / 46.7 @ -1906-09-16 12:19 |
| -1900 | 146100 | 0.2668 / 0.683 / 1.674 @ -1884-04-05 12:10 | 0.09215 / 4.81 / 7.344 @ -1900-01-27 12:17 | -0.0505 / 11.73 / 41.72 @ -1857-10-11 05:59 |
| -1800 | 146100 | 0.219 / 0.6317 / 1.466 @ -1755-09-30 11:20 | 0.06716 / 4.113 / 6.284 @ -1800-03-19 23:37 | -0.1572 / 11.72 / 44.97 @ -1751-10-13 11:18 |
| -1700 | 146100 | 0.2373 / 0.6119 / 1.374 @ -1697-04-11 10:58 | 0.06991 / 3.506 / 5.365 @ -1700-03-14 10:59 | -0.08134 / 11.48 / 42.18 @ -1644-06-08 04:38 |
| -1600 | 146100 | 0.1298 / 0.5453 / 1.288 @ -1512-09-28 09:50 | 0.0448 / 2.952 / -4.539 @ -1600-08-03 16:22 | -0.04606 / 11.95 / -40.37 @ -1566-08-28 10:10 |
| -1500 | 146100 | 0.1465 / 0.5149 / 1.16 @ -1456-09-16 15:31 | 0.04641 / 2.496 / -3.83 @ -1500-09-24 03:46 | -0.06401 / 11.77 / 47 @ -1433-04-13 21:23 |
| -1400 | 146100 | 0.1298 / 0.4827 / 1.041 @ -1382-04-02 03:05 | 0.02833 / 2.09 / 3.221 @ -1400-02-24 09:12 | -0.106 / 12.01 / -41.57 @ -1360-07-15 14:58 |
| -1300 | 146100 | 0.05848 / 0.4472 / 0.9028 @ -1270-03-20 20:28 | 0.02903 / 1.738 / 2.694 @ -1300-04-19 08:38 | -0.07905 / 12.41 / 45.36 @ -1277-07-16 08:30 |
| -1200 | 146100 | 0.1014 / 0.4258 / -0.9225 @ -1112-06-26 19:37 | 0.01796 / 1.446 / 2.237 @ -1200-02-13 14:05 | -0.1261 / 12.2 / -51.82 @ -1120-09-14 13:39 |
| -1100 | 146100 | 0.05346 / 0.3872 / 0.8377 @ -1066-10-07 19:23 | 0.01797 / 1.188 / 1.846 @ -1100-04-07 19:33 | -0.1527 / 12.2 / -45.85 @ -1087-12-25 13:29 |
| -1000 | 146100 | 0.03318 / 0.3633 / -0.7657 @ -0982-01-04 18:57 | 0.01384 / 0.9717 / 1.522 @ -0995-04-13 01:01 | -0.1472 / 12.05 / -46.36 @ -0965-10-14 00:52 |
| -900 | 146100 | 0.06325 / 0.3473 / 0.6755 @ -0823-09-25 12:11 | 0.01066 / 0.7917 / 1.239 @ -0900-03-27 12:33 | -0.2231 / 12.22 / 44.55 @ -0812-10-04 12:08 |
| -800 | 146100 | 0.0096 / 0.3175 / -0.701 @ -0740-12-22 05:48 | 0.01021 / 0.6382 / 1 @ -0800-01-27 12:05 | -0.05139 / 11.64 / 44.32 @ -0712-06-26 23:40 |
| -700 | 146100 | 0.0274 / 0.2931 / -0.6916 @ -0682-07-25 23:32 | 0.006173 / 0.5098 / 0.8068 @ -0699-04-27 17:37 | -0.1466 / 11.89 / 45.13 @ -0681-11-19 05:32 |
| -600 | 146100 | 0.02991 / 0.2748 / -0.6881 @ -0591-09-04 23:08 | 0.006614 / 0.4066 / -0.6617 @ -0599-10-21 05:10 | -0.03675 / 12.14 / -48.81 @ -0527-05-13 22:52 |
| -500 | 146100 | -0.005317 / 0.2559 / -0.5247 @ -0479-09-09 16:39 | 0.003348 / 0.3185 / 0.5138 @ -0493-02-04 10:44 | -0.02253 / 12.35 / -43.3 @ -0434-08-09 10:27 |
| -400 | 146100 | 0.02501 / 0.2352 / 0.5251 @ -0338-04-23 22:02 | 0.003256 / 0.2481 / 0.416 @ -0373-01-24 16:11 | -0.1163 / 12.49 / -48.18 @ -0372-06-09 22:11 |
| -300 | 146100 | 0.005943 / 0.2139 / 0.5498 @ -0282-04-17 21:49 | 0.001655 / 0.1916 / -0.3275 @ -0300-08-03 03:53 | -0.1308 / 12.94 / -48.41 @ -0279-09-02 21:49 |
| -200 | 146100 | -0.002964 / 0.1977 / -0.5802 @ -0182-12-13 15:28 | 0.00177 / 0.1452 / 0.2541 @ -0186-03-02 21:29 | -0.004765 / 13.27 / 49 @ -0124-08-16 03:17 |
| -100 | 146100 | 0.01787 / 0.1834 / -0.4757 @ -0090-01-28 09:11 | 0.0009249 / 0.1097 / -0.2131 @ -0089-08-22 21:11 | -0.1303 / 13.04 / -54.59 @ -0033-08-25 09:01 |
| 0 | 146100 | -0.006327 / 0.1651 / 0.377 @ 0073-03-16 02:43 | 0.0007965 / 0.08153 / 0.157 @ 0009-04-12 02:54 | -0.1218 / 13.02 / 52.41 @ 0031-09-11 14:50 |
| 100 | 146100 | 0.003364 / 0.1491 / -0.5217 @ 0193-01-18 08:24 | 0.0004363 / 0.05942 / -0.1279 @ 0130-10-23 02:34 | -0.04722 / 13.14 / -52.57 @ 0172-02-12 02:27 |
| 200 | 146100 | 0.007921 / 0.1364 / -0.553 @ 0264-12-27 20:13 | 0.0003575 / 0.04285 / -0.1064 @ 0210-08-01 08:21 | -0.109 / 12.63 / -50.17 @ 0250-08-19 14:15 |
| 300 | 146100 | -0.008109 / 0.1238 / -0.4754 @ 0320-12-13 14:04 | 0.0006205 / 0.03069 / -0.09035 @ 0309-11-01 14:05 | -0.1234 / 12.3 / -45.72 @ 0341-10-01 08:00 |
| 400 | 146100 | 0.006659 / 0.1108 / -0.4229 @ 0412-01-28 13:49 | 0.0002157 / 0.02167 / 0.07038 @ 0439-05-04 19:44 | -0.232 / 12.36 / -44.4 @ 0422-06-08 19:47 |
| 500 | 146100 | 0.0009601 / 0.09827 / 0.3768 @ 0575-03-20 19:22 | 2.431e-05 / 0.01534 / -0.06476 @ 0512-11-18 13:32 | -0.08732 / 12 / 44.59 @ 0578-01-01 07:21 |
| 600 | 146100 | -0.003314 / 0.08799 / -0.4362 @ 0639-02-02 13:12 | -0.0001072 / 0.01165 / 0.06375 @ 0639-03-13 13:12 | -0.1339 / 11.86 / 42.92 @ 0630-09-26 07:13 |
| 700 | 146100 | 0.005475 / 0.07919 / -0.4041 @ 0786-03-06 06:50 | -1.066e-05 / 0.009605 / -0.06887 @ 0767-01-14 18:53 | -0.164 / 12.03 / -42.84 @ 0785-10-18 00:50 |
| 800 | 146100 | -0.002915 / 0.06874 / -0.3164 @ 0859-09-18 00:40 | 6.491e-05 / 0.007847 / -0.07229 @ 0858-02-22 12:41 | -0.02908 / 12.27 / -45.54 @ 0824-09-26 06:45 |
| 900 | 146100 | -0.0004624 / 0.06046 / -0.2927 @ 0914-01-31 00:34 | -0.0001475 / 0.008109 / -0.08082 @ 0922-02-06 18:33 | -0.1429 / 11.98 / -52.31 @ 0979-10-23 12:27 |
| 1000 | 146100 | 0.001525 / 0.05427 / -0.2756 @ 1069-02-27 00:19 | 7.739e-05 / 0.007626 / -0.07545 @ 1013-03-19 06:24 | -0.1113 / 11.97 / -44.83 @ 1070-12-07 06:19 |
| 1100 | 146100 | -0.00285 / 0.04869 / 0.3086 @ 1113-12-26 00:16 | -0.0002014 / 0.007426 / -0.07262 @ 1197-02-04 00:11 | -0.06854 / 12.05 / -50.32 @ 1134-11-20 00:15 |
| 1200 | 146100 | 0.001242 / 0.04398 / 0.3042 @ 1241-11-15 18:09 | -9.579e-05 / 0.007664 / -0.07533 @ 1232-03-28 12:10 | -0.1073 / 11.55 / 43.45 @ 1290-01-21 12:07 |
| 1300 | 146100 | 5.402e-05 / 0.04097 / 0.2904 @ 1396-12-13 18:04 | -3.028e-05 / 0.007139 / -0.06807 @ 1360-02-26 00:05 | -0.1102 / 11.39 / 44.96 @ 1354-01-06 12:05 |
| 1400 | 146100 | -0.0005629 / 0.04008 / -0.2765 @ 1497-08-07 12:02 | 4.514e-05 / 0.007656 / -0.07399 @ 1480-01-27 00:03 | -0.07304 / 11.39 / -42.12 @ 1476-09-04 18:03 |
| 1500 | 146100 | 0.0008154 / 0.03784 / 0.2901 @ 1552-01-12 18:01 | -0.0001951 / 0.007372 / -0.06891 @ 1579-03-05 12:01 | -0.1347 / 11.19 / -41.87 @ 1582-08-01 06:01 |
| 1600 | 146100 | -5.031e-05 / 0.03732 / -0.3226 @ 1679-11-07 23:59 | 6.308e-05 / 0.007433 / -0.06617 @ 1699-02-05 11:59 | -0.04007 / 11.15 / -43.19 @ 1631-10-03 18:00 |
| 1700 | 146100 | -7.115e-05 / 0.03777 / 0.3114 @ 1707-02-08 17:59 | 7.91e-05 / 0.007279 / -0.0641 @ 1707-02-01 23:59 | -0.137 / 11.39 / -44.89 @ 1714-11-13 05:59 |
| 1800 | 146100 | 0.0001101 / 0.03852 / -0.3494 @ 1898-11-17 11:59 | 0.0002186 / 0.007176 / -0.06701 @ 1854-03-02 17:59 | -0.04508 / 11.67 / -48.91 @ 1869-12-11 17:59 |
| 1900 | 146100 | -0.0003188 / 0.03823 / -0.3765 @ 1962-10-30 12:00 | -6.834e-05 / 0.007527 / -0.07522 @ 1918-02-12 23:59 | -0.07846 / 11.47 / 46.78 @ 1962-06-15 18:00 |
| 2000 | 146100 | -9.471e-05 / 0.03765 / -0.3969 @ 2053-12-14 12:01 | -8.291e-05 / 0.007337 / -0.06485 @ 2073-03-10 00:01 | -0.1415 / 11.67 / 50.34 @ 2097-11-07 12:02 |
| 2100 | 146100 | 0.0001561 / 0.04121 / -0.4607 @ 2117-11-27 00:03 | 0.0001209 / 0.007131 / -0.05851 @ 2137-02-21 18:04 | -0.08231 / 11.83 / 54.21 @ 2117-07-12 12:03 |
| 2200 | 146100 | 0.0001215 / 0.04238 / -0.4726 @ 2272-12-23 18:10 | 2.197e-05 / 0.007328 / -0.06697 @ 2201-02-06 00:06 | -0.1257 / 12.05 / -54.83 @ 2272-08-03 00:10 |
| 2300 | 146100 | 0.001191 / 0.04102 / -0.4828 @ 2336-12-07 18:13 | -2.487e-05 / 0.007254 / 0.06713 @ 2317-10-08 12:12 | -0.2082 / 12.3 / -64.02 @ 2336-07-19 00:13 |
| 2400 | 146100 | -0.0001713 / 0.04724 / -0.458 @ 2492-01-03 00:23 | 0.0001278 / 0.007406 / 0.08467 @ 2472-11-01 00:21 | -0.08485 / 12.94 / -61.89 @ 2464-06-17 00:21 |
| 2500 | 146100 | -0.0002261 / 0.04386 / -0.5009 @ 2555-12-18 00:27 | -0.0001231 / 0.007547 / 0.08661 @ 2536-10-19 00:26 | -0.01644 / 13.48 / -58.46 @ 2555-07-31 00:27 |
| 2600 | 146100 | 0.001023 / 0.04582 / -0.4631 @ 2619-12-01 12:33 | 0.0002772 / 0.007524 / 0.07538 @ 2691-11-11 18:39 | -0.2274 / 14.22 / -65.29 @ 2619-07-16 00:33 |
| 2700 | 146100 | -0.002317 / 0.05091 / -0.5353 @ 2774-12-27 18:47 | 0.0002244 / 0.007444 / 0.06944 @ 2755-10-29 00:45 | -0.06261 / 15.3 / -69.72 @ 2782-11-18 00:48 |
| 2800 | 146100 | 0.000703 / 0.0513 / -0.4388 @ 2838-12-11 06:54 | 3.819e-05 / 0.007686 / -0.08275 @ 2866-02-21 06:57 | -0.04724 / 16.33 / -66.29 @ 2894-11-24 07:00 |
| 2900 | 146101 | 0.001207 / 0.05854 / -0.4737 @ 2930-01-22 13:04 | 0.0001155 / 0.008336 / -0.08633 @ 2930-02-05 19:04 | -0.045 / 17.03 / -71.67 @ 2937-12-15 13:05 |

<details>
<summary>Venus against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 34 | 146100 | 0.3803 / 0.7753 / 2.22 @ -1994-10-30 06:54 | 0.1008 / 5.623 / 8.551 @ -2000-03-31 06:57 |
| -1900 | 46 | 146100 | 0.2668 / 0.6832 / 2.713 @ -1880-05-05 00:09 | 0.09207 / 4.81 / 7.344 @ -1900-01-27 12:17 |
| -1800 | 59 | 146100 | 0.219 / 0.632 / 2.337 @ -1759-11-03 17:21 | 0.06716 / 4.113 / 6.284 @ -1800-03-19 23:37 |
| -1700 | 60 | 146100 | 0.2373 / 0.6121 / 2.356 @ -1637-05-08 04:36 | 0.06992 / 3.506 / 5.365 @ -1700-03-14 10:59 |
| -1600 | 50 | 146100 | 0.1298 / 0.5455 / -2.243 @ -1524-11-06 09:55 | 0.04473 / 2.953 / -4.539 @ -1600-08-03 16:22 |
| -1500 | 39 | 146100 | 0.1465 / 0.515 / 2 @ -1402-05-11 15:12 | 0.04662 / 2.496 / -3.83 @ -1500-09-24 03:46 |
| -1400 | 39 | 146100 | 0.1298 / 0.4829 / 2.013 @ -1386-05-08 03:07 | 0.02815 / 2.09 / 3.221 @ -1400-02-24 09:12 |
| -1300 | 54 | 146100 | 0.05849 / 0.4476 / -2.539 @ -1281-11-10 08:31 | 0.02907 / 1.738 / -3.745 @ -1289-11-13 08:34 |
| -1200 | 62 | 146100 | 0.1014 / 0.4261 / 2.133 @ -1143-05-09 07:47 | 0.01796 / 1.446 / 2.784 @ -1167-05-15 13:54 |
| -1100 | 58 | 146100 | 0.05346 / 0.3876 / -2.871 @ -1038-11-11 07:14 | 0.01798 / 1.188 / -3.09 @ -1046-11-14 07:16 |
| -1000 | 32 | 146100 | 0.03315 / 0.3635 / -2.239 @ -0908-05-13 00:35 | 0.01398 / 0.9719 / 2.451 @ -0916-05-15 18:38 |
| -900 | 52 | 146100 | 0.06325 / 0.3476 / 2.135 @ -0900-05-12 12:33 | 0.01037 / 0.7918 / -2.636 @ -0803-11-16 06:05 |
| -800 | 35 | 146100 | 0.009616 / 0.3179 / -2.595 @ -0795-11-13 06:03 | 0.01036 / 0.6382 / 1.361 @ -0787-11-10 18:01 |
| -700 | 61 | 146100 | 0.0274 / 0.2936 / -2.469 @ -0665-05-16 05:28 | 0.006166 / 0.5101 / 2.122 @ -0673-05-18 23:30 |
| -600 | 59 | 146100 | 0.0299 / 0.2754 / 2.161 @ -0544-11-13 04:56 | 0.006616 / 0.407 / -2.305 @ -0560-11-18 05:00 |
| -500 | 47 | 146100 | -0.005327 / 0.2565 / -2.638 @ -0422-05-18 10:23 | 0.003422 / 0.3189 / 2.045 @ -0430-05-20 22:26 |
| -400 | 58 | 146100 | 0.02501 / 0.2358 / -1.877 @ -0309-11-16 21:55 | 0.003087 / 0.2487 / -2.077 @ -0317-11-20 03:57 |
| -300 | 25 | 146100 | 0.005954 / 0.214 / -0.9172 @ -0293-11-12 15:52 | 0.001794 / 0.1919 / 1.27 @ -0293-11-13 03:52 |
| -200 | 49 | 146100 | -0.002954 / 0.1984 / 2.105 @ -0171-05-18 21:26 | 0.001712 / 0.1461 / 2.113 @ -0187-05-23 03:29 |
| -100 | 56 | 146100 | 0.01788 / 0.1843 / 2.23 @ -0066-11-20 15:07 | 0.0009168 / 0.1111 / 2.211 @ -0058-11-17 15:05 |
| 0 | 57 | 146100 | -0.006331 / 0.166 / 2.27 @ 0072-05-20 02:43 | 0.0008097 / 0.08337 / 2.209 @ 0056-05-24 08:46 |
| 100 | 54 | 146100 | 0.003359 / 0.1501 / 2.223 @ 0177-11-21 14:26 | 0.000383 / 0.0619 / 2.347 @ 0185-11-18 14:25 |
| 200 | 28 | 146100 | 0.007905 / 0.1367 / -1.42 @ 0299-05-27 02:07 | 0.0005193 / 0.04479 / 2.119 @ 0299-05-27 08:07 |
| 300 | 49 | 146100 | -0.008091 / 0.1247 / -1.992 @ 0307-05-25 20:06 | 0.0004291 / 0.03403 / -2.051 @ 0323-05-21 20:03 |
| 400 | 46 | 146100 | 0.006661 / 0.1122 / -2.02 @ 0420-11-22 19:47 | 0.0002753 / 0.0269 / 2.28 @ 0428-11-20 13:46 |
| 500 | 60 | 146100 | 0.0009491 / 0.09984 / -2.15 @ 0550-05-27 01:26 | 2.574e-05 / 0.0236 / 2.284 @ 0542-05-29 13:27 |
| 600 | 59 | 146100 | -0.003317 / 0.08975 / -2.313 @ 0655-11-28 07:09 | -0.0001106 / 0.02102 / 2.15 @ 0671-11-23 13:07 |
| 700 | 29 | 146100 | 0.005454 / 0.08006 / 1.837 @ 0793-05-29 18:49 | 0.000139 / 0.01574 / 2.112 @ 0785-05-31 18:50 |
| 800 | 61 | 146100 | -0.002912 / 0.07106 / -2.204 @ 0898-11-29 06:36 | -0.0002394 / 0.01916 / -1.994 @ 0809-05-25 00:47 |
| 900 | 30 | 146100 | -0.0004319 / 0.06175 / 1.934 @ 0906-11-28 06:35 | 1.621e-06 / 0.01473 / 2.009 @ 0914-11-25 12:34 |
| 1000 | 63 | 146100 | 0.001519 / 0.05695 / 1.812 @ 1044-05-29 18:21 | 7.665e-05 / 0.01925 / -2.084 @ 1052-05-27 00:21 |
| 1100 | 57 | 146100 | -0.002847 / 0.05178 / 2.253 @ 1149-11-30 06:14 | -0.0002003 / 0.01881 / -2.09 @ 1133-12-05 00:15 |
| 1200 | 41 | 146100 | 0.001225 / 0.04706 / -2.137 @ 1287-05-31 06:08 | -1.186e-06 / 0.01655 / 2.076 @ 1271-06-05 00:08 |
| 1300 | 55 | 146100 | 5.309e-05 / 0.04438 / 2.062 @ 1392-12-01 06:04 | -0.0002397 / 0.01813 / -2.234 @ 1376-12-06 00:05 |
| 1400 | 26 | 146100 | -0.000552 / 0.04071 / 1.08 @ 1400-11-29 18:04 | 0.0001956 / 0.01433 / 1.794 @ 1400-11-29 06:04 |
| 1500 | 54 | 146100 | 0.0008202 / 0.04152 / 1.997 @ 1530-06-04 00:02 | -0.0002296 / 0.01809 / -1.961 @ 1538-06-01 06:02 |
| 1600 | 55 | 146100 | -4.692e-05 / 0.04113 / -2.132 @ 1627-12-06 00:00 | 6.827e-05 / 0.01904 / -2.288 @ 1619-12-09 00:01 |
| 1700 | 55 | 146100 | -8.153e-05 / 0.04171 / -2.261 @ 1773-06-04 11:59 | 0.0001068 / 0.01844 / 1.942 @ 1757-06-09 05:59 |
| 1800 | 59 | 146100 | 0.0001061 / 0.04245 / -2.275 @ 1870-12-07 23:59 | 0.0001826 / 0.01925 / -2.213 @ 1862-12-10 23:59 |
| 1900 | 16 | 146100 | -0.0003276 / 0.03845 / -0.7059 @ 1992-06-13 00:00 | 1.866e-05 / 0.01139 / 1.204 @ 1992-06-13 18:00 |
| 2000 | 62 | 146100 | -9.694e-05 / 0.04154 / 2.054 @ 2016-06-07 06:00 | -0.000228 / 0.01912 / -1.824 @ 2024-06-04 12:00 |
| 2100 | 44 | 146100 | 0.0001673 / 0.04457 / 1.93 @ 2121-12-08 00:03 | 0.0002053 / 0.01701 / -2.044 @ 2105-12-12 18:03 |
| 2200 | 58 | 146100 | 0.0001187 / 0.04595 / -2.196 @ 2259-06-09 18:09 | 3.023e-05 / 0.01878 / 1.832 @ 2243-06-14 12:08 |
| 2300 | 59 | 146100 | 0.001193 / 0.04462 / 1.919 @ 2356-12-12 12:14 | -2.49e-05 / 0.01916 / -1.977 @ 2348-12-14 18:14 |
| 2400 | 25 | 146100 | -0.0001862 / 0.04832 / -1.499 @ 2494-06-13 00:23 | 0.0002652 / 0.01404 / 1.7 @ 2486-06-15 18:22 |
| 2500 | 67 | 146100 | -0.0002324 / 0.04817 / 2.229 @ 2599-12-14 12:31 | -0.0004074 / 0.019 / -1.919 @ 2591-12-16 18:30 |
| 2600 | 25 | 146100 | 0.001042 / 0.0469 / 1.708 @ 2607-12-13 00:32 | 0.0004224 / 0.01456 / 1.96 @ 2607-12-12 12:32 |
| 2700 | 58 | 146100 | -0.002319 / 0.05391 / 1.993 @ 2753-06-12 06:45 | 0.0002221 / 0.0188 / -1.791 @ 2761-06-09 18:46 |
| 2800 | 57 | 146100 | 0.0007004 / 0.05416 / 2.193 @ 2842-12-16 12:54 | 3.717e-05 / 0.01924 / 2.024 @ 2850-12-13 12:55 |
| 2900 | 41 | 146101 | 0.001194 / 0.06064 / -1.993 @ 2988-06-15 01:11 | 0.0002213 / 0.01589 / 1.768 @ 2980-06-17 19:10 |
| All | 2425 | 7305001 | 0.03863 / 0.2864 / -2.871 @ -1038-11-11 07:14 | 0.01152 / 1.5 / 8.551 @ -2000-03-31 06:57 |

</details>

### Mars

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.4971 / 0.8159 / 2.047 @ -1958-07-19 00:40 | 0.01552 / 5.573 / -8.546 @ -2000-08-30 06:57 | 0.1081 / 16.1 / -69.64 @ -1977-06-08 18:47 |
| -1900 | 146100 | 0.3665 / 0.7071 / 1.839 @ -1864-06-19 00:02 | -0.07975 / 4.819 / -7.341 @ -1900-07-02 12:16 | -0.1217 / 16.16 / -71.58 @ -1802-04-25 23:38 |
| -1800 | 146100 | 0.3026 / 0.65 / 1.774 @ -1753-07-19 11:19 | 0.04578 / 4.106 / 6.276 @ -1799-01-01 17:37 | 0.05722 / 16.07 / 66.86 @ -1750-09-25 05:18 |
| -1700 | 146100 | 0.3092 / 0.6317 / 1.409 @ -1697-01-05 16:58 | -0.0373 / 3.469 / 5.352 @ -1700-05-03 10:59 | 0.02154 / 15.74 / 61.56 @ -1646-08-11 16:39 |
| -1600 | 146100 | 0.1894 / 0.5527 / 1.468 @ -1548-07-19 04:03 | -0.05581 / 2.955 / 4.538 @ -1600-03-08 22:22 | -0.1929 / 16.17 / -64.04 @ -1546-09-04 16:03 |
| -1500 | 146100 | 0.1961 / 0.5229 / 1.183 @ -1437-08-18 03:24 | 0.008615 / 2.492 / 3.834 @ -1500-01-10 21:46 | -0.08434 / 16.72 / -67.91 @ -1467-09-07 03:35 |
| -1400 | 146100 | 0.1715 / 0.4901 / 1.026 @ -1381-02-05 15:05 | -0.05016 / 2.073 / -3.215 @ -1400-08-26 09:11 | -0.05157 / 16.55 / -72.15 @ -1341-11-05 08:51 |
| -1300 | 146100 | 0.09374 / 0.4486 / 0.9229 @ -1270-01-26 02:28 | -0.06529 / 1.741 / -2.686 @ -1300-06-26 08:38 | -0.08565 / 16.71 / 76.58 @ -1264-05-24 14:26 |
| -1200 | 146100 | 0.1295 / 0.4298 / 1.029 @ -1138-07-18 13:45 | -0.01582 / 1.441 / 2.234 @ -1200-12-23 14:05 | -0.2519 / 17.05 / 69.99 @ -1110-12-26 19:36 |
| -1100 | 146100 | 0.07724 / 0.3884 / 0.7891 @ -1027-08-05 13:11 | -0.04417 / 1.181 / 1.848 @ -1100-04-27 07:33 | 0.09007 / 17.98 / -81.79 @ -1008-06-12 01:05 |
| -1000 | 146100 | 0.05228 / 0.3634 / 0.6782 @ -0933-07-05 00:43 | -0.0366 / 0.9718 / 1.517 @ -1000-03-05 01:03 | -0.09799 / 17.82 / -80.75 @ -0931-03-13 12:42 |
| -900 | 146100 | 0.07785 / 0.3478 / 0.6625 @ -0807-07-24 00:07 | -0.01647 / 0.79 / 1.24 @ -0899-11-18 18:33 | -0.1165 / 18.21 / -119.1 @ -0802-11-11 18:05 |
| -800 | 146100 | 0.02175 / 0.3159 / 0.5864 @ -0730-05-17 05:45 | -0.03197 / 0.6344 / -1.003 @ -0800-08-21 00:05 | 0.06256 / 17.67 / -86.7 @ -0725-12-17 23:44 |
| -700 | 146100 | 0.03709 / 0.2927 / -0.7457 @ -0647-08-11 17:23 | -0.02894 / 0.5106 / 0.8084 @ -0699-02-19 23:37 | 0.02408 / 18.54 / 81.31 @ -0675-03-13 23:31 |
| -600 | 146100 | 0.03753 / 0.2736 / 0.5486 @ -0600-07-02 17:11 | -0.01364 / 0.4047 / 0.6447 @ -0600-12-08 05:11 | -0.09561 / 19.41 / 81.81 @ -0520-02-01 22:51 |
| -500 | 146100 | 0.0006757 / 0.254 / 0.5261 @ -0491-07-22 04:43 | -0.01947 / 0.3174 / -0.5054 @ -0499-08-09 10:45 | -0.109 / 19.11 / 97.85 @ -0421-02-06 16:23 |
| -400 | 146100 | 0.02938 / 0.2344 / -0.4947 @ -0367-06-03 04:09 | -0.01376 / 0.2479 / 0.3942 @ -0400-02-26 16:18 | 0.1454 / 19.53 / 105.6 @ -0344-03-13 16:04 |
| -300 | 146100 | 0.009556 / 0.2119 / 0.4862 @ -0267-10-28 21:46 | -0.008346 / 0.1908 / 0.3264 @ -0284-08-26 09:50 | -0.08036 / 19.52 / 87.21 @ -0292-09-30 03:52 |
| -200 | 146100 | -0.0004855 / 0.1957 / 0.4298 @ -0190-07-16 15:30 | -0.01076 / 0.1447 / 0.2409 @ -0190-12-05 15:30 | -0.001038 / 18.68 / 89.16 @ -0137-06-29 21:20 |
| -100 | 146100 | 0.01985 / 0.181 / 0.4304 @ -0081-07-25 03:09 | -0.008073 / 0.1093 / -0.1834 @ -0100-03-18 21:13 | -0.03246 / 18.27 / -71.38 @ -0062-10-31 15:06 |
| 0 | 146100 | -0.005223 / 0.1625 / 0.3694 @ 0092-07-03 20:40 | -0.004516 / 0.08087 / 0.1401 @ 0047-08-09 20:47 | -0.1993 / 19.03 / 91.28 @ 0017-05-01 14:52 |
| 100 | 146100 | 0.004183 / 0.1455 / -0.4637 @ 0171-05-18 14:27 | -0.004776 / 0.05916 / 0.1057 @ 0111-07-20 20:37 | -0.09539 / 17.63 / -76.95 @ 0173-08-24 14:27 |
| 200 | 146100 | 0.008562 / 0.1323 / 0.3414 @ 0220-08-27 02:20 | -0.003023 / 0.04261 / 0.08281 @ 0220-07-30 08:20 | 0.1293 / 17.71 / -76.45 @ 0274-10-04 20:11 |
| 300 | 146100 | -0.00749 / 0.1194 / -0.301 @ 0301-11-07 14:07 | -0.001764 / 0.02972 / 0.06574 @ 0301-10-12 02:07 | 0.004061 / 16.87 / 77.83 @ 0350-04-12 13:59 |
| 400 | 146100 | 0.00688 / 0.1047 / 0.24 @ 0423-06-26 07:47 | -0.001765 / 0.02058 / -0.04371 @ 0406-06-07 01:50 | -0.1252 / 18.23 / 87.28 @ 0479-12-12 01:37 |
| 500 | 146100 | 0.0005979 / 0.09281 / -0.3899 @ 0581-05-30 07:21 | -0.001183 / 0.01415 / 0.04105 @ 0504-07-23 01:33 | -0.05267 / 18.12 / -92.87 @ 0504-08-22 19:33 |
| 600 | 146100 | -0.003484 / 0.0816 / 0.3345 @ 0630-08-19 13:13 | -0.0007497 / 0.009584 / 0.05012 @ 0630-08-02 01:13 | -0.0193 / 17.8 / -73.26 @ 0634-10-25 13:12 |
| 700 | 146100 | 0.005535 / 0.07209 / 0.265 @ 0758-11-11 18:54 | -0.0003753 / 0.006399 / 0.02454 @ 0741-09-08 12:56 | -0.04854 / 17.58 / -83.72 @ 0711-01-30 01:01 |
| 800 | 146100 | -0.003234 / 0.06126 / 0.2259 @ 0835-07-31 06:43 | -0.0002134 / 0.005105 / 0.04681 @ 0867-07-18 18:39 | -0.04042 / 18.77 / 79.76 @ 0835-06-23 12:44 |
| 900 | 146100 | -0.0004212 / 0.05322 / 0.323 @ 0961-08-19 00:29 | -0.0002843 / 0.004121 / 0.03814 @ 0914-08-03 00:34 | -0.047 / 18.62 / -75.84 @ 0967-05-29 06:28 |
| 1000 | 146100 | 0.00155 / 0.04471 / 0.2182 @ 1038-06-02 06:22 | -0.0001608 / 0.003497 / 0.02585 @ 1040-08-13 18:22 | -0.08527 / 18.7 / -89.09 @ 1068-11-10 00:19 |
| 1100 | 146100 | -0.002799 / 0.04003 / -0.2386 @ 1121-09-20 18:16 | -0.0001349 / 0.003596 / 0.03673 @ 1198-07-15 12:11 | 0.04081 / 17.83 / 86.08 @ 1121-10-09 18:16 |
| 1200 | 146100 | 0.0008192 / 0.03411 / 0.2634 @ 1245-08-14 06:09 | -8.57e-05 / 0.003578 / 0.02665 @ 1230-10-15 18:10 | -0.1301 / 18.27 / -73.73 @ 1251-04-16 00:09 |
| 1300 | 146100 | 0.0001636 / 0.02846 / 0.1975 @ 1324-09-07 00:06 | 3.984e-07 / 0.003526 / 0.04561 @ 1324-08-13 00:06 | -0.08567 / 17.37 / -85.87 @ 1375-07-07 00:05 |
| 1400 | 146100 | -0.0005112 / 0.02705 / 0.2194 @ 1452-10-30 06:03 | -0.000106 / 0.003537 / -0.02394 @ 1403-06-22 06:04 | -0.04399 / 16.92 / 69.19 @ 1452-10-10 18:03 |
| 1500 | 146100 | 0.0007635 / 0.02388 / -0.187 @ 1576-06-29 12:01 | 6.191e-05 / 0.003346 / 0.02647 @ 1561-08-03 18:01 | -0.009247 / 17.08 / -70.78 @ 1553-10-02 00:01 |
| 1600 | 146100 | -0.0004529 / 0.02336 / -0.2234 @ 1655-07-10 00:00 | 7.351e-05 / 0.003545 / 0.04096 @ 1687-08-14 17:59 | -0.006542 / 17.03 / 68.1 @ 1684-01-30 11:59 |
| 1700 | 146100 | -0.0005221 / 0.02388 / -0.2382 @ 1736-08-30 05:59 | 0.0001601 / 0.003445 / 0.02546 @ 1706-12-26 17:59 | 0.04814 / 17.15 / 94.14 @ 1736-04-28 05:59 |
| 1800 | 146100 | -1.031e-06 / 0.02344 / 0.1885 @ 1860-07-25 23:59 | -2.561e-05 / 0.003538 / -0.02862 @ 1879-10-26 17:59 | 0.155 / 17.99 / 90.7 @ 1807-11-04 05:59 |
| 1900 | 146100 | -0.0006354 / 0.02294 / 0.2152 @ 1988-10-16 00:00 | 2.634e-05 / 0.003652 / 0.03219 @ 1986-07-26 18:00 | -0.08005 / 17.96 / -95.75 @ 1962-09-16 00:00 |
| 2000 | 146100 | -0.0001476 / 0.02316 / 0.2063 @ 2067-10-20 12:01 | -0.0002121 / 0.003797 / 0.03016 @ 2018-08-13 18:00 | -0.155 / 18.15 / 93.14 @ 2092-03-05 18:02 |
| 2100 | 146100 | 0.0001788 / 0.025 / -0.2203 @ 2146-09-16 12:04 | -2.713e-05 / 0.003575 / 0.02505 @ 2146-09-21 12:04 | -0.08887 / 19.67 / -97.05 @ 2193-12-30 00:06 |
| 2200 | 146100 | 0.0002726 / 0.02469 / 0.325 @ 2270-07-31 18:09 | -9.295e-05 / 0.003371 / -0.02122 @ 2223-08-27 18:07 | -0.02919 / 19.1 / 93.88 @ 2298-08-13 18:11 |
| 2300 | 146100 | 0.0008771 / 0.02419 / -0.1655 @ 2398-08-17 12:16 | 4.639e-05 / 0.004008 / 0.03884 @ 2319-09-03 12:12 | 0.05807 / 18.59 / -88.74 @ 2300-09-14 12:11 |
| 2400 | 146100 | -5.784e-05 / 0.03018 / -0.2897 @ 2477-09-17 00:22 | -8.142e-05 / 0.003499 / 0.04834 @ 2445-09-06 06:19 | 0.03004 / 19.91 / 83.84 @ 2499-12-15 00:23 |
| 2500 | 146100 | -0.0001382 / 0.02885 / -0.2432 @ 2554-06-05 18:27 | -0.0001254 / 0.003363 / 0.02678 @ 2571-09-07 00:29 | -0.1507 / 19.97 / -88.58 @ 2524-08-30 18:25 |
| 2600 | 146100 | 0.001285 / 0.03151 / 0.248 @ 2601-08-03 06:31 | -7.226e-05 / 0.003669 / 0.0365 @ 2618-08-29 18:33 | -0.1291 / 21.1 / -85.2 @ 2631-09-24 00:34 |
| 2700 | 146100 | -0.002076 / 0.03626 / -0.2846 @ 2761-09-12 18:46 | -9.875e-05 / 0.003809 / 0.03444 @ 2776-08-18 00:47 | -0.04593 / 21.43 / -90.69 @ 2755-12-15 12:45 |
| 2800 | 146100 | 0.000445 / 0.04562 / -0.319 @ 2887-10-01 18:59 | -9.516e-05 / 0.003573 / 0.02539 @ 2840-10-02 12:54 | -0.1133 / 21.66 / 89.87 @ 2863-05-14 12:57 |
| 2900 | 146101 | 0.001161 / 0.04998 / -0.3006 @ 2964-06-19 13:08 | -0.0002156 / 0.00372 / 0.02284 @ 2981-08-24 07:11 | 0.1356 / 23.39 / -107 @ 2938-05-19 13:05 |

<details>
<summary>Mars against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 44 | 146100 | 0.4971 / 0.8161 / 2.643 @ -1978-04-06 00:48 | 0.01555 / 5.573 / 8.801 @ -1946-04-16 18:35 |
| -1900 | 43 | 146100 | 0.3665 / 0.7074 / 2.751 @ -1899-04-09 18:16 | -0.07977 / 4.819 / -8.132 @ -1874-10-18 06:06 |
| -1800 | 43 | 146100 | 0.3026 / 0.6502 / -2.342 @ -1748-10-12 23:17 | 0.04579 / 4.106 / -6.519 @ -1795-10-21 23:35 |
| -1700 | 41 | 146100 | 0.3092 / 0.632 / -2.531 @ -1669-10-17 16:48 | -0.03731 / 3.468 / 6.138 @ -1662-04-20 16:45 |
| -1600 | 42 | 146100 | 0.1894 / 0.553 / -1.949 @ -1543-10-11 04:02 | -0.05583 / 2.956 / -5.835 @ -1590-10-20 04:18 |
| -1500 | 43 | 146100 | 0.1961 / 0.5232 / -2.546 @ -1464-10-15 03:34 | 0.008617 / 2.492 / 4.763 @ -1457-04-20 03:31 |
| -1400 | 41 | 146100 | 0.1715 / 0.4905 / 2.252 @ -1385-10-18 21:06 | -0.05018 / 2.073 / -4.344 @ -1306-10-22 08:40 |
| -1300 | 45 | 146100 | 0.09374 / 0.4489 / 2.35 @ -1252-04-18 14:22 | -0.06529 / 1.741 / -3.478 @ -1227-10-26 02:14 |
| -1200 | 39 | 146100 | 0.1295 / 0.4302 / 2.534 @ -1101-10-20 01:33 | -0.01581 / 1.441 / 3.801 @ -1173-04-22 19:56 |
| -1100 | 36 | 146100 | 0.07724 / 0.3887 / 2.593 @ -1047-04-17 19:17 | -0.04413 / 1.181 / -3.342 @ -1022-10-24 07:09 |
| -1000 | 38 | 146100 | 0.05228 / 0.3639 / 1.944 @ -0975-10-15 18:55 | -0.03666 / 0.9719 / -2.683 @ -0943-10-28 00:46 |
| -900 | 49 | 146100 | 0.07787 / 0.3484 / 2.477 @ -0842-04-17 18:16 | -0.01642 / 0.7902 / 3.07 @ -0889-04-26 06:30 |
| -800 | 37 | 146100 | 0.02175 / 0.3164 / -1.98 @ -0763-04-21 05:54 | -0.03202 / 0.6346 / -2.769 @ -0738-10-26 11:47 |
| -700 | 47 | 146100 | 0.03707 / 0.2934 / -2.564 @ -0612-10-21 17:14 | -0.02886 / 0.511 / 2.462 @ -0605-04-27 23:12 |
| -600 | 39 | 146100 | 0.03753 / 0.274 / 2.09 @ -0558-04-20 05:00 | -0.0137 / 0.4049 / 1.843 @ -0526-05-01 16:52 |
| -500 | 39 | 146100 | 0.0006775 / 0.2547 / -2.063 @ -0407-10-21 10:19 | -0.01944 / 0.3179 / -2.462 @ -0454-10-29 16:32 |
| -400 | 44 | 146100 | 0.02938 / 0.2351 / -2.11 @ -0328-10-24 04:00 | -0.01374 / 0.2486 / 2.107 @ -0400-04-27 04:18 |
| -300 | 45 | 146100 | 0.00955 / 0.2127 / -2.336 @ -0274-04-23 15:48 | -0.008327 / 0.1916 / 2.023 @ -0202-10-19 21:32 |
| -200 | 39 | 146100 | -0.0004835 / 0.1967 / -2.083 @ -0123-10-23 21:17 | -0.01073 / 0.1461 / -2.322 @ -0170-10-31 21:26 |
| -100 | 43 | 146100 | 0.01985 / 0.1818 / 2.541 @ -0044-10-26 15:03 | -0.008137 / 0.1106 / 1.837 @ -0037-05-04 09:02 |
| 0 | 46 | 146100 | -0.005218 / 0.1638 / 2.28 @ 0089-04-28 02:41 | -0.004428 / 0.08286 / 1.988 @ 0082-10-22 08:42 |
| 100 | 38 | 146100 | 0.004189 / 0.1465 / 2.053 @ 0161-10-25 14:29 | -0.004839 / 0.06255 / -2.338 @ 0114-11-03 08:37 |
| 200 | 51 | 146100 | 0.008561 / 0.1339 / 2.295 @ 0240-10-29 02:16 | -0.002994 / 0.04578 / 1.824 @ 0287-10-22 08:09 |
| 300 | 39 | 146100 | -0.007489 / 0.1208 / -1.913 @ 0319-11-03 08:04 | -0.001783 / 0.03563 / -2.304 @ 0398-11-05 13:51 |
| 400 | 43 | 146100 | 0.006885 / 0.1063 / 2.087 @ 0499-04-26 07:34 | -0.001752 / 0.02804 / 2.185 @ 0452-05-04 19:42 |
| 500 | 38 | 146100 | 0.0006028 / 0.09443 / -2.334 @ 0524-11-01 07:30 | -0.001146 / 0.02054 / 1.983 @ 0571-10-25 01:22 |
| 600 | 44 | 146100 | -0.003479 / 0.08361 / 1.914 @ 0603-11-05 01:17 | -0.0007568 / 0.02244 / -2.323 @ 0682-11-08 01:05 |
| 700 | 42 | 146100 | 0.00553 / 0.07463 / -2.348 @ 0729-11-01 06:58 | -0.0003831 / 0.01898 / 1.995 @ 0736-05-08 06:57 |
| 800 | 46 | 146100 | -0.003234 / 0.06429 / -2.323 @ 0808-11-03 18:47 | -0.000209 / 0.01818 / 2.183 @ 0855-10-27 12:41 |
| 900 | 40 | 146100 | -0.000421 / 0.05605 / -1.925 @ 0934-10-31 06:32 | -0.0003251 / 0.02091 / -2.14 @ 0966-11-10 12:28 |
| 1000 | 46 | 146100 | 0.001558 / 0.04921 / 2.35 @ 1092-11-05 12:18 | -8.772e-05 / 0.01683 / 1.931 @ 1020-05-10 12:23 |
| 1100 | 40 | 146100 | -0.002786 / 0.04323 / 1.862 @ 1146-05-05 18:14 | -0.000198 / 0.01915 / 2.331 @ 1139-10-31 06:14 |
| 1200 | 40 | 146100 | 0.000824 / 0.03937 / -1.951 @ 1297-11-05 12:07 | -5.584e-05 / 0.01854 / -1.996 @ 1250-11-13 00:09 |
| 1300 | 44 | 146100 | 0.0001586 / 0.03327 / 2.213 @ 1351-05-04 00:06 | 1.25e-05 / 0.01809 / 1.852 @ 1304-05-13 00:07 |
| 1400 | 34 | 146100 | -0.0005162 / 0.03153 / 1.961 @ 1430-05-08 00:04 | -0.0001387 / 0.01812 / 2.126 @ 1423-11-02 18:04 |
| 1500 | 49 | 146100 | 0.0007702 / 0.03146 / 2.117 @ 1581-11-08 06:01 | 0.0001447 / 0.02013 / -1.935 @ 1534-11-16 12:02 |
| 1600 | 40 | 146100 | -0.0004535 / 0.02859 / 2.11 @ 1660-11-10 18:00 | 8.107e-06 / 0.01687 / 1.97 @ 1628-11-01 06:00 |
| 1700 | 46 | 146100 | -0.0005158 / 0.03149 / 1.948 @ 1714-05-10 05:59 | 0.0002375 / 0.02048 / -2.073 @ 1739-11-15 17:59 |
| 1800 | 37 | 146100 | -7.289e-06 / 0.02857 / 2.295 @ 1865-11-10 23:59 | -8.68e-05 / 0.01811 / -1.82 @ 1818-11-18 23:59 |
| 1900 | 50 | 146100 | -0.0006324 / 0.03136 / -2.299 @ 1919-05-10 05:59 | 0.0001123 / 0.01823 / 2.095 @ 1912-11-04 23:59 |
| 2000 | 33 | 146100 | -0.0001525 / 0.028 / -1.904 @ 2070-11-11 06:01 | -0.0002164 / 0.01851 / -2.269 @ 2023-11-18 06:00 |
| 2100 | 43 | 146100 | 0.0001841 / 0.03065 / -2.306 @ 2149-11-14 12:04 | -2.575e-05 / 0.0204 / 2.214 @ 2196-11-07 00:06 |
| 2200 | 44 | 146100 | 0.0002678 / 0.03209 / -2.225 @ 2203-05-12 06:06 | -6.37e-05 / 0.0159 / -1.507 @ 2228-11-17 18:08 |
| 2300 | 38 | 146100 | 0.0008825 / 0.02894 / -1.878 @ 2354-11-15 00:14 | -5.825e-06 / 0.01999 / 2.154 @ 2361-05-19 00:14 |
| 2400 | 48 | 146100 | -4.826e-05 / 0.0367 / 2.219 @ 2487-05-12 06:22 | -5.162e-05 / 0.01893 / 1.97 @ 2480-11-09 12:22 |
| 2500 | 41 | 146100 | -0.0001412 / 0.03387 / -2.021 @ 2559-11-14 06:28 | -0.0001404 / 0.01791 / -2.07 @ 2591-11-23 12:30 |
| 2600 | 47 | 146100 | 0.001285 / 0.03651 / 1.904 @ 2638-11-16 18:34 | -7.642e-05 / 0.02175 / 2.181 @ 2645-05-21 00:35 |
| 2700 | 40 | 146100 | -0.00207 / 0.04106 / 2.022 @ 2771-05-15 00:47 | -0.000109 / 0.01709 / -2.007 @ 2796-11-23 00:49 |
| 2800 | 48 | 146100 | 0.0004446 / 0.04881 / 2.018 @ 2850-05-18 06:55 | -7.55e-05 / 0.01955 / -1.852 @ 2875-11-26 06:58 |
| 2900 | 35 | 146101 | 0.001163 / 0.05291 / -1.825 @ 2922-11-20 13:03 | -0.0002038 / 0.01868 / 2.254 @ 2969-11-13 01:09 |
| All | 2107 | 7305001 | 0.05249 / 0.2914 / 2.751 @ -1899-04-09 18:16 | -0.009721 / 1.494 / 8.801 @ -1946-04-16 18:35 |

</details>

### Jupiter

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.4162 / 0.757 / 1.448 @ -1940-08-25 12:32 | 0.0445 / 5.628 / 8.523 @ -1998-05-22 00:56 | 0.259 / 46.67 / 189.7 @ -1941-10-11 18:33 |
| -1900 | 146100 | 0.2987 / 0.6663 / 1.273 @ -1810-08-28 11:41 | -0.4213 / 4.824 / -7.305 @ -1897-09-15 12:15 | 0.1927 / 43.64 / 159.7 @ -1822-11-01 11:46 |
| -1800 | 146100 | 0.2435 / 0.6175 / 1.246 @ -1791-03-18 11:34 | -0.07308 / 4.102 / 6.244 @ -1796-03-25 17:36 | 0.1953 / 46.62 / -174.4 @ -1715-09-22 23:05 |
| -1700 | 146100 | 0.2577 / 0.6019 / 1.144 @ -1698-10-02 22:58 | -0.1902 / 3.48 / -5.312 @ -1696-12-08 22:58 | 0.2479 / 42.94 / -158.1 @ -1666-01-02 10:47 |
| -1600 | 146100 | 0.1454 / 0.5343 / 0.9917 @ -1567-03-17 16:10 | -0.182 / 2.956 / -4.539 @ -1600-03-20 22:22 | 0.4409 / 47.06 / 167 @ -1560-11-27 16:08 |
| -1500 | 146100 | 0.1596 / 0.5074 / 0.8979 @ -1494-04-18 09:44 | -0.03845 / 2.493 / 3.832 @ -1500-06-04 21:46 | 0.5115 / 46.49 / -173.9 @ -1406-02-04 09:14 |
| -1400 | 146100 | 0.139 / 0.4764 / 0.8817 @ -1400-03-18 15:12 | -0.1986 / 2.098 / -3.213 @ -1399-09-18 21:11 | 0.03123 / 45.91 / 179.5 @ -1325-03-13 20:46 |
| -1300 | 146100 | 0.06732 / 0.4408 / 0.8406 @ -1288-08-22 02:34 | 0.002995 / 1.746 / 2.681 @ -1298-04-03 08:37 | 0.2564 / 50.73 / 189.9 @ -1205-10-31 14:06 |
| -1200 | 146100 | 0.1076 / 0.4221 / 0.7152 @ -1121-10-01 07:40 | -0.1432 / 1.448 / -2.226 @ -1197-02-10 20:04 | 0.04001 / 46.07 / -201.5 @ -1172-11-27 19:56 |
| -1100 | 146100 | 0.05841 / 0.3837 / 0.6696 @ -1047-10-22 01:17 | -0.01842 / 1.186 / 1.834 @ -1097-07-10 01:32 | 0.0977 / 53.06 / -216.3 @ -1050-10-22 01:18 |
| -1000 | 146100 | 0.03754 / 0.3597 / 0.6295 @ -0991-08-25 19:00 | -0.07133 / 0.9692 / -1.505 @ -0996-10-04 19:01 | 0.02466 / 50.67 / 203.3 @ -0978-06-16 06:56 |
| -900 | 146100 | 0.06583 / 0.3445 / 0.5963 @ -0898-09-29 18:32 | -0.04525 / 0.7891 / 1.224 @ -0895-04-23 06:32 | 0.8077 / 52.73 / -210.2 @ -0857-12-06 00:21 |
| -800 | 146100 | 0.01148 / 0.3145 / 0.5209 @ -0787-08-22 00:01 | -0.02049 / 0.6374 / 1.001 @ -0800-04-07 12:05 | 0.1528 / 52.02 / 190 @ -0790-02-20 12:02 |
| -700 | 146100 | 0.02864 / 0.2901 / 0.491 @ -0693-04-04 23:35 | -0.04899 / 0.513 / -0.8059 @ -0699-01-05 17:37 | 0.8366 / 48.51 / -193.2 @ -0669-09-09 11:29 |
| -600 | 146100 | 0.03127 / 0.2725 / 0.4677 @ -0600-03-15 05:11 | -0.002357 / 0.4066 / 0.6391 @ -0598-02-19 23:10 | -0.5242 / 51.77 / -197.9 @ -0554-10-26 10:59 |
| -500 | 146100 | -0.004661 / 0.2529 / 0.4312 @ -0469-09-16 04:36 | -0.03441 / 0.3206 / -0.5035 @ -0498-10-09 16:45 | -0.09027 / 49.19 / 195.5 @ -0434-10-26 04:27 |
| -400 | 146100 | 0.02546 / 0.2325 / -0.3804 @ -0330-06-25 04:00 | -0.003236 / 0.2478 / 0.395 @ -0397-11-24 04:17 | -0.242 / 53.59 / -195.7 @ -0314-08-18 15:57 |
| -300 | 146100 | 0.006382 / 0.2112 / 0.3592 @ -0209-09-08 03:34 | -0.0168 / 0.1904 / -0.3034 @ -0297-12-11 15:53 | -0.05374 / 54.93 / 212.6 @ -0246-08-03 21:42 |
| -200 | 146100 | -0.002857 / 0.1946 / 0.3277 @ -0171-04-25 03:26 | -0.007616 / 0.1448 / 0.229 @ -0195-03-19 09:31 | -0.2277 / 54.3 / 210.3 @ -0125-03-19 09:17 |
| -100 | 146100 | 0.01787 / 0.1801 / -0.3161 @ -0089-10-07 15:11 | -0.005449 / 0.109 / 0.1764 @ -0100-02-14 09:13 | 0.2621 / 58.72 / -212.9 @ -0005-02-22 20:56 |
| 0 | 146100 | -0.006878 / 0.1621 / 0.2848 @ 0033-02-25 08:50 | -0.007451 / 0.08127 / -0.1336 @ 0000-10-28 20:55 | -0.9475 / 51.8 / -208.7 @ 0067-07-14 08:44 |
| 100 | 146100 | 0.003153 / 0.144 / 0.2483 @ 0146-05-02 08:31 | -0.001025 / 0.0592 / 0.09662 @ 0101-05-06 08:39 | -0.03895 / 58.58 / 230.7 @ 0101-10-22 08:39 |
| 200 | 146100 | 0.008004 / 0.1308 / 0.2482 @ 0219-06-02 20:20 | -0.004693 / 0.04259 / -0.07179 @ 0202-08-01 20:23 | 0.1851 / 54.33 / -209.4 @ 0256-10-11 20:14 |
| 300 | 146100 | -0.007834 / 0.1186 / -0.2304 @ 0340-12-01 14:00 | -0.0007024 / 0.02965 / 0.05231 @ 0303-03-31 08:06 | 0.1715 / 56.27 / -213 @ 0370-11-27 19:55 |
| 400 | 146100 | 0.006646 / 0.1035 / 0.1919 @ 0479-08-16 01:37 | -0.002016 / 0.02054 / -0.03465 @ 0416-07-12 07:48 | 0.07272 / 58.55 / 228.9 @ 0491-12-05 19:35 |
| 500 | 146100 | 0.0004124 / 0.09047 / -0.1788 @ 0527-01-11 07:30 | -0.0006251 / 0.01356 / 0.02595 @ 0504-08-21 19:33 | 0.7096 / 57.08 / 220.1 @ 0564-07-05 07:24 |
| 600 | 146100 | -0.003814 / 0.08038 / -0.1821 @ 0600-11-22 13:18 | -0.0006102 / 0.009162 / -0.01789 @ 0606-05-18 07:17 | 0.7443 / 58.77 / -223.4 @ 0611-11-24 01:16 |
| 700 | 146100 | 0.005209 / 0.06936 / -0.1451 @ 0731-01-08 06:58 | -0.000396 / 0.006066 / -0.01375 @ 0712-03-23 01:01 | -0.5634 / 58.81 / 213.4 @ 0718-10-10 07:00 |
| 800 | 146100 | -0.003279 / 0.05928 / 0.1306 @ 0834-07-10 18:44 | 0.0001003 / 0.003668 / -0.008618 @ 0807-03-21 06:47 | 0.7049 / 59.25 / -220.4 @ 0838-07-19 18:43 |
| 900 | 146100 | -0.0004521 / 0.05054 / 0.1396 @ 0908-09-24 06:35 | -0.0001736 / 0.002508 / -0.007938 @ 0938-03-30 06:31 | -0.2176 / 63.07 / -229.7 @ 0992-10-22 12:26 |
| 1000 | 146100 | 0.001627 / 0.04232 / 0.1167 @ 1038-09-29 06:22 | 0.0001094 / 0.002068 / -0.008499 @ 1008-05-02 00:24 | 0.2737 / 60.07 / 245.1 @ 1027-02-06 00:23 |
| 1100 | 146100 | -0.002516 / 0.03612 / -0.105 @ 1177-06-11 12:12 | -0.0003535 / 0.001574 / 0.006032 @ 1118-12-31 18:16 | -0.08247 / 61.92 / 228.9 @ 1107-05-04 00:17 |
| 1200 | 146100 | 0.0008975 / 0.02989 / 0.1087 @ 1298-10-04 18:07 | 0.0001565 / 0.00158 / -0.005247 @ 1245-04-18 18:09 | -0.9689 / 59.17 / 225.8 @ 1262-11-28 06:08 |
| 1300 | 146100 | 5.036e-05 / 0.02417 / 0.07601 @ 1337-10-03 18:06 | 0.000175 / 0.00144 / -0.005372 @ 1304-03-13 12:07 | -0.2885 / 60.77 / -252 @ 1334-08-19 06:06 |
| 1400 | 146100 | -0.0008224 / 0.02229 / -0.09908 @ 1418-10-10 12:04 | -6.782e-05 / 0.001559 / -0.006311 @ 1451-07-06 06:03 | 0.08112 / 63.85 / 232.6 @ 1454-08-05 00:03 |
| 1500 | 146100 | 0.0007635 / 0.01958 / -0.08312 @ 1572-10-28 12:01 | -8.514e-05 / 0.001486 / 0.005403 @ 1524-10-18 06:02 | -0.2155 / 64.88 / -248.4 @ 1570-08-17 18:01 |
| 1600 | 146100 | -0.0001547 / 0.01974 / -0.07872 @ 1606-06-22 12:01 | 6.369e-05 / 0.00147 / 0.00649 @ 1611-02-09 18:01 | 0.2615 / 67.9 / -243.9 @ 1691-04-09 23:59 |
| 1700 | 146100 | -0.0003646 / 0.01872 / -0.09045 @ 1760-07-17 23:59 | 3.161e-05 / 0.001354 / 0.00619 @ 1702-03-25 05:59 | -0.2827 / 67.57 / -278 @ 1763-10-23 17:59 |
| 1800 | 146100 | -3.186e-05 / 0.01847 / -0.07725 @ 1882-12-22 17:59 | -0.0002408 / 0.001501 / 0.006294 @ 1877-06-15 05:59 | -0.09523 / 65.84 / -266.3 @ 1878-12-24 23:59 |
| 1900 | 146100 | -0.0001135 / 0.01788 / 0.07634 @ 1915-09-14 17:59 | -0.0002398 / 0.001392 / 0.006856 @ 1961-07-24 23:59 | -0.4646 / 68.29 / -246.1 @ 1999-09-13 18:00 |
| 2000 | 146100 | -0.0002999 / 0.01801 / 0.08914 @ 2069-10-07 12:01 | 0.0001154 / 0.001447 / 0.005156 @ 2009-09-19 00:00 | -0.05031 / 62.84 / -244.9 @ 2072-03-04 00:01 |
| 2100 | 146100 | 0.0002173 / 0.01907 / -0.09606 @ 2189-10-05 06:06 | 0.0001021 / 0.001414 / 0.006602 @ 2178-11-04 06:05 | -0.3569 / 68.64 / 247.2 @ 2186-09-23 00:06 |
| 2200 | 146100 | -3.367e-05 / 0.01845 / 0.07364 @ 2262-12-14 00:09 | 1.463e-05 / 0.001485 / 0.006127 @ 2248-12-07 06:08 | 0.1282 / 64.58 / -237.8 @ 2259-11-13 06:09 |
| 2300 | 146100 | 0.0007585 / 0.02006 / 0.08728 @ 2376-07-29 06:15 | 0.0001625 / 0.001502 / -0.006003 @ 2382-01-05 18:15 | -0.4359 / 69.46 / 263.8 @ 2381-03-25 00:15 |
| 2400 | 146100 | -0.0005327 / 0.02213 / -0.087 @ 2424-07-21 06:18 | -6.68e-06 / 0.001545 / 0.005979 @ 2472-10-30 00:21 | -0.1311 / 70.95 / -266.3 @ 2495-09-29 12:23 |
| 2500 | 146100 | -0.0003478 / 0.02214 / -0.07993 @ 2531-07-31 00:26 | -4.899e-05 / 0.0015 / -0.005166 @ 2501-04-05 06:23 | 0.5351 / 66.71 / 265.7 @ 2569-02-07 06:29 |
| 2600 | 146100 | 0.001371 / 0.02838 / -0.1134 @ 2685-08-30 12:39 | 2.967e-05 / 0.001574 / 0.005881 @ 2648-06-13 00:35 | 0.4688 / 75.86 / -265.8 @ 2688-11-29 06:39 |
| 2700 | 146100 | -0.00226 / 0.03204 / 0.1083 @ 2732-08-22 06:43 | 4.181e-06 / 0.001491 / 0.005229 @ 2781-08-15 00:48 | -0.6896 / 69.2 / 258.9 @ 2736-07-23 12:43 |
| 2800 | 146100 | 0.0006494 / 0.03792 / 0.1329 @ 2805-10-17 06:50 | 0.0002856 / 0.001663 / -0.005422 @ 2858-03-06 06:56 | 0.4018 / 75.54 / 265.1 @ 2803-07-10 18:50 |
| 2900 | 146101 | 0.001183 / 0.04561 / 0.135 @ 2993-06-10 07:12 | -0.0001224 / 0.001874 / 0.006431 @ 2957-07-30 07:08 | 0.2984 / 75.01 / 297.4 @ 2924-01-20 13:04 |

<details>
<summary>Jupiter against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 22 | 146100 | 0.4162 / 0.7571 / 2.971 @ -1978-11-16 06:48 | 0.04452 / 5.628 / 8.523 @ -1998-05-22 00:56 |
| -1900 | 25 | 146100 | 0.2987 / 0.6665 / 3.028 @ -1883-11-21 00:10 | -0.4212 / 4.824 / -7.305 @ -1897-09-15 12:15 |
| -1800 | 29 | 146100 | 0.2435 / 0.6178 / 3.033 @ -1717-11-20 23:06 | -0.0731 / 4.102 / 6.244 @ -1796-03-25 17:36 |
| -1700 | 32 | 146100 | 0.2577 / 0.6022 / 3.046 @ -1604-05-28 16:24 | -0.1902 / 3.48 / -5.312 @ -1696-12-08 22:58 |
| -1600 | 26 | 146100 | 0.1454 / 0.5346 / -2.723 @ -1539-11-25 04:00 | -0.182 / 2.956 / -4.539 @ -1600-03-20 22:22 |
| -1500 | 27 | 146100 | 0.1596 / 0.5077 / 3.024 @ -1456-11-24 21:31 | -0.03842 / 2.493 / 3.832 @ -1500-06-04 21:46 |
| -1400 | 25 | 146100 | 0.139 / 0.4766 / 2.098 @ -1343-06-03 02:52 | -0.1986 / 2.098 / -3.213 @ -1399-09-18 21:11 |
| -1300 | 30 | 146100 | 0.06733 / 0.4411 / 2.401 @ -1272-05-29 20:28 | 0.002959 / 1.746 / 2.681 @ -1298-04-03 08:37 |
| -1200 | 28 | 146100 | 0.1076 / 0.4225 / -2.721 @ -1112-11-30 07:37 | -0.1433 / 1.448 / 2.409 @ -1165-06-09 01:54 |
| -1100 | 30 | 146100 | 0.05841 / 0.3842 / 2.916 @ -1029-12-01 07:11 | -0.01845 / 1.186 / 2.152 @ -1082-06-09 07:28 |
| -1000 | 29 | 146100 | 0.03754 / 0.3601 / 2.503 @ -0934-12-06 00:43 | -0.07129 / 0.9693 / 1.96 @ -0999-06-09 19:02 |
| -900 | 25 | 146100 | 0.06583 / 0.3449 / -2.556 @ -0851-12-06 12:19 | -0.04523 / 0.7892 / -2.254 @ -0839-12-11 00:15 |
| -800 | 25 | 146100 | 0.01149 / 0.3148 / 2.081 @ -0768-12-05 05:56 | -0.0205 / 0.6376 / -2.179 @ -0756-12-09 23:52 |
| -700 | 32 | 146100 | 0.02864 / 0.2907 / 2.687 @ -0602-12-05 05:11 | -0.04898 / 0.5133 / 2.059 @ -0655-06-13 11:25 |
| -600 | 32 | 146100 | 0.03126 / 0.2732 / 2.419 @ -0584-06-08 11:07 | -0.002383 / 0.4069 / -1.856 @ -0525-05-30 04:52 |
| -500 | 26 | 146100 | -0.004647 / 0.2534 / 2.049 @ -0430-06-04 04:26 | -0.0344 / 0.321 / -2.15 @ -0412-12-15 10:21 |
| -400 | 25 | 146100 | 0.02547 / 0.233 / -2.033 @ -0347-06-03 22:04 | -0.003221 / 0.2484 / -2.058 @ -0329-12-15 16:00 |
| -300 | 25 | 146100 | 0.006375 / 0.2118 / -2.251 @ -0258-12-11 09:44 | -0.01678 / 0.191 / -2.103 @ -0246-12-15 21:41 |
| -200 | 30 | 146100 | -0.002848 / 0.1954 / -2.043 @ -0104-12-06 15:13 | -0.007571 / 0.1459 / 2.138 @ -0199-12-02 09:32 |
| -100 | 29 | 146100 | 0.01787 / 0.1809 / -2.159 @ -0086-06-10 21:10 | -0.005495 / 0.1104 / -2.095 @ -0015-06-04 20:58 |
| 0 | 32 | 146100 | -0.006892 / 0.1632 / -2.071 @ 0009-06-14 20:54 | -0.007482 / 0.08317 / -2.255 @ 0098-12-20 08:39 |
| 100 | 28 | 146100 | 0.00316 / 0.1449 / 1.982 @ 0163-06-09 08:29 | -0.0009983 / 0.06179 / -2.194 @ 0181-12-20 08:26 |
| 200 | 25 | 146100 | 0.008009 / 0.1318 / 2.211 @ 0252-12-15 14:15 | -0.004672 / 0.04569 / 2.134 @ 0228-12-06 14:18 |
| 300 | 27 | 146100 | -0.007829 / 0.1197 / -2.293 @ 0341-06-14 14:00 | -0.0006877 / 0.03429 / 2.133 @ 0394-12-07 01:51 |
| 400 | 30 | 146100 | 0.006649 / 0.1049 / 2.142 @ 0436-06-18 07:45 | -0.002024 / 0.02753 / -2.233 @ 0495-06-09 01:35 |
| 500 | 32 | 146100 | 0.0003986 / 0.09245 / -2.13 @ 0584-12-16 01:20 | -0.0006484 / 0.02149 / -2.194 @ 0525-12-25 19:30 |
| 600 | 33 | 146100 | -0.003799 / 0.08261 / -2.212 @ 0679-12-22 01:06 | -0.0006121 / 0.0208 / -2.382 @ 0608-12-26 01:17 |
| 700 | 27 | 146100 | 0.005197 / 0.07116 / 2.267 @ 0762-12-22 00:53 | -0.0004039 / 0.01896 / 2.016 @ 0792-06-29 18:49 |
| 800 | 26 | 146100 | -0.003283 / 0.06153 / -2.048 @ 0845-12-21 12:42 | 0.0001176 / 0.01669 / 2.17 @ 0821-12-12 06:45 |
| 900 | 30 | 146100 | -0.0004359 / 0.05346 / 2.111 @ 0934-06-20 00:32 | -0.0001434 / 0.01859 / 2.156 @ 0904-12-12 12:35 |
| 1000 | 29 | 146100 | 0.001644 / 0.04561 / 2.001 @ 1023-12-27 00:23 | 0.0001037 / 0.01736 / -2.071 @ 1035-12-31 18:22 |
| 1100 | 34 | 146100 | -0.002516 / 0.04117 / 2.09 @ 1112-06-24 18:16 | -0.0003722 / 0.01742 / -2.219 @ 1119-01-01 00:16 |
| 1200 | 32 | 146100 | 0.0009149 / 0.03494 / -2.105 @ 1278-06-24 06:08 | 0.0001434 / 0.0186 / 2.12 @ 1248-12-16 12:09 |
| 1300 | 31 | 146100 | 4.578e-05 / 0.02982 / 2.187 @ 1373-06-28 18:05 | 0.0002337 / 0.0188 / 2.276 @ 1302-07-04 18:07 |
| 1400 | 28 | 146100 | -0.0008367 / 0.02793 / -2.182 @ 1438-12-27 06:03 | -2.738e-05 / 0.01811 / 2.068 @ 1497-12-17 06:02 |
| 1500 | 29 | 146100 | 0.0007527 / 0.02647 / -2.181 @ 1539-07-01 00:02 | -0.0001019 / 0.01902 / -2.141 @ 1598-06-20 06:01 |
| 1600 | 29 | 146100 | -0.0001493 / 0.02711 / -2.403 @ 1604-12-27 00:01 | 5.619e-05 / 0.01715 / -2.27 @ 1629-01-04 18:00 |
| 1700 | 33 | 146100 | -0.0003552 / 0.02684 / 2.193 @ 1705-06-30 05:59 | 4.56e-06 / 0.01804 / -2.128 @ 1764-06-19 17:59 |
| 1800 | 31 | 146100 | -4.538e-05 / 0.02545 / -2.077 @ 1866-01-01 05:59 | -0.0002108 / 0.01924 / 2.236 @ 1895-07-10 11:59 |
| 1900 | 29 | 146100 | -9.795e-05 / 0.02471 / 2.132 @ 1954-06-30 11:59 | -0.0002233 / 0.01742 / 2.343 @ 1924-12-23 05:59 |
| 2000 | 31 | 146100 | -0.0002993 / 0.02505 / -2.04 @ 2044-01-06 00:00 | 0.0001119 / 0.01874 / 2.192 @ 2007-12-23 06:00 |
| 2100 | 30 | 146100 | 0.0002195 / 0.02658 / 2.124 @ 2132-07-04 06:04 | 0.0001161 / 0.01918 / -2.13 @ 2191-06-24 12:06 |
| 2200 | 37 | 146100 | -2.247e-05 / 0.02838 / 2.291 @ 2215-07-05 06:07 | -1.022e-05 / 0.01793 / 2.179 @ 2239-07-15 06:08 |
| 2300 | 29 | 146100 | 0.0007358 / 0.02665 / 2.056 @ 2381-07-04 18:15 | 0.000173 / 0.01814 / 2.212 @ 2322-07-15 12:12 |
| 2400 | 34 | 146100 | -0.0005599 / 0.02845 / 2.096 @ 2459-01-05 18:20 | 9.337e-06 / 0.01923 / 2.383 @ 2434-12-27 18:19 |
| 2500 | 31 | 146100 | -0.0003427 / 0.02745 / 1.917 @ 2554-01-10 12:27 | -1.915e-05 / 0.01876 / 2.187 @ 2517-12-28 06:25 |
| 2600 | 33 | 146100 | 0.001362 / 0.03369 / 2.112 @ 2637-01-11 00:34 | 5.834e-05 / 0.01904 / -2.224 @ 2649-01-15 18:35 |
| 2700 | 34 | 146100 | -0.002243 / 0.0378 / 2.25 @ 2708-01-07 18:41 | -3.657e-05 / 0.01898 / -2.207 @ 2784-06-30 00:48 |
| 2800 | 36 | 146100 | 0.0006525 / 0.04316 / -2.208 @ 2803-01-11 18:50 | 0.0002802 / 0.01802 / 2.07 @ 2862-01-01 18:57 |
| 2900 | 33 | 146101 | 0.001179 / 0.04911 / -2.365 @ 2969-01-11 01:09 | -0.0001079 / 0.01966 / -2.291 @ 2993-01-19 19:12 |
| All | 1475 | 7305001 | 0.04223 / 0.2805 / 3.046 @ -1604-05-28 16:24 | -0.02982 / 1.5 / 8.523 @ -1998-05-22 00:56 |

</details>

### Saturn

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.3904 / 0.7617 / 1.526 @ -1996-03-03 18:55 | -1.085 / 5.681 / -8.455 @ -1993-10-01 12:54 | -1.049 / 64.12 / 354.3 @ -1913-11-16 12:21 |
| -1900 | 146100 | 0.2727 / 0.6412 / 1.28 @ -1847-04-17 17:56 | -0.1484 / 4.746 / 7.222 @ -1889-04-10 00:12 | 0.7457 / 51.98 / 308.4 @ -1832-04-06 17:50 |
| -1800 | 146100 | 0.2192 / 0.6323 / 1.283 @ -1790-04-04 17:34 | -0.2326 / 4.081 / 6.285 @ -1800-01-25 23:37 | -0.1431 / 65.98 / 335.7 @ -1793-03-05 17:35 |
| -1700 | 146100 | 0.2323 / 0.582 / 1.103 @ -1642-03-21 16:38 | -0.5969 / 3.521 / -5.339 @ -1699-10-22 04:59 | 0.4554 / 57.84 / -326.1 @ -1673-04-22 10:49 |
| -1600 | 146100 | 0.1283 / 0.5424 / 1.028 @ -1568-09-07 04:11 | 0.1367 / 2.986 / 4.499 @ -1595-04-30 04:20 | -0.1576 / 67.65 / -300.3 @ -1593-05-01 16:20 |
| -1500 | 146100 | 0.1476 / 0.5027 / 0.9382 @ -1437-03-08 03:24 | -0.4669 / 2.516 / -3.783 @ -1493-10-13 09:44 | -0.8182 / 65.89 / -284.4 @ -1417-10-29 15:17 |
| -1400 | 146100 | 0.1272 / 0.4705 / 0.8777 @ -1363-09-21 20:59 | -0.06684 / 2.054 / 3.158 @ -1389-05-09 03:08 | 1.471 / 56.67 / -257.5 @ -1316-10-07 08:43 |
| -1300 | 146100 | 0.05628 / 0.447 / 0.8006 @ -1288-03-11 14:34 | -0.07397 / 1.73 / 2.691 @ -1300-03-03 14:38 | 0.6203 / 58.73 / 289.3 @ -1216-03-16 14:10 |
| -1200 | 146100 | 0.09692 / 0.4143 / 0.7199 @ -1158-03-28 07:52 | -0.2404 / 1.455 / -2.231 @ -1199-11-18 02:04 | -2.458 / 52.92 / -280.3 @ -1178-03-10 19:58 |
| -1100 | 146100 | 0.05135 / 0.3888 / 0.6864 @ -1083-03-25 01:28 | 0.07057 / 1.199 / 1.827 @ -1094-03-18 01:31 | 0.5916 / 65.12 / 325.4 @ -1097-05-04 19:32 |
| -1000 | 146100 | 0.03183 / 0.3561 / 0.5989 @ -0934-03-01 00:43 | -0.1628 / 0.9777 / -1.495 @ -0993-11-22 07:00 | 1.211 / 70.79 / 402.8 @ -0978-06-01 06:56 |
| -900 | 146100 | 0.06101 / 0.3443 / 0.5853 @ -0879-04-18 12:27 | -0.0211 / 0.7761 / 1.207 @ -0888-03-14 18:30 | 1.452 / 73.9 / 416.5 @ -0859-07-20 06:21 |
| -800 | 146100 | 0.007319 / 0.3148 / 0.5114 @ -0730-03-24 17:45 | -0.01479 / 0.6353 / 1 @ -0800-03-24 12:05 | 2.191 / 68.57 / 436.1 @ -0740-10-27 23:48 |
| -700 | 146100 | 0.02489 / 0.2888 / 0.4788 @ -0656-09-10 23:25 | -0.0825 / 0.5159 / -0.8005 @ -0699-12-25 23:37 | -0.8303 / 69.13 / -380.1 @ -0620-11-03 05:16 |
| -600 | 146100 | 0.02823 / 0.2731 / 0.445 @ -0600-03-15 05:11 | 0.0268 / 0.4088 / 0.6328 @ -0594-04-13 17:09 | 0.7259 / 57.17 / 300.4 @ -0501-04-12 04:46 |
| -500 | 146100 | -0.006569 / 0.2513 / 0.3966 @ -0451-09-25 16:31 | -0.05043 / 0.3195 / -0.4986 @ -0492-02-15 16:43 | -0.4456 / 54.32 / 347.4 @ -0500-10-11 22:45 |
| -400 | 146100 | 0.02385 / 0.233 / 0.3732 @ -0376-03-14 10:12 | -0.005871 / 0.2429 / 0.3858 @ -0388-12-13 16:14 | 0.3825 / 67.39 / 319.7 @ -0381-11-11 04:13 |
| -300 | 146100 | 0.004863 / 0.2101 / 0.3564 @ -0265-04-01 15:46 | -0.0003694 / 0.1909 / 0.3083 @ -0300-08-29 09:53 | -0.7097 / 66.86 / -283.6 @ -0266-12-15 15:46 |
| -200 | 146100 | -0.004311 / 0.1944 / -0.3112 @ -0125-05-17 09:17 | -0.02217 / 0.1469 / -0.2339 @ -0199-12-29 21:32 | 0.5553 / 66.38 / 292.9 @ -0124-07-11 15:17 |
| -100 | 146100 | 0.01689 / 0.1797 / 0.2894 @ -0023-03-14 14:59 | 0.008755 / 0.1102 / 0.1746 @ -0093-03-11 09:12 | 0.718 / 63.38 / 323 @ -0005-08-26 02:56 |
| 0 | 146100 | -0.007378 / 0.1604 / 0.2515 @ 0014-03-25 08:53 | -0.01124 / 0.08059 / -0.1316 @ 0008-10-18 02:54 | -0.3068 / 48.7 / -249.6 @ 0092-07-11 14:40 |
| 100 | 146100 | 0.002639 / 0.1441 / -0.2353 @ 0135-07-30 02:33 | -0.001175 / 0.05775 / 0.09577 @ 0112-06-25 14:37 | 0.488 / 58.94 / -331.1 @ 0115-10-22 20:36 |
| 200 | 146100 | 0.007788 / 0.13 / -0.2186 @ 0210-01-15 20:21 | 0.000586 / 0.04252 / 0.0719 @ 0200-07-07 14:23 | 0.2385 / 66.19 / 286.5 @ 0235-12-14 08:17 |
| 300 | 146100 | -0.008456 / 0.1177 / 0.1953 @ 0351-03-22 07:59 | -0.00426 / 0.03039 / -0.05066 @ 0301-11-18 08:07 | 1.152 / 65.6 / 342.7 @ 0349-06-26 01:59 |
| 400 | 146100 | 0.006469 / 0.1029 / -0.1978 @ 0471-01-01 13:39 | 0.001932 / 0.02045 / 0.03539 @ 0407-03-17 07:49 | 1.246 / 65.18 / -367.9 @ 0470-01-01 07:39 |
| 500 | 146100 | 0.0001791 / 0.08945 / 0.1734 @ 0591-04-08 01:19 | -0.001956 / 0.01352 / 0.02433 @ 0524-09-13 13:30 | 0.729 / 62.69 / -350 @ 0589-03-26 13:20 |
| 600 | 146100 | -0.003926 / 0.07862 / 0.1421 @ 0611-03-16 01:16 | 1.39e-05 / 0.008898 / 0.01697 @ 0643-11-11 13:11 | 0.7188 / 44.95 / -224.4 @ 0671-04-07 19:07 |
| 700 | 146100 | 0.005238 / 0.06805 / -0.136 @ 0711-06-30 01:01 | 0.0002741 / 0.005836 / 0.01342 @ 0701-07-04 19:02 | 0.4152 / 62.3 / 341 @ 0709-03-26 19:01 |
| 800 | 146100 | -0.003194 / 0.05726 / 0.09806 @ 0832-12-03 06:44 | -0.0006556 / 0.003689 / -0.008613 @ 0805-01-26 00:48 | -0.6457 / 57.41 / 334.7 @ 0828-05-14 12:44 |
| 900 | 146100 | -0.0003905 / 0.04785 / 0.1027 @ 0906-09-19 06:35 | -4.005e-06 / 0.002438 / -0.006631 @ 0948-10-02 18:30 | 0.6175 / 67.04 / 334.6 @ 0947-08-10 00:30 |
| 1000 | 146100 | 0.001638 / 0.04007 / -0.07835 @ 1086-10-24 06:18 | -0.0001246 / 0.001768 / -0.005676 @ 1073-07-08 12:19 | -0.2297 / 67.41 / 322.5 @ 1066-10-19 12:20 |
| 1100 | 146100 | -0.002664 / 0.03232 / 0.06576 @ 1189-03-04 12:12 | -0.0003055 / 0.001534 / -0.004808 @ 1187-02-06 18:12 | 0.9362 / 62.28 / -307.9 @ 1147-11-14 18:14 |
| 1200 | 146100 | 0.0007366 / 0.02555 / 0.07665 @ 1206-12-22 06:11 | 0.0002384 / 0.001574 / 0.005871 @ 1295-09-13 18:07 | -0.3063 / 53.21 / -279.9 @ 1266-12-19 00:08 |
| 1300 | 146100 | 0.0003168 / 0.01964 / -0.06479 @ 1327-02-10 06:06 | -0.0001363 / 0.001526 / -0.005115 @ 1308-05-30 06:07 | -2.355 / 57.89 / -259.6 @ 1306-03-27 06:07 |
| 1400 | 146100 | -0.0007043 / 0.01568 / 0.05111 @ 1447-04-03 06:03 | -7.585e-05 / 0.001472 / -0.006178 @ 1425-05-16 00:04 | 0.9976 / 59.68 / 284.9 @ 1444-03-31 06:03 |
| 1500 | 146100 | 0.0008015 / 0.01263 / 0.05425 @ 1522-08-09 00:02 | 0.0001727 / 0.001353 / -0.004326 @ 1590-01-31 06:01 | -0.2363 / 65.59 / -266.7 @ 1544-07-04 12:02 |
| 1600 | 146100 | -0.0004382 / 0.01011 / -0.056 @ 1642-09-02 00:00 | 8.156e-05 / 0.001428 / -0.004238 @ 1660-03-04 00:00 | 1.284 / 67.41 / -314 @ 1644-10-09 00:00 |
| 1700 | 146100 | -0.0002902 / 0.008636 / -0.05071 @ 1761-09-24 17:59 | 6.374e-05 / 0.001357 / -0.00491 @ 1751-04-16 17:59 | -0.8398 / 62.56 / 355.5 @ 1763-01-29 05:59 |
| 1800 | 146100 | -8.335e-06 / 0.008637 / 0.05518 @ 1879-11-28 17:59 | 0.0001089 / 0.001503 / 0.006299 @ 1881-03-20 11:59 | 1.567 / 65.46 / 380.9 @ 1882-03-11 11:59 |
| 1900 | 146100 | -0.0001287 / 0.007673 / -0.05558 @ 1999-12-24 06:00 | 3.461e-05 / 0.001547 / -0.005853 @ 1905-06-28 23:59 | 2.321 / 52.92 / 254 @ 1900-12-11 11:59 |
| 2000 | 146100 | 0.0002212 / 0.007456 / -0.05502 @ 2000-02-04 00:00 | 0.0002093 / 0.001593 / -0.005383 @ 2044-11-25 12:00 | -0.4202 / 68.29 / 396.4 @ 2001-04-27 18:00 |
| 2100 | 146100 | 0.0002322 / 0.00909 / -0.05335 @ 2119-03-15 18:03 | -2.93e-05 / 0.001603 / 0.007448 @ 2161-04-19 18:05 | 1.19 / 71.25 / -356.5 @ 2121-05-16 12:03 |
| 2200 | 146100 | 0.0001033 / 0.009506 / -0.05493 @ 2238-06-28 18:08 | -1.255e-05 / 0.001554 / -0.005345 @ 2241-12-03 18:08 | 2.584 / 70.24 / 331.8 @ 2239-10-05 06:08 |
| 2300 | 146100 | 0.001252 / 0.01073 / 0.0575 @ 2358-07-19 12:14 | 6.114e-05 / 0.001415 / 0.005769 @ 2360-11-25 12:14 | -0.7268 / 65.3 / -295.8 @ 2359-09-19 18:14 |
| 2400 | 146100 | -0.0003592 / 0.01287 / -0.05331 @ 2476-11-04 00:22 | 5.147e-05 / 0.001362 / -0.004956 @ 2435-07-29 18:19 | -0.2882 / 59.96 / -255 @ 2475-06-25 06:22 |
| 2500 | 146100 | -0.0003556 / 0.01516 / -0.05801 @ 2595-12-18 06:31 | -6.871e-05 / 0.001568 / -0.006257 @ 2536-04-21 00:26 | -0.3403 / 54.76 / -239 @ 2593-01-05 18:30 |
| 2600 | 146100 | 0.0007381 / 0.02034 / -0.05057 @ 2615-11-10 06:32 | 1.58e-05 / 0.001413 / 0.004311 @ 2682-02-26 06:38 | -1.015 / 52.87 / 240.9 @ 2618-12-08 18:33 |
| 2700 | 146100 | -0.002376 / 0.02721 / 0.07185 @ 2734-01-24 00:43 | -0.0002173 / 0.001577 / -0.006831 @ 2712-03-08 06:41 | 0.2988 / 64.86 / 274.1 @ 2738-01-31 18:44 |
| 2800 | 146100 | 0.0005377 / 0.03325 / -0.09742 @ 2854-01-11 00:56 | 0.0001414 / 0.001745 / -0.005159 @ 2864-01-22 18:57 | -0.9738 / 65.41 / -290.8 @ 2856-05-13 18:56 |
| 2900 | 146101 | 0.0009502 / 0.041 / 0.113 @ 2974-03-09 07:10 | -1.612e-05 / 0.001749 / -0.005663 @ 2952-03-12 13:07 | 2.041 / 66.44 / 278.9 @ 2974-07-25 01:10 |

<details>
<summary>Saturn against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 13 | 146100 | 0.3904 / 0.7618 / -2.496 @ -1912-06-12 06:21 | -1.085 / 5.681 / -8.455 @ -1993-10-01 12:54 |
| -1900 | 14 | 146100 | 0.2727 / 0.6413 / 2.588 @ -1867-12-12 18:03 | -0.1485 / 4.746 / 7.222 @ -1889-04-10 00:12 |
| -1800 | 14 | 146100 | 0.2192 / 0.6324 / -2.79 @ -1706-06-14 11:02 | -0.2326 / 4.082 / 6.285 @ -1800-01-25 23:37 |
| -1700 | 12 | 146100 | 0.2323 / 0.5821 / -2.192 @ -1632-12-09 22:34 | -0.5969 / 3.521 / -5.339 @ -1699-10-22 04:59 |
| -1600 | 15 | 146100 | 0.1283 / 0.5425 / 3.02 @ -1514-12-13 03:51 | 0.1368 / 2.986 / 4.499 @ -1595-04-30 04:20 |
| -1500 | 13 | 146100 | 0.1476 / 0.5029 / 2.614 @ -1441-06-17 03:26 | -0.4669 / 2.516 / -3.783 @ -1493-10-13 09:44 |
| -1400 | 16 | 146100 | 0.1272 / 0.4707 / 2.401 @ -1382-06-19 03:05 | -0.06685 / 2.054 / 3.158 @ -1389-05-09 03:08 |
| -1300 | 15 | 146100 | 0.05626 / 0.4472 / 2.598 @ -1249-12-16 02:21 | -0.07397 / 1.73 / 2.691 @ -1300-03-03 14:38 |
| -1200 | 13 | 146100 | 0.09691 / 0.4145 / -2.585 @ -1131-12-18 07:43 | -0.2404 / 1.455 / -2.231 @ -1199-11-18 02:04 |
| -1100 | 10 | 146100 | 0.05136 / 0.3889 / 2.074 @ -1043-12-15 07:15 | 0.07054 / 1.199 / -1.895 @ -1013-12-22 07:06 |
| -1000 | 18 | 146100 | 0.03183 / 0.3563 / -2.697 @ -0925-12-20 06:40 | -0.1629 / 0.9778 / -1.968 @ -0970-06-16 18:54 |
| -900 | 12 | 146100 | 0.06103 / 0.3445 / -2.52 @ -0852-06-21 06:19 | -0.02109 / 0.7762 / 2.375 @ -0896-12-15 06:32 |
| -800 | 16 | 146100 | 0.00732 / 0.3151 / -2.358 @ -0719-12-20 17:42 | -0.01481 / 0.6354 / -1.868 @ -0705-06-19 11:39 |
| -700 | 10 | 146100 | 0.02489 / 0.289 / -2.411 @ -0646-06-22 11:23 | -0.08247 / 0.516 / 2.336 @ -0690-12-16 23:34 |
| -600 | 15 | 146100 | 0.02824 / 0.2735 / -2.402 @ -0513-12-22 16:49 | 0.02677 / 0.4089 / -1.863 @ -0542-12-27 04:56 |
| -500 | 14 | 146100 | -0.006575 / 0.2516 / -2.013 @ -0454-12-24 16:32 | -0.05042 / 0.3198 / 2.353 @ -0425-12-19 16:24 |
| -400 | 15 | 146100 | 0.02387 / 0.2335 / 2.216 @ -0322-06-24 15:59 | -0.005886 / 0.2432 / 1.987 @ -0351-07-01 04:05 |
| -300 | 13 | 146100 | 0.004857 / 0.2105 / 2.19 @ -0204-06-27 09:33 | -0.000375 / 0.1912 / -2.145 @ -0277-12-29 03:48 |
| -200 | 11 | 146100 | -0.004313 / 0.1947 / -1.98 @ -0145-06-30 21:21 | -0.02219 / 0.1473 / -2.199 @ -0116-06-23 03:16 |
| -100 | 15 | 146100 | 0.01687 / 0.1801 / -2.059 @ -0071-12-29 21:07 | 0.008777 / 0.1113 / -2.157 @ -0012-12-30 20:57 |
| 0 | 13 | 146100 | -0.007376 / 0.1608 / -1.869 @ 0017-12-26 08:52 | -0.01124 / 0.08115 / -1.721 @ 0048-01-02 08:47 |
| 100 | 14 | 146100 | 0.002639 / 0.1445 / -2.198 @ 0135-12-31 02:33 | -0.001148 / 0.05962 / 2.346 @ 0105-12-24 02:38 |
| 200 | 14 | 146100 | 0.007773 / 0.1306 / -2.362 @ 0282-12-30 08:10 | 0.0005658 / 0.04376 / 1.666 @ 0252-12-23 02:15 |
| 300 | 12 | 146100 | -0.008466 / 0.1182 / -2.213 @ 0342-01-01 14:00 | -0.00422 / 0.03306 / -2.227 @ 0355-06-28 13:58 |
| 400 | 16 | 146100 | 0.00649 / 0.1038 / 2.059 @ 0488-12-29 13:36 | 0.001899 / 0.02431 / -2.301 @ 0460-01-04 13:41 |
| 500 | 14 | 146100 | 0.0001816 / 0.09022 / 2.06 @ 0591-07-04 13:19 | -0.001926 / 0.01754 / 1.866 @ 0576-12-26 19:22 |
| 600 | 12 | 146100 | -0.00393 / 0.0794 / 1.712 @ 0694-12-30 13:03 | 1.802e-05 / 0.01454 / 2.061 @ 0635-12-29 19:12 |
| 700 | 17 | 146100 | 0.005237 / 0.06924 / -1.757 @ 0709-07-08 19:01 | 0.0002386 / 0.01571 / -2.217 @ 0738-07-01 18:57 |
| 800 | 12 | 146100 | -0.003201 / 0.05842 / 2.244 @ 0813-01-02 12:46 | -0.0006365 / 0.0113 / 1.929 @ 0841-12-29 06:43 |
| 900 | 14 | 146100 | -0.0003997 / 0.04974 / -2.008 @ 0931-01-07 06:32 | -1.634e-06 / 0.01299 / -1.976 @ 0990-01-08 12:26 |
| 1000 | 14 | 146100 | 0.001641 / 0.04184 / 2.056 @ 1019-01-04 18:23 | -0.000127 / 0.01381 / -1.988 @ 1049-01-10 18:21 |
| 1100 | 14 | 146100 | -0.002668 / 0.03504 / 2.13 @ 1121-07-08 12:16 | -0.0002956 / 0.01115 / 2.022 @ 1107-01-02 18:17 |
| 1200 | 14 | 146100 | 0.0007481 / 0.02808 / -1.702 @ 1225-01-05 12:10 | 0.000247 / 0.01386 / -2.001 @ 1255-01-12 06:09 |
| 1300 | 13 | 146100 | 0.0003078 / 0.02322 / -2.116 @ 1386-07-11 00:05 | -0.0001186 / 0.01143 / 2.228 @ 1313-01-03 00:07 |
| 1400 | 11 | 146100 | -0.0007219 / 0.01985 / -2.273 @ 1490-01-08 06:02 | -9.932e-05 / 0.01151 / -1.851 @ 1474-07-06 00:03 |
| 1500 | 18 | 146100 | 0.0007987 / 0.01817 / 2.213 @ 1549-01-09 18:01 | 0.0001683 / 0.01565 / -1.954 @ 1533-07-08 00:02 |
| 1600 | 13 | 146100 | -0.0004781 / 0.01543 / -2.098 @ 1667-01-12 23:59 | 0.0001203 / 0.01296 / 2.145 @ 1637-01-06 06:00 |
| 1700 | 12 | 146100 | -0.0002997 / 0.01404 / -2.07 @ 1755-01-10 11:59 | 2.323e-05 / 0.01126 / -2.039 @ 1785-01-15 23:59 |
| 1800 | 15 | 146100 | 5.022e-06 / 0.01597 / 2.298 @ 1814-01-12 05:59 | 0.0001267 / 0.01251 / -2.289 @ 1857-07-10 05:59 |
| 1900 | 16 | 146100 | -0.0001314 / 0.01493 / 1.718 @ 1932-01-16 17:59 | 2.924e-05 / 0.01401 / -2.158 @ 1991-01-18 06:00 |
| 2000 | 13 | 146100 | 0.0002254 / 0.01412 / -1.985 @ 2079-01-15 06:02 | 0.0002142 / 0.01113 / -2.099 @ 2063-07-11 12:01 |
| 2100 | 14 | 146100 | 0.0002137 / 0.01576 / -1.905 @ 2167-01-13 00:05 | -3.196e-05 / 0.01432 / 2.171 @ 2108-01-11 12:03 |
| 2200 | 13 | 146100 | 0.0001027 / 0.01519 / -2.007 @ 2226-01-15 06:07 | -9.801e-06 / 0.009685 / -1.938 @ 2256-01-21 18:09 |
| 2300 | 14 | 146100 | 0.001258 / 0.01562 / 2.125 @ 2344-01-19 00:13 | 6.504e-05 / 0.01442 / 2.087 @ 2314-01-12 12:12 |
| 2400 | 15 | 146100 | -0.0003536 / 0.0186 / -1.911 @ 2432-01-15 18:19 | 6.66e-05 / 0.01378 / 2.058 @ 2417-07-23 18:18 |
| 2500 | 12 | 146100 | -0.0003573 / 0.01912 / 2.318 @ 2550-01-18 06:27 | -8.596e-05 / 0.01093 / -2.383 @ 2521-01-23 00:25 |
| 2600 | 12 | 146100 | 0.0007367 / 0.0237 / 2.078 @ 2668-01-22 06:37 | 3.802e-05 / 0.0111 / 2.32 @ 2638-01-15 12:34 |
| 2700 | 13 | 146100 | -0.002371 / 0.02938 / 2.093 @ 2756-01-19 12:45 | -0.0002566 / 0.01443 / -2.156 @ 2711-07-18 18:41 |
| 2800 | 11 | 146100 | 0.0005409 / 0.03499 / 2.015 @ 2874-01-22 00:58 | 0.0001521 / 0.009448 / 2.048 @ 2844-01-16 12:55 |
| 2900 | 15 | 146101 | 0.0009371 / 0.04289 / -1.972 @ 2962-01-20 07:08 | -3.367e-05 / 0.01417 / -2.104 @ 2917-07-18 13:03 |
| All | 684 | 7305001 | 0.03819 / 0.2787 / 3.02 @ -1514-12-13 03:51 | -0.06089 / 1.5 / -8.455 @ -1993-10-01 12:54 |

</details>

### Uranus

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.4054 / 0.748 / 1.364 @ -1977-04-01 00:47 | 0.2835 / 5.287 / -8.189 @ -1972-11-04 18:45 | 1.623 / 101.5 / 307.4 @ -1901-09-28 18:17 |
| -1900 | 146100 | 0.2908 / 0.6578 / 1.233 @ -1866-09-28 18:03 | -0.8232 / 5.005 / -7.204 @ -1889-12-17 18:12 | -1.608 / 123.6 / -301.3 @ -1899-08-13 06:16 |
| -1800 | 146100 | 0.2323 / 0.611 / 1.169 @ -1773-10-06 05:27 | -0.398 / 4.072 / -6.132 @ -1800-06-11 23:37 | -0.06986 / 162.6 / -400.5 @ -1733-08-23 11:12 |
| -1700 | 146100 | 0.2568 / 0.6004 / 1.08 @ -1698-03-25 22:59 | 0.5013 / 3.348 / 5.15 @ -1677-06-19 22:51 | -0.6788 / 115.1 / 244.9 @ -1693-06-29 22:57 |
| -1600 | 146100 | 0.1405 / 0.5321 / 0.9611 @ -1567-03-17 10:10 | 0.7533 / 3.148 / 4.485 @ -1593-06-09 10:20 | 1.007 / 109.7 / -287.7 @ -1539-08-27 04:00 |
| -1500 | 146100 | 0.1563 / 0.5041 / 0.8896 @ -1438-09-25 03:24 | 0.2513 / 2.379 / -3.63 @ -1470-12-17 15:36 | 0.04473 / 57.15 / 128.2 @ -1441-12-10 09:25 |
| -1400 | 146100 | 0.1396 / 0.4753 / 0.8447 @ -1400-04-14 21:11 | -0.3009 / 2.123 / -3.137 @ -1386-12-12 21:06 | -0.5034 / 34.18 / 128.9 @ -1374-08-14 03:02 |
| -1300 | 146100 | 0.06401 / 0.4403 / 0.7761 @ -1270-09-29 08:28 | -0.2098 / 1.767 / -2.69 @ -1300-04-19 14:38 | -1.709 / 21.1 / -57.4 @ -1258-05-15 02:24 |
| -1200 | 146100 | 0.1085 / 0.4217 / 0.714 @ -1195-03-17 20:03 | 0.1702 / 1.36 / 2.127 @ -1174-06-30 01:57 | -0.1307 / 49.23 / 146.3 @ -1141-03-09 01:46 |
| -1100 | 146100 | 0.05795 / 0.3827 / 0.6532 @ -1065-04-04 19:22 | 0.3091 / 1.261 / 1.811 @ -1090-05-15 01:30 | -0.2193 / 71.33 / -274.2 @ -1001-02-10 07:03 |
| -1000 | 146100 | 0.03622 / 0.3593 / 0.6087 @ -0991-09-22 07:00 | 0.1394 / 0.9483 / 1.443 @ -1001-12-19 13:03 | 1.954 / 127.4 / -317.1 @ -0987-01-05 06:59 |
| -900 | 146100 | 0.06701 / 0.3444 / 0.5715 @ -0898-09-29 18:32 | -0.08838 / 0.7823 / -1.191 @ -0883-12-04 18:28 | -1.69 / 144.3 / -403.3 @ -0808-12-20 18:07 |
| -800 | 146100 | 0.01086 / 0.3142 / 0.5043 @ -0787-09-18 06:01 | -0.09093 / 0.6619 / -0.9995 @ -0799-11-30 06:04 | -0.03116 / 136.4 / -350.3 @ -0793-01-21 12:03 |
| -700 | 146100 | 0.02955 / 0.29 / 0.4716 @ -0693-10-13 05:35 | 0.04423 / 0.4772 / 0.7543 @ -0671-04-29 23:29 | -0.2075 / 128 / -287.1 @ -0614-12-24 23:14 |
| -600 | 146100 | 0.03161 / 0.2715 / 0.4426 @ -0600-10-19 11:11 | 0.1045 / 0.4259 / 0.6229 @ -0588-06-22 05:08 | -2.885 / 64.71 / -216.6 @ -0600-11-07 05:11 |
| -500 | 146100 | -0.004874 / 0.2529 / 0.3938 @ -0488-03-07 16:42 | 0.05673 / 0.3183 / 0.5026 @ -0501-12-13 16:46 | -2.008 / 46.5 / 134.3 @ -0463-11-23 16:35 |
| -400 | 146100 | 0.02604 / 0.2324 / 0.3656 @ -0395-09-21 16:16 | -0.01851 / 0.2387 / -0.3755 @ -0379-01-06 16:12 | 1.027 / 21.63 / 83.35 @ -0345-12-21 10:04 |
| -300 | 146100 | 0.006516 / 0.2103 / 0.3356 @ -0283-03-21 15:50 | -0.03034 / 0.2011 / -0.3038 @ -0297-12-08 09:53 | -1.246 / 31.26 / -137.7 @ -0229-12-19 21:38 |
| -200 | 146100 | -0.00294 / 0.1944 / 0.3075 @ -0190-03-29 09:30 | 0.007243 / 0.1359 / 0.2151 @ -0168-03-15 03:26 | -2.684 / 57.72 / -156.8 @ -0159-09-13 21:24 |
| -100 | 146100 | 0.01823 / 0.1794 / 0.285 @ -0097-03-09 03:12 | 0.02724 / 0.113 / 0.1697 @ -0087-06-03 15:10 | 4.827 / 112 / 282.5 @ -0061-12-25 21:06 |
| 0 | 146100 | -0.006389 / 0.161 / -0.2573 @ 0024-01-03 20:51 | 0.01658 / 0.08275 / 0.1322 @ 0001-02-11 20:55 | 1.27 / 120.3 / -301.3 @ 0090-06-02 02:40 |
| 100 | 146100 | 0.003103 / 0.1437 / -0.2355 @ 0117-06-24 14:36 | -0.002167 / 0.05546 / -0.09146 @ 0124-01-20 14:35 | -1.691 / 159.6 / -355.8 @ 0118-03-08 20:36 |
| 200 | 146100 | 0.00796 / 0.13 / -0.2104 @ 0228-06-14 20:18 | -0.007337 / 0.0448 / -0.06876 @ 0207-09-16 08:22 | -2.648 / 124.4 / -290.4 @ 0270-05-10 02:12 |
| 300 | 146100 | -0.008091 / 0.1174 / -0.1836 @ 0303-12-21 08:06 | 0.0001587 / 0.02815 / 0.04436 @ 0335-06-20 02:01 | 0.1884 / 94.87 / 285 @ 0300-05-27 08:07 |
| 400 | 146100 | 0.006515 / 0.1025 / 0.1621 @ 0406-09-08 13:49 | 0.004861 / 0.02079 / 0.03332 @ 0419-12-30 19:47 | 2.24 / 57.57 / -145.1 @ 0450-06-21 01:42 |
| 500 | 146100 | 0.0006133 / 0.08911 / -0.1459 @ 0507-12-17 13:33 | 0.003248 / 0.01428 / 0.02387 @ 0501-08-20 07:34 | 2.164 / 23.07 / 87.92 @ 0560-11-15 07:24 |
| 600 | 146100 | -0.003677 / 0.07853 / -0.1255 @ 0601-06-30 13:18 | 0.0001113 / 0.008299 / -0.01409 @ 0628-07-30 07:13 | 0.4195 / 26.71 / 106.5 @ 0698-09-25 01:03 |
| 700 | 146100 | 0.005201 / 0.06789 / 0.1081 @ 0722-04-02 00:59 | -0.001099 / 0.006065 / -0.01052 @ 0708-01-29 01:01 | 0.004841 / 56.57 / 184.1 @ 0765-04-25 00:53 |
| 800 | 146100 | -0.003211 / 0.05733 / -0.09666 @ 0824-06-13 00:45 | -1.137e-05 / 0.003289 / 0.006397 @ 0832-08-01 06:44 | 0.8066 / 87.73 / 262.8 @ 0865-04-09 12:40 |
| 900 | 146100 | -0.0003914 / 0.04741 / -0.08253 @ 0935-06-27 00:32 | 0.0005462 / 0.002224 / -0.004887 @ 0976-11-22 12:27 | -0.6655 / 119.7 / -260 @ 0932-12-20 00:32 |
| 1000 | 146100 | 0.001594 / 0.03965 / -0.07719 @ 1028-11-21 12:23 | 0.0005471 / 0.001569 / 0.003643 @ 1008-05-01 18:24 | -2.291 / 155.5 / -373.5 @ 1029-08-15 06:23 |
| 1100 | 146100 | -0.002655 / 0.0325 / 0.06412 @ 1113-08-29 00:16 | 0.0001216 / 0.0009113 / 0.003652 @ 1107-06-03 18:17 | 0.5028 / 126.8 / 290.8 @ 1125-02-16 06:15 |
| 1200 | 146100 | 0.000983 / 0.02497 / 0.05026 @ 1207-02-16 00:11 | -1.006e-05 / 0.0008563 / -0.004603 @ 1277-06-13 12:08 | 0.1193 / 114.3 / -281.7 @ 1251-07-02 06:09 |
| 1300 | 146100 | -6.31e-05 / 0.0188 / -0.04037 @ 1309-05-21 06:07 | 0.0001175 / 0.0008382 / -0.003054 @ 1315-12-10 18:07 | 0.4472 / 70.99 / 229.5 @ 1305-06-27 06:07 |
| 1400 | 146100 | -0.0007659 / 0.01344 / -0.02752 @ 1400-11-03 00:04 | 5.599e-05 / 0.000734 / -0.003166 @ 1478-11-20 18:03 | -2.121 / 38.24 / -155.6 @ 1403-09-25 12:04 |
| 1500 | 146100 | 0.0009079 / 0.00909 / -0.01759 @ 1512-11-05 18:02 | -6.959e-05 / 0.0007605 / -0.003227 @ 1562-11-22 06:01 | -1.382 / 20.45 / 59.3 @ 1524-01-06 12:02 |
| 1600 | 146100 | -0.000271 / 0.006059 / -0.01653 @ 1608-05-25 18:01 | -0.0001273 / 0.0007471 / 0.003294 @ 1608-05-26 00:01 | -1.003 / 41.21 / -140.7 @ 1692-04-11 11:59 |
| 1700 | 146100 | -0.0004283 / 0.00499 / -0.01351 @ 1774-06-25 23:59 | -4.678e-05 / 0.0008707 / 0.002866 @ 1732-12-02 05:59 | -0.262 / 71.31 / -248.1 @ 1792-01-22 05:59 |
| 1800 | 146100 | -3.222e-05 / 0.005765 / 0.01614 @ 1873-01-26 23:59 | -0.0001144 / 0.0006762 / -0.003258 @ 1819-12-17 05:59 | 3.183 / 120.9 / 294 @ 1870-03-05 17:59 |
| 1900 | 146100 | -0.0004827 / 0.007135 / -0.0191 @ 1982-06-08 12:00 | 4.662e-05 / 0.0007899 / -0.003756 @ 1903-12-18 17:59 | -0.6421 / 131.3 / -360.7 @ 1954-12-07 05:59 |
| 2000 | 146100 | -5.766e-05 / 0.007054 / 0.01837 @ 2038-12-05 00:00 | -6.587e-05 / 0.0006654 / -0.005399 @ 2026-05-22 18:00 | -3.275 / 147.4 / -331.5 @ 2052-04-28 12:01 |
| 2100 | 146100 | -6.606e-05 / 0.005882 / -0.01626 @ 2148-05-22 12:04 | 0.000208 / 0.0007603 / 0.00331 @ 2155-12-21 12:05 | -0.3525 / 119.6 / 266.9 @ 2136-11-12 00:04 |
| 2200 | 146100 | 0.0003202 / 0.005682 / 0.01606 @ 2209-01-05 18:07 | -0.0001347 / 0.0007142 / -0.002777 @ 2283-06-17 12:10 | 3.195 / 84.92 / 246 @ 2230-10-07 06:08 |
| 2300 | 146100 | 0.0009335 / 0.006435 / 0.01619 @ 2399-03-27 00:16 | 4.808e-05 / 0.0007721 / -0.00454 @ 2317-11-28 06:12 | -1.499 / 54.92 / -160.2 @ 2301-01-25 06:11 |
| 2400 | 146100 | -0.0002368 / 0.009242 / -0.01879 @ 2499-01-07 18:23 | -5.98e-05 / 0.0007158 / -0.003719 @ 2492-12-29 00:23 | 2.424 / 24.3 / -91.14 @ 2410-05-30 12:17 |
| 2500 | 146100 | -0.0005294 / 0.01377 / -0.02792 @ 2591-12-13 12:30 | -3.951e-05 / 0.0008224 / 0.003208 @ 2568-11-25 18:29 | -0.04988 / 23.94 / 85.14 @ 2592-05-11 00:30 |
| 2600 | 146100 | 0.0008958 / 0.01919 / -0.03931 @ 2686-01-17 18:39 | 0.0001285 / 0.0008377 / -0.004346 @ 2654-12-07 00:36 | -1.741 / 61.63 / 158.8 @ 2647-01-26 18:35 |
| 2700 | 146100 | -0.00213 / 0.02615 / -0.04981 @ 2796-06-30 06:49 | 6.02e-05 / 0.0008621 / 0.003615 @ 2780-05-24 12:48 | -1.637 / 104.3 / 320.2 @ 2795-10-12 12:49 |
| 2800 | 146100 | 0.0008074 / 0.03288 / 0.06688 @ 2881-03-29 00:59 | -0.0002241 / 0.0008716 / 0.003649 @ 2824-12-17 12:52 | 1.838 / 127 / 321 @ 2882-02-16 06:59 |
| 2900 | 146101 | 0.001046 / 0.04077 / -0.07921 @ 2983-07-04 01:11 | -8.8e-05 / 0.001306 / -0.003682 @ 2984-11-18 07:11 | -1.88 / 155.1 / -351.2 @ 2977-09-03 13:10 |

<details>
<summary>Uranus against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 50 | 146100 | 0.4054 / 0.7483 / 3.247 @ -1995-05-22 00:55 | 0.2835 / 5.287 / -8.189 @ -1972-11-04 18:45 |
| -1900 | 34 | 146100 | 0.2908 / 0.6581 / 2.943 @ -1829-05-14 23:49 | -0.8232 / 5.005 / -7.204 @ -1889-12-17 18:12 |
| -1800 | 50 | 146100 | 0.2323 / 0.6114 / 2.867 @ -1791-11-08 17:34 | -0.398 / 4.072 / -6.132 @ -1800-06-11 23:37 |
| -1700 | 33 | 146100 | 0.2567 / 0.6006 / 2.782 @ -1659-05-27 04:44 | 0.5013 / 3.348 / 5.15 @ -1677-06-19 22:51 |
| -1600 | 34 | 146100 | 0.1405 / 0.5324 / -2.649 @ -1576-05-22 22:14 | 0.7533 / 3.148 / 4.485 @ -1593-06-09 10:20 |
| -1500 | 51 | 146100 | 0.1563 / 0.5046 / 2.485 @ -1491-05-29 03:43 | 0.2513 / 2.379 / -3.63 @ -1470-12-17 15:36 |
| -1400 | 32 | 146100 | 0.1396 / 0.4756 / -2.626 @ -1370-11-19 09:01 | -0.3009 / 2.123 / -3.137 @ -1386-12-12 21:06 |
| -1300 | 48 | 146100 | 0.06403 / 0.4409 / 2.744 @ -1288-11-11 20:34 | -0.2098 / 1.767 / -2.69 @ -1300-04-19 14:38 |
| -1200 | 41 | 146100 | 0.1084 / 0.4223 / 2.681 @ -1158-05-19 07:51 | 0.1701 / 1.36 / -2.759 @ -1199-12-03 08:04 |
| -1100 | 37 | 146100 | 0.05792 / 0.3833 / -2.501 @ -1075-05-16 07:25 | 0.3091 / 1.261 / 2.351 @ -1071-06-04 01:24 |
| -1000 | 51 | 146100 | 0.03615 / 0.3601 / -2.585 @ -0906-05-23 06:35 | 0.1394 / 0.9485 / 2.376 @ -0987-06-05 12:59 |
| -900 | 33 | 146100 | 0.06701 / 0.3449 / 2.431 @ -0823-05-19 12:11 | -0.0884 / 0.7825 / 2.24 @ -0819-06-07 18:10 |
| -800 | 40 | 146100 | 0.01089 / 0.3149 / -2.524 @ -0739-05-20 11:48 | -0.09088 / 0.6621 / 2.307 @ -0735-06-08 05:47 |
| -700 | 48 | 146100 | 0.02953 / 0.2909 / 2.467 @ -0616-11-19 23:15 | 0.04415 / 0.4776 / -2.263 @ -0612-12-06 17:14 |
| -600 | 35 | 146100 | 0.03163 / 0.2722 / -2.353 @ -0570-05-28 11:03 | 0.1045 / 0.4263 / -2.105 @ -0528-12-08 04:52 |
| -500 | 49 | 146100 | -0.004834 / 0.254 / -2.449 @ -0404-05-20 10:19 | 0.05669 / 0.3191 / 2.124 @ -0484-06-07 16:41 |
| -400 | 36 | 146100 | 0.026 / 0.2332 / 2.366 @ -0320-05-20 09:58 | -0.01848 / 0.2396 / 2.259 @ -0316-06-08 09:57 |
| -300 | 34 | 146100 | 0.006528 / 0.2112 / 2.239 @ -0282-11-16 15:49 | -0.03032 / 0.202 / 2.264 @ -0232-06-09 21:39 |
| -200 | 55 | 146100 | -0.002951 / 0.196 / -2.232 @ -0197-11-22 21:31 | 0.007244 / 0.1379 / -2.065 @ -0193-12-09 09:31 |
| -100 | 36 | 146100 | 0.01827 / 0.1806 / -2.083 @ -0068-05-25 03:07 | 0.02724 / 0.1148 / -2.345 @ -0025-12-11 02:59 |
| 0 | 39 | 146100 | -0.00642 / 0.1623 / 2.319 @ 0016-05-25 02:53 | 0.01651 / 0.08555 / 2.171 @ 0052-11-11 08:47 |
| 100 | 45 | 146100 | 0.003155 / 0.1456 / -2.486 @ 0100-05-26 20:39 | -0.00209 / 0.05953 / 2.103 @ 0187-06-10 20:25 |
| 200 | 38 | 146100 | 0.007969 / 0.1316 / 2.23 @ 0224-11-30 20:19 | -0.007329 / 0.0491 / 2.19 @ 0271-06-12 02:12 |
| 300 | 50 | 146100 | -0.008117 / 0.1198 / -2.359 @ 0306-11-24 14:06 | 0.0001334 / 0.03725 / 2.287 @ 0355-06-13 13:58 |
| 400 | 34 | 146100 | 0.006478 / 0.1044 / -2.2 @ 0475-11-29 19:38 | 0.004836 / 0.02844 / 2.158 @ 0471-11-12 13:39 |
| 500 | 39 | 146100 | 0.0006185 / 0.09135 / 2.296 @ 0520-05-31 07:31 | 0.003225 / 0.0254 / -2.201 @ 0562-12-13 07:24 |
| 600 | 50 | 146100 | -0.003646 / 0.08233 / 2.337 @ 0643-12-02 07:11 | 0.0001313 / 0.02559 / 2.284 @ 0639-11-15 07:12 |
| 700 | 37 | 146100 | 0.005175 / 0.07082 / -2.319 @ 0726-11-29 12:59 | -0.001112 / 0.02102 / -2.058 @ 0768-05-16 06:53 |
| 800 | 51 | 146100 | -0.003219 / 0.06204 / 2.169 @ 0893-11-25 06:36 | -1.526e-05 / 0.02449 / 2.178 @ 0807-11-17 00:47 |
| 900 | 38 | 146100 | -0.0003946 / 0.05146 / 2.077 @ 0938-05-27 06:31 | 0.000545 / 0.02078 / -2.184 @ 0981-12-13 18:27 |
| 1000 | 34 | 146100 | 0.001565 / 0.04422 / -2.276 @ 1061-11-28 12:20 | 0.0005508 / 0.01918 / 2.237 @ 1026-06-16 06:23 |
| 1100 | 55 | 146100 | -0.002611 / 0.04102 / 2.233 @ 1107-06-03 18:17 | 8.145e-05 / 0.02458 / 2.283 @ 1142-11-17 00:14 |
| 1200 | 37 | 146100 | 0.001022 / 0.03246 / 2.321 @ 1229-11-30 00:10 | -3.249e-05 / 0.02064 / 2.221 @ 1226-11-17 12:10 |
| 1300 | 47 | 146100 | -9.45e-05 / 0.03016 / -2.295 @ 1313-12-01 18:07 | 0.0001727 / 0.02258 / 2.274 @ 1310-11-18 18:07 |
| 1400 | 42 | 146100 | -0.0007788 / 0.02532 / -2.115 @ 1481-12-03 12:03 | -8.718e-07 / 0.02236 / 2.112 @ 1478-11-20 12:03 |
| 1500 | 34 | 146100 | 0.000873 / 0.02179 / -2.347 @ 1565-12-05 00:01 | -7.06e-05 / 0.01971 / -2.203 @ 1568-12-17 06:01 |
| 1600 | 55 | 146100 | -0.0002828 / 0.02562 / 2.266 @ 1693-05-30 17:59 | -0.0001437 / 0.02532 / 2.201 @ 1613-06-18 00:01 |
| 1700 | 34 | 146100 | -0.0004025 / 0.02002 / -2.229 @ 1732-12-02 11:59 | -5.373e-05 / 0.02005 / -2.281 @ 1774-05-19 05:59 |
| 1800 | 47 | 146100 | -3.7e-05 / 0.02377 / -2.286 @ 1816-12-03 23:59 | -4.373e-05 / 0.02329 / 2.068 @ 1897-11-21 05:59 |
| 1900 | 48 | 146100 | -0.0004995 / 0.025 / -2.179 @ 1900-12-05 11:59 | -5.464e-05 / 0.02318 / 2.176 @ 1981-11-22 18:00 |
| 2000 | 35 | 146100 | -2.759e-05 / 0.02143 / 2.224 @ 2028-05-30 18:00 | -7.743e-05 / 0.01957 / 2.064 @ 2032-06-18 00:00 |
| 2100 | 51 | 146100 | -2.715e-05 / 0.02518 / 2.285 @ 2113-06-06 00:03 | 0.0001492 / 0.02407 / -2.259 @ 2193-05-20 00:06 |
| 2200 | 39 | 146100 | 0.0003194 / 0.02081 / 2.142 @ 2236-12-09 06:08 | -0.0001054 / 0.022 / -2.261 @ 2239-12-23 00:08 |
| 2300 | 36 | 146100 | 0.0009577 / 0.02124 / 2.009 @ 2364-06-04 18:14 | 5.361e-05 / 0.02035 / -2.185 @ 2361-05-23 00:14 |
| 2400 | 47 | 146100 | -0.0002458 / 0.02628 / 2.337 @ 2487-12-08 06:22 | -8.269e-05 / 0.02365 / -2.127 @ 2490-12-21 06:23 |
| 2500 | 34 | 146100 | -0.0005138 / 0.02412 / -2.151 @ 2572-12-13 18:29 | -6.896e-05 / 0.01995 / -2.242 @ 2574-12-22 18:29 |
| 2600 | 42 | 146100 | 0.0008468 / 0.02877 / -2.261 @ 2654-12-07 00:36 | 7.907e-05 / 0.02213 / -2.374 @ 2658-12-24 06:36 |
| 2700 | 45 | 146100 | -0.002123 / 0.03441 / -2.229 @ 2739-12-13 06:44 | 0.0001466 / 0.02292 / -2.248 @ 2780-05-24 06:48 |
| 2800 | 34 | 146100 | 0.0007859 / 0.03813 / 2.262 @ 2823-12-13 12:52 | -0.0002486 / 0.01957 / 2.312 @ 2819-11-25 18:52 |
| 2900 | 49 | 146101 | 0.0009882 / 0.04709 / -2.279 @ 2906-12-10 19:02 | -9.819e-05 / 0.02362 / 2.347 @ 2903-11-27 07:01 |
| All | 2093 | 7305001 | 0.04143 / 0.2788 / 3.247 @ -1995-05-22 00:55 | 0.01406 / 1.484 / -8.189 @ -1972-11-04 18:45 |

</details>

### Neptune

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 0.3613 / 0.7327 / 1.369 @ -1996-09-11 00:55 | -0.3975 / 6.079 / -8.45 @ -1993-12-06 06:54 | 5.39 / 115.5 / -322.8 @ -1902-03-16 18:17 |
| -1900 | 146100 | 0.2304 / 0.6421 / 1.261 @ -1847-03-21 11:56 | -1.95 / 4.857 / 7.018 @ -1901-12-17 12:17 | 5.046 / 103.5 / 259.4 @ -1900-11-30 00:16 |
| -1800 | 146100 | 0.1919 / 0.6017 / 1.175 @ -1773-10-06 05:27 | 2.687 / 3.74 / 5.766 @ -1747-06-09 23:17 | -7.672 / 126.7 / 295.4 @ -1751-06-20 11:19 |
| -1700 | 146100 | 0.2324 / 0.5953 / 1.093 @ -1679-03-25 16:51 | -2.278 / 3.377 / -5.048 @ -1666-12-12 22:46 | -3.091 / 126.8 / -337.1 @ -1608-06-20 04:25 |
| -1600 | 146100 | 0.1253 / 0.528 / 0.9773 @ -1587-10-19 04:17 | 0.9097 / 3.15 / 4.408 @ -1583-06-13 04:16 | -3.931 / 112.6 / -260.8 @ -1569-06-24 16:11 |
| -1500 | 146100 | 0.1282 / 0.4983 / 0.8959 @ -1438-09-25 03:24 | 0.3368 / 2.644 / -3.834 @ -1501-12-05 21:47 | -1.168 / 118 / -288.3 @ -1468-11-18 21:35 |
| -1400 | 146100 | 0.109 / 0.468 / 0.8297 @ -1363-09-21 20:59 | -1.166 / 1.999 / -2.875 @ -1338-12-07 02:50 | -3.243 / 126.6 / 274.4 @ -1324-02-04 08:46 |
| -1300 | 146100 | 0.04893 / 0.4397 / 0.7882 @ -1270-09-29 08:28 | 1.184 / 1.585 / 2.475 @ -1255-06-11 20:23 | 6.345 / 114.1 / -304.9 @ -1212-01-20 08:09 |
| -1200 | 146100 | 0.09762 / 0.4215 / 0.7231 @ -1195-03-17 20:03 | -0.7831 / 1.469 / -2.122 @ -1174-12-09 13:56 | -3.041 / 110.8 / -292.4 @ -1174-11-25 19:56 |
| -1100 | 146100 | 0.04731 / 0.3818 / 0.6433 @ -1084-09-14 19:28 | 0.1343 / 1.287 / 1.813 @ -1091-06-01 19:30 | -0.2264 / 127.6 / 286.4 @ -1062-11-29 19:21 |
| -1000 | 146100 | 0.0223 / 0.3588 / 0.5887 @ -0935-09-18 00:43 | 0.3178 / 0.9868 / -1.471 @ -1000-06-15 19:03 | 10.28 / 122.1 / -321.9 @ -0918-03-11 12:38 |
| -900 | 146100 | 0.05485 / 0.3419 / 0.5495 @ -0861-10-10 00:22 | -0.523 / 0.7283 / -1.103 @ -0846-12-13 06:17 | 9.441 / 121.1 / -299.5 @ -0879-02-17 12:27 |
| -800 | 146100 | 0.005989 / 0.3141 / 0.5216 @ -0786-10-05 18:01 | 0.4128 / 0.6049 / 0.9232 @ -0763-05-30 17:54 | 2.555 / 123.1 / -296.6 @ -0739-04-23 05:48 |
| -700 | 146100 | 0.02511 / 0.2902 / 0.4857 @ -0693-04-04 23:35 | -0.1972 / 0.5429 / -0.771 @ -0682-12-01 11:32 | 1.023 / 111.6 / -281.9 @ -0624-06-15 23:17 |
| -600 | 146100 | 0.02621 / 0.2708 / 0.4339 @ -0600-04-11 11:11 | -0.03695 / 0.433 / 0.6379 @ -0600-06-12 17:11 | -0.2285 / 112.7 / -301.3 @ -0599-10-31 17:10 |
| -500 | 146100 | -0.009833 / 0.2532 / 0.3975 @ -0469-03-08 16:37 | 0.1555 / 0.3047 / 0.4332 @ -0436-06-20 22:27 | -2.128 / 125.4 / -282.7 @ -0484-10-23 16:41 |
| -400 | 146100 | 0.02261 / 0.232 / 0.3684 @ -0376-03-14 10:12 | -0.1753 / 0.2276 / -0.3522 @ -0352-07-30 10:06 | 3.441 / 125.7 / -309.7 @ -0304-02-17 21:54 |
| -300 | 146100 | 0.005005 / 0.2104 / 0.3387 @ -0283-03-21 15:50 | 0.1067 / 0.1923 / 0.2844 @ -0272-06-29 03:47 | -0.08665 / 112 / 286.4 @ -0231-07-02 15:38 |
| -200 | 146100 | -0.004376 / 0.1941 / 0.3068 @ -0190-03-29 09:30 | -0.029 / 0.1575 / -0.2292 @ -0192-12-19 15:30 | -2.925 / 125.1 / -316.8 @ -0189-01-19 03:30 |
| -100 | 146100 | 0.01618 / 0.1794 / 0.2845 @ -0097-04-05 15:12 | -0.03145 / 0.1122 / 0.1754 @ -0100-11-26 21:13 | 2.855 / 124.8 / -320.6 @ -0049-06-20 03:04 |
| 0 | 146100 | -0.007746 / 0.1611 / -0.2524 @ 0005-12-24 08:54 | 0.04941 / 0.07391 / 0.112 @ 0057-04-16 20:46 | -1.499 / 106.2 / 246.1 @ 0063-09-19 14:45 |
| 100 | 146100 | 0.002359 / 0.1436 / -0.2296 @ 0116-12-14 08:36 | -0.04082 / 0.05611 / -0.08693 @ 0139-03-19 08:33 | -5.602 / 116.1 / 274.9 @ 0133-05-10 02:34 |
| 200 | 146100 | 0.007496 / 0.1302 / 0.2031 @ 0201-03-29 02:23 | 0.01829 / 0.04494 / 0.0658 @ 0216-04-24 02:20 | 1.905 / 129.5 / 315.5 @ 0234-10-12 20:17 |
| 300 | 146100 | -0.008414 / 0.1173 / -0.1848 @ 0321-12-31 14:03 | -6.707e-05 / 0.03169 / -0.05088 @ 0307-06-06 02:06 | -3.365 / 122 / -300.4 @ 0386-04-19 07:53 |
| 400 | 146100 | 0.006523 / 0.1024 / -0.1642 @ 0414-12-09 19:48 | -0.008932 / 0.01941 / 0.03116 @ 0400-01-07 13:51 | 2.151 / 120.8 / 310.6 @ 0414-02-28 13:48 |
| 500 | 146100 | 0.0003696 / 0.08929 / -0.1447 @ 0507-12-17 13:33 | 0.009389 / 0.01262 / 0.0208 @ 0545-08-17 01:27 | 4.479 / 123.1 / -312.4 @ 0565-03-03 13:23 |
| 600 | 146100 | -0.003798 / 0.07844 / 0.1283 @ 0610-10-03 07:16 | -0.005784 / 0.009012 / -0.01552 @ 0606-07-26 01:17 | 7.43 / 112.7 / 280.9 @ 0677-09-01 13:06 |
| 700 | 146100 | 0.005507 / 0.06786 / 0.1132 @ 0703-03-05 13:02 | 0.001295 / 0.006024 / 0.01006 @ 0725-02-28 06:59 | -6.892 / 115.5 / 302.8 @ 0708-09-12 01:01 |
| 800 | 146100 | -0.003049 / 0.05699 / -0.09687 @ 0806-01-04 06:47 | 0.000817 / 0.003744 / -0.006606 @ 0805-05-11 00:47 | -6.929 / 124 / -276.2 @ 0859-05-29 18:40 |
| 900 | 146100 | -0.00066 / 0.04726 / -0.07707 @ 0917-01-06 12:34 | -0.0009914 / 0.002058 / -0.005048 @ 0965-01-17 12:29 | -1.87 / 117.7 / -305.6 @ 0999-12-18 00:25 |
| 1000 | 146100 | 0.001684 / 0.03917 / -0.06756 @ 1011-06-19 06:24 | 0.0006538 / 0.001449 / -0.00422 @ 1095-07-20 12:17 | -4.068 / 113.9 / -303.2 @ 0999-12-24 12:25 |
| 1100 | 146100 | -0.002702 / 0.03187 / -0.0525 @ 1104-06-26 06:17 | -0.0002373 / 0.001188 / 0.003379 @ 1183-01-27 18:12 | -2.694 / 129.4 / -304.3 @ 1153-09-11 12:14 |
| 1200 | 146100 | 0.0009139 / 0.02445 / 0.04498 @ 1207-03-15 06:11 | 9.303e-05 / 0.001 / 0.002845 @ 1218-08-08 18:10 | 0.465 / 126.5 / -300.7 @ 1255-02-13 00:09 |
| 1300 | 146100 | 0.0001221 / 0.01851 / 0.03638 @ 1317-04-25 12:07 | 0.0003459 / 0.001025 / 0.002936 @ 1348-01-30 18:06 | 0.902 / 106.5 / -313.2 @ 1395-08-24 06:04 |
| 1400 | 146100 | -0.0003712 / 0.01406 / -0.03159 @ 1420-01-20 00:04 | -1.05e-05 / 0.0009832 / -0.004063 @ 1424-07-23 18:04 | -6.9 / 118.7 / -293.2 @ 1408-09-16 06:04 |
| 1500 | 146100 | 0.0007718 / 0.01004 / -0.02042 @ 1529-12-20 18:02 | 0.0002534 / 0.001006 / -0.003699 @ 1511-01-30 00:02 | -5.207 / 126 / -307.1 @ 1574-10-22 06:01 |
| 1600 | 146100 | -0.0002972 / 0.006428 / 0.01589 @ 1634-02-25 00:00 | 4.51e-06 / 0.0009116 / -0.00294 @ 1695-03-19 17:59 | 3.932 / 115 / 271.4 @ 1687-04-05 17:59 |
| 1700 | 146100 | -0.0003404 / 0.004766 / -0.01409 @ 1701-02-17 11:59 | 0.0001827 / 0.001005 / 0.002672 @ 1757-08-05 11:59 | -8.971 / 119.6 / -296.5 @ 1728-08-25 23:59 |
| 1800 | 146100 | -7.478e-05 / 0.004087 / -0.0115 @ 1885-09-24 17:59 | -6.526e-05 / 0.001129 / 0.003543 @ 1835-05-26 23:59 | 2.44 / 125.7 / -317.2 @ 1868-12-21 17:59 |
| 1900 | 146100 | -0.0002154 / 0.003358 / -0.009177 @ 1956-10-19 23:59 | 0.0003485 / 0.0008519 / 0.002858 @ 1977-07-05 18:00 | 6.934 / 115.9 / 266.1 @ 1981-04-24 18:00 |
| 2000 | 146100 | 0.0002412 / 0.003381 / 0.01077 @ 2003-01-31 00:00 | 0.0001748 / 0.000947 / 0.003342 @ 2086-08-08 12:02 | 3.815 / 111.9 / 283 @ 2012-03-24 12:00 |
| 2100 | 146100 | 0.0001895 / 0.004035 / 0.009951 @ 2177-01-26 18:05 | -0.0001147 / 0.0008803 / 0.003784 @ 2167-01-31 12:05 | 0.1634 / 123 / 300.4 @ 2165-11-03 06:05 |
| 2200 | 146100 | 1.045e-05 / 0.004614 / -0.01311 @ 2276-03-24 06:10 | -9.366e-06 / 0.0008323 / -0.002977 @ 2251-08-11 18:09 | 3.411 / 110.7 / -274.1 @ 2272-11-07 06:10 |
| 2300 | 146100 | 0.0008695 / 0.006489 / 0.01759 @ 2396-02-13 06:16 | -0.000314 / 0.0009563 / -0.004482 @ 2335-02-10 00:13 | 7.607 / 119.4 / -309.6 @ 2342-09-06 00:13 |
| 2400 | 146100 | -6.24e-05 / 0.009927 / 0.0236 @ 2471-09-22 06:21 | 0.000131 / 0.0008067 / 0.003303 @ 2494-01-29 06:23 | -1.368 / 136.1 / -357.8 @ 2418-06-26 00:18 |
| 2500 | 146100 | -0.0006475 / 0.01401 / -0.02989 @ 2575-06-12 12:29 | -0.0001952 / 0.00098 / -0.003037 @ 2581-08-16 12:30 | -5.429 / 124 / -275.5 @ 2597-11-16 12:31 |
| 2600 | 146100 | 0.0009681 / 0.01898 / -0.03855 @ 2685-06-11 12:39 | 7.179e-05 / 0.000867 / -0.004046 @ 2666-02-16 18:37 | 3.012 / 105.9 / 292.7 @ 2600-06-28 18:31 |
| 2700 | 146100 | -0.002379 / 0.02579 / -0.0452 @ 2759-12-21 18:46 | -0.0001672 / 0.001028 / -0.003131 @ 2760-08-05 18:46 | 4.558 / 119.7 / 311.7 @ 2710-02-24 12:41 |
| 2800 | 146100 | 0.000255 / 0.0326 / -0.05834 @ 2890-06-26 01:00 | 0.0004417 / 0.001132 / 0.006726 @ 2824-02-04 12:52 | 7.638 / 123.8 / 279.9 @ 2881-02-13 06:59 |
| 2900 | 146101 | 0.001269 / 0.04048 / -0.06854 @ 2983-12-19 19:11 | -0.000461 / 0.001195 / 0.004026 @ 2989-02-06 13:11 | -0.01366 / 112.6 / 318.3 @ 2996-01-06 01:12 |

<details>
<summary>Neptune against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 13 | 146100 | 0.3613 / 0.7328 / 2.381 @ -1946-12-20 00:35 | -0.3975 / 6.079 / -8.45 @ -1993-12-06 06:54 |
| -1900 | 12 | 146100 | 0.2304 / 0.6422 / 3.259 @ -1865-06-23 06:03 | -1.95 / 4.857 / 7.018 @ -1901-12-17 12:17 |
| -1800 | 17 | 146100 | 0.1919 / 0.6018 / 2.569 @ -1701-06-23 11:00 | 2.687 / 3.74 / 5.766 @ -1747-06-09 23:17 |
| -1700 | 20 | 146100 | 0.2324 / 0.5955 / 3.108 @ -1700-06-25 22:59 | -2.278 / 3.377 / -5.048 @ -1666-12-12 22:46 |
| -1600 | 11 | 146100 | 0.1253 / 0.5281 / 2.232 @ -1534-06-30 03:58 | 0.9097 / 3.15 / 4.408 @ -1583-06-13 04:16 |
| -1500 | 10 | 146100 | 0.1282 / 0.4984 / 2.302 @ -1454-12-21 15:30 | 0.3368 / 2.644 / -3.834 @ -1501-12-05 21:47 |
| -1400 | 12 | 146100 | 0.109 / 0.4682 / -2.404 @ -1372-06-26 15:02 | -1.166 / 1.999 / -2.875 @ -1338-12-07 02:50 |
| -1300 | 24 | 146100 | 0.0489 / 0.44 / -2.577 @ -1207-06-29 08:07 | 1.184 / 1.585 / 2.475 @ -1255-06-11 20:23 |
| -1200 | 12 | 146100 | 0.09762 / 0.4217 / 2.203 @ -1122-12-30 19:40 | -0.7832 / 1.469 / 2.634 @ -1126-12-22 07:41 |
| -1100 | 14 | 146100 | 0.0473 / 0.382 / -2.31 @ -1041-07-04 13:15 | 0.1343 / 1.287 / -2.463 @ -1044-06-26 19:16 |
| -1000 | 11 | 146100 | 0.0223 / 0.3589 / -1.926 @ -0959-12-30 00:50 | 0.3178 / 0.9869 / 2.324 @ -0961-12-26 00:51 |
| -900 | 15 | 146100 | 0.05485 / 0.3421 / 2.4 @ -0878-07-02 18:27 | -0.523 / 0.7284 / -2.035 @ -0879-06-30 12:27 |
| -800 | 26 | 146100 | 0.005979 / 0.3146 / 2.398 @ -0713-07-04 11:41 | 0.4128 / 0.6051 / 1.91 @ -0797-12-26 06:04 |
| -700 | 13 | 146100 | 0.02511 / 0.2905 / -2.473 @ -0629-01-02 05:18 | -0.1972 / 0.543 / 2.301 @ -0632-12-28 05:19 |
| -600 | 14 | 146100 | 0.0262 / 0.2711 / -2.193 @ -0548-07-07 16:58 | -0.03696 / 0.4332 / -2.031 @ -0550-07-03 10:58 |
| -500 | 12 | 146100 | -0.009836 / 0.2535 / -2.289 @ -0463-01-07 10:35 | 0.1555 / 0.3049 / 1.83 @ -0467-12-31 22:36 |
| -400 | 16 | 146100 | 0.0226 / 0.2324 / -2.414 @ -0384-07-07 22:14 | -0.1752 / 0.228 / -2.303 @ -0386-07-03 16:14 |
| -300 | 21 | 146100 | 0.005017 / 0.211 / -2.072 @ -0299-01-07 21:53 | 0.1066 / 0.1928 / -2.009 @ -0221-07-06 09:36 |
| -200 | 12 | 146100 | -0.004362 / 0.1945 / -2.123 @ -0135-01-08 09:19 | -0.029 / 0.158 / 2.209 @ -0138-01-01 21:20 |
| -100 | 12 | 146100 | 0.01616 / 0.1797 / -2.206 @ -0055-07-12 03:05 | -0.03143 / 0.1128 / -2.213 @ -0057-07-07 21:05 |
| 0 | 14 | 146100 | -0.007744 / 0.1616 / -2.187 @ 0029-01-08 20:50 | 0.0494 / 0.07499 / 2.187 @ 0027-01-04 20:51 |
| 100 | 28 | 146100 | 0.002378 / 0.1448 / 2.23 @ 0110-07-14 14:37 | -0.04083 / 0.05877 / 2.232 @ 0191-01-05 08:24 |
| 200 | 12 | 146100 | 0.007511 / 0.1307 / 2.341 @ 0275-07-17 14:11 | 0.01829 / 0.04639 / -2.248 @ 0272-07-10 02:11 |
| 300 | 14 | 146100 | -0.008418 / 0.118 / -2.483 @ 0358-01-13 07:58 | -8.235e-05 / 0.03422 / 2.124 @ 0356-01-09 07:58 |
| 400 | 11 | 146100 | 0.006512 / 0.1029 / -1.897 @ 0438-07-15 19:44 | -0.008929 / 0.02238 / 2.214 @ 0442-07-24 19:44 |
| 500 | 12 | 146100 | 0.0003806 / 0.09008 / -2.173 @ 0523-01-16 07:30 | 0.009383 / 0.01745 / 2.204 @ 0520-01-09 19:31 |
| 600 | 28 | 146100 | -0.003786 / 0.0805 / 2.127 @ 0686-01-14 01:05 | -0.005796 / 0.01972 / 2.057 @ 0685-01-11 19:05 |
| 700 | 14 | 146100 | 0.005515 / 0.06909 / 2.207 @ 0768-07-21 06:53 | 0.001296 / 0.01376 / -1.953 @ 0765-07-14 18:53 |
| 800 | 13 | 146100 | -0.00303 / 0.0583 / -2.128 @ 0852-01-19 18:41 | 0.0008182 / 0.01248 / 2.083 @ 0849-01-12 06:42 |
| 900 | 11 | 146100 | -0.0006556 / 0.04834 / 1.853 @ 0934-07-26 18:32 | -0.0009885 / 0.01138 / -2.259 @ 0930-07-17 18:32 |
| 1000 | 27 | 146100 | 0.001691 / 0.04308 / -2.277 @ 1097-07-25 00:17 | 0.000606 / 0.01662 / 2.004 @ 1014-01-16 06:24 |
| 1100 | 14 | 146100 | -0.002699 / 0.03417 / -2.209 @ 1181-01-23 06:12 | -0.0002193 / 0.01439 / 2.343 @ 1178-01-16 18:12 |
| 1200 | 14 | 146100 | 0.0009227 / 0.02729 / 2.171 @ 1262-07-27 12:08 | 9.086e-05 / 0.01251 / -2.227 @ 1259-07-21 00:09 |
| 1300 | 15 | 146100 | 0.0001226 / 0.02304 / 2.283 @ 1346-01-25 18:06 | 0.0003403 / 0.01362 / -2.242 @ 1348-01-30 18:06 |
| 1400 | 16 | 146100 | -0.0003775 / 0.01922 / -2.218 @ 1426-07-29 06:04 | -6.874e-06 / 0.01343 / 2.127 @ 1429-08-04 18:04 |
| 1500 | 24 | 146100 | 0.000761 / 0.01851 / -2.098 @ 1511-01-30 00:02 | 0.000278 / 0.0165 / -2.223 @ 1588-07-24 06:01 |
| 1600 | 14 | 146100 | -0.0002958 / 0.01469 / -2.286 @ 1674-01-26 23:59 | -1.212e-05 / 0.01294 / -2.127 @ 1677-02-01 23:59 |
| 1700 | 14 | 146100 | -0.0003495 / 0.01349 / 1.995 @ 1755-07-31 23:59 | 0.0001801 / 0.01212 / 2.146 @ 1758-08-07 17:59 |
| 1800 | 15 | 146100 | -7.696e-05 / 0.01324 / 2.116 @ 1838-01-27 23:59 | -5.445e-05 / 0.0129 / 1.751 @ 1835-01-21 23:59 |
| 1900 | 15 | 146100 | -0.0002246 / 0.0135 / 2.082 @ 1920-08-03 17:59 | 0.0003501 / 0.01321 / -2.26 @ 1917-07-28 05:59 |
| 2000 | 29 | 146100 | 0.0002114 / 0.01854 / 1.998 @ 2085-08-05 12:02 | 0.0001917 / 0.01799 / 2.053 @ 2001-01-26 06:00 |
| 2100 | 12 | 146100 | 0.0001811 / 0.01301 / 2.213 @ 2168-02-02 12:05 | -0.0001071 / 0.01232 / -2.33 @ 2171-02-09 00:05 |
| 2200 | 14 | 146100 | 8.095e-07 / 0.01324 / 1.94 @ 2250-08-09 06:08 | -9.613e-07 / 0.01205 / -2.297 @ 2246-07-31 06:08 |
| 2300 | 15 | 146100 | 0.0008622 / 0.01476 / -2.13 @ 2334-02-08 00:13 | -0.0003016 / 0.01313 / 2.107 @ 2330-01-30 06:12 |
| 2400 | 27 | 146100 | -5.759e-05 / 0.01982 / -2.122 @ 2498-02-07 06:23 | 0.0001721 / 0.01593 / 2.005 @ 2417-08-16 06:18 |
| 2500 | 20 | 146100 | -0.0006448 / 0.02055 / -2.165 @ 2578-08-10 00:29 | -0.0002271 / 0.01569 / -2.113 @ 2500-02-12 00:23 |
| 2600 | 13 | 146100 | 0.0009771 / 0.02266 / -2.133 @ 2662-02-08 12:36 | 5.633e-05 / 0.01306 / 2.333 @ 2659-02-02 00:36 |
| 2700 | 15 | 146100 | -0.002377 / 0.02879 / 2.19 @ 2743-08-13 06:44 | -0.0001616 / 0.01274 / -2.114 @ 2740-08-05 18:44 |
| 2800 | 14 | 146100 | 0.0002545 / 0.03514 / 2.143 @ 2827-02-10 18:53 | 0.000456 / 0.01271 / 2.02 @ 2823-02-02 06:52 |
| 2900 | 32 | 146101 | 0.001288 / 0.04454 / -2.231 @ 2992-02-13 19:12 | -0.000458 / 0.01897 / -2.071 @ 2994-02-17 13:12 |
| All | 813 | 7305001 | 0.0347 / 0.2754 / 3.259 @ -1865-06-23 06:03 | -0.02598 / 1.522 / -8.45 @ -1993-12-06 06:54 |

</details>

### Pluto

| Start | N | λ (″) | β (″) | Distance (km) |
| --- | --- | --- | --- | --- |
| -2000 | 146100 | 1.059 / 1.541 / 2.992 @ -1995-02-21 18:55 | -3.612 / 5.049 / -8.113 @ -1966-12-09 06:43 | -5.275 / 89.45 / -291.6 @ -1956-12-30 12:39 |
| -1900 | 146100 | 0.6483 / 1.178 / 2.672 @ -1885-09-29 00:10 | 5.876 / 5.935 / 6.754 @ -1849-06-16 11:56 | 2.783 / 30.83 / -83.08 @ -1895-09-17 18:14 |
| -1800 | 146100 | 0.4691 / 0.9822 / 2.213 @ -1735-03-14 05:13 | -1.199 / 3.727 / -5.528 @ -1721-12-15 05:07 | 4.762 / 100.7 / -327.2 @ -1706-06-20 11:02 |
| -1700 | 146100 | 0.7752 / 1.006 / 1.99 @ -1661-09-01 16:45 | 1.972 / 3.212 / 4.561 @ -1606-06-13 16:24 | -1.396 / 53.82 / -206.9 @ -1700-01-05 04:59 |
| -1600 | 146100 | 0.04395 / 0.5992 / 1.417 @ -1512-10-14 21:50 | 2.374 / 3.008 / 4.541 @ -1600-04-10 16:22 | -8.148 / 42.87 / -160.7 @ -1521-08-29 09:54 |
| -1500 | 146100 | 0.4092 / 0.7528 / 1.671 @ -1493-03-12 03:44 | -1.305 / 2.339 / -3.67 @ -1476-12-03 21:38 | 3.44 / 79.93 / -218.3 @ -1482-05-22 09:40 |
| -1400 | 146100 | 0.1644 / 0.5805 / 1.458 @ -1400-09-11 09:11 | 2.597 / 2.624 / 2.995 @ -1362-06-04 20:58 | 0.01705 / 30.27 / 88.13 @ -1347-04-11 14:53 |
| -1300 | 146100 | 0.1466 / 0.5444 / 1.243 @ -1251-03-21 20:22 | -0.8522 / 1.525 / -2.358 @ -1231-12-01 02:15 | -2.735 / 82.18 / -240.7 @ -1232-01-31 20:15 |
| -1200 | 146100 | 0.3038 / 0.5175 / 1.095 @ -1159-09-18 01:52 | 1.167 / 1.433 / 1.906 @ -1119-06-10 01:39 | 7.339 / 45.54 / -183.5 @ -1193-06-30 02:03 |
| -1100 | 146100 | 0.02386 / 0.4217 / 0.8989 @ -1009-03-04 07:05 | 0.669 / 1.097 / 1.823 @ -1101-12-08 19:33 | -4.591 / 46.71 / -147 @ -1011-09-24 07:06 |
| -1000 | 146100 | 0.1133 / 0.3977 / 0.8101 @ -0916-09-18 00:38 | -0.3331 / 0.9452 / -1.468 @ -0984-01-06 00:58 | -5.529 / 79.73 / -249 @ -0977-04-08 06:56 |
| -900 | 146100 | 0.03222 / 0.3619 / 0.7568 @ -0898-09-29 18:32 | 0.9534 / 0.9789 / 1.168 @ -0877-06-24 00:26 | -4.499 / 31.75 / -104.2 @ -0890-02-16 00:30 |
| -800 | 146100 | 0.03685 / 0.3325 / 0.6365 @ -0767-03-13 17:55 | -0.3951 / 0.5469 / -0.8743 @ -0740-12-18 11:48 | 6.997 / 79.86 / 235.2 @ -0733-09-21 11:46 |
| -700 | 146100 | 0.08524 / 0.3084 / 0.593 @ -0674-09-01 11:30 | 0.509 / 0.5517 / 0.6858 @ -0633-05-31 11:19 | 0.6795 / 43.94 / -193 @ -0696-02-07 17:36 |
| -600 | 146100 | 0.02202 / 0.2804 / 0.4907 @ -0507-04-17 16:47 | 0.1242 / 0.3472 / 0.5979 @ -0600-01-01 11:11 | -4.452 / 62.4 / 233.4 @ -0501-08-14 04:46 |
| -500 | 146100 | 0.01283 / 0.2548 / 0.4502 @ -0433-10-06 10:26 | -0.03867 / 0.3139 / -0.4984 @ -0493-01-11 04:44 | -6.762 / 91.44 / 287.2 @ -0470-10-12 16:37 |
| -400 | 146100 | 0.00365 / 0.2355 / 0.3972 @ -0395-09-21 16:16 | 0.2776 / 0.2946 / 0.382 @ -0390-06-05 22:15 | -3.709 / 32.09 / -105.1 @ -0305-08-27 09:55 |
| -300 | 146100 | 0.01284 / 0.2126 / 0.3813 @ -0265-04-01 09:46 | -0.1308 / 0.165 / -0.2686 @ -0249-12-17 21:42 | -1.22 / 81.11 / -225.6 @ -0249-10-31 21:42 |
| -200 | 146100 | 0.00753 / 0.197 / 0.3407 @ -0190-03-29 09:30 | 0.1634 / 0.1681 / 0.1998 @ -0143-06-03 21:21 | -3.326 / 35.22 / 105.1 @ -0126-12-27 09:18 |
| -100 | 146100 | 0.01544 / 0.1794 / -0.2962 @ -0088-07-06 15:11 | 0.006329 / 0.08964 / 0.149 @ -0100-01-11 03:13 | 2.177 / 60.73 / 211.5 @ -0004-05-01 20:56 |
| 0 | 146100 | -0.003808 / 0.1613 / -0.2625 @ 0024-01-03 20:51 | 0.009115 / 0.07934 / -0.1334 @ 0001-03-31 02:55 | 0.01332 / 69.28 / 216.3 @ 0004-05-06 08:55 |
| 100 | 146100 | -0.004103 / 0.1437 / -0.2319 @ 0135-12-17 02:33 | 0.05859 / 0.06584 / 0.09619 @ 0100-04-12 08:39 | 3.649 / 32.26 / 107.3 @ 0122-09-20 14:35 |
| 200 | 146100 | 0.00959 / 0.1303 / 0.2075 @ 0200-10-16 02:23 | -0.02938 / 0.03792 / -0.06233 @ 0243-11-15 14:16 | 0.8077 / 83.96 / -230.8 @ 0262-08-05 02:13 |
| 300 | 146100 | -0.007059 / 0.1175 / 0.1831 @ 0312-09-11 14:05 | 0.03556 / 0.03604 / 0.04297 @ 0336-05-05 02:01 | 0.02706 / 35.07 / -112.1 @ 0301-02-25 02:07 |
| 400 | 146100 | 0.00596 / 0.1022 / -0.1666 @ 0414-12-09 19:48 | -0.003307 / 0.0163 / -0.02646 @ 0487-01-13 01:36 | -2.472 / 54.83 / -210.8 @ 0498-10-20 19:34 |
| 500 | 146100 | 0.0007881 / 0.0894 / -0.143 @ 0507-07-06 07:33 | 0.004773 / 0.01313 / -0.02334 @ 0503-06-03 13:34 | -6.134 / 81.59 / -298.2 @ 0512-02-15 07:32 |
| 600 | 146100 | -0.005195 / 0.07845 / -0.1273 @ 0600-12-24 07:18 | 0.007444 / 0.009225 / 0.01677 @ 0600-01-14 19:18 | -0.383 / 31.27 / -97.32 @ 0692-01-19 01:04 |
| 700 | 146100 | 0.005447 / 0.06777 / -0.1077 @ 0712-12-28 19:01 | -0.004157 / 0.005948 / -0.01173 @ 0736-01-06 00:57 | 3.423 / 105.1 / 299.3 @ 0764-04-05 06:53 |
| 800 | 146100 | -0.00299 / 0.05708 / 0.09256 @ 0815-03-12 12:46 | 0.004148 / 0.004292 / 0.006968 @ 0822-08-06 06:45 | 3.673 / 34.04 / -106.9 @ 0843-03-28 06:43 |
| 900 | 146100 | -0.0005778 / 0.04706 / -0.0768 @ 0917-06-16 00:34 | -0.0004242 / 0.001644 / -0.00441 @ 0981-02-04 06:27 | -4.273 / 64.03 / -202 @ 0985-04-24 06:27 |
| 1000 | 146100 | 0.001633 / 0.03896 / 0.06885 @ 1000-04-05 00:25 | 0.0003024 / 0.001184 / -0.003573 @ 1003-09-13 12:25 | 2.92 / 59.07 / 199 @ 1013-09-27 06:24 |
| 1100 | 146100 | -0.003022 / 0.03173 / -0.05186 @ 1122-07-07 12:16 | 0.0002339 / 0.0008698 / -0.002291 @ 1189-07-04 18:12 | 5.508 / 34.63 / 113.3 @ 1199-02-06 18:11 |
| 1200 | 146100 | 0.0007253 / 0.0243 / -0.04143 @ 1252-06-03 18:09 | -0.000304 / 0.001081 / -0.003414 @ 1232-08-15 06:10 | 0.0178 / 81.62 / 222 @ 1237-11-16 18:09 |
| 1300 | 146100 | -0.0001305 / 0.0184 / -0.03316 @ 1308-06-22 12:07 | -3.726e-05 / 0.0006146 / -0.002196 @ 1320-06-25 18:06 | -4.481 / 30.2 / -113 @ 1301-11-26 06:07 |
| 1400 | 146100 | -0.0009522 / 0.01375 / -0.02523 @ 1494-05-07 00:02 | -0.0002634 / 0.00101 / -0.004715 @ 1498-12-19 00:02 | -6.496 / 62.84 / 207.8 @ 1493-06-06 18:02 |
| 1500 | 146100 | 0.0007076 / 0.00923 / 0.02176 @ 1504-03-19 00:02 | 1.897e-05 / 0.0007223 / 0.002149 @ 1527-01-02 00:02 | -0.5557 / 55.87 / 167 @ 1501-07-30 06:02 |
| 1600 | 146100 | -0.0003739 / 0.005319 / -0.01108 @ 1606-06-22 12:01 | -6.696e-05 / 0.0006496 / -0.002766 @ 1682-07-07 17:59 | -1.942 / 32.55 / -97.17 @ 1679-12-18 11:59 |
| 1700 | 146100 | -0.0002528 / 0.004081 / -0.01272 @ 1737-04-10 05:59 | 0.0002448 / 0.0009673 / 0.005477 @ 1737-04-08 11:59 | -6.596 / 99.12 / 273.6 @ 1742-12-04 17:59 |
| 1800 | 146100 | -0.0002346 / 0.001545 / -0.005706 @ 1812-09-06 05:59 | 0.0002386 / 0.0006522 / 0.001975 @ 1858-01-07 05:59 | 5.547 / 27.41 / -83.22 @ 1802-02-16 11:59 |
| 1900 | 146100 | -0.0003898 / 0.002676 / -0.009873 @ 1972-10-25 06:00 | -6.023e-05 / 0.001023 / -0.003472 @ 1981-11-05 06:00 | 5.768 / 90.71 / -335.7 @ 1995-01-04 18:00 |
| 2000 | 146100 | -3.581e-05 / 0.001856 / 0.009541 @ 2001-02-06 06:00 | 9.077e-06 / 0.0007587 / -0.003025 @ 2003-08-13 18:00 | -3.393 / 58.71 / -215.8 @ 2000-08-11 00:00 |
| 2100 | 146100 | 7.823e-05 / 0.001681 / 0.008328 @ 2194-03-26 12:06 | -6.681e-05 / 0.0007178 / 0.002235 @ 2199-11-14 06:06 | 1.806 / 37.57 / -126.4 @ 2180-03-24 06:06 |
| 2200 | 146100 | 0.0001497 / 0.004113 / 0.0133 @ 2228-08-19 00:08 | 6.746e-05 / 0.001109 / 0.003283 @ 2297-12-29 18:11 | 2.351 / 80.01 / 243.6 @ 2247-06-08 18:08 |
| 2300 | 146100 | 0.0004376 / 0.005566 / 0.01175 @ 2397-02-21 12:16 | -0.0001116 / 0.0006527 / -0.001827 @ 2308-03-14 06:11 | 6.157 / 31.63 / 88.63 @ 2304-02-11 18:11 |
| 2400 | 146100 | -0.0001256 / 0.009312 / -0.02074 @ 2499-01-07 18:23 | 7.397e-05 / 0.0009643 / -0.003309 @ 2485-12-20 18:22 | 0.396 / 76.29 / -229.7 @ 2499-11-12 18:23 |
| 2500 | 146100 | -0.0002316 / 0.01353 / -0.02448 @ 2592-12-31 00:30 | 0.0001231 / 0.0006781 / -0.00359 @ 2522-04-14 18:25 | -0.2371 / 59.2 / 229.3 @ 2502-12-27 12:23 |
| 2600 | 146100 | 0.001003 / 0.01902 / -0.03275 @ 2685-06-11 18:39 | 1.239e-05 / 0.0005705 / 0.001678 @ 2662-06-16 12:36 | -0.7009 / 37.37 / -116.5 @ 2663-03-12 06:37 |
| 2700 | 146100 | -0.002156 / 0.02592 / -0.04656 @ 2797-06-19 12:50 | 2.043e-05 / 0.001086 / -0.0031 @ 2716-01-24 00:41 | 1.319 / 79.57 / 223.2 @ 2752-04-29 06:45 |
| 2800 | 146100 | 0.0005922 / 0.03243 / -0.0551 @ 2890-06-26 01:00 | 0.0005381 / 0.0008518 / 0.002175 @ 2803-10-15 18:50 | 3.515 / 30.42 / 100.1 @ 2894-11-27 13:00 |
| 2900 | 146101 | 0.001108 / 0.0402 / 0.07093 @ 2992-10-22 01:12 | -0.0003943 / 0.001292 / -0.005502 @ 2973-03-31 13:10 | 0.6459 / 92.13 / -254.9 @ 2965-09-04 19:09 |

<details>
<summary>Pluto against the default Horizons disk convention, including hidden positions</summary>

| Start | Disk | N | λ (″) | β (″) |
| --- | --- | --- | --- | --- |
| -2000 | 3 | 146100 | 1.059 / 1.541 / 2.992 @ -1995-02-21 18:55 | -3.612 / 5.049 / -8.113 @ -1966-12-09 06:43 |
| -1900 | 0 | 146100 | 0.6483 / 1.178 / 2.672 @ -1885-09-29 00:10 | 5.876 / 5.935 / 6.754 @ -1849-06-16 11:56 |
| -1800 | 2 | 146100 | 0.4691 / 0.9822 / 2.213 @ -1735-03-14 05:13 | -1.199 / 3.727 / -5.528 @ -1721-12-15 05:07 |
| -1700 | 2 | 146100 | 0.7752 / 1.006 / 1.99 @ -1661-09-01 16:45 | 1.973 / 3.212 / 4.561 @ -1606-06-13 16:24 |
| -1600 | 3 | 146100 | 0.04395 / 0.5992 / 2.231 @ -1529-05-27 03:57 | 2.374 / 3.008 / 4.541 @ -1600-04-10 16:22 |
| -1500 | 2 | 146100 | 0.4092 / 0.7528 / 1.671 @ -1493-03-12 03:44 | -1.305 / 2.339 / -3.67 @ -1476-12-03 21:38 |
| -1400 | 0 | 146100 | 0.1644 / 0.5805 / 1.458 @ -1400-09-11 09:11 | 2.597 / 2.624 / 2.995 @ -1362-06-04 20:58 |
| -1300 | 2 | 146100 | 0.1466 / 0.5444 / 1.429 @ -1283-05-30 14:32 | -0.8522 / 1.525 / -2.358 @ -1231-12-01 02:15 |
| -1200 | 3 | 146100 | 0.3038 / 0.5176 / 2.422 @ -1196-11-27 20:03 | 1.167 / 1.433 / 1.906 @ -1119-06-10 01:39 |
| -1100 | 2 | 146100 | 0.02386 / 0.4217 / -1.083 @ -1037-06-02 01:14 | 0.669 / 1.097 / 2.523 @ -1036-06-02 13:14 |
| -1000 | 2 | 146100 | 0.1133 / 0.3977 / -1.279 @ -0949-12-03 06:47 | -0.3331 / 0.9452 / -2.467 @ -0949-12-03 00:47 |
| -900 | 0 | 146100 | 0.03222 / 0.3619 / 0.7568 @ -0898-09-29 18:32 | 0.9534 / 0.9789 / 1.168 @ -0877-06-24 00:26 |
| -800 | 4 | 146100 | 0.03686 / 0.3326 / 1.905 @ -0790-06-05 12:02 | -0.3951 / 0.5469 / 2.009 @ -0703-12-03 23:38 |
| -700 | 0 | 146100 | 0.08524 / 0.3084 / 0.593 @ -0674-09-01 11:30 | 0.509 / 0.5517 / 0.6858 @ -0633-05-31 11:19 |
| -600 | 2 | 146100 | 0.02201 / 0.2805 / -1.721 @ -0543-06-09 10:56 | 0.1242 / 0.3472 / 0.8422 @ -0543-06-09 04:56 |
| -500 | 2 | 146100 | 0.01284 / 0.2548 / 2.344 @ -0456-12-08 10:33 | -0.03866 / 0.3139 / -0.4984 @ -0493-01-11 04:44 |
| -400 | 0 | 146100 | 0.00365 / 0.2355 / 0.3972 @ -0395-09-21 16:16 | 0.2776 / 0.2946 / 0.382 @ -0390-06-05 22:15 |
| -300 | 4 | 146100 | 0.01286 / 0.2128 / 2.629 @ -0209-12-11 21:34 | -0.1308 / 0.1651 / 1.425 @ -0296-06-12 15:53 |
| -200 | 0 | 146100 | 0.00753 / 0.197 / 0.3407 @ -0190-03-29 09:30 | 0.1634 / 0.1681 / 0.1998 @ -0143-06-03 21:21 |
| -100 | 3 | 146100 | 0.01544 / 0.1794 / 1.273 @ -0049-06-16 15:04 | 0.006336 / 0.08989 / 1.694 @ -0049-06-16 21:04 |
| 0 | 2 | 146100 | -0.003798 / 0.1614 / 2.186 @ 0038-12-15 02:49 | 0.00911 / 0.07936 / -0.4219 @ 0038-12-15 08:49 |
| 100 | 3 | 146100 | -0.004103 / 0.1439 / 1.764 @ 0198-06-18 14:23 | 0.05861 / 0.06596 / 1.181 @ 0198-06-18 20:23 |
| 200 | 2 | 146100 | 0.009601 / 0.1305 / 1.987 @ 0285-12-18 02:09 | -0.02938 / 0.03795 / 0.4618 @ 0285-12-18 08:09 |
| 300 | 0 | 146100 | -0.007059 / 0.1175 / 0.1831 @ 0312-09-11 14:05 | 0.03556 / 0.03604 / 0.04297 @ 0336-05-05 02:01 |
| 400 | 2 | 146100 | 0.005973 / 0.1024 / 2.347 @ 0445-06-21 13:43 | -0.003302 / 0.01636 / 0.3777 @ 0445-06-21 19:43 |
| 500 | 1 | 146100 | 0.0007903 / 0.0894 / 0.3968 @ 0532-12-21 01:29 | 0.004788 / 0.01431 / 2.176 @ 0532-12-21 01:29 |
| 600 | 2 | 146100 | -0.005185 / 0.07857 / 1.678 @ 0692-06-24 07:04 | 0.007432 / 0.009843 / -1.079 @ 0692-06-24 13:04 |
| 700 | 1 | 146100 | 0.005446 / 0.06777 / -0.1077 @ 0712-12-28 19:01 | -0.004174 / 0.008587 / -2.367 @ 0780-12-25 18:51 |
| 800 | 0 | 146100 | -0.00299 / 0.05708 / 0.09256 @ 0815-03-12 12:46 | 0.004148 / 0.004292 / 0.006968 @ 0822-08-06 06:45 |
| 900 | 2 | 146100 | -0.000582 / 0.04708 / -0.5401 @ 0939-06-28 06:31 | -0.0004247 / 0.006641 / -1.774 @ 0939-06-28 06:31 |
| 1000 | 2 | 146100 | 0.001643 / 0.03943 / 2.178 @ 1027-12-29 00:23 | 0.0003124 / 0.002931 / 0.7349 @ 1027-12-29 06:23 |
| 1100 | 3 | 146100 | -0.003023 / 0.03248 / -1.965 @ 1187-07-02 12:12 | 0.0002245 / 0.002295 / -0.5813 @ 1187-07-02 06:12 |
| 1200 | 1 | 146100 | 0.0007287 / 0.02433 / 0.5129 @ 1276-01-01 12:08 | -0.0003185 / 0.005625 / -2.11 @ 1276-01-01 12:08 |
| 1300 | 0 | 146100 | -0.0001305 / 0.0184 / -0.03316 @ 1308-06-22 12:07 | -3.726e-05 / 0.0006146 / -0.002196 @ 1320-06-25 18:06 |
| 1400 | 2 | 146100 | -0.0009625 / 0.01437 / -1.598 @ 1435-07-06 12:03 | -0.0002487 / 0.004241 / 1.353 @ 1435-07-06 06:03 |
| 1500 | 2 | 146100 | 0.00071 / 0.01063 / 1.606 @ 1523-01-04 12:02 | 4.201e-05 / 0.00628 / 1.792 @ 1523-01-04 18:02 |
| 1600 | 3 | 146100 | -0.0003767 / 0.006874 / -1.475 @ 1682-07-07 17:59 | -7.466e-05 / 0.006977 / -1.741 @ 1682-07-07 11:59 |
| 1700 | 2 | 146100 | -0.000242 / 0.007541 / 2.306 @ 1771-01-07 11:59 | 0.0002407 / 0.001478 / -0.3043 @ 1771-01-07 17:59 |
| 1800 | 0 | 146100 | -0.0002346 / 0.001545 / -0.005706 @ 1812-09-06 05:59 | 0.0002386 / 0.0006522 / 0.001975 @ 1858-01-07 05:59 |
| 1900 | 3 | 146100 | -0.0003898 / 0.007217 / -1.833 @ 1930-07-12 11:59 | -7.157e-05 / 0.002757 / -0.718 @ 1930-07-12 05:59 |
| 2000 | 2 | 146100 | -2.627e-05 / 0.004542 / 1.575 @ 2019-01-11 06:00 | -6.614e-06 / 0.004489 / -1.484 @ 2019-01-11 12:00 |
| 2100 | 2 | 146100 | 6.654e-05 / 0.006254 / -2.241 @ 2178-07-15 00:05 | -7.044e-05 / 0.001217 / -0.2673 @ 2178-07-14 18:05 |
| 2200 | 2 | 146100 | 0.0001509 / 0.006102 / 1.308 @ 2267-01-15 00:09 | 4.322e-05 / 0.006701 / -2.006 @ 2267-01-15 06:09 |
| 2300 | 0 | 146100 | 0.0004376 / 0.005566 / 0.01175 @ 2397-02-21 12:16 | -0.0001116 / 0.0006527 / -0.001827 @ 2308-03-14 06:11 |
| 2400 | 3 | 146100 | -0.0001249 / 0.01179 / 2.117 @ 2426-07-18 00:18 | 6.97e-05 / 0.001361 / -0.2556 @ 2426-07-18 06:18 |
| 2500 | 1 | 146100 | -0.0002308 / 0.01353 / 0.1146 @ 2515-01-18 12:24 | 0.0001112 / 0.004598 / -1.738 @ 2515-01-18 12:24 |
| 2600 | 3 | 146100 | 0.001004 / 0.02016 / 1.861 @ 2674-07-21 06:38 | 7.979e-07 / 0.00268 / -0.7356 @ 2674-07-21 12:38 |
| 2700 | 2 | 146100 | -0.002167 / 0.02639 / -1.882 @ 2763-01-22 00:46 | 1.032e-05 / 0.002988 / -0.8833 @ 2763-01-21 18:46 |
| 2800 | 0 | 146100 | 0.0005922 / 0.03243 / -0.0551 @ 2890-06-26 01:00 | 0.0005381 / 0.0008518 / 0.002175 @ 2803-10-15 18:50 |
| 2900 | 3 | 146101 | 0.001109 / 0.04055 / 1.661 @ 2922-07-24 13:03 | -0.0004038 / 0.007761 / 1.835 @ 2923-07-26 07:04 |
| All | 87 | 7305001 | 0.08764 / 0.4166 / 2.992 @ -1995-02-21 18:55 | 0.1781 / 1.515 / -8.113 @ -1966-12-09 06:43 |

</details>

## Horizons response manifest

Original text responses. The linked queries reproduce the parameters. A later request may change the header time, hash or small-body solution.

| Cached file and query | UTC fetch date | Bytes | SHA-256 |
| --- | --- | --- | --- |
| [modern301.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%27301%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 889038 | `33f0b9bbd9c715b7e8e4eb317158cee8189e5583606ac312b3e5123fc3a0f6a3` |
| [modern10.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%2710%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 888920 | `3151bd5993503deb744b14d0aef0da19f4e548802d5e1e951ab105d8e01c2a7b` |
| [modern1.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%271%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 888913 | `2724f561417e817dd933f173af44c19f960dd63f50d471cd2f61717cd7a4d25c` |
| [modern2.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 888902 | `be3b1134a8c3672f8b1babba7357991169aaf84bafc623d190d0f050671d111c` |
| [modern4.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%274%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887757 | `c2a222c837fd969b134669e23e8318ba7d85fa996291a6146e946179731a6577` |
| [modern5.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%275%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887794 | `6c1494239b2beb32904b2659c9013eb54eb83caf14779429ab72d4b7d953ce86` |
| [modern6.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%276%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887790 | `8c3598d51864355a14b55327f7cf96a003129e6e05b737ae4c517ae9fc0a5f56` |
| [modern7.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%277%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887791 | `ac8066c02a085e8cd47671f5912bc2e514b500adda556bb978945a22da98bf7a` |
| [modern8.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%278%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887794 | `6f07c82302bc99fa16e9d242f4df787454551d9f1dcf8c991fa1d201bcb325b9` |
| [modern9.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%279%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2415020.5%27&STOP_TIME=%27JD2488434.5%27&STEP_SIZE=%2710%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 887884 | `d1f5579c1fdbe097fd1701b15ae29c2819684048a0894b7b98417264ec71b26e` |
| [wide301.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%27301%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1420639 | `8bd3e76486e804e03faa2464f5c5b621bed455083d9673f2c627d57c77c50b5e` |
| [wide10.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%2710%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1420521 | `7df91e7c99e6d380cff262b3436939974ccbd583d94a73c1415485569de7eadc` |
| [wide1.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%271%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1420514 | `8b0f657bbf5a77baa438dc7a173d45aa5d9eb6fe94c03c7bed5afaf5bed262ab` |
| [wide2.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1420503 | `2da7657735d110244adda0f78d28907096348d6e0c92dc36312b9864bfbf109c` |
| [wide4.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%274%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419358 | `44e963153bcb496d119a7656a1010e7bafb1e99107fb91f8b815104b41b35cb8` |
| [wide5.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%275%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419395 | `66a90a8c6805ea94fdda8f6232dcaff82fc4aa00357600318059135031bd5265` |
| [wide6.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%276%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419391 | `6fc06e8cc88c2daa7fd0b15b27b9d5f6a68dfab3e6ffa7db04a483d0f3a06b04` |
| [wide7.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%277%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419392 | `2d5cfeef5730edba39d406df95bc55baf41b56b304949d600d8c158e619e5873` |
| [wide8.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%278%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419395 | `a62972c71b498669b22833e11ae428ea93774b32a8082ba129e274e6c9fe1fde` |
| [wide9.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%279%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD979985.5%27&STOP_TIME=%27JD2828079.5%27&STEP_SIZE=%27157%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 1419485 | `2590b7fec7dd5b9ec6407a09ccf11a0d6a087ad25c42b25f8074e42529fb6e4c` |
| [first.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2305447.75%27&STOP_TIME=%27JD2305448.0%27&STEP_SIZE=%271%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 8701 | `33a529ef4dd96a2e393649375eba8162fd4e398fab8ff3399923e1719aac37ae` |
| [chiron.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2305448.5%27&STOP_TIME=%27JD2634166.5%27&STEP_SIZE=%275%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 7897861 | `8d49b2c0665a17c202218aca9dfe3ce8b23582d80921812e482f8c3585af9fe3` |
| [last.txt](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2634164.5%27&STOP_TIME=%27JD2634166.5%27&STEP_SIZE=%271%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES) | 2026-12-17 | 8941 | `947732587a58c68a392ca5f3963b391a114e7da50a62c05cffcd2f464bc236f2` |
