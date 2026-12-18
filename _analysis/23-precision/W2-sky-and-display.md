# W2 · Where to look and what the Moon looks like

17 December 2026 · library 3.3.0 · [probes](../23-probes/W2/) · [independent reference](R-chain.md) · [inventory](T0-inventory.md)

## What this means

- For pointing, the typical size of the error depends on what you measure. Against Horizons at the same TT and UT1, **the Moon was 25.78″ RMS away and the Sun 14.01″**. Very close to overhead a small displacement can change the compass reading by many arcminutes.
- **The largest lunar pointing improvement in this test was using exact parallax.** Moving the observer away from Earth's centre with a vector reduced the Moon's RMS from 25.78″ to 14.31″ on the same sphere and to 12.04″ on the ellipsoid. For equatorial coordinates, using true tilt took declination from 4.82″ to 0.59″ RMS against the modern reference.
- **The illuminated fraction is close** to Horizons (0.00172 percentage points RMS). The direction of the bright side can be very different for a person on the ground. The library uses the view before local parallax. Near new or full Moon that can even reverse the direction.
- The eight phase labels changed within **19.83 seconds** of every independently solved boundary. At ±60 seconds every label and lunation choice agreed. **There is a separate exact-timestamp bug.** Passing a returned new moon back into the backward search picked the preceding month in 125 of 61,843 cases. See the [reproducer](#the-exact-reset).
- Ancient published phases differ from the DE441 calculation by minutes even after clock conversion. A printed list alone would substantially overstate the library's error against DE441.

[Sampling and clocks](#sampling-and-clocks) · [Pointing](#pointing) · [Equatorial](#equatorial-position-and-tilt) · [Limb](#bright-limb) · [Display](#the-illuminated-disk-and-its-size) · [Phases](#phase-labels-and-age) · [Sources](#inputs-and-reproduction) · [Full statistics](#measurements-by-era)

## Sampling and clocks

All errors are call minus reference except for explicitly named controls. Longitudes, position angles, RA and azimuth use the shortest signed difference. Sky separation is the nonnegative great-circle angle from the two rays (`iauSeps`). Mean is arithmetic on those residuals. Worst is signed at maximum absolute error. Dates in the tables are **proleptic Gregorian TT**, with year zero, rounded to the second for identification. A calendar date on a publisher's page may differ. Worst means worst observed, with no interpolation of maxima.

**Domain.** Engine −40…+10 Julian centuries, both ends included. For engine seconds t, u = (t − 64)/86400 and JD TT = 2451545 + u + ΔT(u)/86400. This gives **990545.53952215…2816795.05059667**, or −2001-12-03 to 3000-01-08. The formal range runs slightly past the years commonly used to name it. For a supplied TT the probe iterates this mapping backwards and checks the round trip within 1 ms. The tests cover the intersection with each reference. Times outside the public input domain are used only for bracketing or as earlier events.

**Horizons (H and U).** The [JPL manual](https://ssd.jpl.nasa.gov/horizons/manual.html) gives 9999 BC…AD 9999 for these long-range objects. [Observer requests](../23-probes/W2/fetch.py) used DE441, TT, decimal degrees, extra precision, no refraction and no altitude or daylight filter. Every row was kept. JD TT 990545.750…2816714.500 every 3,675 h gives 11,927 dates. A second grid from 990546.125 through 2816765.291667 every 755 h gives 58,053. The first uses sites N, S and Q, the second C and P. Both step through the day. Geocentric outputs use **69,980 rows**, local outputs **151,887 site-times per body**. Pooled means weight rows equally. The two grids use different cadences to cover more hour angles and obtain more near-zenith observations in both tropics.

| Site | East longitude | Geodetic latitude | N | Moon separation RMS ″ | Sun separation RMS ″ |
|---|---:|---:|---:|---:|---:|
| N | 30° | 50° | 11,927 | 26.88 | 14.49 |
| S | 151° | −34° | 11,927 | 26.92 | 14.17 |
| Q | −78° | −0.2° | 11,927 | 24.40 | 13.85 |
| C | 76° | 20° | 58,053 | 25.68 | 13.98 |
| P | −48° | −20° | 58,053 | 25.68 | 13.95 |

All are zero height. For quantity 4, obtain **UT1** from the same reply as the angles. When quantity 49 is unavailable before 1962, use quantity 30 as TT−UT1 per JPL's stated omission of the millisecond TDB term. Otherwise TT−UT1 = Q30 − (TDB−TT) − Q49. Use SOFA `iauDtdb` with that site's WGS84 position and approximate UT fraction. Q30 varied by up to 4 µs between sites in the same grid. The Moon and Sun clock columns agree at each site. JPL's EOP file was `eop.261216.p270314`, with data from 1962-01-20 through 2026-12-16 and predictions through 2027-03-13. Later clock values are held fixed in this product.

- **U** runs the unmodified calls at the actual longitude and tᵤ = 86400 × (JD UT1 − 2451545) + 64. This keeps UT1 identical and lets the library choose TT.
- **H** aligns both clocks. Because the API has one time argument, evaluate the ephemeris at the inverse TT time tₑ and pass longitude λ + GMST(tᵤ) − GMST(tₑ), wrapped. Longitude enters these functions only as a sum with GMST. Thus the local sidereal angle is exactly that of the original site at the same UT1, with the library's own rotation law. The probe checks the reconstructed lunar horizontal direction within 10⁻⁹ rad. The engine-time argument of the mean tilt follows tₑ. The clock correction preserves the library's mean versus apparent rotation difference.
- **R** uses [R's completed chain](../23-probes/R/refchain.h) read-only. One instant per engine day with fractional day (29i mod 47)/47 and the upper endpoint added gives **1,826,251 dates**. One site per date cycles N, S, Q, C, P. Both sides use exactly the same u as UT1 and the library's TT for that u. This extends the direct samples through both endpoints.

For R, use apparent rays in the IAU 2006/2000A true equator, `iauGst06a`, `iauHd2ae`, and subtract the WGS84 station vector in local north/east/up coordinates. Scale the Moon by its geometric distance and the Sun by its retarded distance. This is a geometric station correction to the geocentric apparent rays. It omits polar motion, diurnal aberration and a fresh topocentric light-time solution. **Horizons Q4 is the direct apparent test.** At the H sites the R reduction itself differs from Q4 by 11.52″ RMS for the Moon and 11.54″ for the Sun, mostly at the ancient end. Feeding Horizons Q2 Moon through the older `iauGmst82` + `iauEqeq94` and the same station calculation brings that to **0.339″ RMS, 0.988″ worst**. This control changes both the equatorial frame and the Earth rotation. It also checks the UT1 conversion. Do not mix the two long-range frame conventions.

## Pointing

Airless centre against Q4, both clocks aligned. Bands use the reference altitude h. Horizon includes |h| ≤ 2°, zenith h ≥ 88°, ordinary above-horizon 2° < h < 88°. All includes the below-horizon and nadir bands reported separately in the [era tables](#measurements-by-era).

| Body and band | N | Altitude RMS ″ | Azimuth RMS ″ | Sky RMS ″ | Worst sky ″ | Date TT, site |
|---|---:|---:|---:|---:|---:|---|
| Moon, all | 151,887 | 23.77 | 33.81 | 25.78 | 61.27 | −1931-07-07 N |
| Moon, horizon | 3,941 | 10.34 | 10.03 | 14.41 | 32.42 | −1949-06-27 N |
| Moon, ordinary | 72,943 | 21.23 | 23.03 | 23.43 | 55.55 | −1862-12-08 P |
| Moon, zenith | 111 | 9.57 | 581.88 | 14.05 | 21.97 | −0522-08-08 P |
| Sun, all | 151,887 | 11.65 | 30.84 | 14.01 | 33.71 | −1822-01-14 P |
| Sun, horizon | 3,937 | 13.36 | 6.91 | 15.04 | 31.48 | −1953-07-21 C |
| Sun, ordinary | 73,865 | 11.42 | 23.18 | 13.82 | 32.60 | −1954-08-09 C |
| Sun, zenith | 180 | 8.96 | 528.96 | 12.34 | 22.83 | −0297-07-29 C |

At h = 89.8494° the Sun's azimuth differed by −2,550″ (−0328-07-25 C). The azimuth contribution along the sky is only about 6.7″ after multiplying by cos h. The all-sky Moon azimuth maximum was near the **nadir** at −89.7084°. The largest near-zenith Moon azimuth error was −1,705″ at 89.5342° (1546-12-05 P).

### How much the clock matters

RMS, in arcseconds except for the ΔT column. H and U have identical UT1. ΔT is library minus Horizons in seconds. R uses the independent daily grid. Its larger early errors include the different rotation convention. Library GMST minus SOFA GAST reaches −82.26″ there.

| Era | N H/U | ΔT s | Moon H | Moon U | Moon R | Sun H | Sun U | Sun R |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Before −1000 | 30,382 | 416.2 | 25.6 | 234.1 | 37.4 | 14.7 | 24.4 | 30.8 |
| −1000…−1 | 30,375 | 150.0 | 25.8 | 89.2 | 25.7 | 14.3 | 16.6 | 13.8 |
| 0…999 | 30,375 | 116.4 | 25.9 | 72.1 | 25.8 | 13.7 | 15.2 | 13.5 |
| 1000…1699 | 21,266 | 137.3 | 25.7 | 78.8 | 25.8 | 13.6 | 14.0 | 13.7 |
| 1700…1899 | 6,075 | 3.5 | 25.8 | 25.8 | 25.8 | 13.5 | 13.5 | 13.6 |
| 1900…2100 | 6,106 | 43.0 | 25.7 | 34.5 | 25.8 | 13.5 | 13.5 | 13.6 |
| From 2101 | 27,308 | 2,207 | 25.9 | 1,214 | 25.9 | 13.7 | 90.0 | 13.8 |
| All | 151,887 | 959.3 | 25.78 | 528.79 | 28.52 | 14.01 | 41.47 | 18.44 |

The worst U lunar separation was 2,851.47″ on 2998-10-26. The two ΔT models differ by up to 4,366 s. Neither model supplies an observation of future Earth rotation.

### Separating the station approximations

Hold the library direction, distance, geodetic coordinates and local time fixed. Recover the pre-parallax Moon from `mdcMoonEquatorial`. In the same local axes subtract first (0,0,6378) km, then the station from SOFA `iauGd2gc(WGS84)`. The change from the public answer to an exact sphere isolates the approximation asin(6378/d) cos h. The second isolates the adopted sphere including its radius. For the Sun subtract the same ellipsoidal station from the uncorrected vector. These are angular displacements. They do not add as scalar errors.

| Change on H grid | Shift RMS ″ | Largest shift ″ | Resulting sky RMS vs Q4 ″ |
|---|---:|---:|---:|
| Moon, altitude approximation → exact sphere | 21.60 | 33.15 | 14.31 |
| Moon, exact sphere → WGS84 | 7.70 | 14.34 | 12.04 |
| Sun, add parallax | 6.81 | 8.96 | 12.25 |

The lunar approximation is most costly around 45° altitude. Within 2° of the horizon the two lunar shifts are **1.25″ and 8.00″ RMS**, respectively. The missing solar correction biases altitude there by **+8.786″** on average. Its sky effect falls to 0.22″ RMS near zenith. The sphere also misses an azimuth correction at mid-latitudes. These tests change no ephemeris coefficients.

## Equatorial position and tilt

For `mdcMoonEquatorial`, H is apparent Q2 at Earth's centre, in JPL's EOP-corrected IAU 1976/1980 system. R uses the modern apparent direction. The separation between those two references alone is 2.67″ RMS on the same H epochs. The public Moon omits light time. That remains in the apparent comparisons.

| Rotation and reference | N | RA × cos δ RMS ″ | Dec RMS ″ | Sky RMS ″ | Worst sky ″ |
|---|---:|---:|---:|---:|---:|
| Public vs H | 69,980 | 3.478 | 5.089 | 6.164 | 20.230 |
| Public vs R | 1,826,251 | 1.788 | 4.821 | 5.142 | 17.970 |
| IAU 2006 mean vs R | 1,826,251 | 1.783 | 4.483 | 4.825 | 11.947 |
| IAU 2006 true vs R | 1,826,251 | 1.461 | 0.593 | 1.577 | 9.857 |

Raw RA against H was 3.653″ RMS with mean +2.223″. Re-rotate exactly the same public lunar λ, β by SOFA `iauObl06`, then by that angle plus Δε from the reference. The public IAU 1980 mean to 2006 mean change moves the sky direction **1.946″ RMS** (up to 7.735″). The isolated mean to true change moves it **4.604″ RMS** (up to 9.965″). Using the latter true tilt against Q2 also reduces the sky RMS to 3.450″. None of the rotations changes distance.

## Bright limb

`mdcMoonBrightLimbAngle` uses pre-parallax directions. Independently form Moon, Sun and up unit vectors m, s, z. Use their components ordered north, east, up. In that array e = z × m points toward **increasing azimuth**, and v = m × e is zenith projected into the tangent plane. The angle is atan2(s·e, s·v). The two axes have equal length. Both projections become ill-conditioned near alignment, and zenith has no unique tangent direction straight overhead or underfoot.

The closest definition check uses R's **geometric Moon and apparent Sun before station subtraction**, with the actual solar latitude. Q4 tests what the local observer would infer from both apparent centres. Alignment is within 2° of either 0° or 180° Sun–Moon separation. “Clear” here only selects 2° < h < 88° and more than 10° from either alignment. Bands use the reference rays for that comparison.

| Reference and band | N | Mean ° | RMS ° | Worst ° | Date TT, site |
|---|---:|---:|---:|---:|---|
| R geometric, all | 1,826,251 | −0.000004 | 0.01293 | −10.690 | −1836-11-20 C |
| R geometric, ordinary above horizon | 886,519 | +0.000036 | 0.00741 | +0.891 | −0362-06-13 N |
| R geometric, zenith | 819 | −0.00668 | 0.25064 | −2.476 | 1888-07-10 C |
| R geometric, horizon | 51,580 | +0.000006 | 0.00320 | −0.312 | −1861-01-04 S |
| R geometric, alignment | 8,066 | −0.000412 | 0.03387 | +0.891 | −0362-06-13 N |
| H local, all | 151,887 | −0.00187 | 3.545 | +179.46 | 2101-08-09 P |
| H local, clear | 65,527 | −0.00283 | 0.770 | +5.362 | 0372-10-30 N |
| H local, zenith | 111 | +0.00219 | 0.188 | −0.648 | −0557-01-12 C |
| H local, horizon | 3,941 | −0.03950 | 5.272 | −163.28 | −0130-06-29 C |
| H local, alignment | 797 | −0.00316 | 40.466 | +179.46 | 2101-08-09 P |

The largest geometric discrepancy is near the nadir. The largest Q4 discrepancy is above the horizon, only 0.553° from alignment. With **only independent R rays**, switching from geocentric apparent to local gives 3.1853° RMS. The public angle versus the same local R rays also gives 3.1853° RMS. Against the apparent geocentric rays it gives 0.0131°. Most of the local discrepancy is the viewpoint. A display intended to match a photograph should specify whether it wants a local angle, especially around thin crescents.

## The illuminated disk and its size

Direct geocentric Horizons comparisons, N = 69,980 each. Quantities 10 and 13 are percent lit and **diameter**. All size results below are **semidiameters**. pp means percentage points.

| Output and reference | Unit | Mean | RMS | Worst | Date TT |
|---|---|---:|---:|---:|---|
| `mdcPhaseInfo` lit − Q10 | pp | −0.000012 | 0.001722 | −0.003845 | −1092-11-07 |
| `mdcElongation` − lunar minus solar Q31 | ″ | +0.328 | 1.879 | +9.353 | −1279-12-13 |
| `mdcPhaseInfo` cycle − same / 360° | turns | +0.000000253 | 0.000001450 | +0.000007217 | −1279-12-13 |
| `mdcElongationPrecise` folded − Q23 | ″ | −0.027 | 1.832 | +8.361 | −1059-03-27 |
| Same, oriented by longitude | ″ | +0.315 | 1.832 | +8.361 | −1059-03-27 |
| `mdcMoonSemidiameter` − Q13/2 | ″ | +0.02537 | 0.07036 | +0.13234 | 1260-10-20 |
| `mdcSunSemidiameter` − Q13/2 | ″ | +0.00965 | 0.02600 | +0.10822 | −1940-09-16 |
| `mdcEarthshine` − Earth Q10 from Moon | pp | −0.06534 | 0.07972 | −0.13821 | −1985-10-08 |

**Two elongations.** The first is a difference of ecliptic longitudes, so Q31 on both bodies tests its definition. A common moving origin cancels. R independently gives 1.878″ RMS in the modern frame. The second uses centre separation with a zero solar latitude approximation. Compare its smaller angle to Q23. For the directed test take Q23 on the waxing half and 360° − Q23 on the waning half, selected by reference longitude. The Horizons visibility marker is unnecessary.

No branch flips occurred in H. In R's daily sample the **unsigned** separation has 1.828″ RMS and 10.870″ worst. Six of 1,826,251 points were on the other half. The **directed** result then has 44.35″ RMS and **7.43°** worst (−0477-12-19, reference separation 176.286°). With nonzero lunar latitude the two branch values need not meet at the longitude crossing. The six cases are included. On the other 1,826,245 points RMS was 1.828″. Cycle fraction equals the first elongation divided by a turn to floating-point precision.

**Illumination.** As a geometry control, use R's apparent angle ψ and distances d (instantaneous Moon) and r (retarded Sun). With x = d − r cos ψ, the predicted percent is 50 × (1 + x / hypot(x, r sin ψ)). This gives 0.000318 pp RMS between the library and that triangle on the daily grid. Even the independent triangle differs from Q10 by 0.001684 pp RMS on H dates. The triangle does not retime each ray at the Moon. The Q10 comparison is the end result.

The complement identity holds exactly on both grids. The Sun is at finite distance, so the two body-centred phase angles in the triangle need not sum to 180°. Horizons itself gives **100 − Moon Q10 − Earth Q10 = −0.06535 pp mean, 0.07979 pp RMS** with the observer swapped. The complement is an approximation to the reverse view.

**Size.** Use asin(radius/distance), 1,737.4 km and 695,700 km. Sampled library radii span 881.14…1,005.62″ for the Moon and 942.05…977.12″ for the Sun. Daily lunar distance is 10.47 km low on average against geometric DE441. Its semidiameter has +0.02537″ mean and 0.02568″ RMS on that convention, versus 0.07036″ RMS on R's retarded distance. The Sun gives 0.02600″ RMS with the retarded distance. This does not test the separate fixed sunrise limb.

## Phase labels and age

**Independent roots.** Walk forward through all multiples of 45° using R's apparent lunar minus solar longitude. Bracket each successive edge in five days, solve by secant, require the result inside the bracket and an angular residual below 10⁻¹⁰ rad. Include a preceding lunation for the lower boundary. For `mdcPhaseOctant` independently locate the transition of the public `mdcElongation` around each reference, and check the actual labels at ±2 ms. Sectors are half-open, k = 0…7 in increasing longitude. This measures the displayed sector, separate from a forward event solver's stopping rule.

| Check vs R | N | Mean s | RMS s | Worst s | Date TT |
|---|---:|---:|---:|---:|---|
| All transitions | 494,741 | −0.646 | 3.699 | −19.822 | −1343-03-28, k=5 |
| Primary phases, even k | 247,371 | −0.646 | 3.690 | −19.395 | −1060-12-31, k=2 |
| Intermediate, odd k | 247,370 | −0.646 | 3.709 | −19.822 | −1343-03-28, k=5 |
| Backward new-moon timestamp | 61,843 | −0.447 | 3.663 | +17.831 | −1986-05-02 |
| Age one day after new moon | 61,843 | +0.447 | 3.663 | −17.831 | −1986-05-02 |
| Backward timestamp minus public 0° crossing | 61,843 | +0.007 | 0.086 | +0.223 | 2789-02-17 |

There were 14 wrong sectors on the R daily grid and one versus H longitudes. Checking deliberately close to the transitions is much more revealing. For each offset count an event once if either side is wrong. The backward check expects the previous listed new moon before and the current one after, and counts a different lunation when the distance exceeds one day. `mdcMoonAge` was checked on both sides against elapsed engine days, including jumps. Timestamp errors above are measured after conversion to TT. At ±1 s the RMS **age** error is 18.23 days, worst −29.84 days. At ±60 s it is about 3.66 seconds. These probes deliberately straddle a discontinuity. They do not estimate the error rate at random dates.

| Source and test | Pairs | ±1 s | ±10 s | ±60 s | ±10 min | ±1 h |
|---|---:|---:|---:|---:|---:|---:|
| R sector | 494,741 | 375,349 | 7,000 | 0 | 0 | 0 |
| R lunation | 61,843 | 47,122 | 740 | 0 | 0 | 0 |
| GSFC sector | 247,319 | 244,472 | 220,014 | 143,570 | 71,348 | 0 |
| GSFC lunation | 61,829 | 61,150 | 54,975 | 35,979 | 17,847 | 0 |
| IMCCE sector | 202,894 | 192,639 | 157,561 | 102,396 | 1 | 0 |
| IMCCE lunation | 50,724 | 48,204 | 39,410 | 25,607 | 0 | 0 |

One day after each listed new moon the probe checks the returned timestamp and elapsed age. The same choice held on both sides at ±1 day for all complete pairs. At the two domain endpoints the backward call chose the correct lunation, differing by +14.14 s and −5.70 s in engine time. The earlier returned event predates the valid query range.

### The exact reset

`mdcMostRecentNewMoon` should return its input if that input is itself a returned new moon. For each R new moon, query one day later to get stamp s, then query at s and at s ± 0.01 s. The two flanking choices were correct in all **61,843** trials. At s itself **245** ages were nonzero. **125** selected the previous lunation, including **34 of 2,487** in 1900…2100. The remaining 120 were tiny positive ages. This failure uses the library alone and is independent of the external clock.

```cpp
double s, previous, days;
mdcMostRecentNewMoon(15837659.0, &s);  // 15751258.614181196
mdcMostRecentNewMoon(s, &previous);    // 13220101.236431453
mdcMoonAge(s, &days);                  // 29.295802983214617
```

At the next representable input, 15751258.614181198, the call returned that value. In the backward search (`21337aa:src/core.cpp:443`), refining from anchor + k × period and refining from the adjacent grid point plus one period can round the seed differently. The [seed check](../23-probes/W2/reset.cpp) found 1,632 differing seeds. Every shift in the refined instant between the day-later and just-after probes had a differing seed. The largest shift was 45.8 µs. A shift to a later instant predicted every previous-month return at s. The strict comparison magnifies this rounding difference. A focused fix to test is to form each neighbouring seed from its integer lunation index with the same expression. Keep the at-or-before rule. No production change was made.

### Published phases and their clocks

- [NASA Goddard, Fred Espenak](https://eclipse.gsfc.nasa.gov/phase/phasecat.html), −1999…4000, all 50 intersecting century pages through 3000. Use astronomical years and the Julian calendar through 1582-10-04, Gregorian from 1582-10-15. **87** first cells marked December in a new year block still belong to the previous UT year. An example is [−1995](https://eclipse.gsfc.nasa.gov/phase/phases-1999.html). Applying this rule restores continuous chronological order. Phases have minute precision. Compare the printed UT directly to engine time minus 64 seconds. Separately estimate TT by **adding that row block's printed annual ΔT**, also only given in hours and minutes. This reconstruction cannot recover event-specific seconds. The paired label and reset tests use that reconstructed TT. Of 247,367 events parsed, 48 fall beyond the public domain. The first new moon lacks an earlier GSFC event for the paired test.
- [IMCCE OPALE](https://opale.imcce.fr/api/v1/phenomena/moonphases/capability), −4700…2100. Use all requested Gregorian years −2001…2100, with UTC explicitly selected. Per the [OPALE time-scale definition](https://opale.imcce.fr/webservices/api.html), **TT = UTC + (TAI−UTC) + 32.184 s**. Before 1961 OPALE sets TAI−UTC to zero. From 1961 use SOFA `iauDat` including the fractional pre-1972 rates, holding 37 s after the last leap second in the table. These ancient UTC labels are a computational convention. Treating them as UT1 would insert many hours of spurious error. The API prints seconds. Of 202,939 events, 45 precede the lower endpoint. They supply the preceding new moon for the first pair.
- Both lists were checked for chronological order, consecutive phase type and a same-kind R root within one day. Their four primary phases only test even edges. All displayed times and counts below refer to the overlap.

| Comparison | N | Mean s | RMS s | Worst s | Date TT |
|---|---:|---:|---:|---:|---|
| Sector change − GSFC, printed UT | 247,319 | +452.62 | 761.19 | +2,298.58 | −1999-07-30 |
| Sector change − GSFC, reconstructed TT | 247,319 | +453.85 | 762.33 | +2,316.76 | −1999-07-30 |
| GSFC reconstructed TT − R | 247,319 | −454.50 | 763.16 | −2,311.39 | −1999-07-30 |
| Sector change − IMCCE, TT | 202,894 | +124.74 | 188.84 | +605.95 | −2000-01-02 |
| IMCCE converted TT − R | 202,894 | −125.61 | 189.68 | −596.76 | −2000-01-02 |
| Backward timestamp − GSFC, reconstructed TT | 61,830 | +454.65 | 762.97 | +2,291.58 | −1987-06-12 |
| Age vs GSFC, one day later | 61,830 | −454.65 | 762.97 | −2,291.58 | −1987-06-12 |
| Backward timestamp − IMCCE, TT | 50,724 | +124.98 | 189.10 | +591.78 | −1983-10-23 |
| Age vs IMCCE, one day later | 50,724 | −124.98 | 189.10 | −591.78 | −1983-10-23 |

The worst reconstructed GSFC edge difference, +2,316.76 s, occurs at the first quarter on −1999-07-30 TT in the proleptic Gregorian calendar. GSFC itself is 2,311.39 s earlier than R there. The library's ΔT minus the printed annual value has 17.55 s RMS and 44.12 s maximum absolute difference across the overlap. This cannot explain the ancient discrepancy. The [GSFC tables](https://eclipse.gsfc.nasa.gov/phase/phases-1999.html) identify a Meeus-based prediction. The comparison does not isolate a particular term. In 1900…2100 the direct printed-UT edge difference is only 18.17 s RMS. IMCCE gives 2.02 s RMS in 1900…2100 (9,945 edges). Its single failed ±10 minute sector pair is the last quarter on −2000-01-02. That publication is 596.76 s earlier than R and the sector changes 605.95 s after the printed event. The gap persists after applying the documented time scale.

## Inputs and reproduction

With `$TMPDIR` the scratch directory holding `p23/` and `de441/`, run `bash _analysis/23-probes/W2/run.sh "$TMPDIR/p23"` from the repository root. Requires the shared inputs described in [README](README.md), C++17, Python 3 and requests. The [driver](../23-probes/W2/run.sh) calls SOFA validation before use, builds under scratch, reuses cached replies by exact URL, runs the public functions and writes the sufficient statistics and Markdown tables there. [Sky](../23-probes/W2/sky.cpp) · [roots](../23-probes/W2/roots.cpp) · [calendar parsing](../23-probes/W2/lists.py) · [events](../23-probes/W2/events.cpp) · [tables](../23-probes/W2/tables.py).

- [JPL Linux DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), full JD TDB −3100015.5…8000016.5. Shared slice JD 979984.5…2828080.5, records 125225–182977. [Recorded download](../16-probes/DOWNLOADS.sha256) 2026-10-20, local copy 2026-12-16. 470,340,432 B, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`.
- [IAU SOFA ANSI C 2023-10-11](https://www.iausofa.org/2023-10-11c), fetched 2026-12-17. ZIP 3,686,708 B, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. Shared archive library 549,520 B, SHA-256 `26911b3abdd12ad16045cef0d9af4a8b726980cda53bdbd359676536146d50c2`. Hashes checked locally. `t_sofa_c` passed. Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical Union Standards of Fundamental Astronomy. No annual table limits on the rotations. This comparison tests the models over the domain without assuming uniform physical accuracy.
- [Horizons API](https://ssd.jpl.nasa.gov/api/horizons.api), [GSFC catalogue](https://eclipse.gsfc.nasa.gov/phase/phasecat.html) and [OPALE example](https://opale.imcce.fr/api/v1/phenomena/moonphases?year=2000&calendar=gregorian&timescale=UTC), all fetched **2026-12-17 UTC**. The [request builder](../23-probes/W2/fetch.py) defines the URLs. H files beginning with b are the denser grid. geo is 500@399, rev is 399 from 500@301, site files use coord@399. 301 is the Moon and 10 the Sun. Q31 supplies longitude for both bodies. The other requested columns are Q2,10,13,23 for the geocentric Moon, Q13 for the Sun, Q10 for the reverse view and Q4,30,49 at sites.
- The two multi-file inputs below are byte concatenations of original responses in ascending year order, without separators. GSFC uses `phases-1999.html` through `phases2901.html` at 100-year steps. OPALE uses the example URL with each integer year from −2001 through 2100. `sources.tsv` in the W2 scratch directory records each contributing response's URL, UTC retrieval time, byte count and individual SHA-256. The script regenerates it from raw caches and their metadata. The GSFC index and OPALE capability response are listed separately. Later live downloads can change, especially EOP predictions.

<details><summary>Input sizes and SHA-256</summary>

| Input | Bytes | SHA-256 |
|---|---|---|
| GSFC | 6414840 | a16952aae64a1b321106f0727e5531cba88303d47e25dd7adf799590cda9b365 |
| OPALE | 20935885 | e4a8de69d21ba0db2b5eddf94fd6b9389641d16bec5982494006e2de60cb55f3 |
| index | 10790 | 7c0fad2d055ce9b8d9e0190b7a22d94d138636935ad2a4c59b0989bf4e8b132a |
| imcap | 636 | 25d1f0f72950ae0e735fe117197ebfc399bf254371d02bffed35909ac04265ae |
| geo301 | 1393257 | 7bfeb76d794411c8733f3f499bcf711ab6f433b1013e0f7ca17dbf0e3aa23f3d |
| geo10 | 710780 | 8d3efe1349a7ee3f9f14a0135a72f28dda98d3a4ff4db880760906c02b422668 |
| rev | 412794 | 454c4dbdbcd5b1423b42e8736a12d319606e4a52527089a22956bae97ac4adce |
| north301 | 1011606 | a739c20ea4d8d520984ba09f5cffc01d51549b3cfb0df15be3609a5a7b99a06e |
| north10 | 1011488 | f51eb2208ee3bdd29d1677197370e92ae47806b3bc1034266866d05f7c532aaf |
| south301 | 1011606 | 765c412866e33ccc537f3a91abe43d8ec7fe0935d3c44303bbc6e3a28d9d405e |
| south10 | 1011488 | d0053109ccdda16d8f8ece3c682426116ab05d376f8e42009469d818f6a404ea |
| tropic301 | 1011606 | 5ccbba19dc55e182b3971112d668737950992de1a576d2260effaaf1e22a374f |
| tropic10 | 1011488 | 91db31a36db7fbad4df036dbecbe160f8ad4edfb2bce1df6d751adad3774788b |
| bgeo301 | 6743872 | 17cb8117aa1ad226c84b93a35261738f12ce115f0f980ddd37bc2edc712bee99 |
| bgeo10 | 3432213 | 91732f7c68e62677d81517574357df755d1b24100bf771060882c876425bd590 |
| brev | 1981077 | 0525da0f54ca2e7a1784838e788ef22640c8e6377c3caa997dfba31d56674db0 |
| bcancer301 | 4886189 | a9155bbd7a79ffc2920ecef374142ef07f96898304e9ff148d641d00bcd90d9d |
| bcancer10 | 4886071 | c942a9f735a6ef2e46e25cc8029716ae8d94f15be47c372ea07e0798a86092c5 |
| bcapricorn301 | 4886189 | cde05f29ee046884f62615f683e6344cf6a236409a33d6dbef398303cc4136ba |
| bcapricorn10 | 4886071 | df7b4aea89d2c54ee4122bda6f5b548551f939797a9dd5d5b0691cd63c08855b |
| sources.tsv | 852681 | 3900fd6ef359def7393de01e1d8651a53c7d0fac12ccfc7a5e226f0a83364b2d |

</details>

## Measurements by era

Every continuous row gives N, mean, RMS, signed largest absolute value and its TT date. The last column identifies the site or the reference octant k where applicable. For event offsets the date labels the reference event. Extra digits support reproduction and do not imply observational accuracy. “All” means the covered rows for that measure. The outer bins end at the actual limits described above. Empty bins are omitted.

- **H, U, R** follow [Sampling and clocks](#sampling-and-clocks). M and S denote Moon and Sun. x, y are RA and Dec or azimuth and altitude. arc is RA difference times cos(reference Dec). sep is separation. In the clock table H.clock is seconds. Other angular directions are arcseconds. Two-letter site keys such as H.NM give matched sky separation. H.axes compares R to Q2, H.from2 the older Q2 reduction to Q4, checkM/S the R station reduction to Q4. R.rotation is GMST minus GAST.
- **eq, mean, true** compare the three rotations to the named reference. poly is public minus modern mean, tilt is modern mean minus true. **linear, sphere, solar** are original minus changed positions in each isolated step. ball, ell and add are the resulting residuals against the reference.
- **H, Z, V, B, D** as suffixes are horizon, zenith, ordinary above, ordinary below (−88° < h < −2°), nadir (h ≤ −88°). Limb is in degrees. pa is the local comparison, geom geometric geocentric, geo apparent geocentric, shift apparent geocentric minus local. A, L, O give distances from alignment ≤2°, (2°,10°], >10°. clear additionally selects ordinary above. Each limb band uses its own reference direction.
- **lit, triangle, reverse, complement** are pp as defined in the disk section. lon, prec, same (directed with matching branch), fold and both radii are arcseconds. cycle is turns. R.range is km. R.moon and R.retarded are instantaneous and light-time radius comparisons.
- **D, G, I** as prefixes are independent roots, GSFC and IMCCE. edge is label change minus event, list is converted publication minus R, ut and newUT use GSFC UT directly, clock is model minus printed ΔT. new and age use the day-later query. jump1 and jump60 pool age residuals on both sides in **days**. Other event residuals are seconds. solver compares the returned stamp to the instantaneous 0° edge. self is the repeated call minus the stamp. B.seed compares the two starting estimates and B.move compares the just-after timestamp to the day-later one.
- Count tables use disagreements. For H/R, oct and flip are instantaneous sector and directed half. For D/G/I, oct and miss are pairs with a sector or lunation error. D.branch counts individual wrong directed halves at ±1 s around k = 0 and 4. D.notZero, atWrong, before and after refer to the exact reset test. B.changed counts distinct seeds.

<details><summary>Apparent equatorial directions and tilt in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.eq.x | All | 69,980 | 2.2226 | 3.6528 | +14.36 | -1892-07-13 14:00:00 |  |
| H.eq.x | <−1000 | 13,998 | 3.5895 | 4.3597 | +14.36 | -1892-07-13 14:00:00 |  |
| H.eq.x | −1000…−1 | 13,995 | 4.5479 | 4.8943 | +10.9658 | -0023-11-27 00:00:00 |  |
| H.eq.x | 0…999 | 13,995 | 3.6629 | 4.044 | +9.77294 | 0051-08-16 14:00:00 |  |
| H.eq.x | 1000…1699 | 9,798 | 1.0957 | 1.7541 | +6.83443 | 1595-10-05 09:00:00 |  |
| H.eq.x | 1700…1899 | 2,799 | 0.54725 | 1.4465 | +5.42965 | 1784-06-01 15:00:00 |  |
| H.eq.x | 1900…2100 | 2,813 | -0.094015 | 1.3358 | -5.15201 | 2061-06-19 19:00:00 |  |
| H.eq.x | ≥2101 | 12,582 | -1.7184 | 2.2297 | -6.92885 | 2955-02-25 11:00:00 |  |
| H.eq.arc | All | 69,980 | 2.1192 | 3.4779 | +13.7991 | -1892-07-13 14:00:00 |  |
| H.eq.arc | <−1000 | 13,998 | 3.4203 | 4.1505 | +13.7991 | -1892-07-13 14:00:00 |  |
| H.eq.arc | −1000…−1 | 13,995 | 4.337 | 4.6583 | +10.0315 | -0023-11-27 00:00:00 |  |
| H.eq.arc | 0…999 | 13,995 | 3.4962 | 3.8523 | +9.23491 | 0062-07-24 19:00:00 |  |
| H.eq.arc | 1000…1699 | 9,798 | 1.047 | 1.6696 | +6.58647 | 1595-10-05 09:00:00 |  |
| H.eq.arc | 1700…1899 | 2,799 | 0.52149 | 1.3727 | +5.22528 | 1736-02-26 16:00:00 |  |
| H.eq.arc | 1900…2100 | 2,813 | -0.091721 | 1.2699 | -4.65006 | 2061-06-19 19:00:00 |  |
| H.eq.arc | ≥2101 | 12,582 | -1.6422 | 2.125 | -6.37117 | 2813-05-20 01:00:00 |  |
| H.eq.y | All | 69,980 | 0.0029663 | 5.0889 | +19.3668 | -1986-01-17 19:00:00 |  |
| H.eq.y | <−1000 | 13,998 | 0.0087358 | 6.6435 | +19.3668 | -1986-01-17 19:00:00 |  |
| H.eq.y | −1000…−1 | 13,995 | 0.00030393 | 4.9156 | +13.6624 | -0963-12-18 18:00:00 |  |
| H.eq.y | 0…999 | 13,995 | -0.00056085 | 4.5734 | -10.6949 | 0042-06-20 06:00:00 |  |
| H.eq.y | 1000…1699 | 9,798 | 0.014499 | 4.4806 | +10.0902 | 1113-03-19 12:00:00 |  |
| H.eq.y | 1700…1899 | 2,799 | 0.014698 | 4.4636 | +9.93067 | 1838-09-26 13:00:00 |  |
| H.eq.y | 1900…2100 | 2,813 | -0.00081282 | 4.4871 | +9.85594 | 1913-03-29 00:00:00 |  |
| H.eq.y | ≥2101 | 12,582 | -0.0073139 | 4.4968 | -10.0243 | 2201-12-26 03:00:00 |  |
| H.eq.sep | All | 69,980 | 5.4218 | 6.1638 | +20.2302 | -1856-11-17 00:00:00 |  |
| H.eq.sep | <−1000 | 13,998 | 6.7817 | 7.8334 | +20.2302 | -1856-11-17 00:00:00 |  |
| H.eq.sep | −1000…−1 | 13,995 | 6.3684 | 6.7722 | +14.8755 | -0999-01-04 20:00:00 |  |
| H.eq.sep | 0…999 | 13,995 | 5.5875 | 5.9797 | +12.8212 | 0062-06-23 08:00:00 |  |
| H.eq.sep | 1000…1699 | 9,798 | 4.0966 | 4.7816 | +10.6279 | 1113-03-19 12:00:00 |  |
| H.eq.sep | 1700…1899 | 2,799 | 3.9108 | 4.67 | +9.93081 | 1838-09-26 13:00:00 |  |
| H.eq.sep | 1900…2100 | 2,813 | 3.8855 | 4.6634 | +9.8863 | 1913-03-29 00:00:00 |  |
| H.eq.sep | ≥2101 | 12,582 | 4.3831 | 4.9737 | +10.6809 | 2424-12-07 23:00:00 |  |
| H.axes.x | All | 69,980 | 1.7882 | 2.6434 | -3.96608 | 2992-05-11 11:00:00 |  |
| H.axes.x | <−1000 | 13,998 | 2.9515 | 2.9726 | +3.74912 | -1011-05-19 23:00:00 |  |
| H.axes.x | −1000…−1 | 13,995 | 3.412 | 3.4205 | +3.95904 | -0433-04-26 09:00:00 |  |
| H.axes.x | 0…999 | 13,995 | 2.9368 | 2.9601 | +3.84087 | 0015-04-12 04:00:00 |  |
| H.axes.x | 1000…1699 | 9,798 | 1.5955 | 1.6581 | +2.62332 | 1001-05-19 15:00:00 |  |
| H.axes.x | 1700…1899 | 2,799 | 0.51774 | 0.54214 | +0.869162 | 1707-11-27 08:00:00 |  |
| H.axes.x | 1900…2100 | 2,813 | 0.036749 | 0.10994 | +0.259116 | 1900-02-23 08:00:00 |  |
| H.axes.x | ≥2101 | 12,582 | -1.7654 | 2.0159 | -3.96608 | 2992-05-11 11:00:00 |  |
| H.axes.arc | All | 69,980 | 1.707 | 2.5205 | -3.52655 | 2998-08-24 22:00:00 |  |
| H.axes.arc | <−1000 | 13,998 | 2.819 | 2.8382 | +3.38118 | -1009-02-08 03:00:00 |  |
| H.axes.arc | −1000…−1 | 13,995 | 3.2559 | 3.2591 | +3.5098 | -0431-11-25 03:00:00 |  |
| H.axes.arc | 0…999 | 13,995 | 2.8036 | 2.8212 | +3.40102 | 0001-01-24 13:00:00 |  |
| H.axes.arc | 1000…1699 | 9,798 | 1.5236 | 1.5807 | +2.31368 | 1003-12-19 09:00:00 |  |
| H.axes.arc | 1700…1899 | 2,799 | 0.49451 | 0.51707 | +0.780998 | 1700-03-28 13:00:00 |  |
| H.axes.arc | 1900…2100 | 2,813 | 0.035289 | 0.10502 | +0.241835 | 1900-03-26 19:00:00 |  |
| H.axes.arc | ≥2101 | 12,582 | -1.6867 | 1.923 | -3.52655 | 2998-08-24 22:00:00 |  |
| H.axes.y | All | 69,980 | -1.6463e-05 | 0.86561 | -2.47837 | -2000-09-11 18:00:00 |  |
| H.axes.y | <−1000 | 13,998 | -3.7633e-05 | 1.1745 | -2.47837 | -2000-09-11 18:00:00 |  |
| H.axes.y | −1000…−1 | 13,995 | 4.1425e-05 | 1.0304 | +1.46621 | -0391-01-01 05:00:00 |  |
| H.axes.y | 0…999 | 13,995 | 3.2146e-05 | 0.89252 | +1.42655 | 0000-05-17 21:00:00 |  |
| H.axes.y | 1000…1699 | 9,798 | -0.0002166 | 0.48697 | -0.951669 | 1000-01-06 18:00:00 |  |
| H.axes.y | 1700…1899 | 2,799 | 0.00027441 | 0.14681 | -0.30252 | 1700-12-05 05:00:00 |  |
| H.axes.y | 1900…2100 | 2,813 | -5.6801e-05 | 0.030551 | +0.0961944 | 2099-09-16 07:00:00 |  |
| H.axes.y | ≥2101 | 12,582 | -1.1205e-05 | 0.61332 | -1.46498 | 2998-03-20 15:00:00 |  |
| H.axes.sep | All | 69,980 | 2.4502 | 2.665 | +3.6387 | -1995-01-01 16:00:00 |  |
| H.axes.sep | <−1000 | 13,998 | 3.0599 | 3.0716 | +3.6387 | -1995-01-01 16:00:00 |  |
| H.axes.sep | −1000…−1 | 13,995 | 3.4176 | 3.4181 | +3.51183 | -0429-01-08 02:00:00 |  |
| H.axes.sep | 0…999 | 13,995 | 2.9423 | 2.959 | +3.40951 | 0000-03-15 23:00:00 |  |
| H.axes.sep | 1000…1699 | 9,798 | 1.5948 | 1.654 | +2.31722 | 1000-05-07 03:00:00 |  |
| H.axes.sep | 1700…1899 | 2,799 | 0.51374 | 0.5375 | +0.783406 | 1700-02-24 12:00:00 |  |
| H.axes.sep | 1900…2100 | 2,813 | 0.092232 | 0.10938 | +0.245238 | 1900-03-26 19:00:00 |  |
| H.axes.sep | ≥2101 | 12,582 | 1.7728 | 2.0184 | +3.54036 | 2999-09-06 10:00:00 |  |
| H.true.x | All | 69,980 | 2.2194 | 3.4792 | +11.222 | -1892-07-13 14:00:00 |  |
| H.true.x | <−1000 | 13,998 | 3.5873 | 4.1585 | +11.222 | -1892-07-13 14:00:00 |  |
| H.true.x | −1000…−1 | 13,995 | 4.5434 | 4.7802 | +9.89699 | -0504-06-06 04:00:00 |  |
| H.true.x | 0…999 | 13,995 | 3.66 | 3.9009 | +9.71523 | 0054-07-21 04:00:00 |  |
| H.true.x | 1000…1699 | 9,798 | 1.0925 | 1.3862 | +5.72141 | 1426-02-01 16:00:00 |  |
| H.true.x | 1700…1899 | 2,799 | 0.54138 | 0.9794 | +4.37947 | 1736-02-26 16:00:00 |  |
| H.true.x | 1900…2100 | 2,813 | -0.095111 | 0.79222 | -3.57713 | 2061-05-19 08:00:00 |  |
| H.true.x | ≥2101 | 12,582 | -1.7214 | 1.9741 | -5.85058 | 2774-07-16 08:00:00 |  |
| H.true.arc | All | 69,980 | 2.1161 | 3.3118 | +10.7837 | -1892-07-13 14:00:00 |  |
| H.true.arc | <−1000 | 13,998 | 3.4181 | 3.9542 | +10.7837 | -1892-07-13 14:00:00 |  |
| H.true.arc | −1000…−1 | 13,995 | 4.3327 | 4.5487 | +9.28508 | -0504-07-07 15:00:00 |  |
| H.true.arc | 0…999 | 13,995 | 3.4935 | 3.7167 | +8.90434 | 0054-07-21 04:00:00 |  |
| H.true.arc | 1000…1699 | 9,798 | 1.0439 | 1.3217 | +5.30048 | 1426-02-01 16:00:00 |  |
| H.true.arc | 1700…1899 | 2,799 | 0.51595 | 0.93188 | +4.35427 | 1736-02-26 16:00:00 |  |
| H.true.arc | 1900…2100 | 2,813 | -0.092803 | 0.75553 | -3.32528 | 1936-10-02 03:00:00 |  |
| H.true.arc | ≥2101 | 12,582 | -1.6451 | 1.8832 | -5.60324 | 2774-07-16 08:00:00 |  |
| H.true.y | All | 69,980 | 0.0033122 | 0.96828 | -5.46386 | -1845-04-20 11:00:00 |  |
| H.true.y | <−1000 | 13,998 | 0.0083475 | 1.2553 | -5.46386 | -1845-04-20 11:00:00 |  |
| H.true.y | −1000…−1 | 13,995 | 0.0012126 | 1.1841 | +3.46446 | -0268-08-24 21:00:00 |  |
| H.true.y | 0…999 | 13,995 | 0.0009308 | 1.0564 | -3.49419 | 0278-03-26 11:00:00 |  |
| H.true.y | 1000…1699 | 9,798 | 0.013984 | 0.47702 | -2.71655 | 1595-09-05 03:00:00 |  |
| H.true.y | 1700…1899 | 2,799 | 0.005876 | 0.4346 | -1.73292 | 1806-02-03 20:00:00 |  |
| H.true.y | 1900…2100 | 2,813 | -0.0018771 | 0.41293 | -1.765 | 1992-02-18 20:00:00 |  |
| H.true.y | ≥2101 | 12,582 | -0.0050257 | 0.63517 | -2.19833 | 2820-10-13 15:00:00 |  |
| H.true.sep | All | 69,980 | 2.9203 | 3.4504 | +11.9015 | -1845-04-20 11:00:00 |  |
| H.true.sep | <−1000 | 13,998 | 3.6939 | 4.1486 | +11.9015 | -1845-04-20 11:00:00 |  |
| H.true.sep | −1000…−1 | 13,995 | 4.4777 | 4.7003 | +9.63189 | -0504-07-07 15:00:00 |  |
| H.true.sep | 0…999 | 13,995 | 3.638 | 3.8639 | +9.15246 | 0054-07-21 04:00:00 |  |
| H.true.sep | 1000…1699 | 9,798 | 1.2211 | 1.4051 | +5.36641 | 1595-09-05 03:00:00 |  |
| H.true.sep | 1700…1899 | 2,799 | 0.87978 | 1.0282 | +4.53443 | 1736-02-26 16:00:00 |  |
| H.true.sep | 1900…2100 | 2,813 | 0.73777 | 0.86101 | +3.48524 | 1936-10-02 03:00:00 |  |
| H.true.sep | ≥2101 | 12,582 | 1.794 | 1.9874 | +5.75501 | 2774-07-16 08:00:00 |  |
| R.eq.x | All | 1,826,251 | 0.43098 | 1.8785 | +11.3745 | -1892-07-14 05:50:18 |  |
| R.eq.x | <−1000 | 365,272 | 0.63609 | 2.5146 | +11.3745 | -1892-07-14 05:50:18 |  |
| R.eq.x | −1000…−1 | 365,242 | 1.1301 | 2.1012 | +9.02991 | -0208-04-24 13:31:09 |  |
| R.eq.x | 0…999 | 365,244 | 0.72382 | 1.7124 | +8.40668 | 0063-07-14 06:34:35 |  |
| R.eq.x | 1000…1699 | 255,670 | -0.50262 | 1.4522 | -6.44436 | 1281-03-26 01:55:01 |  |
| R.eq.x | 1700…1899 | 73,048 | 0.023085 | 1.3255 | +5.25854 | 1736-02-25 05:51:28 |  |
| R.eq.x | 1900…2100 | 73,414 | -0.13779 | 1.3327 | +5.72927 | 1987-06-10 16:35:36 |  |
| R.eq.x | ≥2101 | 328,361 | 0.04426 | 1.4106 | +6.48737 | 2993-03-31 12:41:22 |  |
| R.eq.arc | All | 1,826,251 | 0.40894 | 1.7879 | +11.0414 | -1892-07-14 05:50:18 |  |
| R.eq.arc | <−1000 | 365,272 | 0.59914 | 2.3957 | +11.0414 | -1892-07-14 05:50:18 |  |
| R.eq.arc | −1000…−1 | 365,242 | 1.076 | 2.0004 | +8.37901 | -0208-04-24 13:31:09 |  |
| R.eq.arc | 0…999 | 365,244 | 0.69027 | 1.6278 | +8.0733 | 0063-07-14 06:34:35 |  |
| R.eq.arc | 1000…1699 | 255,670 | -0.4803 | 1.38 | -6.25523 | 1281-03-26 01:55:01 |  |
| R.eq.arc | 1700…1899 | 73,048 | 0.021722 | 1.2589 | +5.1795 | 1736-02-25 20:39:59 |  |
| R.eq.arc | 1900…2100 | 73,414 | -0.13186 | 1.2669 | +5.20385 | 1987-06-10 16:35:36 |  |
| R.eq.arc | ≥2101 | 328,361 | 0.041937 | 1.3423 | +6.10761 | 2993-03-31 12:41:22 |  |
| R.eq.y | All | 1,826,251 | 0.0030449 | 4.8207 | -17.4568 | -1968-12-07 01:44:48 |  |
| R.eq.y | <−1000 | 365,272 | 0.00097783 | 5.8796 | -17.4568 | -1968-12-07 01:44:48 |  |
| R.eq.y | −1000…−1 | 365,242 | 0.0026178 | 4.6527 | -12.9687 | -0963-12-31 09:39:54 |  |
| R.eq.y | 0…999 | 365,244 | 0.003791 | 4.4648 | -10.3925 | 0759-03-15 06:46:12 |  |
| R.eq.y | 1000…1699 | 255,670 | 0.0038688 | 4.4783 | +10.4011 | 1019-09-14 23:37:26 |  |
| R.eq.y | 1700…1899 | 73,048 | 0.0070047 | 4.4628 | +10.081 | 1820-09-16 07:54:01 |  |
| R.eq.y | 1900…2100 | 73,414 | 0.0061928 | 4.4906 | -10.0218 | 1913-09-23 15:03:01 |  |
| R.eq.y | ≥2101 | 328,361 | 0.0027633 | 4.4705 | -10.349 | 2908-12-15 06:54:11 |  |
| R.eq.sep | All | 1,826,251 | 4.2678 | 5.1416 | +17.9695 | -1893-06-24 01:45:37 |  |
| R.eq.sep | <−1000 | 365,272 | 5.1476 | 6.3489 | +17.9695 | -1893-06-24 01:45:37 |  |
| R.eq.sep | −1000…−1 | 365,242 | 4.3382 | 5.0645 | +13.181 | -0926-12-14 07:57:05 |  |
| R.eq.sep | 0…999 | 365,244 | 4.0381 | 4.7523 | +10.7769 | 0024-12-18 07:11:34 |  |
| R.eq.sep | 1000…1699 | 255,670 | 3.9286 | 4.6861 | +10.4291 | 1113-03-19 17:22:34 |  |
| R.eq.sep | 1700…1899 | 73,048 | 3.854 | 4.637 | +10.081 | 1820-09-16 07:54:01 |  |
| R.eq.sep | 1900…2100 | 73,414 | 3.8867 | 4.6659 | +10.0248 | 1913-09-23 15:03:01 |  |
| R.eq.sep | ≥2101 | 328,361 | 3.908 | 4.6677 | +10.5864 | 2983-07-01 07:33:46 |  |
| R.mean.x | All | 1,826,251 | 0.43097 | 1.8773 | +11.0483 | -1866-06-24 03:06:53 |  |
| R.mean.x | <−1000 | 365,272 | 0.63653 | 2.4748 | +11.0483 | -1866-06-24 03:06:53 |  |
| R.mean.x | −1000…−1 | 365,242 | 1.1296 | 2.133 | +9.4076 | -0208-04-24 13:31:09 |  |
| R.mean.x | 0…999 | 365,244 | 0.72387 | 1.7226 | +8.23177 | 0063-07-14 06:34:35 |  |
| R.mean.x | 1000…1699 | 255,670 | -0.50263 | 1.4501 | -6.43051 | 1281-03-26 01:55:01 |  |
| R.mean.x | 1700…1899 | 73,048 | 0.023103 | 1.3255 | +5.26088 | 1736-02-25 05:51:28 |  |
| R.mean.x | 1900…2100 | 73,414 | -0.13783 | 1.3344 | +5.73832 | 1987-06-10 16:35:36 |  |
| R.mean.x | ≥2101 | 328,361 | 0.044274 | 1.4138 | +6.49868 | 2993-03-31 12:41:22 |  |
| R.mean.arc | All | 1,826,251 | 0.40893 | 1.7835 | +10.4989 | -1845-04-21 04:30:38 |  |
| R.mean.arc | <−1000 | 365,272 | 0.59955 | 2.3495 | +10.4989 | -1845-04-21 04:30:38 |  |
| R.mean.arc | −1000…−1 | 365,242 | 1.0755 | 2.0267 | +8.72948 | -0208-04-24 13:31:09 |  |
| R.mean.arc | 0…999 | 365,244 | 0.69031 | 1.6369 | +7.90532 | 0063-07-14 06:34:35 |  |
| R.mean.arc | 1000…1699 | 255,670 | -0.4803 | 1.3782 | -6.24179 | 1281-03-26 01:55:01 |  |
| R.mean.arc | 1700…1899 | 73,048 | 0.021739 | 1.2589 | +5.18158 | 1736-02-25 20:39:59 |  |
| R.mean.arc | 1900…2100 | 73,414 | -0.13189 | 1.2684 | +5.21207 | 1987-06-10 16:35:36 |  |
| R.mean.arc | ≥2101 | 328,361 | 0.041949 | 1.3452 | +6.11826 | 2993-03-31 12:41:22 |  |
| R.mean.y | All | 1,826,251 | 0.0031091 | 4.483 | +10.574 | -0228-09-20 18:41:35 |  |
| R.mean.y | <−1000 | 365,272 | 0.0012109 | 4.5164 | +10.403 | -1865-03-12 04:07:52 |  |
| R.mean.y | −1000…−1 | 365,242 | 0.0026963 | 4.4844 | +10.574 | -0228-09-20 18:41:35 |  |
| R.mean.y | 0…999 | 365,244 | 0.0038029 | 4.4677 | -10.5441 | 0219-03-11 18:25:00 |  |
| R.mean.y | 1000…1699 | 255,670 | 0.0038688 | 4.4769 | +10.3717 | 1019-09-14 23:37:26 |  |
| R.mean.y | 1700…1899 | 73,048 | 0.0070027 | 4.463 | +10.0838 | 1820-09-16 07:54:01 |  |
| R.mean.y | 1900…2100 | 73,414 | 0.0062136 | 4.4907 | -10.0449 | 1913-09-23 15:03:01 |  |
| R.mean.y | ≥2101 | 328,361 | 0.0027563 | 4.4686 | -10.279 | 2908-12-15 06:54:11 |  |
| R.mean.sep | All | 1,826,251 | 4.1197 | 4.8247 | +11.9471 | -1865-07-15 07:11:34 |  |
| R.mean.sep | <−1000 | 365,272 | 4.4714 | 5.0909 | +11.9471 | -1865-07-15 07:11:34 |  |
| R.mean.sep | −1000…−1 | 365,242 | 4.2727 | 4.9211 | +11.2767 | -0506-03-26 06:34:20 |  |
| R.mean.sep | 0…999 | 365,244 | 4.0397 | 4.7581 | +10.953 | 0052-03-11 13:45:22 |  |
| R.mean.sep | 1000…1699 | 255,670 | 3.9277 | 4.6843 | +10.3803 | 1113-03-19 17:22:34 |  |
| R.mean.sep | 1700…1899 | 73,048 | 3.8542 | 4.6372 | +10.0838 | 1820-09-16 07:54:01 |  |
| R.mean.sep | 1900…2100 | 73,414 | 3.887 | 4.6664 | +10.062 | 2099-09-22 08:27:50 |  |
| R.mean.sep | ≥2101 | 328,361 | 3.9079 | 4.6667 | +10.5444 | 2983-07-01 07:33:46 |  |
| R.true.x | All | 1,826,251 | 0.4311 | 1.5363 | +10.3611 | -1849-12-26 08:37:02 |  |
| R.true.x | <−1000 | 365,272 | 0.63731 | 2.22 | +10.3611 | -1849-12-26 08:37:02 |  |
| R.true.x | −1000…−1 | 365,242 | 1.1291 | 1.8283 | +8.22389 | -0211-01-27 15:03:44 |  |
| R.true.x | 0…999 | 365,244 | 0.72436 | 1.3379 | +7.20874 | 0311-01-21 16:07:43 |  |
| R.true.x | 1000…1699 | 255,670 | -0.5025 | 0.97462 | -5.18627 | 1450-10-30 20:13:23 |  |
| R.true.x | 1700…1899 | 73,048 | 0.020227 | 0.78571 | +4.00459 | 1736-02-25 20:39:59 |  |
| R.true.x | 1900…2100 | 73,414 | -0.13542 | 0.80894 | +5.07606 | 1984-02-16 11:29:11 |  |
| R.true.x | ≥2101 | 328,361 | 0.044102 | 0.95514 | +5.87778 | 2991-01-20 07:04:05 |  |
| R.true.arc | All | 1,826,251 | 0.40906 | 1.4612 | +9.15096 | -1849-12-26 08:37:02 |  |
| R.true.arc | <−1000 | 365,272 | 0.6003 | 2.1089 | +9.15096 | -1849-12-26 08:37:02 |  |
| R.true.arc | −1000…−1 | 365,242 | 1.075 | 1.7394 | +7.48243 | -0211-01-27 15:03:44 |  |
| R.true.arc | 0…999 | 365,244 | 0.69076 | 1.2737 | +6.41412 | 0311-01-21 16:07:43 |  |
| R.true.arc | 1000…1699 | 255,670 | -0.48015 | 0.92876 | -4.80892 | 1450-10-30 20:13:23 |  |
| R.true.arc | 1700…1899 | 73,048 | 0.018999 | 0.74818 | +3.94793 | 1736-02-25 20:39:59 |  |
| R.true.arc | 1900…2100 | 73,414 | -0.12968 | 0.77078 | +4.78614 | 1984-02-16 11:29:11 |  |
| R.true.arc | ≥2101 | 328,361 | 0.041803 | 0.91057 | +5.22365 | 2991-01-20 07:04:05 |  |
| R.true.y | All | 1,826,251 | 0.003223 | 0.59261 | -5.02946 | -1845-04-19 22:53:37 |  |
| R.true.y | <−1000 | 365,272 | 0.00089978 | 0.86016 | -5.02946 | -1845-04-19 22:53:37 |  |
| R.true.y | −1000…−1 | 365,242 | 0.0037013 | 0.63038 | -2.89309 | -0228-08-17 04:23:44 |  |
| R.true.y | 0…999 | 365,244 | 0.0034399 | 0.53325 | +2.61887 | 0051-02-27 08:08:31 |  |
| R.true.y | 1000…1699 | 255,670 | 0.0042673 | 0.44394 | -2.34594 | 1595-09-06 08:26:30 |  |
| R.true.y | 1700…1899 | 73,048 | 0.003441 | 0.41485 | -2.13289 | 1877-02-27 16:34:37 |  |
| R.true.y | 1900…2100 | 73,414 | 0.0045243 | 0.41357 | +1.93021 | 1990-04-19 20:40:44 |  |
| R.true.y | ≥2101 | 328,361 | 0.0038812 | 0.3767 | -2.26821 | 2993-03-29 07:04:21 |  |
| R.true.sep | All | 1,826,251 | 1.263 | 1.5768 | +9.85721 | -1865-07-16 22:00:05 |  |
| R.true.sep | <−1000 | 365,272 | 1.9052 | 2.2776 | +9.85721 | -1865-07-16 22:00:05 |  |
| R.true.sep | −1000…−1 | 365,242 | 1.6048 | 1.8501 | +7.63703 | -0211-01-27 15:03:44 |  |
| R.true.sep | 0…999 | 365,244 | 1.159 | 1.3809 | +6.58884 | 0063-07-14 06:34:35 |  |
| R.true.sep | 1000…1699 | 255,670 | 0.87512 | 1.0294 | +5.04551 | 1281-03-26 16:43:32 |  |
| R.true.sep | 1700…1899 | 73,048 | 0.73328 | 0.8555 | +4.10664 | 1839-04-11 23:13:04 |  |
| R.true.sep | 1900…2100 | 73,414 | 0.74928 | 0.87472 | +4.82988 | 1984-02-16 11:29:11 |  |
| R.true.sep | ≥2101 | 328,361 | 0.81892 | 0.98541 | +5.29185 | 2992-02-08 05:32:18 |  |
| R.poly.x | All | 1,826,251 | 1.002e-05 | 0.45228 | +2.32051 | -1998-05-08 08:04:52 |  |
| R.poly.x | <−1000 | 365,272 | -0.00043107 | 0.94008 | +2.32051 | -1998-05-08 08:04:52 |  |
| R.poly.x | −1000…−1 | 365,242 | 0.00052706 | 0.36593 | +1.06293 | -0993-04-21 08:47:47 |  |
| R.poly.x | 0…999 | 365,244 | -4.4925e-05 | 0.069197 | +0.268657 | 0012-05-15 00:04:44 |  |
| R.poly.x | 1000…1699 | 255,670 | 8.8825e-06 | 0.0083993 | +0.0191312 | 1320-01-28 03:25:38 |  |
| R.poly.x | 1700…1899 | 73,048 | -1.7996e-05 | 0.0019923 | -0.00610608 | 1705-11-08 06:52:43 |  |
| R.poly.x | 1900…2100 | 73,414 | 4.1394e-05 | 0.0070899 | +0.0185122 | 2097-05-04 13:03:29 |  |
| R.poly.x | ≥2101 | 328,361 | -1.321e-05 | 0.015794 | +0.0349479 | 2543-10-23 14:29:05 |  |
| R.poly.arc | All | 1,826,251 | 7.914e-06 | 0.42886 | +2.16724 | -1998-05-08 08:04:52 |  |
| R.poly.arc | <−1000 | 365,272 | -0.00041253 | 0.89134 | +2.16724 | -1998-05-08 08:04:52 |  |
| R.poly.arc | −1000…−1 | 365,242 | 0.00049568 | 0.34714 | +0.988313 | -0993-10-16 19:31:02 |  |
| R.poly.arc | 0…999 | 365,244 | -4.2639e-05 | 0.065686 | -0.250197 | 0000-01-03 12:52:47 |  |
| R.poly.arc | 1000…1699 | 255,670 | 8.3008e-06 | 0.0079758 | -0.0178221 | 1296-11-10 15:41:42 |  |
| R.poly.arc | 1700…1899 | 73,048 | -1.6826e-05 | 0.001891 | -0.00568085 | 1705-11-08 06:52:43 |  |
| R.poly.arc | 1900…2100 | 73,414 | 3.8424e-05 | 0.0067333 | +0.0172686 | 2097-04-20 06:55:49 |  |
| R.poly.arc | ≥2101 | 328,361 | -1.2312e-05 | 0.015007 | -0.0326271 | 2567-07-30 23:11:48 |  |
| R.poly.y | All | 1,826,251 | -6.4163e-05 | 1.8977 | +7.73465 | -2000-04-12 20:51:40 |  |
| R.poly.y | <−1000 | 365,272 | -0.00023303 | 3.9409 | +7.73465 | -2000-04-12 20:51:40 |  |
| R.poly.y | −1000…−1 | 365,242 | -7.847e-05 | 1.5438 | -3.57518 | -1000-01-28 01:10:23 |  |
| R.poly.y | 0…999 | 365,244 | -1.1866e-05 | 0.29415 | +0.91988 | 0000-01-07 00:06:49 |  |
| R.poly.y | 1000…1699 | 255,670 | 5.2886e-08 | 0.035837 | +0.0644008 | 1310-03-31 00:52:45 |  |
| R.poly.y | 1700…1899 | 73,048 | 1.9693e-06 | 0.0084314 | -0.0217771 | 1700-01-31 20:09:18 |  |
| R.poly.y | 1900…2100 | 73,414 | -2.0742e-05 | 0.030299 | -0.0633384 | 2100-12-02 23:47:02 |  |
| R.poly.y | ≥2101 | 328,361 | 7.0112e-06 | 0.067881 | -0.118535 | 2559-04-27 09:54:33 |  |
| R.poly.sep | All | 1,826,251 | 1.0422 | 1.9455 | +7.73473 | -2000-04-12 20:51:40 |  |
| R.poly.sep | <−1000 | 365,272 | 3.5727 | 4.0404 | +7.73473 | -2000-04-12 20:51:40 |  |
| R.poly.sep | −1000…−1 | 365,242 | 1.3439 | 1.5823 | +3.57519 | -1000-01-28 01:10:23 |  |
| R.poly.sep | 0…999 | 365,244 | 0.20946 | 0.3014 | +0.919971 | 0000-01-07 00:06:49 |  |
| R.poly.sep | 1000…1699 | 255,670 | 0.032241 | 0.036714 | +0.0644009 | 1310-03-31 00:52:45 |  |
| R.poly.sep | 1700…1899 | 73,048 | 0.0067729 | 0.0086408 | +0.0217773 | 1700-01-31 20:09:18 |  |
| R.poly.sep | 1900…2100 | 73,414 | 0.026904 | 0.031038 | +0.0633426 | 2100-12-02 23:47:02 |  |
| R.poly.sep | ≥2101 | 328,361 | 0.061504 | 0.06952 | +0.118535 | 2559-04-27 09:54:33 |  |
| R.tilt.x | All | 1,826,251 | -0.00013195 | 1.0505 | +2.73441 | -1735-09-18 18:36:38 |  |
| R.tilt.x | <−1000 | 365,272 | -0.00078766 | 1.0605 | +2.73441 | -1735-09-18 18:36:38 |  |
| R.tilt.x | −1000…−1 | 365,242 | 0.00046812 | 1.0567 | -2.725 | -0824-09-24 11:02:19 |  |
| R.tilt.x | 0…999 | 365,244 | -0.00049354 | 1.048 | -2.71374 | 0144-09-24 06:21:31 |  |
| R.tilt.x | 1000…1699 | 255,670 | -0.00013028 | 1.048 | -2.70189 | 1056-09-28 01:06:15 |  |
| R.tilt.x | 1700…1899 | 73,048 | 0.0028755 | 1.047 | -2.69126 | 1801-03-25 20:09:22 |  |
| R.tilt.x | 1900…2100 | 73,414 | -0.0024098 | 1.0459 | +2.69049 | 1988-03-21 13:01:08 |  |
| R.tilt.x | ≥2101 | 328,361 | 0.00017116 | 1.0389 | +2.68694 | 2230-03-19 14:10:08 |  |
| R.tilt.arc | All | 1,826,251 | -0.0001245 | 0.99616 | -2.54966 | -1773-09-25 20:23:01 |  |
| R.tilt.arc | <−1000 | 365,272 | -0.00074686 | 1.0046 | -2.54966 | -1773-09-25 20:23:01 |  |
| R.tilt.arc | −1000…−1 | 365,242 | 0.00044737 | 1.0015 | +2.53865 | -0972-09-18 02:03:05 |  |
| R.tilt.arc | 0…999 | 365,244 | -0.0004525 | 0.99394 | +2.52657 | 0089-09-24 13:08:38 |  |
| R.tilt.arc | 1000…1699 | 255,670 | -0.00014994 | 0.99419 | +2.52092 | 1076-03-17 16:23:54 |  |
| R.tilt.arc | 1700…1899 | 73,048 | 0.0027394 | 0.9931 | +2.51173 | 1802-03-23 04:50:13 |  |
| R.tilt.arc | 1900…2100 | 73,414 | -0.002211 | 0.99263 | +2.5091 | 1988-03-21 13:01:08 |  |
| R.tilt.arc | ≥2101 | 328,361 | 0.00014575 | 0.98616 | +2.50707 | 2230-03-19 14:10:08 |  |
| R.tilt.y | All | 1,826,251 | -0.00011388 | 4.4953 | -9.96494 | 2685-12-18 08:33:29 |  |
| R.tilt.y | <−1000 | 365,272 | 0.00031108 | 4.4836 | -9.93802 | -1019-12-21 07:23:30 |  |
| R.tilt.y | −1000…−1 | 365,242 | -0.0010051 | 4.4936 | -9.94228 | -0014-12-18 01:10:19 |  |
| R.tilt.y | 0…999 | 365,244 | 0.00036299 | 4.4923 | +9.94403 | 0991-12-28 11:55:17 |  |
| R.tilt.y | 1000…1699 | 255,670 | -0.00039858 | 4.5063 | -9.94053 | 1419-12-25 20:44:41 |  |
| R.tilt.y | 1700…1899 | 73,048 | 0.0035617 | 4.4871 | +9.95971 | 1866-12-21 18:06:40 |  |
| R.tilt.y | 1900…2100 | 73,414 | 0.0016893 | 4.5246 | -9.95436 | 2052-12-21 02:18:27 |  |
| R.tilt.y | ≥2101 | 328,361 | -0.0011249 | 4.5003 | -9.96494 | 2685-12-18 08:33:29 |  |
| R.tilt.sep | All | 1,826,251 | 3.7439 | 4.6044 | +9.96496 | 2685-12-18 08:33:29 |  |
| R.tilt.sep | <−1000 | 365,272 | 3.7359 | 4.5948 | +9.93802 | -1019-12-21 07:23:30 |  |
| R.tilt.sep | −1000…−1 | 365,242 | 3.7447 | 4.6038 | +9.94383 | -0014-12-18 01:10:19 |  |
| R.tilt.sep | 0…999 | 365,244 | 3.7398 | 4.6009 | +9.94441 | 0991-12-28 11:55:17 |  |
| R.tilt.sep | 1000…1699 | 255,670 | 3.7532 | 4.6147 | +9.94121 | 1419-12-25 20:44:41 |  |
| R.tilt.sep | 1700…1899 | 73,048 | 3.7334 | 4.5957 | +9.96022 | 1866-12-21 18:06:40 |  |
| R.tilt.sep | 1900…2100 | 73,414 | 3.7723 | 4.6322 | +9.95452 | 2052-12-21 02:18:27 |  |
| R.tilt.sep | ≥2101 | 328,361 | 3.745 | 4.6071 | +9.96496 | 2685-12-18 08:33:29 |  |

</details>

<details><summary>H · Moon horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.M.y | All | 151,887 | -3.064 | 23.766 | -60.2751 | -1562-06-13 00:00:00 | N |
| H.M.y | <−1000 | 30,382 | -3.0522 | 23.288 | -60.2751 | -1562-06-13 00:00:00 | N |
| H.M.y | −1000…−1 | 30,375 | -3.0567 | 23.785 | -55.3985 | -0202-01-18 09:00:00 | S |
| H.M.y | 0…999 | 30,375 | -3.0644 | 23.958 | -53.0903 | 0784-07-11 12:00:00 | N |
| H.M.y | 1000…1699 | 21,266 | -3.0663 | 23.865 | -53.3478 | 1306-01-24 00:00:00 | N |
| H.M.y | 1700…1899 | 6,075 | -3.0566 | 23.893 | -49.8717 | 1870-05-13 06:00:00 | N |
| H.M.y | 1900…2100 | 6,106 | -3.071 | 23.842 | -50.1759 | 2050-03-20 21:00:00 | N |
| H.M.y | ≥2101 | 27,308 | -3.0832 | 23.933 | -53.9402 | 2926-01-06 00:00:00 | N |
| H.M.x | All | 151,887 | -0.082531 | 33.805 | +2271.13 | -0549-11-26 05:00:00 | C |
| H.M.x | <−1000 | 30,382 | -0.099374 | 35.25 | -1710.92 | -1687-11-13 06:00:00 | P |
| H.M.x | −1000…−1 | 30,375 | -0.085635 | 36.76 | +2271.13 | -0549-11-26 05:00:00 | C |
| H.M.x | 0…999 | 30,375 | -0.22094 | 31.412 | +1597.24 | 0253-11-09 18:00:00 | P |
| H.M.x | 1000…1699 | 21,266 | -0.089236 | 34.36 | -1704.88 | 1546-12-05 17:00:00 | P |
| H.M.x | 1700…1899 | 6,075 | 0.50287 | 32.121 | +1115.42 | 1730-02-15 14:00:00 | P |
| H.M.x | 1900…2100 | 6,106 | -0.15503 | 29.386 | +841.301 | 2012-10-20 20:00:00 | P |
| H.M.x | ≥2101 | 27,308 | -0.015178 | 32.111 | -1391.92 | 2981-04-01 08:00:00 | P |
| H.M.sep | All | 151,887 | 23.394 | 25.778 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.M.sep | <−1000 | 30,382 | 23.173 | 25.561 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.M.sep | −1000…−1 | 30,375 | 23.407 | 25.814 | +55.6588 | -0202-01-18 09:00:00 | S |
| H.M.sep | 0…999 | 30,375 | 23.518 | 25.915 | +53.6063 | 0784-07-11 12:00:00 | N |
| H.M.sep | 1000…1699 | 21,266 | 23.399 | 25.749 | +54.003 | 1306-01-24 00:00:00 | N |
| H.M.sep | 1700…1899 | 6,075 | 23.43 | 25.775 | +50.0731 | 1870-05-13 06:00:00 | N |
| H.M.sep | 1900…2100 | 6,106 | 23.382 | 25.736 | +50.8668 | 2050-03-20 21:00:00 | N |
| H.M.sep | ≥2101 | 27,308 | 23.477 | 25.856 | +53.9615 | 2926-01-06 00:00:00 | N |
| H.M.H.y | All | 3,941 | -1.6895 | 10.339 | -26.6579 | -1375-01-04 15:00:00 | N |
| H.M.H.y | <−1000 | 817 | -1.4074 | 10.299 | -26.6579 | -1375-01-04 15:00:00 | N |
| H.M.H.y | −1000…−1 | 796 | -1.8624 | 10.465 | -21.953 | -0204-06-02 13:00:00 | C |
| H.M.H.y | 0…999 | 818 | -1.9632 | 10.364 | -21.6924 | 0055-01-17 00:00:00 | S |
| H.M.H.y | 1000…1699 | 538 | -1.7334 | 10.128 | -20.1622 | 1659-01-24 06:00:00 | N |
| H.M.H.y | 1700…1899 | 153 | -1.3386 | 10.26 | -17.8319 | 1880-03-01 00:00:00 | P |
| H.M.H.y | 1900…2100 | 144 | -1.9077 | 9.6874 | -18.1596 | 1982-10-31 08:00:00 | P |
| H.M.H.y | ≥2101 | 675 | -1.4935 | 10.527 | -20.5086 | 2726-11-16 15:00:00 | N |
| H.M.H.x | All | 3,941 | -0.087608 | 10.034 | -31.36 | -1580-06-02 15:00:00 | N |
| H.M.H.x | <−1000 | 817 | 0.034485 | 10.789 | -31.36 | -1580-06-02 15:00:00 | N |
| H.M.H.x | −1000…−1 | 796 | -0.31297 | 9.7264 | -27.8709 | -0278-03-02 18:00:00 | N |
| H.M.H.x | 0…999 | 818 | 0.024356 | 9.7991 | -26.501 | 0021-07-04 00:00:00 | N |
| H.M.H.x | 1000…1699 | 538 | -0.37217 | 9.6983 | -23.6678 | 1044-01-14 21:00:00 | N |
| H.M.H.x | 1700…1899 | 153 | 0.66798 | 9.606 | -23.9567 | 1843-02-11 03:00:00 | N |
| H.M.H.x | 1900…2100 | 144 | 0.06059 | 10.132 | +22.8946 | 2075-10-16 12:00:00 | N |
| H.M.H.x | ≥2101 | 675 | -0.081388 | 10.058 | +25.9258 | 2409-12-05 03:00:00 | N |
| H.M.H.sep | All | 3,941 | 13.402 | 14.406 | +32.4235 | -1949-06-27 15:00:00 | N |
| H.M.H.sep | <−1000 | 817 | 13.738 | 14.914 | +32.4235 | -1949-06-27 15:00:00 | N |
| H.M.H.sep | −1000…−1 | 796 | 13.223 | 14.285 | +28.3086 | -0278-03-02 18:00:00 | N |
| H.M.H.sep | 0…999 | 818 | 13.255 | 14.262 | +26.9747 | 0522-07-02 09:00:00 | N |
| H.M.H.sep | 1000…1699 | 538 | 13.239 | 14.021 | +24.0199 | 1044-01-14 21:00:00 | N |
| H.M.H.sep | 1700…1899 | 153 | 13.281 | 14.054 | +23.9698 | 1843-02-11 03:00:00 | N |
| H.M.H.sep | 1900…2100 | 144 | 13.064 | 14.017 | +22.976 | 2075-10-16 12:00:00 | N |
| H.M.H.sep | ≥2101 | 675 | 13.613 | 14.558 | +26.0177 | 2409-12-05 03:00:00 | N |
| H.M.Z.y | All | 111 | 2.6421 | 9.5656 | +20.9581 | 0019-10-04 00:00:00 | C |
| H.M.Z.y | <−1000 | 30 | 7.0833 | 10.46 | +19.6806 | -1303-02-21 20:00:00 | C |
| H.M.Z.y | −1000…−1 | 21 | 1.2932 | 9.8068 | +20.6039 | -0522-08-08 07:00:00 | P |
| H.M.Z.y | 0…999 | 20 | 4.0987 | 9.642 | +20.9581 | 0019-10-04 00:00:00 | C |
| H.M.Z.y | 1000…1699 | 10 | 0.40003 | 10.188 | +15.2749 | 1545-12-24 16:00:00 | C |
| H.M.Z.y | 1700…1899 | 3 | -0.13577 | 4.0134 | -5.33643 | 1727-09-18 18:00:00 | P |
| H.M.Z.y | 1900…2100 | 5 | -5.8533 | 6.9374 | -11.774 | 2058-08-08 09:00:00 | Q |
| H.M.Z.y | ≥2101 | 22 | -0.12194 | 8.7086 | +16.3926 | 2382-06-23 00:00:00 | P |
| H.M.Z.x | All | 111 | 18.161 | 581.88 | -1704.88 | 1546-12-05 17:00:00 | P |
| H.M.Z.x | <−1000 | 30 | -76.56 | 455.53 | -1411.45 | -1339-01-20 19:00:00 | P |
| H.M.Z.x | −1000…−1 | 21 | -0.47369 | 545.79 | -1292.8 | -0170-06-11 14:00:00 | C |
| H.M.Z.x | 0…999 | 20 | 70.255 | 546.17 | +1597.24 | 0253-11-09 18:00:00 | P |
| H.M.Z.x | 1000…1699 | 10 | -77.686 | 942.71 | -1704.88 | 1546-12-05 17:00:00 | P |
| H.M.Z.x | 1700…1899 | 3 | 509.1 | 907.1 | +1115.42 | 1730-02-15 14:00:00 | P |
| H.M.Z.x | 1900…2100 | 5 | -176.98 | 555.64 | +841.301 | 2012-10-20 20:00:00 | P |
| H.M.Z.x | ≥2101 | 22 | 138.72 | 532.46 | +1192.78 | 2892-07-14 06:00:00 | C |
| H.M.Z.sep | All | 111 | 13.428 | 14.049 | +21.9745 | -0522-08-08 07:00:00 | P |
| H.M.Z.sep | <−1000 | 30 | 13.441 | 13.736 | +20.061 | -1303-02-21 20:00:00 | C |
| H.M.Z.sep | −1000…−1 | 21 | 12.965 | 14.103 | +21.9745 | -0522-08-08 07:00:00 | P |
| H.M.Z.sep | 0…999 | 20 | 12.295 | 13.203 | +21.7371 | 0019-10-04 00:00:00 | C |
| H.M.Z.sep | 1000…1699 | 10 | 14.232 | 14.4 | +17.0048 | 1134-12-20 12:00:00 | P |
| H.M.Z.sep | 1700…1899 | 3 | 14.085 | 14.379 | +17.7062 | 1730-02-15 14:00:00 | P |
| H.M.Z.sep | 1900…2100 | 5 | 14.641 | 14.841 | +17.3464 | 1955-02-05 18:00:00 | C |
| H.M.Z.sep | ≥2101 | 22 | 14.15 | 14.754 | +19.8437 | 2709-05-04 09:00:00 | C |
| H.M.V.y | All | 72,943 | 17.48 | 21.234 | +55.1924 | -1862-12-08 09:00:00 | P |
| H.M.V.y | <−1000 | 14,575 | 16.922 | 20.778 | +55.1924 | -1862-12-08 09:00:00 | P |
| H.M.V.y | −1000…−1 | 14,590 | 17.435 | 21.26 | +53.3172 | -0799-01-02 02:00:00 | P |
| H.M.V.y | 0…999 | 14,563 | 17.678 | 21.442 | +52.8024 | 0187-02-08 09:00:00 | Q |
| H.M.V.y | 1000…1699 | 10,226 | 17.702 | 21.298 | +49.0143 | 1294-09-28 15:00:00 | Q |
| H.M.V.y | 1700…1899 | 2,921 | 17.716 | 21.354 | +46.6214 | 1890-07-02 00:00:00 | P |
| H.M.V.y | 1900…2100 | 2,943 | 17.653 | 21.268 | +49.8618 | 2038-11-24 12:00:00 | Q |
| H.M.V.y | ≥2101 | 13,125 | 17.666 | 21.388 | +49.6002 | 2951-12-19 12:00:00 | P |
| H.M.V.x | All | 72,943 | -0.053677 | 23.029 | +541.166 | -1246-02-20 03:00:00 | Q |
| H.M.V.x | <−1000 | 14,575 | -0.069947 | 22.325 | +541.166 | -1246-02-20 03:00:00 | Q |
| H.M.V.x | −1000…−1 | 14,590 | 0.0056795 | 23.629 | -484.206 | -0632-07-11 13:00:00 | C |
| H.M.V.x | 0…999 | 14,563 | -0.18671 | 23.472 | +443.46 | 0745-01-21 15:00:00 | C |
| H.M.V.x | 1000…1699 | 10,226 | -0.038081 | 23.187 | -474.082 | 1278-03-14 17:00:00 | C |
| H.M.V.x | 1700…1899 | 2,921 | 0.31029 | 22.529 | +288.339 | 1888-10-10 20:00:00 | P |
| H.M.V.x | 1900…2100 | 2,943 | 0.12861 | 21.67 | +242.467 | 1990-09-02 01:00:00 | P |
| H.M.V.x | ≥2101 | 13,125 | -0.088016 | 22.908 | -360.472 | 2509-05-06 03:00:00 | P |
| H.M.V.sep | All | 72,943 | 20.94 | 23.429 | +55.55 | -1862-12-08 09:00:00 | P |
| H.M.V.sep | <−1000 | 14,575 | 20.534 | 23.006 | +55.55 | -1862-12-08 09:00:00 | P |
| H.M.V.sep | −1000…−1 | 14,590 | 20.939 | 23.448 | +54.2175 | -0799-01-02 02:00:00 | P |
| H.M.V.sep | 0…999 | 14,563 | 21.151 | 23.65 | +53.2178 | 0187-02-08 09:00:00 | Q |
| H.M.V.sep | 1000…1699 | 10,226 | 21.008 | 23.457 | +49.0202 | 1294-09-28 15:00:00 | Q |
| H.M.V.sep | 1700…1899 | 2,921 | 21.057 | 23.517 | +47.7947 | 1853-06-18 22:00:00 | P |
| H.M.V.sep | 1900…2100 | 2,943 | 20.958 | 23.431 | +49.9177 | 2038-11-24 12:00:00 | Q |
| H.M.V.sep | ≥2101 | 13,125 | 21.073 | 23.582 | +50.8379 | 2951-12-19 12:00:00 | P |
| H.M.B.y | All | 74,790 | -23.18 | 26.483 | -60.2751 | -1562-06-13 00:00:00 | N |
| H.M.B.y | <−1000 | 14,945 | -22.641 | 25.986 | -60.2751 | -1562-06-13 00:00:00 | N |
| H.M.B.y | −1000…−1 | 14,939 | -23.137 | 26.506 | -55.3985 | -0202-01-18 09:00:00 | S |
| H.M.B.y | 0…999 | 14,951 | -23.335 | 26.685 | -53.0903 | 0784-07-11 12:00:00 | N |
| H.M.B.y | 1000…1699 | 10,478 | -23.408 | 26.603 | -53.3478 | 1306-01-24 00:00:00 | N |
| H.M.B.y | 1700…1899 | 2,995 | -23.398 | 26.603 | -49.8717 | 1870-05-13 06:00:00 | N |
| H.M.B.y | 1900…2100 | 3,011 | -23.383 | 26.57 | -50.1759 | 2050-03-20 21:00:00 | N |
| H.M.B.y | ≥2101 | 13,471 | -23.385 | 26.639 | -53.9402 | 2926-01-06 00:00:00 | N |
| H.M.B.x | All | 74,790 | -0.031557 | 26.282 | +522.778 | -1801-06-26 14:00:00 | P |
| H.M.B.x | <−1000 | 14,945 | 0.0056113 | 31.106 | +522.778 | -1801-06-26 14:00:00 | P |
| H.M.B.x | −1000…−1 | 14,939 | 0.081653 | 26.675 | -466.864 | -0503-07-20 03:00:00 | P |
| H.M.B.x | 0…999 | 14,951 | -0.071048 | 24.874 | -472.817 | 0562-03-15 14:00:00 | C |
| H.M.B.x | 1000…1699 | 10,478 | -0.082425 | 23.49 | -435.868 | 1267-11-12 17:00:00 | P |
| H.M.B.x | 1700…1899 | 2,995 | 0.024597 | 23.396 | +330.338 | 1882-09-30 18:00:00 | P |
| H.M.B.x | 1900…2100 | 3,011 | -0.26112 | 23.252 | -299.083 | 2009-08-13 21:00:00 | P |
| H.M.B.x | ≥2101 | 13,471 | -0.076115 | 24.781 | -472.178 | 2391-05-07 05:00:00 | P |
| H.M.B.sep | All | 74,790 | 26.339 | 28.329 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.M.B.sep | <−1000 | 14,945 | 26.285 | 28.268 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.M.B.sep | −1000…−1 | 14,939 | 26.391 | 28.395 | +55.6588 | -0202-01-18 09:00:00 | S |
| H.M.B.sep | 0…999 | 14,951 | 26.412 | 28.424 | +53.6063 | 0784-07-11 12:00:00 | N |
| H.M.B.sep | 1000…1699 | 10,478 | 26.275 | 28.249 | +54.003 | 1306-01-24 00:00:00 | N |
| H.M.B.sep | 1700…1899 | 2,995 | 26.277 | 28.242 | +50.0731 | 1870-05-13 06:00:00 | N |
| H.M.B.sep | 1900…2100 | 3,011 | 26.269 | 28.224 | +50.8668 | 2050-03-20 21:00:00 | N |
| H.M.B.sep | ≥2101 | 13,471 | 26.338 | 28.322 | +53.9615 | 2926-01-06 00:00:00 | N |
| H.M.D.y | All | 102 | -4.0054 | 11.819 | -24.8758 | -1336-03-29 18:00:00 | P |
| H.M.D.y | <−1000 | 15 | -4.5697 | 14.375 | -24.8758 | -1336-03-29 18:00:00 | P |
| H.M.D.y | −1000…−1 | 29 | -4.5566 | 12.188 | +21.2256 | -0203-12-20 19:00:00 | P |
| H.M.D.y | 0…999 | 23 | -5.2265 | 11.818 | -19.7081 | 0748-03-30 14:00:00 | C |
| H.M.D.y | 1000…1699 | 14 | -2.4008 | 9.2519 | -17.5084 | 1452-12-16 16:00:00 | C |
| H.M.D.y | 1700…1899 | 3 | -11.585 | 11.824 | -14.7422 | 1862-01-28 18:00:00 | C |
| H.M.D.y | 1900…2100 | 3 | 1.5303 | 8.7225 | -10.2421 | 1919-10-14 20:00:00 | P |
| H.M.D.y | ≥2101 | 15 | -1.5916 | 10.902 | -18.4075 | 2519-09-06 03:00:00 | C |
| H.M.D.x | All | 102 | -77.75 | 666.05 | +2271.13 | -0549-11-26 05:00:00 | C |
| H.M.D.x | <−1000 | 15 | 12.336 | 804.43 | -1710.92 | -1687-11-13 06:00:00 | P |
| H.M.D.x | −1000…−1 | 29 | -125.68 | 741.39 | +2271.13 | -0549-11-26 05:00:00 | C |
| H.M.D.x | 0…999 | 23 | -189.35 | 537.83 | -1205 | 0121-09-14 21:00:00 | Q |
| H.M.D.x | 1000…1699 | 14 | 23.748 | 590.99 | -1295.84 | 1329-11-17 17:00:00 | P |
| H.M.D.x | 1700…1899 | 3 | 148.46 | 470.14 | -482.069 | 1864-12-01 21:00:00 | C |
| H.M.D.x | 1900…2100 | 3 | 112.44 | 484.57 | -552.147 | 1919-10-14 20:00:00 | P |
| H.M.D.x | ≥2101 | 15 | -82.061 | 667.96 | -1391.92 | 2981-04-01 08:00:00 | P |
| H.M.D.sep | All | 102 | 15.909 | 16.658 | +27.4325 | -1953-08-21 13:00:00 | P |
| H.M.D.sep | <−1000 | 15 | 19.49 | 20.337 | +27.4325 | -1953-08-21 13:00:00 | P |
| H.M.D.sep | −1000…−1 | 29 | 15.48 | 16.225 | +22.352 | -0203-12-20 19:00:00 | P |
| H.M.D.sep | 0…999 | 23 | 15.421 | 16.134 | +21.2539 | 0078-02-24 18:00:00 | C |
| H.M.D.sep | 1000…1699 | 14 | 14.435 | 15.078 | +18.749 | 1678-11-16 21:00:00 | C |
| H.M.D.sep | 1700…1899 | 3 | 17.926 | 17.955 | +19.0714 | 1864-12-01 21:00:00 | C |
| H.M.D.sep | 1900…2100 | 3 | 14.333 | 14.7 | +16.9031 | 1919-10-14 20:00:00 | P |
| H.M.D.sep | ≥2101 | 15 | 15.189 | 15.663 | +19.7006 | 2577-05-21 05:00:00 | P |

</details>

<details><summary>U · Moon horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| U.M.y | All | 151,887 | -3.0184 | 419.97 | +2850.96 | 2998-10-26 20:00:00 | C |
| U.M.y | <−1000 | 30,382 | -3.0075 | 185.9 | +397.517 | -1953-02-13 19:00:00 | P |
| U.M.y | −1000…−1 | 30,375 | -3.0716 | 71.766 | +198.481 | -0986-12-19 02:00:00 | P |
| U.M.y | 0…999 | 30,375 | -3.0734 | 58.56 | +168.582 | 0187-02-08 09:00:00 | Q |
| U.M.y | 1000…1699 | 21,266 | -3.0661 | 63.789 | +167.346 | 1240-01-17 16:00:00 | C |
| U.M.y | 1700…1899 | 6,075 | -3.058 | 23.939 | -50.4619 | 1793-08-22 09:00:00 | N |
| U.M.y | 1900…2100 | 6,106 | -3.0531 | 30.04 | +126.732 | 2100-11-30 17:00:00 | P |
| U.M.y | ≥2101 | 27,308 | -2.8565 | 964.12 | +2850.96 | 2998-10-26 20:00:00 | C |
| U.M.x | All | 151,887 | 1.1588 | 1878.9 | +573780 | 2981-04-01 08:00:00 | P |
| U.M.x | <−1000 | 30,382 | 2.0903 | 513.21 | -33182.4 | -1816-02-26 00:00:00 | P |
| U.M.x | −1000…−1 | 30,375 | -0.84751 | 208.02 | -16621.7 | -0549-11-26 05:00:00 | C |
| U.M.x | 0…999 | 30,375 | -0.48171 | 157.94 | +11782.7 | 0121-09-14 21:00:00 | Q |
| U.M.x | 1000…1699 | 21,266 | 1.3081 | 158.82 | +8985.71 | 1422-11-25 17:00:00 | P |
| U.M.x | 1700…1899 | 6,075 | 0.51231 | 31.144 | +1035.03 | 1730-02-15 14:00:00 | P |
| U.M.x | 1900…2100 | 6,106 | -0.059863 | 46.39 | +894.603 | 2012-10-20 20:00:00 | P |
| U.M.x | ≥2101 | 27,308 | 4.4787 | 4387.1 | +573780 | 2981-04-01 08:00:00 | P |
| U.M.sep | All | 151,887 | 265.85 | 528.79 | +2851.47 | 2998-10-26 20:00:00 | C |
| U.M.sep | <−1000 | 30,382 | 226.68 | 234.07 | +407.853 | -1953-02-13 19:00:00 | P |
| U.M.sep | −1000…−1 | 30,375 | 76.411 | 89.18 | +205.408 | -0986-12-19 02:00:00 | P |
| U.M.sep | 0…999 | 30,375 | 62.999 | 72.139 | +169.427 | 0187-02-08 09:00:00 | Q |
| U.M.sep | 1000…1699 | 21,266 | 70.265 | 78.845 | +171.503 | 1294-09-28 15:00:00 | Q |
| U.M.sep | 1700…1899 | 6,075 | 23.481 | 25.84 | +50.4913 | 1793-08-22 09:00:00 | N |
| U.M.sep | 1900…2100 | 6,106 | 29.441 | 34.505 | +126.792 | 2100-11-30 17:00:00 | P |
| U.M.sep | ≥2101 | 27,308 | 1004.9 | 1214.2 | +2851.47 | 2998-10-26 20:00:00 | C |
| U.M.H.y | All | 3,941 | 4.7947 | 440.95 | +2519.35 | 2975-01-18 08:00:00 | P |
| U.M.H.y | <−1000 | 817 | 8.4703 | 199.36 | +352.3 | -1861-07-16 14:00:00 | C |
| U.M.H.y | −1000…−1 | 796 | -0.66831 | 73.062 | -149.533 | -0983-04-16 11:00:00 | P |
| U.M.H.y | 0…999 | 818 | -2.9411 | 57.805 | +125.434 | 0225-06-08 12:00:00 | P |
| U.M.H.y | 1000…1699 | 538 | 1.5936 | 67.566 | -132.876 | 1295-06-05 09:00:00 | P |
| U.M.H.y | 1700…1899 | 153 | -1.4639 | 10.341 | +18.1954 | 1761-05-11 18:00:00 | Q |
| U.M.H.y | 1900…2100 | 144 | -0.35538 | 21.339 | -72.2763 | 2084-12-23 22:00:00 | C |
| U.M.H.y | ≥2101 | 675 | 21.231 | 1035.9 | +2519.35 | 2975-01-18 08:00:00 | P |
| U.M.H.x | All | 3,941 | -12.568 | 262.86 | -2190.31 | 2949-06-29 00:00:00 | N |
| U.M.H.x | <−1000 | 817 | -10.698 | 118.84 | -307.345 | -1838-03-02 15:00:00 | N |
| U.M.H.x | −1000…−1 | 796 | -4.0686 | 43.558 | -157.564 | -0953-03-10 12:00:00 | N |
| U.M.H.x | 0…999 | 818 | -1.5041 | 34.483 | -120.609 | 0257-02-13 06:00:00 | N |
| U.M.H.x | 1000…1699 | 538 | 1.0254 | 39.222 | +112.138 | 1319-06-25 00:00:00 | N |
| U.M.H.x | 1700…1899 | 153 | 0.76622 | 9.5595 | -22.9076 | 1843-02-11 03:00:00 | N |
| U.M.H.x | 1900…2100 | 144 | -0.67471 | 15.559 | -65.3757 | 2087-07-13 00:00:00 | N |
| U.M.H.x | ≥2101 | 675 | -54.659 | 617.53 | -2190.31 | 2949-06-29 00:00:00 | N |
| U.M.H.sep | All | 3,941 | 254.86 | 513.33 | +2648.37 | 2976-12-10 10:00:00 | C |
| U.M.H.sep | <−1000 | 817 | 225.38 | 232.08 | +370.428 | -1992-09-21 21:00:00 | N |
| U.M.H.sep | −1000…−1 | 796 | 71.357 | 85.056 | +173.136 | -0985-08-27 18:00:00 | P |
| U.M.H.sep | 0…999 | 818 | 58.391 | 67.305 | +135.337 | 0225-06-08 12:00:00 | P |
| U.M.H.sep | 1000…1699 | 538 | 69.436 | 78.121 | +139.716 | 1294-03-21 23:00:00 | P |
| U.M.H.sep | 1700…1899 | 153 | 13.317 | 14.081 | +22.9492 | 1843-02-11 03:00:00 | N |
| U.M.H.sep | 1900…2100 | 144 | 20.899 | 26.407 | +72.5193 | 2084-12-23 22:00:00 | C |
| U.M.H.sep | ≥2101 | 675 | 997.49 | 1205.9 | +2648.37 | 2976-12-10 10:00:00 | C |
| U.M.Z.y | All | 111 | -3.4772 | 391.85 | +2151.16 | 2888-03-24 08:00:00 | P |
| U.M.Z.y | <−1000 | 30 | 16.134 | 158.22 | -300.696 | -1984-08-18 13:00:00 | P |
| U.M.Z.y | −1000…−1 | 21 | -4.3226 | 59.992 | -139.782 | -0557-01-12 00:00:00 | C |
| U.M.Z.y | 0…999 | 20 | 3.2116 | 50.277 | +122.423 | 0188-12-31 15:00:00 | P |
| U.M.Z.y | 1000…1699 | 10 | -16.022 | 40.362 | -79.7311 | 1236-11-09 17:00:00 | P |
| U.M.Z.y | 1700…1899 | 3 | -0.98604 | 4.306 | -6.50455 | 1727-09-18 18:00:00 | P |
| U.M.Z.y | 1900…2100 | 5 | -2.8704 | 5.3893 | -7.48004 | 1952-09-07 22:00:00 | C |
| U.M.Z.y | ≥2101 | 22 | -30.269 | 856.79 | +2151.16 | 2888-03-24 08:00:00 | P |
| U.M.Z.x | All | 111 | -4682.2 | 26539 | -172149 | 2892-07-14 06:00:00 | C |
| U.M.Z.x | <−1000 | 30 | 510.3 | 7877.3 | -18453.1 | -1339-01-20 19:00:00 | P |
| U.M.Z.x | −1000…−1 | 21 | -336.84 | 2802.8 | -7140.07 | -0522-08-08 07:00:00 | P |
| U.M.Z.x | 0…999 | 20 | -1048.1 | 2798.1 | -9764.76 | 0253-11-09 18:00:00 | P |
| U.M.Z.x | 1000…1699 | 10 | 1307.7 | 4038.4 | +8985.71 | 1422-11-25 17:00:00 | P |
| U.M.Z.x | 1700…1899 | 3 | 518.07 | 831.11 | +1035.03 | 1730-02-15 14:00:00 | P |
| U.M.Z.x | 1900…2100 | 5 | -2.5586 | 553.96 | +894.603 | 2012-10-20 20:00:00 | P |
| U.M.Z.x | ≥2101 | 22 | -23710 | 58709 | -172149 | 2892-07-14 06:00:00 | C |
| U.M.Z.sep | All | 111 | 313.84 | 609.68 | +2392.67 | 2950-03-30 08:00:00 | P |
| U.M.Z.sep | <−1000 | 30 | 221.7 | 229.2 | +334.022 | -1984-08-18 13:00:00 | P |
| U.M.Z.sep | −1000…−1 | 21 | 69.169 | 84.946 | +145.451 | -0945-08-14 10:00:00 | C |
| U.M.Z.sep | 0…999 | 20 | 57.511 | 66.963 | +123.778 | 0188-12-31 15:00:00 | P |
| U.M.Z.sep | 1000…1699 | 10 | 51.449 | 64.923 | +119.039 | 1236-11-09 17:00:00 | P |
| U.M.Z.sep | 1700…1899 | 3 | 12.744 | 13.236 | +16.4254 | 1730-02-15 14:00:00 | P |
| U.M.Z.sep | 1900…2100 | 5 | 13.234 | 13.605 | +17.7222 | 1955-02-05 18:00:00 | C |
| U.M.Z.sep | ≥2101 | 22 | 1134.7 | 1338.2 | +2392.67 | 2950-03-30 08:00:00 | P |
| U.M.V.y | All | 72,943 | 16.979 | 422.47 | +2850.96 | 2998-10-26 20:00:00 | C |
| U.M.V.y | <−1000 | 14,575 | 16.678 | 186.48 | +397.517 | -1953-02-13 19:00:00 | P |
| U.M.V.y | −1000…−1 | 14,590 | 17.366 | 71.219 | +198.481 | -0986-12-19 02:00:00 | P |
| U.M.V.y | 0…999 | 14,563 | 17.711 | 57.795 | +168.582 | 0187-02-08 09:00:00 | Q |
| U.M.V.y | 1000…1699 | 10,226 | 17.514 | 63.216 | +167.346 | 1240-01-17 16:00:00 | C |
| U.M.V.y | 1700…1899 | 2,921 | 17.723 | 21.415 | +48.5417 | 1816-04-13 03:00:00 | Q |
| U.M.V.y | 1900…2100 | 2,943 | 17.66 | 28.115 | +126.732 | 2100-11-30 17:00:00 | P |
| U.M.V.y | ≥2101 | 13,125 | 15.336 | 969.82 | +2850.96 | 2998-10-26 20:00:00 | C |
| U.M.V.x | All | 72,943 | 1.9421 | 892.85 | -76515.6 | 2991-08-02 08:00:00 | C |
| U.M.V.x | <−1000 | 14,575 | 0.099698 | 381.5 | -6742.48 | -1822-02-14 22:00:00 | P |
| U.M.V.x | −1000…−1 | 14,590 | 0.28342 | 147.7 | +3699.82 | -0970-08-22 12:00:00 | C |
| U.M.V.x | 0…999 | 14,563 | -0.22313 | 109.38 | -2003.89 | 0171-03-04 18:00:00 | C |
| U.M.V.x | 1000…1699 | 10,226 | 0.27282 | 126.9 | +2774.01 | 1365-03-11 15:00:00 | C |
| U.M.V.x | 1700…1899 | 2,921 | 0.27508 | 22.711 | +308.367 | 1888-10-10 20:00:00 | P |
| U.M.V.x | 1900…2100 | 2,943 | -0.25832 | 41.926 | -688.861 | 2074-10-25 20:00:00 | P |
| U.M.V.x | ≥2101 | 13,125 | 10.399 | 2053.8 | -76515.6 | 2991-08-02 08:00:00 | C |
| U.M.V.sep | All | 72,943 | 267.31 | 533.79 | +2851.47 | 2998-10-26 20:00:00 | C |
| U.M.V.sep | <−1000 | 14,575 | 228.24 | 235.77 | +407.853 | -1953-02-13 19:00:00 | P |
| U.M.V.sep | −1000…−1 | 14,590 | 75.61 | 89.122 | +205.408 | -0986-12-19 02:00:00 | P |
| U.M.V.sep | 0…999 | 14,563 | 62.109 | 71.883 | +169.427 | 0187-02-08 09:00:00 | Q |
| U.M.V.sep | 1000…1699 | 10,226 | 69.759 | 78.915 | +171.503 | 1294-09-28 15:00:00 | Q |
| U.M.V.sep | 1700…1899 | 2,921 | 21.121 | 23.606 | +49.6901 | 1853-06-18 22:00:00 | P |
| U.M.V.sep | 1900…2100 | 2,943 | 27.276 | 32.935 | +126.792 | 2100-11-30 17:00:00 | P |
| U.M.V.sep | ≥2101 | 13,125 | 1014 | 1225.6 | +2851.47 | 2998-10-26 20:00:00 | C |
| U.M.B.y | All | 74,790 | -22.959 | 416.48 | -2791.32 | 2998-10-26 20:00:00 | P |
| U.M.B.y | <−1000 | 14,945 | -22.882 | 184.61 | -395.314 | -1992-11-17 07:00:00 | P |
| U.M.B.y | −1000…−1 | 14,939 | -23.138 | 72.271 | -197.82 | -0986-01-25 15:00:00 | Q |
| U.M.B.y | 0…999 | 14,951 | -23.331 | 59.368 | -162.527 | 0225-06-08 12:00:00 | C |
| U.M.B.y | 1000…1699 | 10,478 | -23.406 | 64.18 | -165.556 | 1294-02-18 12:00:00 | P |
| U.M.B.y | 1700…1899 | 2,995 | -23.399 | 26.637 | -50.4619 | 1793-08-22 09:00:00 | N |
| U.M.B.y | 1900…2100 | 3,011 | -23.434 | 32.178 | -108.409 | 2100-04-24 12:00:00 | C |
| U.M.B.y | ≥2101 | 13,471 | -21.884 | 954.93 | -2791.32 | 2998-10-26 20:00:00 | P |
| U.M.B.x | All | 74,790 | 2.4429 | 814.9 | +36629.1 | 2882-03-14 06:00:00 | P |
| U.M.B.x | <−1000 | 14,945 | 1.8548 | 391.83 | -6167.25 | -1800-12-13 09:00:00 | C |
| U.M.B.x | −1000…−1 | 14,939 | 0.42529 | 137.72 | +3240.07 | -0893-04-19 10:00:00 | P |
| U.M.B.x | 0…999 | 14,951 | 0.039196 | 108.02 | +2053.57 | 0289-03-03 16:00:00 | C |
| U.M.B.x | 1000…1699 | 10,478 | 0.2129 | 114.43 | +1780.38 | 1267-11-12 17:00:00 | P |
| U.M.B.x | 1700…1899 | 2,995 | 0.047625 | 23.497 | +322.695 | 1738-01-18 18:00:00 | C |
| U.M.B.x | 1900…2100 | 3,011 | -0.077934 | 41.603 | +874.433 | 2083-09-09 01:00:00 | P |
| U.M.B.x | ≥2101 | 13,471 | 10.831 | 1863.3 | +36629.1 | 2882-03-14 06:00:00 | P |
| U.M.B.sep | All | 74,790 | 264.95 | 524.51 | +2791.76 | 2998-10-26 20:00:00 | P |
| U.M.B.sep | <−1000 | 14,945 | 225.22 | 232.5 | +398.722 | -1992-11-17 07:00:00 | P |
| U.M.B.sep | −1000…−1 | 14,939 | 77.48 | 89.463 | +203.44 | -0984-03-03 12:00:00 | P |
| U.M.B.sep | 0…999 | 14,951 | 64.13 | 72.652 | +162.54 | 0225-06-08 12:00:00 | C |
| U.M.B.sep | 1000…1699 | 10,478 | 70.828 | 78.832 | +166.27 | 1294-02-18 12:00:00 | P |
| U.M.B.sep | 1700…1899 | 2,995 | 26.317 | 28.289 | +50.4913 | 1793-08-22 09:00:00 | N |
| U.M.B.sep | 1900…2100 | 3,011 | 32.005 | 36.336 | +115.041 | 2099-08-15 20:00:00 | C |
| U.M.B.sep | ≥2101 | 13,471 | 995.92 | 1203.1 | +2791.76 | 2998-10-26 20:00:00 | P |
| U.M.D.y | All | 102 | 16.434 | 383.12 | +2232.56 | 2985-07-22 06:00:00 | C |
| U.M.D.y | <−1000 | 15 | 6.7874 | 201.35 | -343.66 | -1953-08-21 13:00:00 | P |
| U.M.D.y | −1000…−1 | 29 | -13.548 | 54.362 | -110.374 | -0593-09-20 02:00:00 | P |
| U.M.D.y | 0…999 | 23 | -4.5962 | 42.059 | +104.083 | 0227-02-27 16:00:00 | C |
| U.M.D.y | 1000…1699 | 14 | 18.05 | 48.65 | -102.01 | 1352-01-06 12:00:00 | P |
| U.M.D.y | 1700…1899 | 3 | -12.506 | 12.553 | -14.0331 | 1862-01-28 18:00:00 | C |
| U.M.D.y | 1900…2100 | 3 | 4.0038 | 10.728 | +12.0347 | 2045-09-14 22:00:00 | C |
| U.M.D.y | ≥2101 | 15 | 123.06 | 973.08 | +2232.56 | 2985-07-22 06:00:00 | C |
| U.M.D.x | All | 102 | 4126.4 | 58574 | +573780 | 2981-04-01 08:00:00 | P |
| U.M.D.x | <−1000 | 15 | 1850.9 | 10687 | -33182.4 | -1816-02-26 00:00:00 | P |
| U.M.D.x | −1000…−1 | 29 | -893.78 | 4340 | -16621.7 | -0549-11-26 05:00:00 | C |
| U.M.D.x | 0…999 | 23 | 444.53 | 3306.9 | +11782.7 | 0121-09-14 21:00:00 | Q |
| U.M.D.x | 1000…1699 | 14 | 654.92 | 2245.7 | +3642.74 | 1515-12-03 17:00:00 | P |
| U.M.D.x | 1700…1899 | 3 | 164.89 | 464.01 | +480.975 | 1862-01-28 18:00:00 | C |
| U.M.D.x | 1900…2100 | 3 | 246.44 | 628.82 | +802.452 | 2045-09-14 22:00:00 | C |
| U.M.D.x | ≥2101 | 15 | 26561 | 1.5218e+05 | +573780 | 2981-04-01 08:00:00 | P |
| U.M.D.sep | All | 102 | 254.89 | 550.25 | +2463.97 | 2981-04-01 08:00:00 | P |
| U.M.D.sep | <−1000 | 15 | 244.73 | 251.78 | +343.987 | -1953-08-21 13:00:00 | P |
| U.M.D.sep | −1000…−1 | 29 | 72.441 | 85.405 | +159.61 | -0983-06-18 09:00:00 | P |
| U.M.D.sep | 0…999 | 23 | 59.907 | 69.558 | +118.716 | 0227-02-27 16:00:00 | C |
| U.M.D.sep | 1000…1699 | 14 | 63.57 | 74.281 | +112.463 | 1272-03-03 15:00:00 | C |
| U.M.D.sep | 1700…1899 | 3 | 18.264 | 18.271 | +18.6516 | 1701-12-17 17:00:00 | P |
| U.M.D.sep | 1900…2100 | 3 | 17.96 | 18.07 | +20.776 | 2045-09-14 22:00:00 | C |
| U.M.D.sep | ≥2101 | 15 | 1190 | 1403.1 | +2463.97 | 2981-04-01 08:00:00 | P |

</details>

<details><summary>R · Moon horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| R.M.y | All | 1,826,251 | -3.9444 | 25.443 | +113.239 | -1990-01-06 23:51:32 | Q |
| R.M.y | <−1000 | 365,272 | -3.9346 | 31.4 | +113.239 | -1990-01-06 23:51:32 | Q |
| R.M.y | −1000…−1 | 365,242 | -3.9365 | 23.616 | -57.6464 | -0607-11-29 00:21:28 | N |
| R.M.y | 0…999 | 365,244 | -3.9453 | 23.73 | -54.7045 | 0430-07-21 13:14:54 | N |
| R.M.y | 1000…1699 | 255,670 | -3.9477 | 23.75 | -54.2638 | 1324-01-06 00:52:19 | N |
| R.M.y | 1700…1899 | 73,048 | -3.95 | 23.755 | -53.3639 | 1864-07-18 10:57:46 | N |
| R.M.y | 1900…2100 | 73,414 | -3.9598 | 23.739 | -54.4523 | 1906-05-10 08:55:12 | N |
| R.M.y | ≥2101 | 328,361 | -3.956 | 23.791 | -54.8812 | 2278-12-14 19:18:46 | N |
| R.M.x | All | 1,826,251 | -0.0034533 | 50.649 | +40528.6 | -1836-11-20 09:02:38 | C |
| R.M.x | <−1000 | 365,272 | 0.05466 | 91.758 | +40528.6 | -1836-11-20 09:02:38 | C |
| R.M.x | −1000…−1 | 365,242 | -0.047256 | 35.344 | -12849.6 | -0634-12-09 17:50:11 | P |
| R.M.x | 0…999 | 365,244 | 0.035727 | 31.403 | +9091.45 | 0957-07-06 08:24:13 | C |
| R.M.x | 1000…1699 | 255,670 | -0.051016 | 27.816 | -3143.88 | 1443-03-21 12:33:58 | P |
| R.M.x | 1700…1899 | 73,048 | 0.17949 | 27.294 | -1612.25 | 1728-03-25 04:50:11 | Q |
| R.M.x | 1900…2100 | 73,414 | -0.061141 | 27.454 | +2533.72 | 1937-09-27 21:41:28 | P |
| R.M.x | ≥2101 | 328,361 | -0.053725 | 38.454 | -12512.8 | 2893-02-17 12:29:23 | P |
| R.M.sep | All | 1,826,251 | 25.157 | 28.52 | +114.399 | -1990-01-06 23:51:32 | Q |
| R.M.sep | <−1000 | 365,272 | 32.256 | 37.449 | +114.399 | -1990-01-06 23:51:32 | Q |
| R.M.sep | −1000…−1 | 365,242 | 23.282 | 25.714 | +57.647 | -0607-11-29 00:21:28 | N |
| R.M.sep | 0…999 | 365,244 | 23.382 | 25.802 | +54.7158 | 0430-07-21 13:14:54 | N |
| R.M.sep | 1000…1699 | 255,670 | 23.413 | 25.823 | +54.2871 | 1324-01-06 00:52:19 | N |
| R.M.sep | 1700…1899 | 73,048 | 23.422 | 25.833 | +53.6541 | 1827-12-20 01:15:40 | N |
| R.M.sep | 1900…2100 | 73,414 | 23.397 | 25.814 | +54.5125 | 1906-05-10 08:55:12 | N |
| R.M.sep | ≥2101 | 328,361 | 23.459 | 25.904 | +54.9621 | 2278-12-14 19:18:46 | N |
| R.M.H.y | All | 51,483 | -2.5411 | 14.422 | +78.9106 | -1972-01-17 01:46:46 | Q |
| R.M.H.y | <−1000 | 10,294 | -2.6542 | 25.205 | +78.9106 | -1972-01-17 01:46:46 | Q |
| R.M.H.y | −1000…−1 | 10,375 | -2.495 | 10.024 | -23.6292 | -0643-11-07 20:25:45 | N |
| R.M.H.y | 0…999 | 10,242 | -2.4602 | 9.9622 | +20.7525 | 0354-09-05 01:12:06 | Q |
| R.M.H.y | 1000…1699 | 7,243 | -2.5545 | 10.046 | -20.3451 | 1471-02-13 14:05:19 | N |
| R.M.H.y | 1700…1899 | 2,063 | -2.4282 | 10.037 | -19.5766 | 1751-01-16 20:09:22 | N |
| R.M.H.y | 1900…2100 | 2,103 | -2.3079 | 10.059 | -19.5723 | 1901-07-29 16:04:02 | N |
| R.M.H.y | ≥2101 | 9,163 | -2.625 | 10.224 | +22.046 | 2299-11-06 21:53:00 | Q |
| R.M.H.x | All | 51,483 | -0.35531 | 12.61 | -74.4758 | -1992-07-23 17:44:28 | N |
| R.M.H.x | <−1000 | 10,294 | -1.837 | 18.428 | -74.4758 | -1992-07-23 17:44:28 | N |
| R.M.H.x | −1000…−1 | 10,375 | 0.18753 | 10.722 | +28.7654 | -0643-12-03 06:38:30 | N |
| R.M.H.x | 0…999 | 10,242 | -0.17732 | 10.653 | -27.5246 | 0056-01-23 10:10:16 | N |
| R.M.H.x | 1000…1699 | 7,243 | -0.019368 | 10.584 | -27.3996 | 1657-02-28 04:20:02 | N |
| R.M.H.x | 1700…1899 | 2,063 | -0.097774 | 10.656 | -24.5527 | 1770-02-25 15:33:40 | N |
| R.M.H.x | 1900…2100 | 2,103 | 0.14393 | 10.651 | +25.2428 | 2093-11-19 05:54:25 | N |
| R.M.H.x | ≥2101 | 9,163 | 0.057496 | 10.709 | +27.4383 | 2822-05-12 03:10:03 | N |
| R.M.H.sep | All | 51,483 | 16.158 | 19.155 | +84.7966 | -1992-07-23 17:44:28 | N |
| R.M.H.sep | <−1000 | 10,294 | 25.818 | 31.221 | +84.7966 | -1992-07-23 17:44:28 | N |
| R.M.H.sep | −1000…−1 | 10,375 | 13.72 | 14.676 | +30.1161 | -0904-10-28 17:02:12 | S |
| R.M.H.sep | 0…999 | 10,242 | 13.662 | 14.584 | +27.6208 | 0056-01-23 10:10:16 | N |
| R.M.H.sep | 1000…1699 | 7,243 | 13.691 | 14.591 | +27.4866 | 1657-02-28 04:20:02 | N |
| R.M.H.sep | 1700…1899 | 2,063 | 13.754 | 14.637 | +25.0191 | 1770-02-25 15:33:40 | N |
| R.M.H.sep | 1900…2100 | 2,103 | 13.767 | 14.649 | +25.2737 | 2093-11-19 05:54:25 | N |
| R.M.H.sep | ≥2101 | 9,163 | 13.894 | 14.805 | +27.4497 | 2822-05-12 03:10:03 | N |
| R.M.Z.y | All | 787 | 1.7193 | 12.173 | +71.1258 | -1989-05-07 20:47:09 | C |
| R.M.Z.y | <−1000 | 173 | 0.75236 | 18.958 | +71.1258 | -1989-05-07 20:47:09 | C |
| R.M.Z.y | −1000…−1 | 146 | 2.5447 | 9.2529 | +19.6475 | -0734-05-06 18:47:41 | C |
| R.M.Z.y | 0…999 | 170 | 2.3375 | 8.9788 | -17.4262 | 0335-04-05 12:29:19 | P |
| R.M.Z.y | 1000…1699 | 106 | 1.3861 | 9.4726 | +19.3837 | 1692-02-23 11:28:27 | C |
| R.M.Z.y | 1700…1899 | 36 | 1.1932 | 10.474 | +19.61 | 1879-02-18 13:30:46 | P |
| R.M.Z.y | 1900…2100 | 31 | 3.0952 | 10.19 | +17.0428 | 1964-04-11 16:35:16 | Q |
| R.M.Z.y | ≥2101 | 125 | 1.3457 | 9.6181 | +19.3791 | 2655-05-05 14:07:44 | C |
| R.M.Z.x | All | 787 | -5.3726 | 936.75 | +9091.45 | 0957-07-06 08:24:13 | C |
| R.M.Z.x | <−1000 | 173 | -39.662 | 1321.3 | -6186.99 | -1878-01-20 02:10:30 | C |
| R.M.Z.x | −1000…−1 | 146 | 44.066 | 602.34 | +2870.28 | -0863-12-03 19:23:33 | Q |
| R.M.Z.x | 0…999 | 170 | 5.0492 | 920.9 | +9091.45 | 0957-07-06 08:24:13 | C |
| R.M.Z.x | 1000…1699 | 106 | -46.077 | 596.76 | -3129.41 | 1608-10-16 21:12:16 | P |
| R.M.Z.x | 1700…1899 | 36 | 44.425 | 659.95 | -1612.25 | 1728-03-25 04:50:11 | Q |
| R.M.Z.x | 1900…2100 | 31 | 108.16 | 552.44 | +1656.05 | 1910-11-03 16:04:14 | P |
| R.M.Z.x | ≥2101 | 125 | -37.815 | 1014.1 | -7358.35 | 2906-09-02 01:47:32 | C |
| R.M.Z.sep | All | 787 | 14.312 | 17.259 | +71.7152 | -1898-09-16 05:21:58 | Q |
| R.M.Z.sep | <−1000 | 173 | 21.695 | 27.372 | +71.7152 | -1898-09-16 05:21:58 | Q |
| R.M.Z.sep | −1000…−1 | 146 | 11.662 | 12.572 | +21.4247 | -0734-05-06 18:47:41 | C |
| R.M.Z.sep | 0…999 | 170 | 11.771 | 12.728 | +21.5293 | 0596-02-18 17:54:17 | C |
| R.M.Z.sep | 1000…1699 | 106 | 12.376 | 13.154 | +19.581 | 1692-02-23 11:28:27 | C |
| R.M.Z.sep | 1700…1899 | 36 | 13.336 | 14.109 | +20.3263 | 1787-02-15 13:31:08 | P |
| R.M.Z.sep | 1900…2100 | 31 | 12.977 | 13.538 | +17.9806 | 2093-11-01 03:21:13 | Q |
| R.M.Z.sep | ≥2101 | 125 | 12.895 | 13.568 | +20.59 | 2655-05-05 14:07:44 | C |
| R.M.V.y | All | 874,398 | 16.471 | 22.393 | +113.239 | -1990-01-06 23:51:32 | Q |
| R.M.V.y | <−1000 | 174,832 | 16.166 | 29.066 | +113.239 | -1990-01-06 23:51:32 | Q |
| R.M.V.y | −1000…−1 | 174,838 | 16.461 | 20.288 | +52.7863 | -0643-12-06 17:52:33 | P |
| R.M.V.y | 0…999 | 174,911 | 16.56 | 20.398 | +50.8745 | 0633-08-28 09:38:10 | Q |
| R.M.V.y | 1000…1699 | 122,409 | 16.612 | 20.416 | +50.1044 | 1024-02-19 22:35:46 | Q |
| R.M.V.y | 1700…1899 | 34,947 | 16.627 | 20.427 | +50.0263 | 1825-02-05 09:56:33 | Q |
| R.M.V.y | 1900…2100 | 35,140 | 16.583 | 20.392 | +50.0468 | 1945-04-11 13:31:18 | Q |
| R.M.V.y | ≥2101 | 157,321 | 16.554 | 20.45 | +51.0773 | 2317-11-17 23:56:30 | Q |
| R.M.V.x | All | 874,398 | 0.01648 | 28.282 | -1437.99 | -1952-02-02 06:45:04 | C |
| R.M.V.x | <−1000 | 174,832 | 0.082567 | 46.56 | -1437.99 | -1952-02-02 06:45:04 | C |
| R.M.V.x | −1000…−1 | 174,838 | -0.018397 | 20.841 | -501.141 | -0224-08-21 02:50:59 | C |
| R.M.V.x | 0…999 | 174,911 | 0.023396 | 21.397 | -517.738 | 0578-02-02 13:52:03 | C |
| R.M.V.x | 1000…1699 | 122,409 | 0.021818 | 21.747 | -528.311 | 1637-01-11 20:10:19 | C |
| R.M.V.x | 1700…1899 | 34,947 | 0.25782 | 21.904 | +388.209 | 1740-04-06 15:02:58 | C |
| R.M.V.x | 1900…2100 | 35,140 | -0.23859 | 21.668 | -457.994 | 2002-10-20 04:20:26 | Q |
| R.M.V.x | ≥2101 | 157,321 | -0.026684 | 21.577 | +448.823 | 2168-12-13 17:42:07 | C |
| R.M.V.sep | All | 874,398 | 22.216 | 25.875 | +114.399 | -1990-01-06 23:51:32 | Q |
| R.M.V.sep | <−1000 | 174,832 | 29.585 | 35.528 | +114.399 | -1990-01-06 23:51:32 | Q |
| R.M.V.sep | −1000…−1 | 174,838 | 20.239 | 22.684 | +53.1686 | -0643-12-06 17:52:33 | P |
| R.M.V.sep | 0…999 | 174,911 | 20.396 | 22.846 | +51.0877 | 0930-07-03 10:29:38 | C |
| R.M.V.sep | 1000…1699 | 122,409 | 20.432 | 22.878 | +50.6445 | 1098-08-06 10:45:16 | C |
| R.M.V.sep | 1700…1899 | 34,947 | 20.439 | 22.893 | +50.0286 | 1825-02-05 09:56:33 | Q |
| R.M.V.sep | 1900…2100 | 35,140 | 20.386 | 22.841 | +50.0568 | 1945-04-11 13:31:18 | Q |
| R.M.V.sep | ≥2101 | 157,321 | 20.443 | 22.935 | +52.4834 | 2317-11-18 14:45:01 | C |
| R.M.B.y | All | 898,747 | -23.893 | 28.553 | -108.568 | -1990-02-05 12:06:49 | Q |
| R.M.B.y | <−1000 | 179,790 | -23.557 | 33.829 | -108.568 | -1990-02-05 12:06:49 | Q |
| R.M.B.y | −1000…−1 | 179,720 | -23.871 | 26.965 | -57.6464 | -0607-11-29 00:21:28 | N |
| R.M.B.y | 0…999 | 179,760 | -23.989 | 27.082 | -54.7045 | 0430-07-21 13:14:54 | N |
| R.M.B.y | 1000…1699 | 125,800 | -24.039 | 27.108 | -54.2638 | 1324-01-06 00:52:19 | N |
| R.M.B.y | 1700…1899 | 35,974 | -24.034 | 27.102 | -53.3639 | 1864-07-18 10:57:46 | N |
| R.M.B.y | 1900…2100 | 36,106 | -24.059 | 27.111 | -54.4523 | 1906-05-10 08:55:12 | N |
| R.M.B.y | ≥2101 | 161,597 | -24.003 | 27.145 | -54.8812 | 2278-12-14 19:18:46 | N |
| R.M.B.x | All | 898,747 | -0.0095365 | 29.12 | +1546.09 | -1859-08-22 06:07:54 | Q |
| R.M.B.x | <−1000 | 179,790 | -0.020252 | 48.526 | +1546.09 | -1859-08-22 06:07:54 | Q |
| R.M.B.x | −1000…−1 | 179,720 | -0.037198 | 22.238 | +493.388 | -0195-05-02 11:56:36 | C |
| R.M.B.x | 0…999 | 179,760 | 0.035538 | 21.476 | +534.492 | 0541-02-06 14:59:17 | C |
| R.M.B.x | 1000…1699 | 125,800 | 0.0070185 | 21.392 | +452.428 | 1121-03-05 09:42:28 | P |
| R.M.B.x | 1700…1899 | 35,974 | 0.079728 | 21.792 | +479.103 | 1863-08-12 01:15:39 | P |
| R.M.B.x | 1900…2100 | 36,106 | -0.2445 | 21.36 | -420.117 | 1906-09-10 21:10:31 | P |
| R.M.B.x | ≥2101 | 161,597 | 0.0027463 | 21.663 | -531.644 | 2911-10-31 18:39:12 | P |
| R.M.B.sep | All | 898,747 | 28.552 | 31.302 | +108.654 | -1990-02-05 12:06:49 | Q |
| R.M.B.sep | <−1000 | 179,790 | 35.24 | 39.553 | +108.654 | -1990-02-05 12:06:49 | Q |
| R.M.B.sep | −1000…−1 | 179,720 | 26.813 | 28.816 | +57.647 | -0607-11-29 00:21:28 | N |
| R.M.B.sep | 0…999 | 179,760 | 26.862 | 28.851 | +54.7158 | 0430-07-21 13:14:54 | N |
| R.M.B.sep | 1000…1699 | 125,800 | 26.893 | 28.868 | +54.2871 | 1324-01-06 00:52:19 | N |
| R.M.B.sep | 1700…1899 | 35,974 | 26.891 | 28.867 | +53.6541 | 1827-12-20 01:15:40 | N |
| R.M.B.sep | 1900…2100 | 36,106 | 26.907 | 28.885 | +54.5125 | 1906-05-10 08:55:12 | N |
| R.M.B.sep | ≥2101 | 161,597 | 26.955 | 28.958 | +54.9621 | 2278-12-14 19:18:46 | N |
| R.M.D.y | All | 836 | -3.0383 | 14.329 | -68.5526 | -1970-08-10 14:31:41 | C |
| R.M.D.y | <−1000 | 183 | -5.1716 | 23.366 | -68.5526 | -1970-08-10 14:31:41 | C |
| R.M.D.y | −1000…−1 | 163 | -1.6439 | 10.64 | -23.0082 | -0646-11-27 22:29:05 | P |
| R.M.D.y | 0…999 | 161 | -2.6102 | 10.281 | -19.6371 | 0374-03-11 13:24:13 | P |
| R.M.D.y | 1000…1699 | 112 | -2.4623 | 9.6397 | -18.5115 | 1308-12-08 17:13:13 | P |
| R.M.D.y | 1700…1899 | 28 | -1.8278 | 11.82 | -17.4763 | 1790-05-30 08:55:23 | C |
| R.M.D.y | 1900…2100 | 34 | -0.71955 | 10.352 | +16.6185 | 1944-05-13 11:28:44 | C |
| R.M.D.y | ≥2101 | 155 | -3.5742 | 10.864 | -22.5425 | 2651-11-07 21:16:21 | C |
| R.M.D.x | All | 836 | 12.411 | 1737.8 | +40528.6 | -1836-11-20 09:02:38 | C |
| R.M.D.x | <−1000 | 183 | 190.94 | 3278.9 | +40528.6 | -1836-11-20 09:02:38 | C |
| R.M.D.x | −1000…−1 | 163 | -96.547 | 1206.6 | -12849.6 | -0634-12-09 17:50:11 | P |
| R.M.D.x | 0…999 | 161 | 21.901 | 567.55 | +2043.53 | 0263-04-27 07:03:55 | P |
| R.M.D.x | 1000…1699 | 112 | -103.33 | 625.38 | -3143.88 | 1443-03-21 12:33:58 | P |
| R.M.D.x | 1700…1899 | 28 | -5.8707 | 407.59 | -1028.27 | 1832-07-25 00:45:00 | P |
| R.M.D.x | 1900…2100 | 34 | 266.69 | 610.31 | +2533.72 | 1937-09-27 21:41:28 | P |
| R.M.D.x | ≥2101 | 155 | -62.496 | 1155.3 | -12512.8 | 2893-02-17 12:29:23 | P |
| R.M.D.sep | All | 836 | 16.051 | 19.04 | +71.0082 | -1970-08-10 14:31:41 | C |
| R.M.D.sep | <−1000 | 183 | 25.716 | 30.426 | +71.0082 | -1970-08-10 14:31:41 | C |
| R.M.D.sep | −1000…−1 | 163 | 13.791 | 14.767 | +23.7512 | -0646-11-27 22:29:05 | P |
| R.M.D.sep | 0…999 | 161 | 13.114 | 14.071 | +19.9346 | 0710-03-03 16:04:48 | C |
| R.M.D.sep | 1000…1699 | 112 | 13.052 | 13.974 | +18.5985 | 1139-01-08 18:22:12 | C |
| R.M.D.sep | 1700…1899 | 28 | 13.614 | 14.313 | +18.7302 | 1790-05-30 08:55:23 | C |
| R.M.D.sep | 1900…2100 | 34 | 12.479 | 13.454 | +18.6676 | 1979-12-20 20:09:59 | C |
| R.M.D.sep | ≥2101 | 155 | 13.455 | 14.479 | +22.7028 | 2651-11-07 21:16:21 | C |

</details>

<details><summary>H · Sun horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.S.y | All | 151,887 | 6.4666 | 11.652 | +33.5068 | -1822-01-14 11:00:00 | P |
| H.S.y | <−1000 | 30,382 | 6.4704 | 11.885 | +33.5068 | -1822-01-14 11:00:00 | P |
| H.S.y | −1000…−1 | 30,375 | 6.4725 | 11.915 | +31.1785 | -0166-02-08 03:00:00 | Q |
| H.S.y | 0…999 | 30,375 | 6.4651 | 11.503 | +30.424 | 0038-02-06 15:00:00 | C |
| H.S.y | 1000…1699 | 21,266 | 6.4675 | 11.465 | +27.7979 | 1098-02-13 00:00:00 | Q |
| H.S.y | 1700…1899 | 6,075 | 6.4492 | 11.383 | +25.388 | 1787-01-21 13:00:00 | C |
| H.S.y | 1900…2100 | 6,106 | 6.4492 | 11.375 | +25.8917 | 2038-11-24 12:00:00 | Q |
| H.S.y | ≥2101 | 27,308 | 6.4644 | 11.526 | +28.3894 | 2951-03-03 12:00:00 | Q |
| H.S.x | All | 151,887 | -0.046506 | 30.841 | -2550.1 | -0328-07-25 11:00:00 | C |
| H.S.x | <−1000 | 30,382 | -0.0077702 | 30.403 | -1869.81 | -1181-11-17 23:00:00 | P |
| H.S.x | −1000…−1 | 30,375 | -0.015549 | 33.898 | -2550.1 | -0328-07-25 11:00:00 | C |
| H.S.x | 0…999 | 30,375 | -0.12738 | 27.699 | -1053.45 | 0932-01-17 16:00:00 | P |
| H.S.x | 1000…1699 | 21,266 | 0.057666 | 25.495 | +984.915 | 1694-07-21 07:00:00 | C |
| H.S.x | 1700…1899 | 6,075 | 0.14289 | 37.207 | +1455.95 | 1817-11-22 15:00:00 | P |
| H.S.x | 1900…2100 | 6,106 | -0.254 | 34.189 | -1420.64 | 2094-11-19 15:00:00 | P |
| H.S.x | ≥2101 | 27,308 | -0.11094 | 32.48 | -1448.01 | 2125-11-22 15:00:00 | P |
| H.S.sep | All | 151,887 | 12.631 | 14.014 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.S.sep | <−1000 | 30,382 | 13.202 | 14.673 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.S.sep | −1000…−1 | 30,375 | 12.817 | 14.339 | +31.5897 | -0185-02-11 00:00:00 | P |
| H.S.sep | 0…999 | 30,375 | 12.38 | 13.714 | +31.2961 | 0038-02-06 15:00:00 | C |
| H.S.sep | 1000…1699 | 21,266 | 12.353 | 13.646 | +27.9606 | 1098-02-13 00:00:00 | Q |
| H.S.sep | 1700…1899 | 6,075 | 12.295 | 13.537 | +26.0227 | 1788-03-05 12:00:00 | C |
| H.S.sep | 1900…2100 | 6,106 | 12.295 | 13.532 | +26.4281 | 2075-11-07 08:00:00 | P |
| H.S.sep | ≥2101 | 27,308 | 12.435 | 13.719 | +28.9393 | 2968-11-05 08:00:00 | P |
| H.S.H.y | All | 3,937 | 8.7564 | 13.359 | +31.4214 | -1953-07-21 02:00:00 | C |
| H.S.H.y | <−1000 | 786 | 8.6888 | 13.549 | +31.4214 | -1953-07-21 02:00:00 | C |
| H.S.H.y | −1000…−1 | 822 | 8.8467 | 13.77 | +31.1785 | -0166-02-08 03:00:00 | Q |
| H.S.H.y | 0…999 | 802 | 8.649 | 13.207 | +28.3249 | 0317-03-01 15:00:00 | C |
| H.S.H.y | 1000…1699 | 579 | 8.8124 | 13.066 | +25.9975 | 1284-09-29 13:00:00 | C |
| H.S.H.y | 1700…1899 | 137 | 9.5207 | 13.881 | +24.6807 | 1731-03-31 13:00:00 | C |
| H.S.H.y | 1900…2100 | 150 | 8.7973 | 12.732 | +24.7791 | 1963-10-19 01:00:00 | C |
| H.S.H.y | ≥2101 | 661 | 8.6377 | 13.075 | +26.5779 | 2858-11-10 01:00:00 | C |
| H.S.H.x | All | 3,937 | -0.092803 | 6.9124 | -20.9683 | -1988-06-30 13:00:00 | C |
| H.S.H.x | <−1000 | 786 | 0.0025587 | 7.9975 | -20.9683 | -1988-06-30 13:00:00 | C |
| H.S.H.x | −1000…−1 | 822 | -0.17972 | 6.8412 | -18.0083 | -0296-02-21 09:00:00 | N |
| H.S.H.x | 0…999 | 802 | -0.24733 | 6.2462 | -15.5454 | 0766-07-02 03:00:00 | N |
| H.S.H.x | 1000…1699 | 579 | 0.19809 | 6.8389 | -15.1624 | 1677-02-02 15:00:00 | N |
| H.S.H.x | 1700…1899 | 137 | -0.73656 | 6.0733 | -13.0241 | 1734-02-09 15:00:00 | N |
| H.S.H.x | 1900…2100 | 150 | 0.51435 | 6.3712 | +15.0081 | 2074-12-14 06:00:00 | N |
| H.S.H.x | ≥2101 | 661 | -0.16977 | 6.7212 | -15.0817 | 2762-12-06 09:00:00 | S |
| H.S.H.sep | All | 3,937 | 13.316 | 15.041 | +31.48 | -1953-07-21 02:00:00 | C |
| H.S.H.sep | <−1000 | 786 | 13.998 | 15.732 | +31.48 | -1953-07-21 02:00:00 | C |
| H.S.H.sep | −1000…−1 | 822 | 13.567 | 15.375 | +31.1785 | -0166-02-08 03:00:00 | Q |
| H.S.H.sep | 0…999 | 802 | 12.897 | 14.609 | +28.9283 | 0317-03-01 15:00:00 | C |
| H.S.H.sep | 1000…1699 | 579 | 13.154 | 14.747 | +27.0778 | 1284-09-29 13:00:00 | C |
| H.S.H.sep | 1700…1899 | 137 | 13.255 | 15.151 | +25.3955 | 1732-08-15 21:00:00 | P |
| H.S.H.sep | 1900…2100 | 150 | 12.566 | 14.236 | +25.7827 | 1963-10-19 01:00:00 | C |
| H.S.H.sep | ≥2101 | 661 | 13.027 | 14.701 | +26.9516 | 2149-11-02 01:00:00 | C |
| H.S.Z.y | All | 180 | -0.20182 | 8.9593 | +21.9042 | -0297-07-29 11:00:00 | C |
| H.S.Z.y | <−1000 | 21 | -1.1487 | 10.264 | +17.949 | -1544-07-31 17:00:00 | C |
| H.S.Z.y | −1000…−1 | 23 | 1.7669 | 10.687 | +21.9042 | -0297-07-29 11:00:00 | C |
| H.S.Z.y | 0…999 | 24 | 0.24082 | 7.8689 | +12.4069 | 0375-07-24 09:00:00 | C |
| H.S.Z.y | 1000…1699 | 25 | -0.29784 | 8.3005 | -14.0814 | 1535-05-22 07:00:00 | C |
| H.S.Z.y | 1700…1899 | 14 | -0.77462 | 7.6256 | +14.8539 | 1843-05-22 07:00:00 | C |
| H.S.Z.y | 1900…2100 | 13 | -0.6515 | 8.4773 | +13.8689 | 2002-07-22 07:00:00 | C |
| H.S.Z.y | ≥2101 | 60 | -0.53104 | 8.8057 | +17.0509 | 2895-07-20 07:00:00 | C |
| H.S.Z.x | All | 180 | -1.3479 | 528.96 | -2550.1 | -0328-07-25 11:00:00 | C |
| H.S.Z.x | <−1000 | 21 | -35.38 | 579.74 | -1869.81 | -1181-11-17 23:00:00 | P |
| H.S.Z.x | −1000…−1 | 23 | -79.862 | 785.17 | -2550.1 | -0328-07-25 11:00:00 | C |
| H.S.Z.x | 0…999 | 24 | 6.2331 | 369.33 | -1053.45 | 0932-01-17 16:00:00 | P |
| H.S.Z.x | 1000…1699 | 25 | 48.961 | 377.65 | +984.915 | 1694-07-21 07:00:00 | C |
| H.S.Z.x | 1700…1899 | 14 | 129.36 | 615.39 | +1455.95 | 1817-11-22 15:00:00 | P |
| H.S.Z.x | 1900…2100 | 13 | -15.595 | 541.02 | -1420.64 | 2094-11-19 15:00:00 | P |
| H.S.Z.x | ≥2101 | 60 | -10.746 | 468.7 | -1448.01 | 2125-11-22 15:00:00 | P |
| H.S.Z.sep | All | 180 | 11.754 | 12.34 | +22.8309 | -0297-07-29 11:00:00 | C |
| H.S.Z.sep | <−1000 | 21 | 12.84 | 13.864 | +21.2472 | -1932-01-19 04:00:00 | P |
| H.S.Z.sep | −1000…−1 | 23 | 12.138 | 13.248 | +22.8309 | -0297-07-29 11:00:00 | C |
| H.S.Z.sep | 0…999 | 24 | 10.749 | 11.152 | +17.4775 | 0932-01-17 16:00:00 | P |
| H.S.Z.sep | 1000…1699 | 25 | 11.626 | 11.968 | +16.2582 | 1694-07-21 07:00:00 | C |
| H.S.Z.sep | 1700…1899 | 14 | 11.137 | 11.396 | +16.5731 | 1787-07-29 07:00:00 | C |
| H.S.Z.sep | 1900…2100 | 13 | 12.105 | 12.464 | +17.3632 | 2094-11-19 15:00:00 | P |
| H.S.Z.sep | ≥2101 | 60 | 11.751 | 12.201 | +20.9291 | 2987-11-18 15:00:00 | P |
| H.S.V.y | All | 73,865 | 6.1354 | 11.422 | +32.5364 | -1954-08-09 01:00:00 | C |
| H.S.V.y | <−1000 | 14,783 | 5.5549 | 11.307 | +32.5364 | -1954-08-09 01:00:00 | C |
| H.S.V.y | −1000…−1 | 14,758 | 6.0523 | 11.614 | +30.5129 | -0185-02-11 00:00:00 | P |
| H.S.V.y | 0…999 | 14,755 | 6.2986 | 11.364 | +30.424 | 0038-02-06 15:00:00 | C |
| H.S.V.y | 1000…1699 | 10,350 | 6.3521 | 11.357 | +27.3666 | 1173-02-14 13:00:00 | C |
| H.S.V.y | 1700…1899 | 2,970 | 6.3757 | 11.281 | +25.0701 | 1788-03-05 12:00:00 | C |
| H.S.V.y | 1900…2100 | 2,959 | 6.3538 | 11.328 | +25.8917 | 2038-11-24 12:00:00 | Q |
| H.S.V.y | ≥2101 | 13,290 | 6.4211 | 11.5 | +28.3894 | 2951-03-03 12:00:00 | Q |
| H.S.V.x | All | 73,865 | 0.033542 | 23.184 | +520.886 | -1879-07-15 19:00:00 | C |
| H.S.V.x | <−1000 | 14,783 | -0.10203 | 24.01 | +520.886 | -1879-07-15 19:00:00 | C |
| H.S.V.x | −1000…−1 | 14,758 | 0.22683 | 23.089 | -485.597 | -0688-01-10 21:00:00 | P |
| H.S.V.x | 0…999 | 14,755 | 0.10587 | 21.289 | -383.151 | 0343-11-12 17:00:00 | P |
| H.S.V.x | 1000…1699 | 10,350 | 0.048199 | 21.706 | -371.163 | 1510-08-01 07:00:00 | C |
| H.S.V.x | 1700…1899 | 2,970 | 0.0075406 | 22.289 | +322.361 | 1878-07-12 07:00:00 | C |
| H.S.V.x | 1900…2100 | 2,959 | -0.35842 | 25.212 | -412.748 | 2001-11-12 15:00:00 | P |
| H.S.V.x | ≥2101 | 13,290 | -0.028921 | 25.127 | +456.024 | 2557-12-02 15:00:00 | P |
| H.S.V.sep | All | 73,865 | 12.477 | 13.822 | +32.5972 | -1954-08-09 01:00:00 | C |
| H.S.V.sep | <−1000 | 14,783 | 12.773 | 14.192 | +32.5972 | -1954-08-09 01:00:00 | C |
| H.S.V.sep | −1000…−1 | 14,758 | 12.604 | 14.078 | +31.5897 | -0185-02-11 00:00:00 | P |
| H.S.V.sep | 0…999 | 14,755 | 12.303 | 13.601 | +31.2961 | 0038-02-06 15:00:00 | C |
| H.S.V.sep | 1000…1699 | 10,350 | 12.295 | 13.555 | +27.7055 | 1173-02-14 13:00:00 | C |
| H.S.V.sep | 1700…1899 | 2,970 | 12.277 | 13.48 | +26.0227 | 1788-03-05 12:00:00 | C |
| H.S.V.sep | 1900…2100 | 2,959 | 12.278 | 13.496 | +25.9892 | 2038-11-24 12:00:00 | Q |
| H.S.V.sep | ≥2101 | 13,290 | 12.433 | 13.716 | +28.8161 | 2950-10-05 02:00:00 | C |
| H.S.B.y | All | 73,797 | 6.7015 | 11.792 | +33.5068 | -1822-01-14 11:00:00 | P |
| H.S.B.y | <−1000 | 14,769 | 7.2897 | 12.352 | +33.5068 | -1822-01-14 11:00:00 | P |
| H.S.B.y | −1000…−1 | 14,747 | 6.778 | 12.106 | +30.9287 | -0018-02-12 17:00:00 | C |
| H.S.B.y | 0…999 | 14,766 | 6.5367 | 11.552 | +29.5682 | 0002-02-06 01:00:00 | P |
| H.S.B.y | 1000…1699 | 10,303 | 6.474 | 11.485 | +27.7979 | 1098-02-13 00:00:00 | Q |
| H.S.B.y | 1700…1899 | 2,951 | 6.4181 | 11.374 | +25.388 | 1787-01-21 13:00:00 | C |
| H.S.B.y | 1900…2100 | 2,981 | 6.46 | 11.363 | +25.7619 | 2075-11-07 08:00:00 | P |
| H.S.B.y | ≥2101 | 13,280 | 6.4395 | 11.483 | +28.2341 | 2951-11-18 01:00:00 | C |
| H.S.B.x | All | 73,797 | -0.090893 | 22.262 | -457.242 | -1862-06-02 15:00:00 | P |
| H.S.B.x | <−1000 | 14,769 | 0.010597 | 24.532 | -457.242 | -1862-06-02 15:00:00 | P |
| H.S.B.x | −1000…−1 | 14,747 | -0.10547 | 22.785 | +425.147 | -0276-08-03 07:00:00 | P |
| H.S.B.x | 0…999 | 14,766 | -0.12598 | 21.255 | -349.816 | 0058-07-07 06:00:00 | P |
| H.S.B.x | 1000…1699 | 10,303 | -0.02405 | 20.449 | +341.447 | 1397-12-02 19:00:00 | C |
| H.S.B.x | 1700…1899 | 2,951 | -0.43363 | 22.93 | +349.328 | 1863-01-09 19:00:00 | C |
| H.S.B.x | 1900…2100 | 2,981 | -0.12952 | 20.786 | +241.114 | 2046-12-30 19:00:00 | C |
| H.S.B.x | ≥2101 | 13,280 | -0.1156 | 21.624 | -376.016 | 2448-01-07 19:00:00 | C |
| H.S.B.sep | All | 73,797 | 12.752 | 14.154 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.S.B.sep | <−1000 | 14,769 | 13.592 | 15.087 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.S.B.sep | −1000…−1 | 14,747 | 12.992 | 14.542 | +31.5233 | -0204-01-28 17:00:00 | C |
| H.S.B.sep | 0…999 | 14,766 | 12.432 | 13.783 | +30.262 | 0002-02-06 01:00:00 | P |
| H.S.B.sep | 1000…1699 | 10,303 | 12.368 | 13.679 | +27.9606 | 1098-02-13 00:00:00 | Q |
| H.S.B.sep | 1700…1899 | 2,951 | 12.276 | 13.527 | +25.7215 | 1787-01-21 13:00:00 | C |
| H.S.B.sep | 1900…2100 | 2,981 | 12.301 | 13.537 | +26.4281 | 2075-11-07 08:00:00 | P |
| H.S.B.sep | ≥2101 | 13,280 | 12.412 | 13.681 | +28.9393 | 2968-11-05 08:00:00 | P |
| H.S.D.y | All | 108 | 0.063202 | 8.6837 | +22.0246 | -1858-07-21 15:00:00 | P |
| H.S.D.y | <−1000 | 23 | -0.084724 | 9.5374 | +22.0246 | -1858-07-21 15:00:00 | P |
| H.S.D.y | −1000…−1 | 25 | 0.63066 | 7.8061 | +16.6567 | -0764-07-29 09:00:00 | P |
| H.S.D.y | 0…999 | 28 | -0.78719 | 8.0022 | -15.3068 | 0819-05-22 04:00:00 | P |
| H.S.D.y | 1000…1699 | 9 | -0.44541 | 9.1121 | -13.2788 | 1211-11-18 19:00:00 | C |
| H.S.D.y | 1700…1899 | 3 | 3.2283 | 9.0523 | +10.6748 | 1771-05-20 03:00:00 | P |
| H.S.D.y | 1900…2100 | 3 | 3.2081 | 8.9133 | +14.8085 | 1956-01-17 19:00:00 | C |
| H.S.D.y | ≥2101 | 17 | -0.014778 | 9.4055 | +15.0607 | 2572-01-17 19:00:00 | C |
| H.S.D.x | All | 108 | -20.607 | 404.19 | +1299.49 | -0313-05-19 07:00:00 | P |
| H.S.D.x | <−1000 | 23 | 80.728 | 393.64 | +853.462 | -1675-07-31 14:00:00 | P |
| H.S.D.x | −1000…−1 | 25 | -11.197 | 454.43 | +1299.49 | -0313-05-19 07:00:00 | P |
| H.S.D.x | 0…999 | 28 | -125.8 | 487.03 | -996.361 | 0231-11-23 21:00:00 | C |
| H.S.D.x | 1000…1699 | 9 | -40.385 | 340.88 | +576.04 | 1180-11-15 19:00:00 | C |
| H.S.D.x | 1700…1899 | 3 | 138.38 | 159.06 | +196.4 | 1710-01-21 19:00:00 | C |
| H.S.D.x | 1900…2100 | 3 | 7.1124 | 229.1 | -315.083 | 1925-01-14 19:00:00 | C |
| H.S.D.x | ≥2101 | 17 | -20.771 | 242.13 | -388.052 | 2541-01-14 19:00:00 | C |
| H.S.D.sep | All | 108 | 11.468 | 12.179 | +22.026 | -1858-07-21 15:00:00 | P |
| H.S.D.sep | <−1000 | 23 | 11.557 | 12.715 | +22.026 | -1858-07-21 15:00:00 | P |
| H.S.D.sep | −1000…−1 | 25 | 10.987 | 12.114 | +19.5021 | -0521-07-20 08:00:00 | P |
| H.S.D.sep | 0…999 | 28 | 11.992 | 12.404 | +18.0864 | 0055-01-25 22:00:00 | C |
| H.S.D.sep | 1000…1699 | 9 | 11.201 | 11.646 | +15.2579 | 1211-11-18 19:00:00 | C |
| H.S.D.sep | 1700…1899 | 3 | 10.446 | 10.571 | +12.5714 | 1771-05-20 03:00:00 | P |
| H.S.D.sep | 1900…2100 | 3 | 11.047 | 11.519 | +15.4065 | 1956-01-17 19:00:00 | C |
| H.S.D.sep | ≥2101 | 17 | 11.591 | 11.808 | +15.0664 | 2572-01-17 19:00:00 | C |

</details>

<details><summary>U · Sun horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| U.S.y | All | 151,887 | 6.4823 | 33.182 | +201.746 | 2997-02-04 16:00:00 | C |
| U.S.y | <−1000 | 30,382 | 6.4716 | 19.559 | +53.5381 | -1991-08-27 10:00:00 | P |
| U.S.y | −1000…−1 | 30,375 | 6.4732 | 13.614 | +37.5357 | -0595-03-21 19:00:00 | C |
| U.S.y | 0…999 | 30,375 | 6.4657 | 12.634 | +36.083 | 0168-02-27 17:00:00 | C |
| U.S.y | 1000…1699 | 21,266 | 6.473 | 11.758 | +30.4121 | 1294-04-28 12:00:00 | Q |
| U.S.y | 1700…1899 | 6,075 | 6.4487 | 11.383 | +25.1975 | 1787-01-21 13:00:00 | C |
| U.S.y | 1900…2100 | 6,106 | 6.4508 | 11.384 | +27.9981 | 2086-02-05 21:00:00 | P |
| U.S.y | ≥2101 | 27,308 | 6.5447 | 71.758 | +201.746 | 2997-02-04 16:00:00 | C |
| U.S.x | All | 151,887 | 0.44038 | 102.3 | -11954.3 | 2741-11-23 15:00:00 | P |
| U.S.x | <−1000 | 30,382 | 0.20177 | 54.114 | +2612.44 | -1914-05-24 19:00:00 | C |
| U.S.x | −1000…−1 | 30,375 | 0.01221 | 38.512 | -2849.16 | -0328-07-25 11:00:00 | C |
| U.S.x | 0…999 | 30,375 | -0.057035 | 30.715 | -1066.56 | 0391-01-23 21:00:00 | C |
| U.S.x | 1000…1699 | 21,266 | -0.11676 | 26.731 | +963.558 | 1694-07-21 07:00:00 | C |
| U.S.x | 1700…1899 | 6,075 | 0.1434 | 37.288 | +1476.01 | 1817-11-22 15:00:00 | P |
| U.S.x | 1900…2100 | 6,106 | -0.20896 | 32.016 | -1096.72 | 2094-11-19 15:00:00 | P |
| U.S.x | ≥2101 | 27,308 | 2.3805 | 226.17 | -11954.3 | 2741-11-23 15:00:00 | P |
| U.S.sep | All | 151,887 | 26.177 | 41.468 | +202.112 | 2997-02-04 16:00:00 | C |
| U.S.sep | <−1000 | 30,382 | 21.874 | 24.444 | +54.3684 | -1991-08-27 10:00:00 | P |
| U.S.sep | −1000…−1 | 30,375 | 14.569 | 16.566 | +38.5851 | -0910-01-25 18:00:00 | C |
| U.S.sep | 0…999 | 30,375 | 13.469 | 15.203 | +36.6535 | 0131-02-14 15:00:00 | C |
| U.S.sep | 1000…1699 | 21,266 | 12.604 | 14.031 | +31.0575 | 1349-11-11 01:00:00 | C |
| U.S.sep | 1700…1899 | 6,075 | 12.296 | 13.537 | +25.842 | 1788-03-05 12:00:00 | C |
| U.S.sep | 1900…2100 | 6,106 | 12.288 | 13.547 | +28.9173 | 2086-02-05 21:00:00 | P |
| U.S.sep | ≥2101 | 27,308 | 74.776 | 90.012 | +202.112 | 2997-02-04 16:00:00 | C |
| U.S.H.y | All | 3,937 | 9.4655 | 35.039 | +195.168 | 2997-09-12 21:00:00 | P |
| U.S.H.y | <−1000 | 786 | 8.6379 | 22.059 | +52.2533 | -1954-11-11 10:00:00 | P |
| U.S.H.y | −1000…−1 | 822 | 8.9623 | 15.578 | +36.3059 | -0781-03-06 19:00:00 | C |
| U.S.H.y | 0…999 | 802 | 8.6158 | 14.253 | +35.3889 | 0317-03-01 15:00:00 | C |
| U.S.H.y | 1000…1699 | 579 | 8.7663 | 13.33 | +28.5264 | 1405-09-04 01:00:00 | C |
| U.S.H.y | 1700…1899 | 137 | 9.5059 | 13.87 | +24.5837 | 1731-03-31 13:00:00 | C |
| U.S.H.y | 1900…2100 | 150 | 8.7841 | 12.841 | +27.2651 | 2087-01-17 22:00:00 | P |
| U.S.H.y | ≥2101 | 661 | 12.865 | 77.153 | +195.168 | 2997-09-12 21:00:00 | P |
| U.S.H.x | All | 3,937 | 0.043613 | 21.921 | -161.324 | 2957-01-14 06:00:00 | N |
| U.S.H.x | <−1000 | 786 | -0.58743 | 12.853 | -37.3956 | -1918-02-02 18:00:00 | N |
| U.S.H.x | −1000…−1 | 822 | -0.32582 | 8.092 | -25.4041 | -0965-01-11 21:00:00 | N |
| U.S.H.x | 0…999 | 802 | -0.20553 | 6.9523 | -19.9609 | 0352-09-15 18:00:00 | N |
| U.S.H.x | 1000…1699 | 579 | 0.046421 | 7.1355 | +18.3363 | 1200-10-31 15:00:00 | N |
| U.S.H.x | 1700…1899 | 137 | -0.73934 | 6.0757 | -12.9634 | 1734-02-09 15:00:00 | N |
| U.S.H.x | 1900…2100 | 150 | 0.51358 | 6.3738 | -15.5493 | 2066-07-26 18:00:00 | N |
| U.S.H.x | ≥2101 | 661 | 1.6089 | 49.639 | -161.324 | 2957-01-14 06:00:00 | N |
| U.S.H.sep | All | 3,937 | 26.375 | 41.328 | +197.585 | 2980-01-16 22:00:00 | P |
| U.S.H.sep | <−1000 | 786 | 22.818 | 25.529 | +52.2613 | -1954-11-11 10:00:00 | P |
| U.S.H.sep | −1000…−1 | 822 | 15.431 | 17.553 | +37.4004 | -0762-01-15 04:00:00 | P |
| U.S.H.sep | 0…999 | 802 | 13.899 | 15.858 | +35.8304 | 0317-03-01 15:00:00 | C |
| U.S.H.sep | 1000…1699 | 579 | 13.429 | 15.119 | +30.3596 | 1183-10-21 09:00:00 | P |
| U.S.H.sep | 1700…1899 | 137 | 13.249 | 15.142 | +25.2994 | 1732-08-15 21:00:00 | P |
| U.S.H.sep | 1900…2100 | 150 | 12.681 | 14.335 | +27.6379 | 2087-01-17 22:00:00 | P |
| U.S.H.sep | ≥2101 | 661 | 76.519 | 91.737 | +197.585 | 2980-01-16 22:00:00 | P |
| U.S.Z.y | All | 180 | 1.3822 | 39.24 | -160.989 | 2957-07-25 07:00:00 | C |
| U.S.Z.y | <−1000 | 21 | 0.087245 | 18.037 | +33.691 | -1932-01-19 04:00:00 | P |
| U.S.Z.y | −1000…−1 | 23 | 1.4227 | 11.607 | -24.4504 | -0948-03-21 00:00:00 | Q |
| U.S.Z.y | 0…999 | 24 | 0.26017 | 8.2928 | +18.399 | 0375-07-24 09:00:00 | C |
| U.S.Z.y | 1000…1699 | 25 | 1.5155 | 8.8117 | +18.9287 | 1258-05-23 07:00:00 | C |
| U.S.Z.y | 1700…1899 | 14 | -0.81162 | 7.6409 | +14.7767 | 1843-05-22 07:00:00 | C |
| U.S.Z.y | 1900…2100 | 13 | -0.20731 | 8.2117 | +13.8703 | 2002-07-22 07:00:00 | C |
| U.S.Z.y | ≥2101 | 60 | 3.0694 | 66.074 | -160.989 | 2957-07-25 07:00:00 | C |
| U.S.Z.x | All | 180 | 79.092 | 1844.3 | -11954.3 | 2741-11-23 15:00:00 | P |
| U.S.Z.x | <−1000 | 21 | 111.68 | 866.59 | +2612.44 | -1914-05-24 19:00:00 | C |
| U.S.Z.x | −1000…−1 | 23 | 16.338 | 826.1 | -2849.16 | -0328-07-25 11:00:00 | C |
| U.S.Z.x | 0…999 | 24 | 66.087 | 407.21 | -932.861 | 0932-01-17 16:00:00 | P |
| U.S.Z.x | 1000…1699 | 25 | 19.502 | 394.7 | +963.558 | 1694-07-21 07:00:00 | C |
| U.S.Z.x | 1700…1899 | 14 | 131.43 | 617.67 | +1476.01 | 1817-11-22 15:00:00 | P |
| U.S.Z.x | 1900…2100 | 13 | 0.79185 | 479.83 | -1096.72 | 2094-11-19 15:00:00 | P |
| U.S.Z.x | ≥2101 | 60 | 126.53 | 3067.5 | -11954.3 | 2741-11-23 15:00:00 | P |
| U.S.Z.sep | All | 180 | 34.179 | 52.88 | +173.891 | 2982-05-15 07:00:00 | C |
| U.S.Z.sep | <−1000 | 21 | 21.544 | 24.153 | +39.9107 | -1914-05-24 19:00:00 | C |
| U.S.Z.sep | −1000…−1 | 23 | 13.87 | 15.213 | +24.5306 | -0948-03-21 00:00:00 | Q |
| U.S.Z.sep | 0…999 | 24 | 11.442 | 12.459 | +21.6663 | 0278-05-28 09:00:00 | C |
| U.S.Z.sep | 1000…1699 | 25 | 11.905 | 12.716 | +20.1519 | 1258-05-23 07:00:00 | C |
| U.S.Z.sep | 1700…1899 | 14 | 11.172 | 11.411 | +16.3973 | 1787-07-29 07:00:00 | C |
| U.S.Z.sep | 1900…2100 | 13 | 11.752 | 11.916 | +15.198 | 1909-07-15 07:00:00 | C |
| U.S.Z.sep | ≥2101 | 60 | 74.989 | 88.913 | +173.891 | 2982-05-15 07:00:00 | C |
| U.S.V.y | All | 73,865 | 5.9857 | 32.951 | +199.517 | 2996-01-10 21:00:00 | Q |
| U.S.V.y | <−1000 | 14,783 | 5.5439 | 19.084 | +53.0277 | -1953-01-13 08:00:00 | P |
| U.S.V.y | −1000…−1 | 14,758 | 6.0374 | 13.293 | +37.2662 | -0874-02-27 19:00:00 | C |
| U.S.V.y | 0…999 | 14,755 | 6.3076 | 12.487 | +35.9289 | 0131-02-14 15:00:00 | C |
| U.S.V.y | 1000…1699 | 10,350 | 6.421 | 11.759 | +30.4121 | 1294-04-28 12:00:00 | Q |
| U.S.V.y | 1700…1899 | 2,970 | 6.3772 | 11.284 | +25.1236 | 1832-11-17 09:00:00 | P |
| U.S.V.y | 1900…2100 | 2,959 | 6.3487 | 11.307 | +27.9981 | 2086-02-05 21:00:00 | P |
| U.S.V.y | ≥2101 | 13,290 | 5.5552 | 71.382 | +199.517 | 2996-01-10 21:00:00 | Q |
| U.S.V.x | All | 73,865 | 0.027623 | 83.214 | -4143.19 | 2865-12-02 15:00:00 | P |
| U.S.V.x | <−1000 | 14,783 | -0.061556 | 41.751 | +986.179 | -1879-07-15 19:00:00 | C |
| U.S.V.x | −1000…−1 | 14,758 | 0.17979 | 27.16 | -667.601 | -0688-01-10 21:00:00 | P |
| U.S.V.x | 0…999 | 14,755 | 0.088586 | 23.372 | -473.381 | 0074-01-06 18:00:00 | P |
| U.S.V.x | 1000…1699 | 10,350 | -0.090008 | 22.643 | -378.383 | 1385-11-11 15:00:00 | P |
| U.S.V.x | 1700…1899 | 2,970 | 0.0069661 | 22.279 | +320.061 | 1878-07-12 07:00:00 | C |
| U.S.V.x | 1900…2100 | 2,959 | -0.33884 | 24.927 | -412.723 | 2001-11-12 15:00:00 | P |
| U.S.V.x | ≥2101 | 13,290 | 0.067976 | 185.67 | -4143.19 | 2865-12-02 15:00:00 | P |
| U.S.V.sep | All | 73,865 | 25.946 | 41.257 | +200.806 | 2998-02-14 12:00:00 | N |
| U.S.V.sep | <−1000 | 14,783 | 21.407 | 24.007 | +53.7422 | -1954-08-09 01:00:00 | C |
| U.S.V.sep | −1000…−1 | 14,758 | 14.302 | 16.279 | +38.5851 | -0910-01-25 18:00:00 | C |
| U.S.V.sep | 0…999 | 14,755 | 13.371 | 15.076 | +36.6535 | 0131-02-14 15:00:00 | C |
| U.S.V.sep | 1000…1699 | 10,350 | 12.611 | 14.049 | +30.9021 | 1257-10-15 02:00:00 | C |
| U.S.V.sep | 1700…1899 | 2,970 | 12.28 | 13.482 | +25.842 | 1788-03-05 12:00:00 | C |
| U.S.V.sep | 1900…2100 | 2,959 | 12.265 | 13.496 | +28.9173 | 2086-02-05 21:00:00 | P |
| U.S.V.sep | ≥2101 | 13,290 | 74.373 | 89.655 | +200.806 | 2998-02-14 12:00:00 | N |
| U.S.B.y | All | 73,797 | 6.826 | 33.292 | +201.746 | 2997-02-04 16:00:00 | C |
| U.S.B.y | <−1000 | 14,769 | 7.305 | 19.89 | +53.5381 | -1991-08-27 10:00:00 | P |
| U.S.B.y | −1000…−1 | 14,747 | 6.7885 | 13.823 | +37.5357 | -0595-03-21 19:00:00 | C |
| U.S.B.y | 0…999 | 14,766 | 6.5285 | 12.697 | +36.083 | 0168-02-27 17:00:00 | C |
| U.S.B.y | 1000…1699 | 10,303 | 6.411 | 11.671 | +30.2196 | 1349-11-11 01:00:00 | C |
| U.S.B.y | 1700…1899 | 2,951 | 6.4166 | 11.372 | +25.1975 | 1787-01-21 13:00:00 | C |
| U.S.B.y | 1900…2100 | 2,981 | 6.4671 | 11.397 | +27.083 | 2084-03-05 00:00:00 | Q |
| U.S.B.y | ≥2101 | 13,280 | 7.159 | 71.861 | +201.746 | 2997-02-04 16:00:00 | C |
| U.S.B.x | All | 73,797 | 0.35811 | 68.846 | +3220.31 | 2756-01-08 19:00:00 | C |
| U.S.B.x | <−1000 | 14,769 | 0.045062 | 42.34 | -928.128 | -1862-06-02 15:00:00 | P |
| U.S.B.x | −1000…−1 | 14,747 | -0.1127 | 26.775 | -480.423 | -0707-01-28 01:00:00 | C |
| U.S.B.x | 0…999 | 14,766 | -0.14878 | 23.766 | +468.54 | 0091-08-03 06:00:00 | P |
| U.S.B.x | 1000…1699 | 10,303 | -0.15227 | 21.134 | -363.669 | 1366-11-30 19:00:00 | C |
| U.S.B.x | 1700…1899 | 2,951 | -0.44044 | 22.925 | +347.699 | 1863-01-09 19:00:00 | C |
| U.S.B.x | 1900…2100 | 2,981 | -0.12831 | 20.585 | +257.483 | 2046-12-30 19:00:00 | C |
| U.S.B.x | ≥2101 | 13,280 | 2.4753 | 149.54 | +3220.31 | 2756-01-08 19:00:00 | C |
| U.S.B.sep | All | 73,797 | 26.377 | 41.649 | +202.112 | 2997-02-04 16:00:00 | C |
| U.S.B.sep | <−1000 | 14,769 | 22.292 | 24.816 | +54.3684 | -1991-08-27 10:00:00 | P |
| U.S.B.sep | −1000…−1 | 14,747 | 14.793 | 16.796 | +38.057 | -0873-02-08 20:00:00 | C |
| U.S.B.sep | 0…999 | 14,766 | 13.547 | 15.298 | +36.3619 | 0168-02-27 17:00:00 | C |
| U.S.B.sep | 1000…1699 | 10,303 | 12.552 | 13.953 | +31.0575 | 1349-11-11 01:00:00 | C |
| U.S.B.sep | 1700…1899 | 2,951 | 12.276 | 13.524 | +25.5299 | 1787-01-21 13:00:00 | C |
| U.S.B.sep | 1900…2100 | 2,981 | 12.295 | 13.566 | +28.2536 | 2085-09-01 14:00:00 | C |
| U.S.B.sep | ≥2101 | 13,280 | 75.072 | 90.267 | +202.112 | 2997-02-04 16:00:00 | C |
| U.S.D.y | All | 108 | 11.104 | 35.366 | +178.141 | 2942-01-22 19:00:00 | C |
| U.S.D.y | <−1000 | 23 | -0.60931 | 16.381 | +34.6998 | -1858-07-21 15:00:00 | P |
| U.S.D.y | −1000…−1 | 25 | 0.53434 | 9.0166 | +24.2449 | -0764-07-29 09:00:00 | P |
| U.S.D.y | 0…999 | 28 | 0.47706 | 9.1694 | +18.7086 | 0391-01-23 21:00:00 | C |
| U.S.D.y | 1000…1699 | 9 | 3.5828 | 9.7136 | +19.1978 | 1273-11-22 19:00:00 | C |
| U.S.D.y | 1700…1899 | 3 | 3.117 | 8.9513 | +10.4915 | 1771-05-20 03:00:00 | P |
| U.S.D.y | 1900…2100 | 3 | 3.2149 | 8.9256 | +14.8303 | 1956-01-17 19:00:00 | C |
| U.S.D.y | ≥2101 | 17 | 66.784 | 85.128 | +178.141 | 2942-01-22 19:00:00 | C |
| U.S.D.x | All | 108 | 222.33 | 1028 | +4702.69 | 2849-01-14 19:00:00 | C |
| U.S.D.x | <−1000 | 23 | 195.27 | 951.51 | +2138.7 | -1530-09-23 15:00:00 | Q |
| U.S.D.x | −1000…−1 | 25 | -29.14 | 560.12 | +1172.11 | -0313-05-19 07:00:00 | P |
| U.S.D.x | 0…999 | 28 | -80.855 | 542.41 | -1066.56 | 0391-01-23 21:00:00 | C |
| U.S.D.x | 1000…1699 | 9 | -55.232 | 389.11 | +850.222 | 1180-11-15 19:00:00 | C |
| U.S.D.x | 1700…1899 | 3 | 137.17 | 158.16 | +195.834 | 1710-01-21 19:00:00 | C |
| U.S.D.x | 1900…2100 | 3 | 7.294 | 229.23 | -315.11 | 1925-01-14 19:00:00 | C |
| U.S.D.x | ≥2101 | 17 | 1328 | 2109.1 | +4702.69 | 2849-01-14 19:00:00 | C |
| U.S.D.sep | All | 108 | 26.805 | 44.375 | +179.108 | 2942-01-22 19:00:00 | C |
| U.S.D.sep | <−1000 | 23 | 21.528 | 24.327 | +40.8313 | -1899-11-25 07:00:00 | C |
| U.S.D.sep | −1000…−1 | 25 | 13.103 | 15.434 | +27.2156 | -0521-07-20 08:00:00 | P |
| U.S.D.sep | 0…999 | 28 | 13.373 | 14.254 | +23.7011 | 0055-01-25 22:00:00 | C |
| U.S.D.sep | 1000…1699 | 9 | 12.253 | 13.103 | +19.7945 | 1273-11-22 19:00:00 | C |
| U.S.D.sep | 1700…1899 | 3 | 10.354 | 10.468 | +12.3892 | 1771-05-20 03:00:00 | P |
| U.S.D.sep | 1900…2100 | 3 | 11.056 | 11.53 | +15.4324 | 1956-01-17 19:00:00 | C |
| U.S.D.sep | ≥2101 | 17 | 89.603 | 104.36 | +179.108 | 2942-01-22 19:00:00 | C |

</details>

<details><summary>R · Sun horizontal angles in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| R.S.y | All | 1,826,251 | 6.642 | 14.683 | +92.174 | -1992-08-24 11:36:46 | Q |
| R.S.y | <−1000 | 365,272 | 6.6445 | 23.927 | +92.174 | -1992-08-24 11:36:46 | Q |
| R.S.y | −1000…−1 | 365,242 | 6.646 | 11.318 | +33.0681 | -0996-11-21 18:30:38 | Q |
| R.S.y | 0…999 | 365,244 | 6.6416 | 11.133 | +28.0345 | 0038-02-13 02:03:00 | Q |
| R.S.y | 1000…1699 | 255,670 | 6.6393 | 11.232 | +28.2513 | 1006-02-19 00:39:56 | Q |
| R.S.y | 1700…1899 | 73,048 | 6.6415 | 11.191 | +26.4562 | 1882-02-15 23:12:53 | Q |
| R.S.y | 1900…2100 | 73,414 | 6.6381 | 11.178 | +26.7899 | 2094-11-06 10:30:12 | Q |
| R.S.y | ≥2101 | 328,361 | 6.6383 | 11.304 | +28.9487 | 2986-11-22 10:07:23 | P |
| R.S.x | All | 1,826,251 | 0.0029938 | 37.778 | -7691.45 | -0489-11-20 19:45:57 | P |
| R.S.x | <−1000 | 365,272 | 0.075166 | 56.346 | +4850.99 | -1973-01-24 04:20:22 | P |
| R.S.x | −1000…−1 | 365,242 | -0.047738 | 32.737 | -7691.45 | -0489-11-20 19:45:57 | P |
| R.S.x | 0…999 | 365,244 | -0.01468 | 27.564 | -3527.9 | 0047-09-23 19:53:46 | Q |
| R.S.x | 1000…1699 | 255,670 | -0.010234 | 31.63 | +3226.4 | 1378-01-19 19:13:47 | C |
| R.S.x | 1700…1899 | 73,048 | 0.0096703 | 27.647 | +1913.12 | 1770-03-20 05:20:54 | Q |
| R.S.x | 1900…2100 | 73,414 | 0.0068181 | 39.902 | +4331.33 | 2021-05-19 06:53:45 | C |
| R.S.x | ≥2101 | 328,361 | 0.0067562 | 32.615 | +4145.82 | 2187-05-19 06:59:25 | C |
| R.S.sep | All | 1,826,251 | 14.902 | 18.44 | +92.5018 | -1990-09-10 09:33:23 | P |
| R.S.sep | <−1000 | 365,272 | 24.741 | 30.83 | +92.5018 | -1990-09-10 09:33:23 | P |
| R.S.sep | −1000…−1 | 365,242 | 12.5 | 13.822 | +33.2399 | -0996-11-21 18:30:38 | Q |
| R.S.sep | 0…999 | 365,244 | 12.324 | 13.531 | +28.0595 | 0038-02-13 02:03:00 | Q |
| R.S.sep | 1000…1699 | 255,670 | 12.433 | 13.67 | +28.289 | 1006-02-19 00:39:56 | Q |
| R.S.sep | 1700…1899 | 73,048 | 12.406 | 13.604 | +26.5626 | 1882-02-15 23:12:53 | Q |
| R.S.sep | 1900…2100 | 73,414 | 12.402 | 13.601 | +26.9296 | 2038-10-28 07:55:13 | P |
| R.S.sep | ≥2101 | 328,361 | 12.533 | 13.77 | +29.3997 | 2968-11-16 10:05:10 | P |
| R.S.H.y | All | 51,010 | 8.8652 | 16.528 | +90.0366 | -1990-09-28 12:06:33 | Q |
| R.S.H.y | <−1000 | 9,915 | 9.1628 | 26.68 | +90.0366 | -1990-09-28 12:06:33 | Q |
| R.S.H.y | −1000…−1 | 10,107 | 8.7554 | 12.954 | +30.5477 | -0773-05-06 16:55:50 | Q |
| R.S.H.y | 0…999 | 10,293 | 8.8098 | 12.848 | +27.0291 | 0950-02-22 13:31:22 | C |
| R.S.H.y | 1000…1699 | 7,209 | 8.8864 | 13.088 | +27.9324 | 1527-08-11 23:15:50 | Q |
| R.S.H.y | 1700…1899 | 2,049 | 8.8017 | 12.671 | +26.1117 | 1806-03-16 23:13:11 | Q |
| R.S.H.y | 1900…2100 | 2,063 | 8.7752 | 12.645 | +25.2374 | 2001-09-20 10:58:44 | Q |
| R.S.H.y | ≥2101 | 9,374 | 8.7473 | 13.016 | +28.6978 | 2950-09-30 12:05:31 | Q |
| R.S.H.x | All | 51,010 | -0.38405 | 9.7168 | -72.0941 | -1989-01-14 03:25:35 | N |
| R.S.H.x | <−1000 | 9,915 | -2.3429 | 16.743 | -72.0941 | -1989-01-14 03:25:35 | N |
| R.S.H.x | −1000…−1 | 10,107 | 0.36668 | 7.1619 | +21.566 | -0960-11-30 12:42:52 | N |
| R.S.H.x | 0…999 | 10,293 | -0.013566 | 6.9239 | -16.142 | 0988-06-25 02:13:29 | N |
| R.S.H.x | 1000…1699 | 7,209 | -0.16449 | 6.9602 | -16.272 | 1360-07-15 02:23:11 | N |
| R.S.H.x | 1700…1899 | 2,049 | -0.021841 | 7.182 | -14.57 | 1770-02-25 15:33:40 | N |
| R.S.H.x | 1900…2100 | 2,063 | 0.032667 | 7.0751 | +15.1241 | 2037-11-28 05:52:40 | N |
| R.S.H.x | ≥2101 | 9,374 | 0.13182 | 7.0554 | +18.1877 | 2968-12-02 07:01:20 | N |
| R.S.H.sep | All | 51,010 | 15.484 | 19.172 | +90.1131 | -1990-09-28 12:06:33 | Q |
| R.S.H.sep | <−1000 | 9,915 | 25.262 | 31.497 | +90.1131 | -1990-09-28 12:06:33 | Q |
| R.S.H.sep | −1000…−1 | 10,107 | 13.141 | 14.802 | +31.0487 | -0829-11-07 07:29:13 | C |
| R.S.H.sep | 0…999 | 10,293 | 13.018 | 14.595 | +27.7886 | 0950-02-22 13:31:22 | C |
| R.S.H.sep | 1000…1699 | 7,209 | 13.205 | 14.823 | +27.9496 | 1527-08-11 23:15:50 | Q |
| R.S.H.sep | 1700…1899 | 2,049 | 13.028 | 14.564 | +26.3381 | 1825-02-21 21:41:14 | P |
| R.S.H.sep | 1900…2100 | 2,063 | 12.985 | 14.489 | +25.9932 | 2038-11-16 01:16:56 | C |
| R.S.H.sep | ≥2101 | 9,374 | 13.216 | 14.805 | +28.6982 | 2950-09-30 12:05:31 | Q |
| R.S.Z.y | All | 1,274 | -0.29396 | 12.52 | -73.4115 | -1954-09-24 05:44:20 | Q |
| R.S.Z.y | <−1000 | 281 | -1.1239 | 22.143 | -73.4115 | -1954-09-24 05:44:20 | Q |
| R.S.Z.y | −1000…−1 | 297 | -0.0043246 | 8.3059 | -20.248 | -0976-05-21 13:49:03 | C |
| R.S.Z.y | 0…999 | 287 | -0.049364 | 8.2 | +17.6322 | 0858-01-21 16:15:07 | P |
| R.S.Z.y | 1000…1699 | 157 | 0.31141 | 7.3486 | +16.8241 | 1024-01-22 15:57:29 | P |
| R.S.Z.y | 1700…1899 | 40 | 0.099331 | 7.3744 | -13.7943 | 1853-11-21 15:02:53 | P |
| R.S.Z.y | 1900…2100 | 34 | -0.27202 | 8.5007 | -15.7984 | 2019-11-21 15:03:57 | P |
| R.S.Z.y | ≥2101 | 178 | -0.48785 | 7.1158 | -17.9241 | 2932-11-19 16:08:29 | P |
| R.S.Z.x | All | 1,274 | 6.893 | 791.12 | -7691.45 | -0489-11-20 19:45:57 | P |
| R.S.Z.x | <−1000 | 281 | 39.464 | 889.55 | +4850.99 | -1973-01-24 04:20:22 | P |
| R.S.Z.x | −1000…−1 | 297 | -2.3602 | 866.28 | -7691.45 | -0489-11-20 19:45:57 | P |
| R.S.Z.x | 0…999 | 287 | -2.8891 | 579.55 | -3527.9 | 0047-09-23 19:53:46 | Q |
| R.S.Z.x | 1000…1699 | 157 | -2.65 | 602.77 | +2465.74 | 1606-05-20 06:54:26 | C |
| R.S.Z.x | 1700…1899 | 40 | 38.667 | 514.99 | +1581.02 | 1855-05-20 06:52:40 | C |
| R.S.Z.x | 1900…2100 | 34 | 43.538 | 1175.3 | +4331.33 | 2021-05-19 06:53:45 | C |
| R.S.Z.x | ≥2101 | 178 | -19.036 | 890.37 | +4145.82 | 2187-05-19 06:59:25 | C |
| R.S.Z.sep | All | 1,274 | 13.874 | 17.145 | +78.4474 | -1954-09-24 05:44:20 | Q |
| R.S.Z.sep | <−1000 | 281 | 22.877 | 28.843 | +78.4474 | -1954-09-24 05:44:20 | Q |
| R.S.Z.sep | −1000…−1 | 297 | 11.401 | 12.162 | +24.1119 | -0996-11-17 22:05:06 | P |
| R.S.Z.sep | 0…999 | 287 | 11.212 | 11.686 | +17.6389 | 0858-01-21 16:15:07 | P |
| R.S.Z.sep | 1000…1699 | 157 | 11.15 | 11.654 | +17.8954 | 1117-09-19 17:22:16 | Q |
| R.S.Z.sep | 1700…1899 | 40 | 10.99 | 11.235 | +14.597 | 1797-11-29 15:03:00 | P |
| R.S.Z.sep | 1900…2100 | 34 | 14.134 | 14.233 | +17.1942 | 2093-11-17 15:05:54 | P |
| R.S.Z.sep | ≥2101 | 178 | 11.082 | 11.695 | +20.1055 | 2968-11-30 16:12:50 | P |
| R.S.V.y | All | 887,220 | 6.4341 | 14.546 | +92.174 | -1992-08-24 11:36:46 | Q |
| R.S.V.y | <−1000 | 177,520 | 6.1072 | 23.689 | +92.174 | -1992-08-24 11:36:46 | Q |
| R.S.V.y | −1000…−1 | 177,431 | 6.4063 | 11.145 | +33.0681 | -0996-11-21 18:30:38 | Q |
| R.S.V.y | 0…999 | 177,408 | 6.5382 | 11.047 | +28.0345 | 0038-02-13 02:03:00 | Q |
| R.S.V.y | 1000…1699 | 124,208 | 6.5655 | 11.167 | +27.8199 | 1378-03-04 22:48:15 | Q |
| R.S.V.y | 1700…1899 | 35,505 | 6.5716 | 11.13 | +26.4562 | 1882-02-15 23:12:53 | Q |
| R.S.V.y | 1900…2100 | 35,684 | 6.55 | 11.102 | +26.2484 | 1974-02-18 23:13:43 | Q |
| R.S.V.y | ≥2101 | 159,464 | 6.5541 | 11.234 | +28.9487 | 2986-11-22 10:07:23 | P |
| R.S.V.x | All | 887,220 | 0.072439 | 27.417 | +1854.62 | -1936-11-10 03:34:30 | P |
| R.S.V.x | <−1000 | 177,520 | 0.21612 | 48.168 | +1854.62 | -1936-11-10 03:34:30 | P |
| R.S.V.x | −1000…−1 | 177,431 | 0.024513 | 19.262 | +556.617 | -0960-11-28 21:54:21 | P |
| R.S.V.x | 0…999 | 177,408 | 0.037915 | 18.729 | -422.744 | 0967-12-01 15:32:06 | P |
| R.S.V.x | 1000…1699 | 124,208 | 0.084328 | 18.409 | +440.698 | 1061-06-01 07:13:33 | C |
| R.S.V.x | 1700…1899 | 35,505 | 0.016503 | 19.408 | +433.728 | 1889-12-02 15:02:40 | P |
| R.S.V.x | 1900…2100 | 35,684 | 0.011201 | 20.777 | +399.931 | 2055-12-02 15:04:31 | P |
| R.S.V.x | ≥2101 | 159,464 | 0.021119 | 18.761 | +474.172 | 2894-12-03 16:04:03 | P |
| R.S.V.sep | All | 887,220 | 14.829 | 18.357 | +92.5018 | -1990-09-10 09:33:23 | P |
| R.S.V.sep | <−1000 | 177,520 | 24.563 | 30.698 | +92.5018 | -1990-09-10 09:33:23 | P |
| R.S.V.sep | −1000…−1 | 177,431 | 12.398 | 13.691 | +33.2399 | -0996-11-21 18:30:38 | Q |
| R.S.V.sep | 0…999 | 177,408 | 12.286 | 13.474 | +28.0595 | 0038-02-13 02:03:00 | Q |
| R.S.V.sep | 1000…1699 | 124,208 | 12.41 | 13.63 | +27.8209 | 1378-03-04 22:48:15 | Q |
| R.S.V.sep | 1700…1899 | 35,505 | 12.389 | 13.569 | +26.5626 | 1882-02-15 23:12:53 | Q |
| R.S.V.sep | 1900…2100 | 35,684 | 12.371 | 13.553 | +26.3862 | 2094-11-07 01:18:42 | C |
| R.S.V.sep | ≥2101 | 159,464 | 12.505 | 13.724 | +29.3997 | 2968-11-16 10:05:10 | P |
| R.S.B.y | All | 885,658 | 6.7408 | 14.713 | +91.9735 | -1992-08-29 13:39:19 | Q |
| R.S.B.y | <−1000 | 177,397 | 7.0627 | 24.004 | +91.9735 | -1992-08-29 13:39:19 | Q |
| R.S.B.y | −1000…−1 | 177,232 | 6.7825 | 11.397 | +32.5484 | -0773-10-28 16:25:04 | Q |
| R.S.B.y | 0…999 | 177,024 | 6.6384 | 11.119 | +28.0042 | 0950-02-27 00:45:24 | Q |
| R.S.B.y | 1000…1699 | 123,919 | 6.6001 | 11.188 | +28.2513 | 1006-02-19 00:39:56 | Q |
| R.S.B.y | 1700…1899 | 35,400 | 6.6041 | 11.17 | +26.062 | 1807-03-07 00:14:28 | Q |
| R.S.B.y | 1900…2100 | 35,585 | 6.6184 | 11.17 | +26.7899 | 2094-11-06 10:30:12 | Q |
| R.S.B.y | ≥2101 | 159,101 | 6.6166 | 11.275 | +28.919 | 2987-11-25 11:39:26 | Q |
| R.S.B.x | All | 885,658 | -0.030028 | 26.712 | -1684.85 | -1989-07-17 16:11:20 | P |
| R.S.B.x | <−1000 | 177,397 | 0.047609 | 46.394 | -1684.85 | -1989-07-17 16:11:20 | P |
| R.S.B.x | −1000…−1 | 177,232 | -0.075633 | 18.778 | -496.89 | -0996-03-16 12:23:11 | Q |
| R.S.B.x | 0…999 | 177,024 | -0.043517 | 18.41 | +496.842 | 0839-03-16 06:04:44 | Q |
| R.S.B.x | 1000…1699 | 123,919 | -0.062738 | 19.315 | -491.962 | 1156-01-29 19:22:28 | C |
| R.S.B.x | 1700…1899 | 35,400 | -0.021986 | 17.174 | -431.599 | 1788-03-25 05:20:55 | Q |
| R.S.B.x | 1900…2100 | 35,585 | -0.0047058 | 18.309 | +397.554 | 2067-08-02 03:20:15 | P |
| R.S.B.x | ≥2101 | 159,101 | -0.032758 | 19.257 | -535.265 | 2840-03-15 06:15:48 | Q |
| R.S.B.sep | All | 885,658 | 14.945 | 18.485 | +92.2225 | -1992-08-29 13:39:19 | Q |
| R.S.B.sep | <−1000 | 177,397 | 24.893 | 30.927 | +92.2225 | -1992-08-29 13:39:19 | Q |
| R.S.B.sep | −1000…−1 | 177,232 | 12.57 | 13.899 | +32.5582 | -0773-10-28 16:25:04 | Q |
| R.S.B.sep | 0…999 | 177,024 | 12.325 | 13.53 | +28.0169 | 0950-02-27 00:45:24 | Q |
| R.S.B.sep | 1000…1699 | 123,919 | 12.413 | 13.643 | +28.289 | 1006-02-19 00:39:56 | Q |
| R.S.B.sep | 1700…1899 | 35,400 | 12.392 | 13.59 | +26.125 | 1731-02-02 23:43:48 | Q |
| R.S.B.sep | 1900…2100 | 35,585 | 12.398 | 13.596 | +26.9296 | 2038-10-28 07:55:13 | P |
| R.S.B.sep | ≥2101 | 159,101 | 12.524 | 13.758 | +29.1612 | 2987-11-07 09:06:14 | P |
| R.S.D.y | All | 1,089 | -0.31387 | 11.273 | -73.6004 | -1953-07-28 15:56:46 | P |
| R.S.D.y | <−1000 | 159 | -3.3988 | 22.851 | -73.6004 | -1953-07-28 15:56:46 | P |
| R.S.D.y | −1000…−1 | 175 | 0.87348 | 8.2496 | +17.7109 | -0957-07-27 10:08:53 | P |
| R.S.D.y | 0…999 | 232 | 0.23642 | 7.8437 | +15.3533 | 0207-01-19 21:30:46 | C |
| R.S.D.y | 1000…1699 | 177 | -0.094723 | 7.5246 | +15.4836 | 1212-01-20 19:19:34 | C |
| R.S.D.y | 1700…1899 | 54 | 0.018821 | 7.0209 | -11.0434 | 1700-11-17 18:37:23 | C |
| R.S.D.y | 1900…2100 | 48 | -0.13592 | 5.9147 | -11.4213 | 2051-01-21 19:09:27 | C |
| R.S.D.y | ≥2101 | 244 | 0.05396 | 7.7935 | +18.28 | 2746-05-20 04:03:31 | P |
| R.S.D.x | All | 1,089 | -19.65 | 681.23 | +3858.48 | -1900-03-20 17:38:17 | Q |
| R.S.D.x | <−1000 | 159 | -45.381 | 941.14 | +3858.48 | -1900-03-20 17:38:17 | Q |
| R.S.D.x | −1000…−1 | 175 | -65.062 | 476.34 | +1971.77 | -0148-03-20 08:43:33 | Q |
| R.S.D.x | 0…999 | 232 | -14.723 | 501.67 | -1822.55 | 0857-03-21 06:02:27 | Q |
| R.S.D.x | 1000…1699 | 177 | -20.986 | 788.59 | +3226.4 | 1378-01-19 19:13:47 | C |
| R.S.D.x | 1700…1899 | 54 | -11.17 | 628.11 | +1913.12 | 1770-03-20 05:20:54 | Q |
| R.S.D.x | 1900…2100 | 48 | -26.654 | 940.76 | +3022.01 | 1957-07-25 03:18:37 | P |
| R.S.D.x | ≥2101 | 244 | 25.473 | 616.02 | +2891.5 | 2123-07-25 03:22:25 | P |
| R.S.D.sep | All | 1,089 | 13.29 | 16.161 | +80.3027 | -1992-03-17 18:15:14 | Q |
| R.S.D.sep | <−1000 | 159 | 24.739 | 31.104 | +80.3027 | -1992-03-17 18:15:14 | Q |
| R.S.D.sep | −1000…−1 | 175 | 11.267 | 11.818 | +19.858 | -0773-08-01 09:16:12 | P |
| R.S.D.sep | 0…999 | 232 | 11.025 | 11.554 | +17.9518 | 0970-07-29 03:47:09 | P |
| R.S.D.sep | 1000…1699 | 177 | 11.932 | 12.463 | +18.3252 | 1284-07-22 03:26:49 | P |
| R.S.D.sep | 1700…1899 | 54 | 9.66 | 9.9996 | +16.5475 | 1844-03-17 05:20:44 | Q |
| R.S.D.sep | 1900…2100 | 48 | 11.988 | 12.262 | +17.4277 | 1936-03-20 05:21:02 | Q |
| R.S.D.sep | ≥2101 | 244 | 11.476 | 11.989 | +18.4032 | 2932-03-18 06:26:16 | Q |

</details>

<details><summary>Clock, rotation and Horizons controls</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.clock | All | 151,887 | 433.06 | 959.31 | +4365.56 | 2999-12-09 19:00:00 | C |
| H.clock | <−1000 | 30,382 | 405.28 | 416.16 | +577.899 | -2001-12-03 06:00:00 | N |
| H.clock | −1000…−1 | 30,375 | 107.79 | 150.02 | +250.744 | -1000-01-23 19:00:00 | C |
| H.clock | 0…999 | 30,375 | 83.609 | 116.43 | +185.544 | 0229-12-31 19:00:00 | C |
| H.clock | 1000…1699 | 21,266 | -118.16 | 137.26 | -195.025 | 1275-03-09 16:00:00 | C |
| H.clock | 1700…1899 | 6,075 | -3.2349 | 3.4534 | -5.93881 | 1700-01-24 15:00:00 | C |
| H.clock | 1900…2100 | 6,106 | 21.635 | 42.955 | +135.498 | 2100-12-12 00:00:00 | S |
| H.clock | ≥2101 | 27,308 | 1832.8 | 2207 | +4365.56 | 2999-12-09 19:00:00 | C |
| R.rotation | All | 1,826,251 | -3.4057 | 16.698 | -82.2606 | -1991-02-11 23:51:54 | C |
| R.rotation | <−1000 | 365,272 | -19.414 | 29.768 | -82.2606 | -1991-02-11 23:51:54 | C |
| R.rotation | −1000…−1 | 365,242 | 3.1172 | 11.358 | +21.0244 | -0698-11-01 19:39:05 | N |
| R.rotation | 0…999 | 365,244 | -1.0773 | 11.099 | -19.0534 | 0913-01-30 22:46:53 | S |
| R.rotation | 1000…1699 | 255,670 | -1.5857 | 11.217 | -19.0616 | 1006-02-06 14:57:48 | N |
| R.rotation | 1700…1899 | 73,048 | -0.35623 | 11.199 | -17.9833 | 1732-02-09 12:29:46 | P |
| R.rotation | 1900…2100 | 73,414 | 0.23624 | 11.154 | +17.6351 | 2094-11-09 06:55:44 | N |
| R.rotation | ≥2101 | 328,361 | 1.6472 | 11.437 | +20.8479 | 2969-11-01 23:52:31 | N |
| H.from2.sep | All | 151,887 | 0.29481 | 0.33894 | +0.987402 | -1956-10-11 15:00:00 | S |
| H.from2.sep | <−1000 | 30,382 | 0.45353 | 0.49661 | +0.987402 | -1956-10-11 15:00:00 | S |
| H.from2.sep | −1000…−1 | 30,375 | 0.30811 | 0.3397 | +0.71219 | -0969-04-04 18:00:00 | N |
| H.from2.sep | 0…999 | 30,375 | 0.24045 | 0.26511 | +0.575516 | 0075-03-03 00:00:00 | N |
| H.from2.sep | 1000…1699 | 21,266 | 0.2262 | 0.24966 | +0.539752 | 1056-03-12 12:00:00 | N |
| H.from2.sep | 1700…1899 | 6,075 | 0.22564 | 0.24904 | +0.532308 | 1814-03-09 12:00:00 | N |
| H.from2.sep | 1900…2100 | 6,106 | 0.23425 | 0.26419 | +0.756565 | 1995-04-19 12:00:00 | N |
| H.from2.sep | ≥2101 | 27,308 | 0.24627 | 0.283 | +0.642705 | 2794-05-16 18:00:00 | N |
| H.checkM.sep | All | 151,887 | 5.4305 | 11.521 | +65.9225 | -2000-01-04 02:00:00 | P |
| H.checkM.sep | <−1000 | 30,382 | 17.71 | 24.828 | +65.9225 | -2000-01-04 02:00:00 | P |
| H.checkM.sep | −1000…−1 | 30,375 | 6.3387 | 6.4196 | +8.08894 | -0691-03-19 15:00:00 | N |
| H.checkM.sep | 0…999 | 30,375 | 2.0708 | 2.2932 | +4.54725 | 0000-12-17 21:00:00 | S |
| H.checkM.sep | 1000…1699 | 21,266 | 0.55077 | 0.59415 | +1.19937 | 1000-01-06 18:00:00 | N |
| H.checkM.sep | 1700…1899 | 6,075 | 0.26768 | 0.28609 | +0.56087 | 1730-05-03 12:00:00 | N |
| H.checkM.sep | 1900…2100 | 6,106 | 0.23486 | 0.26291 | +0.797245 | 2022-07-19 15:00:00 | N |
| H.checkM.sep | ≥2101 | 27,308 | 0.60601 | 0.69178 | +1.65539 | 2988-11-24 18:00:00 | N |
| H.checkS.sep | All | 151,887 | 5.4377 | 11.539 | +64.5696 | -1999-09-24 06:00:00 | P |
| H.checkS.sep | <−1000 | 30,382 | 17.74 | 24.866 | +64.5696 | -1999-09-24 06:00:00 | P |
| H.checkS.sep | −1000…−1 | 30,375 | 6.3491 | 6.4286 | +8.01016 | -0709-03-09 06:00:00 | N |
| H.checkS.sep | 0…999 | 30,375 | 2.0722 | 2.2952 | +4.54862 | 0000-02-15 15:00:00 | S |
| H.checkS.sep | 1000…1699 | 21,266 | 0.54763 | 0.59105 | +1.18651 | 1006-04-22 15:00:00 | S |
| H.checkS.sep | 1700…1899 | 6,075 | 0.26262 | 0.28075 | +0.546282 | 1701-05-29 21:00:00 | N |
| H.checkS.sep | 1900…2100 | 6,106 | 0.22965 | 0.25753 | +0.801454 | 1996-07-21 21:00:00 | N |
| H.checkS.sep | ≥2101 | 27,308 | 0.60358 | 0.68893 | +1.67797 | 2989-09-27 00:00:00 | N |
| H.NM | All | 11,927 | 24.223 | 26.884 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.NM | <−1000 | 2,386 | 24.936 | 27.871 | +61.2659 | -1931-07-07 00:00:00 | N |
| H.NM | −1000…−1 | 2,385 | 24.395 | 27.052 | +54.8283 | -0518-10-12 09:00:00 | N |
| H.NM | 0…999 | 2,385 | 24.049 | 26.647 | +53.6063 | 0784-07-11 12:00:00 | N |
| H.NM | 1000…1699 | 1,670 | 23.747 | 26.292 | +54.003 | 1306-01-24 00:00:00 | N |
| H.NM | 1700…1899 | 477 | 23.935 | 26.384 | +50.0731 | 1870-05-13 06:00:00 | N |
| H.NM | 1900…2100 | 480 | 23.891 | 26.434 | +50.8668 | 2050-03-20 21:00:00 | N |
| H.NM | ≥2101 | 2,144 | 23.94 | 26.504 | +53.9615 | 2926-01-06 00:00:00 | N |
| H.NS | All | 11,927 | 13.402 | 14.495 | +31.4667 | -1934-07-31 03:00:00 | N |
| H.NS | <−1000 | 2,386 | 13.964 | 15.158 | +31.4667 | -1934-07-31 03:00:00 | N |
| H.NS | −1000…−1 | 2,385 | 13.645 | 14.874 | +28.7906 | -0576-02-01 21:00:00 | N |
| H.NS | 0…999 | 2,385 | 13.167 | 14.217 | +27.0031 | 0057-07-23 18:00:00 | N |
| H.NS | 1000…1699 | 1,670 | 13.132 | 14.128 | +25.8992 | 1043-03-14 15:00:00 | N |
| H.NS | 1700…1899 | 477 | 13.031 | 13.995 | +24.7112 | 1731-03-05 18:00:00 | N |
| H.NS | 1900…2100 | 480 | 13.049 | 13.998 | +23.574 | 2066-02-23 15:00:00 | N |
| H.NS | ≥2101 | 2,144 | 13.137 | 14.113 | +25.2927 | 2986-10-21 03:00:00 | N |
| H.SM | All | 11,927 | 24.611 | 26.918 | +57.548 | -1859-03-16 09:00:00 | S |
| H.SM | <−1000 | 2,386 | 24.738 | 27.153 | +57.548 | -1859-03-16 09:00:00 | S |
| H.SM | −1000…−1 | 2,385 | 24.634 | 26.971 | +55.6588 | -0202-01-18 09:00:00 | S |
| H.SM | 0…999 | 2,385 | 24.639 | 26.906 | +51.5219 | 0132-03-09 00:00:00 | S |
| H.SM | 1000…1699 | 1,670 | 24.485 | 26.747 | +49.3714 | 1231-06-09 18:00:00 | S |
| H.SM | 1700…1899 | 477 | 24.477 | 26.728 | +49.8106 | 1752-12-22 06:00:00 | S |
| H.SM | 1900…2100 | 480 | 24.519 | 26.697 | +50.5157 | 1975-08-05 15:00:00 | S |
| H.SM | ≥2101 | 2,144 | 24.564 | 26.832 | +50.981 | 2497-02-16 03:00:00 | S |
| H.SS | All | 11,927 | 12.899 | 14.17 | +31.5658 | -1954-01-14 00:00:00 | S |
| H.SS | <−1000 | 2,386 | 13.481 | 14.822 | +31.5658 | -1954-01-14 00:00:00 | S |
| H.SS | −1000…−1 | 2,385 | 13.058 | 14.49 | +30.66 | -0148-02-18 12:00:00 | S |
| H.SS | 0…999 | 2,385 | 12.649 | 13.876 | +28.6035 | 0003-01-22 12:00:00 | S |
| H.SS | 1000…1699 | 1,670 | 12.631 | 13.819 | +27.0173 | 1173-03-01 09:00:00 | S |
| H.SS | 1700…1899 | 477 | 12.582 | 13.71 | +25.1441 | 1713-02-23 09:00:00 | S |
| H.SS | 1900…2100 | 480 | 12.533 | 13.687 | +24.8939 | 2093-10-25 21:00:00 | S |
| H.SS | ≥2101 | 2,144 | 12.712 | 13.867 | +27.3088 | 2969-03-12 21:00:00 | S |
| H.QM | All | 11,927 | 21.708 | 24.403 | +53.2178 | 0187-02-08 09:00:00 | Q |
| H.QM | <−1000 | 2,386 | 20.967 | 23.656 | +52.1379 | -1860-05-14 03:00:00 | Q |
| H.QM | −1000…−1 | 2,385 | 21.681 | 24.434 | +50.4307 | -0447-08-19 12:00:00 | Q |
| H.QM | 0…999 | 2,385 | 21.996 | 24.704 | +53.2178 | 0187-02-08 09:00:00 | Q |
| H.QM | 1000…1699 | 1,670 | 21.912 | 24.538 | +49.0202 | 1294-09-28 15:00:00 | Q |
| H.QM | 1700…1899 | 477 | 22.025 | 24.606 | +46.0915 | 1731-03-05 18:00:00 | Q |
| H.QM | 1900…2100 | 480 | 21.766 | 24.505 | +49.9177 | 2038-11-24 12:00:00 | Q |
| H.QM | ≥2101 | 2,144 | 22 | 24.676 | +51.9548 | 2820-10-13 15:00:00 | Q |
| H.QS | All | 11,927 | 12.333 | 13.847 | +31.7193 | -1859-08-16 12:00:00 | Q |
| H.QS | <−1000 | 2,386 | 12.906 | 14.514 | +31.7193 | -1859-08-16 12:00:00 | Q |
| H.QS | −1000…−1 | 2,385 | 12.511 | 14.168 | +31.1785 | -0166-02-08 03:00:00 | Q |
| H.QS | 0…999 | 2,385 | 12.085 | 13.547 | +28.6308 | 0075-08-03 03:00:00 | Q |
| H.QS | 1000…1699 | 1,670 | 12.061 | 13.481 | +27.9606 | 1098-02-13 00:00:00 | Q |
| H.QS | 1700…1899 | 477 | 11.966 | 13.346 | +24.918 | 1789-01-11 00:00:00 | Q |
| H.QS | 1900…2100 | 480 | 12.003 | 13.351 | +25.9892 | 2038-11-24 12:00:00 | Q |
| H.QS | ≥2101 | 2,144 | 12.144 | 13.552 | +28.4388 | 2951-03-03 12:00:00 | Q |
| H.CM | All | 58,053 | 23.357 | 25.68 | +56.6024 | -1860-01-21 08:00:00 | C |
| H.CM | <−1000 | 11,612 | 23.061 | 25.336 | +56.6024 | -1860-01-21 08:00:00 | C |
| H.CM | −1000…−1 | 11,610 | 23.36 | 25.706 | +54.2014 | -0503-09-21 01:00:00 | C |
| H.CM | 0…999 | 11,610 | 23.499 | 25.855 | +52.3863 | 0262-06-21 14:00:00 | C |
| H.CM | 1000…1699 | 8,128 | 23.409 | 25.71 | +50.5434 | 1488-09-13 21:00:00 | C |
| H.CM | 1700…1899 | 2,322 | 23.403 | 25.717 | +47.6876 | 1787-02-22 00:00:00 | C |
| H.CM | 1900…2100 | 2,333 | 23.386 | 25.699 | +48.4627 | 1928-03-23 18:00:00 | C |
| H.CM | ≥2101 | 10,438 | 23.468 | 25.801 | +49.2794 | 2803-08-26 06:00:00 | C |
| H.CS | All | 58,053 | 12.569 | 13.98 | +32.7721 | -1786-01-16 01:00:00 | C |
| H.CS | <−1000 | 11,612 | 13.138 | 14.645 | +32.7721 | -1786-01-16 01:00:00 | C |
| H.CS | −1000…−1 | 11,610 | 12.783 | 14.325 | +31.5233 | -0204-01-28 17:00:00 | C |
| H.CS | 0…999 | 11,610 | 12.32 | 13.678 | +31.2961 | 0038-02-06 15:00:00 | C |
| H.CS | 1000…1699 | 8,128 | 12.279 | 13.601 | +27.7055 | 1173-02-14 13:00:00 | C |
| H.CS | 1700…1899 | 2,322 | 12.237 | 13.5 | +26.0227 | 1788-03-05 12:00:00 | C |
| H.CS | 1900…2100 | 2,333 | 12.219 | 13.485 | +25.7827 | 1963-10-19 01:00:00 | C |
| H.CS | ≥2101 | 10,438 | 12.352 | 13.666 | +28.8161 | 2950-10-05 02:00:00 | C |
| H.PM | All | 58,053 | 23.357 | 25.678 | +55.55 | -1862-12-08 09:00:00 | P |
| H.PM | <−1000 | 11,612 | 23.055 | 25.327 | +55.55 | -1862-12-08 09:00:00 | P |
| H.PM | −1000…−1 | 11,610 | 23.354 | 25.695 | +54.4951 | -0744-12-27 00:00:00 | P |
| H.PM | 0…999 | 11,610 | 23.511 | 25.859 | +52.6797 | 0316-07-24 10:00:00 | P |
| H.PM | 1000…1699 | 8,128 | 23.4 | 25.709 | +49.6475 | 1417-07-24 07:00:00 | P |
| H.PM | 1700…1899 | 2,322 | 23.426 | 25.743 | +48.2952 | 1789-08-22 07:00:00 | P |
| H.PM | 1900…2100 | 2,333 | 23.373 | 25.674 | +48.6146 | 2076-07-16 00:00:00 | P |
| H.PM | ≥2101 | 10,438 | 23.472 | 25.809 | +51.2205 | 2913-09-22 00:00:00 | P |
| H.PS | All | 58,053 | 12.541 | 13.95 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.PS | <−1000 | 11,612 | 13.113 | 14.602 | +33.7139 | -1822-01-14 11:00:00 | P |
| H.PS | −1000…−1 | 11,610 | 12.694 | 14.245 | +31.5897 | -0185-02-11 00:00:00 | P |
| H.PS | 0…999 | 11,610 | 12.283 | 13.646 | +30.262 | 0002-02-06 01:00:00 | P |
| H.PS | 1000…1699 | 8,128 | 12.269 | 13.589 | +27.7623 | 1044-02-06 23:00:00 | P |
| H.PS | 1700…1899 | 2,322 | 12.211 | 13.482 | +25.4159 | 1889-10-23 08:00:00 | P |
| H.PS | 1900…2100 | 2,333 | 12.227 | 13.486 | +26.4281 | 2075-11-07 08:00:00 | P |
| H.PS | ≥2101 | 10,438 | 12.376 | 13.694 | +28.9393 | 2968-11-05 08:00:00 | P |

</details>

<details><summary>H · parallax in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.linear.y | All | 151,887 | -0.071825 | 21.602 | +33.153 | 1426-02-01 16:00:00 | C |
| H.linear.y | <−1000 | 30,382 | -0.072494 | 21.595 | +33.052 | -1038-01-30 03:00:00 | Q |
| H.linear.y | −1000…−1 | 30,375 | -0.072503 | 21.597 | +32.9869 | -0497-10-03 03:00:00 | C |
| H.linear.y | 0…999 | 30,375 | -0.072338 | 21.603 | +32.9753 | 0825-03-11 15:00:00 | S |
| H.linear.y | 1000…1699 | 21,266 | -0.071208 | 21.604 | +33.153 | 1426-02-01 16:00:00 | C |
| H.linear.y | 1700…1899 | 6,075 | -0.063138 | 21.607 | +32.9463 | 1790-11-05 17:00:00 | P |
| H.linear.y | 1900…2100 | 6,106 | -0.076557 | 21.602 | +32.9468 | 1914-11-16 17:00:00 | P |
| H.linear.y | ≥2101 | 27,308 | -0.071114 | 21.609 | +33.0736 | 2798-02-22 21:00:00 | N |
| H.linear.x | All | 151,887 | 1.4783e-11 | 2.4616e-10 | +2.4732e-08 | -0522-08-08 07:00:00 | P |
| H.linear.x | <−1000 | 30,382 | 1.5637e-11 | 2.3521e-10 | -1.2824e-08 | -1741-10-11 10:00:00 | C |
| H.linear.x | −1000…−1 | 30,375 | 1.6114e-11 | 2.9331e-10 | +2.4732e-08 | -0522-08-08 07:00:00 | P |
| H.linear.x | 0…999 | 30,375 | 1.3096e-11 | 2.346e-10 | -1.06256e-08 | 0121-09-14 21:00:00 | Q |
| H.linear.x | 1000…1699 | 21,266 | 1.25e-11 | 2.2683e-10 | -1.48392e-08 | 1576-12-26 16:00:00 | C |
| H.linear.x | 1700…1899 | 6,075 | 1.8187e-11 | 2.1283e-10 | +9.5264e-09 | 1730-02-15 14:00:00 | P |
| H.linear.x | 1900…2100 | 6,106 | 1.4945e-11 | 1.8992e-10 | +4.0533e-09 | 2012-10-20 20:00:00 | P |
| H.linear.x | ≥2101 | 27,308 | 1.5213e-11 | 2.4565e-10 | -1.52972e-08 | 2892-07-14 06:00:00 | C |
| H.linear.sep | All | 151,887 | 19.895 | 21.602 | +33.153 | 1426-02-01 16:00:00 | C |
| H.linear.sep | <−1000 | 30,382 | 19.877 | 21.595 | +33.052 | -1038-01-30 03:00:00 | Q |
| H.linear.sep | −1000…−1 | 30,375 | 19.883 | 21.597 | +32.9869 | -0497-10-03 03:00:00 | C |
| H.linear.sep | 0…999 | 30,375 | 19.883 | 21.603 | +32.9753 | 0825-03-11 15:00:00 | S |
| H.linear.sep | 1000…1699 | 21,266 | 19.913 | 21.604 | +33.153 | 1426-02-01 16:00:00 | C |
| H.linear.sep | 1700…1899 | 6,075 | 19.904 | 21.607 | +32.9463 | 1790-11-05 17:00:00 | P |
| H.linear.sep | 1900…2100 | 6,106 | 19.934 | 21.602 | +32.9468 | 1914-11-16 17:00:00 | P |
| H.linear.sep | ≥2101 | 27,308 | 19.917 | 21.609 | +33.0736 | 2798-02-22 21:00:00 | N |
| H.sphere.y | All | 151,887 | -2.9216 | 4.2228 | -14.2506 | 0169-01-29 00:00:00 | N |
| H.sphere.y | <−1000 | 30,382 | -2.9054 | 4.2226 | -14.2458 | -1196-11-12 06:00:00 | N |
| H.sphere.y | −1000…−1 | 30,375 | -2.9146 | 4.2239 | -14.1495 | -0841-12-19 03:00:00 | N |
| H.sphere.y | 0…999 | 30,375 | -2.9254 | 4.2263 | -14.2506 | 0169-01-29 00:00:00 | N |
| H.sphere.y | 1000…1699 | 21,266 | -2.9248 | 4.2194 | -14.2063 | 1184-11-25 21:00:00 | N |
| H.sphere.y | 1700…1899 | 6,075 | -2.9233 | 4.2143 | -13.7433 | 1800-05-08 09:00:00 | N |
| H.sphere.y | 1900…2100 | 6,106 | -2.9357 | 4.2202 | -13.7924 | 2053-12-28 00:00:00 | N |
| H.sphere.y | ≥2101 | 27,308 | -2.9373 | 4.2228 | -14.0944 | 2380-07-31 09:00:00 | N |
| H.sphere.x | All | 151,887 | -0.037778 | 16.826 | -939.562 | 0410-05-10 13:00:00 | C |
| H.sphere.x | <−1000 | 30,382 | -0.080004 | 17.014 | +577.469 | -1572-03-30 22:00:00 | P |
| H.sphere.x | −1000…−1 | 30,375 | -0.085027 | 17.416 | +670.671 | -0549-11-26 05:00:00 | C |
| H.sphere.x | 0…999 | 30,375 | -0.025546 | 17.019 | -939.562 | 0410-05-10 13:00:00 | C |
| H.sphere.x | 1000…1699 | 21,266 | 0.017263 | 16.364 | -526.86 | 1329-11-17 17:00:00 | P |
| H.sphere.x | 1700…1899 | 6,075 | 0.14903 | 16.648 | +392.572 | 1727-09-18 18:00:00 | P |
| H.sphere.x | 1900…2100 | 6,106 | -0.13188 | 14.228 | -303.837 | 1919-10-14 20:00:00 | P |
| H.sphere.x | ≥2101 | 27,308 | -0.015229 | 16.663 | -838 | 2981-04-01 08:00:00 | P |
| H.sphere.sep | All | 151,887 | 7.2219 | 7.7015 | +14.344 | 0795-11-05 21:00:00 | N |
| H.sphere.sep | <−1000 | 30,382 | 7.2155 | 7.6952 | +14.2575 | -1926-02-15 09:00:00 | N |
| H.sphere.sep | −1000…−1 | 30,375 | 7.2185 | 7.698 | +14.3319 | -0220-01-09 00:00:00 | N |
| H.sphere.sep | 0…999 | 30,375 | 7.2225 | 7.702 | +14.344 | 0795-11-05 21:00:00 | N |
| H.sphere.sep | 1000…1699 | 21,266 | 7.2244 | 7.704 | +14.2769 | 1184-11-25 21:00:00 | N |
| H.sphere.sep | 1700…1899 | 6,075 | 7.2241 | 7.7038 | +14.165 | 1734-12-12 21:00:00 | N |
| H.sphere.sep | 1900…2100 | 6,106 | 7.2279 | 7.7079 | +14.2961 | 1991-07-11 09:00:00 | N |
| H.sphere.sep | ≥2101 | 27,308 | 7.2283 | 7.7078 | +14.2907 | 2937-05-02 09:00:00 | N |
| H.solar.y | All | 151,887 | 6.4661 | 6.8105 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solar.y | <−1000 | 30,382 | 6.469 | 6.813 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solar.y | −1000…−1 | 30,375 | 6.4667 | 6.8119 | +8.95279 | -0978-11-15 06:00:00 | Q |
| H.solar.y | 0…999 | 30,375 | 6.4659 | 6.8105 | +8.94763 | 0797-12-10 12:00:00 | Q |
| H.solar.y | 1000…1699 | 21,266 | 6.4641 | 6.8089 | +8.94385 | 1003-12-19 09:00:00 | P |
| H.solar.y | 1700…1899 | 6,075 | 6.4675 | 6.8108 | +8.93514 | 1869-12-31 22:00:00 | P |
| H.solar.y | 1900…2100 | 6,106 | 6.462 | 6.8063 | +8.93692 | 1963-01-08 22:00:00 | P |
| H.solar.y | ≥2101 | 27,308 | 6.4643 | 6.8081 | +8.93631 | 2302-01-11 22:00:00 | P |
| H.solar.x | All | 151,887 | 0.00028952 | 0.051621 | +7.05422 | -0328-07-25 11:00:00 | C |
| H.solar.x | <−1000 | 30,382 | 4.7438e-05 | 0.044326 | -1.72606 | -1050-11-19 02:00:00 | C |
| H.solar.x | −1000…−1 | 30,375 | 9.699e-05 | 0.062492 | +7.05422 | -0328-07-25 11:00:00 | C |
| H.solar.x | 0…999 | 30,375 | -0.00024502 | 0.04403 | -1.34825 | 0788-05-19 04:00:00 | P |
| H.solar.x | 1000…1699 | 21,266 | 0.0004681 | 0.046186 | +1.3564 | 1242-11-20 19:00:00 | C |
| H.solar.x | 1700…1899 | 6,075 | 0.0016173 | 0.064712 | +2.67106 | 1817-11-22 15:00:00 | P |
| H.solar.x | 1900…2100 | 6,106 | 0.00075884 | 0.051934 | +1.60261 | 2094-11-19 15:00:00 | P |
| H.solar.x | ≥2101 | 27,308 | 0.0008282 | 0.054215 | +2.7389 | 2125-11-22 15:00:00 | P |
| H.solar.sep | All | 151,887 | 6.4661 | 6.8105 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solar.sep | <−1000 | 30,382 | 6.469 | 6.813 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solar.sep | −1000…−1 | 30,375 | 6.4667 | 6.8119 | +8.95279 | -0978-11-15 06:00:00 | Q |
| H.solar.sep | 0…999 | 30,375 | 6.4659 | 6.8106 | +8.94763 | 0797-12-10 12:00:00 | Q |
| H.solar.sep | 1000…1699 | 21,266 | 6.4641 | 6.8089 | +8.94386 | 1003-12-19 09:00:00 | P |
| H.solar.sep | 1700…1899 | 6,075 | 6.4675 | 6.8108 | +8.93516 | 1869-12-31 22:00:00 | P |
| H.solar.sep | 1900…2100 | 6,106 | 6.462 | 6.8064 | +8.93693 | 1963-01-08 22:00:00 | P |
| H.solar.sep | ≥2101 | 27,308 | 6.4643 | 6.8081 | +8.93633 | 2302-01-11 22:00:00 | P |
| H.linearH.y | All | 3,941 | 0.46585 | 1.2505 | +2.81287 | -1279-12-13 20:00:00 | C |
| H.linearH.y | <−1000 | 817 | 0.3907 | 1.2073 | +2.81287 | -1279-12-13 20:00:00 | C |
| H.linearH.y | −1000…−1 | 796 | 0.51218 | 1.2626 | +2.74373 | -0837-11-19 13:00:00 | P |
| H.linearH.y | 0…999 | 818 | 0.41492 | 1.2275 | +2.72268 | 0975-09-13 12:00:00 | Q |
| H.linearH.y | 1000…1699 | 538 | 0.51899 | 1.3159 | +2.79647 | 1402-05-27 15:00:00 | C |
| H.linearH.y | 1700…1899 | 153 | 0.51759 | 1.2339 | +2.7089 | 1791-06-13 22:00:00 | C |
| H.linearH.y | 1900…2100 | 144 | 0.48758 | 1.269 | +2.69172 | 1939-07-16 21:00:00 | S |
| H.linearH.y | ≥2101 | 675 | 0.50517 | 1.2612 | +2.80457 | 2604-11-11 10:00:00 | C |
| H.linearH.x | All | 3,941 | 5.8281e-12 | 9.174e-11 | +3.664e-10 | -1629-10-16 03:00:00 | N |
| H.linearH.x | <−1000 | 817 | 7.8763e-12 | 9.2835e-11 | +3.664e-10 | -1629-10-16 03:00:00 | N |
| H.linearH.x | −1000…−1 | 796 | 3.2221e-12 | 9.0274e-11 | +3.664e-10 | -0466-10-07 21:00:00 | N |
| H.linearH.x | 0…999 | 818 | 7.5587e-13 | 9.1442e-11 | +3.664e-10 | 0014-10-19 00:00:00 | N |
| H.linearH.x | 1000…1699 | 538 | 8.0874e-12 | 9.27e-11 | +3.664e-10 | 1301-11-14 18:00:00 | N |
| H.linearH.x | 1700…1899 | 153 | 1.2273e-11 | 9.0015e-11 | +3.664e-10 | 1824-08-31 15:00:00 | S |
| H.linearH.x | 1900…2100 | 144 | 1.9083e-12 | 8.7367e-11 | +3.664e-10 | 1933-04-02 00:00:00 | N |
| H.linearH.x | ≥2101 | 675 | 1.0144e-11 | 9.3001e-11 | +3.664e-10 | 2386-06-14 03:00:00 | N |
| H.linearH.sep | All | 3,941 | 1.0542 | 1.2505 | +2.81287 | -1279-12-13 20:00:00 | C |
| H.linearH.sep | <−1000 | 817 | 1.0036 | 1.2073 | +2.81287 | -1279-12-13 20:00:00 | C |
| H.linearH.sep | −1000…−1 | 796 | 1.0676 | 1.2626 | +2.74373 | -0837-11-19 13:00:00 | P |
| H.linearH.sep | 0…999 | 818 | 1.0358 | 1.2275 | +2.72268 | 0975-09-13 12:00:00 | Q |
| H.linearH.sep | 1000…1699 | 538 | 1.1259 | 1.3159 | +2.79647 | 1402-05-27 15:00:00 | C |
| H.linearH.sep | 1700…1899 | 153 | 1.0118 | 1.2339 | +2.7089 | 1791-06-13 22:00:00 | C |
| H.linearH.sep | 1900…2100 | 144 | 1.0846 | 1.269 | +2.69172 | 1939-07-16 21:00:00 | S |
| H.linearH.sep | ≥2101 | 675 | 1.0679 | 1.2612 | +2.80457 | 2604-11-11 10:00:00 | C |
| H.sphereH.y | All | 3,941 | -2.037 | 2.7891 | -7.42938 | 1096-11-10 15:00:00 | N |
| H.sphereH.y | <−1000 | 817 | -2.0485 | 2.8149 | -7.21654 | -1508-07-12 03:00:00 | N |
| H.sphereH.y | −1000…−1 | 796 | -1.9994 | 2.7373 | -7.34495 | -0558-12-14 12:00:00 | N |
| H.sphereH.y | 0…999 | 818 | -2.047 | 2.7908 | -7.19022 | 0704-01-13 12:00:00 | N |
| H.sphereH.y | 1000…1699 | 538 | -1.9627 | 2.6837 | -7.42938 | 1096-11-10 15:00:00 | N |
| H.sphereH.y | 1700…1899 | 153 | -2.0206 | 2.802 | -6.99849 | 1771-01-01 15:00:00 | N |
| H.sphereH.y | 1900…2100 | 144 | -2.1348 | 2.9296 | -7.17979 | 1950-11-10 06:00:00 | N |
| H.sphereH.y | ≥2101 | 675 | -2.0973 | 2.864 | -7.22605 | 2343-09-09 09:00:00 | N |
| H.sphereH.x | All | 3,941 | 0.056078 | 7.4963 | +12.126 | 2688-04-21 03:00:00 | N |
| H.sphereH.x | <−1000 | 817 | -0.037572 | 7.5053 | -12.0183 | -1629-05-16 00:00:00 | N |
| H.sphereH.x | −1000…−1 | 796 | -0.14289 | 7.4506 | -11.8711 | -0452-03-07 21:00:00 | N |
| H.sphereH.x | 0…999 | 818 | 0.45495 | 7.5376 | +11.9329 | 0414-05-03 03:00:00 | N |
| H.sphereH.x | 1000…1699 | 538 | -0.40284 | 7.4073 | -12.0112 | 1683-10-19 15:00:00 | N |
| H.sphereH.x | 1700…1899 | 153 | 0.63984 | 7.4106 | +11.4639 | 1895-12-08 21:00:00 | N |
| H.sphereH.x | 1900…2100 | 144 | 0.24869 | 7.5358 | +11.8767 | 1944-02-25 06:00:00 | N |
| H.sphereH.x | ≥2101 | 675 | 0.11305 | 7.5703 | +12.126 | 2688-04-21 03:00:00 | N |
| H.sphereH.sep | All | 3,941 | 7.4996 | 7.997 | +14.0724 | 2688-04-21 03:00:00 | N |
| H.sphereH.sep | <−1000 | 817 | 7.4831 | 8.0144 | +13.9466 | -1629-05-16 00:00:00 | N |
| H.sphereH.sep | −1000…−1 | 796 | 7.4563 | 7.9361 | +13.8221 | -0452-03-07 21:00:00 | N |
| H.sphereH.sep | 0…999 | 818 | 7.5538 | 8.0362 | +13.8943 | 0883-11-20 03:00:00 | N |
| H.sphereH.sep | 1000…1699 | 538 | 7.4243 | 7.877 | +13.9762 | 1683-10-19 15:00:00 | N |
| H.sphereH.sep | 1700…1899 | 153 | 7.3283 | 7.9213 | +13.4169 | 1895-12-08 21:00:00 | N |
| H.sphereH.sep | 1900…2100 | 144 | 7.5945 | 8.0837 | +13.8587 | 1944-02-25 06:00:00 | N |
| H.sphereH.sep | ≥2101 | 675 | 7.5834 | 8.0925 | +14.0724 | 2688-04-21 03:00:00 | N |
| H.solarH.y | All | 3,937 | 8.7857 | 8.7864 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solarH.y | <−1000 | 786 | 8.7851 | 8.7858 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solarH.y | −1000…−1 | 822 | 8.7866 | 8.7873 | +8.95279 | -0978-11-15 06:00:00 | Q |
| H.solarH.y | 0…999 | 802 | 8.7864 | 8.787 | +8.94763 | 0797-12-10 12:00:00 | Q |
| H.solarH.y | 1000…1699 | 579 | 8.7859 | 8.7867 | +8.94385 | 1003-12-19 09:00:00 | P |
| H.solarH.y | 1700…1899 | 137 | 8.7851 | 8.7857 | +8.93514 | 1869-12-31 22:00:00 | P |
| H.solarH.y | 1900…2100 | 150 | 8.7924 | 8.793 | +8.93692 | 1963-01-08 22:00:00 | P |
| H.solarH.y | ≥2101 | 661 | 8.7826 | 8.7833 | +8.93631 | 2302-01-11 22:00:00 | P |
| H.solarH.x | All | 3,937 | 0.00061445 | 0.019698 | +0.0294478 | -1748-09-21 15:00:00 | N |
| H.solarH.x | <−1000 | 786 | 0.00032106 | 0.019287 | +0.0294478 | -1748-09-21 15:00:00 | N |
| H.solarH.x | −1000…−1 | 822 | -0.00010799 | 0.019096 | -0.0293362 | -0580-09-24 21:00:00 | N |
| H.solarH.x | 0…999 | 802 | 0.00021089 | 0.01876 | -0.029213 | 0248-09-25 18:00:00 | N |
| H.solarH.x | 1000…1699 | 579 | 0.0020342 | 0.020303 | -0.0282941 | 1626-10-13 15:00:00 | N |
| H.solarH.x | 1700…1899 | 137 | 0.00047053 | 0.020947 | -0.0282458 | 1844-10-15 15:00:00 | N |
| H.solarH.x | 1900…2100 | 150 | 0.0019693 | 0.020924 | -0.0281553 | 2062-10-17 15:00:00 | N |
| H.solarH.x | ≥2101 | 661 | 0.00083015 | 0.0209 | -0.0282067 | 2223-10-14 15:00:00 | N |
| H.solarH.sep | All | 3,937 | 8.7857 | 8.7864 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solarH.sep | <−1000 | 786 | 8.7851 | 8.7859 | +8.95525 | -1541-10-30 09:00:00 | Q |
| H.solarH.sep | −1000…−1 | 822 | 8.7866 | 8.7873 | +8.95279 | -0978-11-15 06:00:00 | Q |
| H.solarH.sep | 0…999 | 802 | 8.7864 | 8.7871 | +8.94763 | 0797-12-10 12:00:00 | Q |
| H.solarH.sep | 1000…1699 | 579 | 8.786 | 8.7867 | +8.94386 | 1003-12-19 09:00:00 | P |
| H.solarH.sep | 1700…1899 | 137 | 8.7851 | 8.7857 | +8.93516 | 1869-12-31 22:00:00 | P |
| H.solarH.sep | 1900…2100 | 150 | 8.7924 | 8.7931 | +8.93693 | 1963-01-08 22:00:00 | P |
| H.solarH.sep | ≥2101 | 661 | 8.7826 | 8.7833 | +8.93633 | 2302-01-11 22:00:00 | P |
| H.solarZ.y | All | 180 | 0.20972 | 0.22086 | +0.328186 | 0136-01-12 18:00:00 | P |
| H.solarZ.y | <−1000 | 21 | 0.20257 | 0.21245 | +0.307749 | -1932-01-19 04:00:00 | P |
| H.solarZ.y | −1000…−1 | 23 | 0.19502 | 0.21198 | +0.319854 | -0541-11-29 20:00:00 | P |
| H.solarZ.y | 0…999 | 24 | 0.23775 | 0.24679 | +0.328186 | 0136-01-12 18:00:00 | P |
| H.solarZ.y | 1000…1699 | 25 | 0.21638 | 0.22418 | +0.310125 | 1351-05-31 07:00:00 | C |
| H.solarZ.y | 1700…1899 | 14 | 0.18872 | 0.20654 | +0.296606 | 1874-05-24 07:00:00 | C |
| H.solarZ.y | 1900…2100 | 13 | 0.19759 | 0.20813 | +0.291789 | 2058-05-14 07:00:00 | C |
| H.solarZ.y | ≥2101 | 60 | 0.2114 | 0.22063 | +0.317018 | 2494-07-12 07:00:00 | C |
| H.solarZ.x | All | 180 | 0.18207 | 0.93839 | +7.05422 | -0328-07-25 11:00:00 | C |
| H.solarZ.x | <−1000 | 21 | 0.063476 | 0.68259 | +1.36462 | -1181-11-17 23:00:00 | P |
| H.solarZ.x | −1000…−1 | 23 | 0.20987 | 1.708 | +7.05422 | -0328-07-25 11:00:00 | C |
| H.solarZ.x | 0…999 | 24 | 0.058066 | 0.51625 | -1.24901 | 0742-07-24 08:00:00 | C |
| H.solarZ.x | 1000…1699 | 25 | -0.095685 | 0.68145 | -1.32369 | 1509-11-22 15:00:00 | P |
| H.solarZ.x | 1700…1899 | 14 | 0.47588 | 1.0807 | +2.67106 | 1817-11-22 15:00:00 | P |
| H.solarZ.x | 1900…2100 | 13 | 0.4414 | 0.74417 | +1.60261 | 2094-11-19 15:00:00 | P |
| H.solarZ.x | ≥2101 | 60 | 0.2535 | 0.81722 | +2.7389 | 2125-11-22 15:00:00 | P |
| H.solarZ.sep | All | 180 | 0.21026 | 0.22126 | +0.328294 | 0136-01-12 18:00:00 | P |
| H.solarZ.sep | <−1000 | 21 | 0.20308 | 0.2129 | +0.308272 | -1932-01-19 04:00:00 | P |
| H.solarZ.sep | −1000…−1 | 23 | 0.19582 | 0.2124 | +0.319854 | -0541-11-29 20:00:00 | P |
| H.solarZ.sep | 0…999 | 24 | 0.23808 | 0.24708 | +0.328294 | 0136-01-12 18:00:00 | P |
| H.solarZ.sep | 1000…1699 | 25 | 0.21688 | 0.22459 | +0.310152 | 1351-05-31 07:00:00 | C |
| H.solarZ.sep | 1700…1899 | 14 | 0.18939 | 0.20698 | +0.297101 | 1874-05-24 07:00:00 | C |
| H.solarZ.sep | 1900…2100 | 13 | 0.19809 | 0.20849 | +0.292142 | 2058-05-14 07:00:00 | C |
| H.solarZ.sep | ≥2101 | 60 | 0.21192 | 0.22104 | +0.317136 | 2494-07-12 07:00:00 | C |
| H.ball.sep | All | 151,887 | 13.37 | 14.306 | +34.9945 | -1859-08-16 12:00:00 | N |
| H.ball.sep | <−1000 | 30,382 | 13.767 | 14.851 | +34.9945 | -1859-08-16 12:00:00 | N |
| H.ball.sep | −1000…−1 | 30,375 | 13.409 | 14.457 | +29.8894 | -0836-07-29 12:00:00 | N |
| H.ball.sep | 0…999 | 30,375 | 13.313 | 14.26 | +29.482 | 0000-07-17 18:00:00 | N |
| H.ball.sep | 1000…1699 | 21,266 | 13.085 | 13.861 | +26.2634 | 1677-02-02 15:00:00 | N |
| H.ball.sep | 1700…1899 | 6,075 | 13.121 | 13.877 | +24.9516 | 1859-01-16 21:00:00 | N |
| H.ball.sep | 1900…2100 | 6,106 | 13.119 | 13.888 | +24.4836 | 2076-08-17 18:00:00 | N |
| H.ball.sep | ≥2101 | 27,308 | 13.281 | 14.093 | +28.8035 | 2820-10-13 15:00:00 | N |
| H.ell.sep | All | 151,887 | 11.2 | 12.041 | +26.0512 | -1860-02-21 19:00:00 | P |
| H.ell.sep | <−1000 | 30,382 | 11.572 | 12.705 | +26.0512 | -1860-02-21 19:00:00 | P |
| H.ell.sep | −1000…−1 | 30,375 | 11.21 | 12.225 | +23.5529 | -0185-02-11 00:00:00 | P |
| H.ell.sep | 0…999 | 30,375 | 11.143 | 11.981 | +23.7195 | 0075-02-19 17:00:00 | C |
| H.ell.sep | 1000…1699 | 21,266 | 10.93 | 11.502 | +19.7883 | 1508-02-01 00:00:00 | P |
| H.ell.sep | 1700…1899 | 6,075 | 10.973 | 11.521 | +19.3165 | 1806-02-03 20:00:00 | C |
| H.ell.sep | 1900…2100 | 6,106 | 10.973 | 11.53 | +19.2114 | 2094-11-19 15:00:00 | C |
| H.ell.sep | ≥2101 | 27,308 | 11.149 | 11.775 | +21.1717 | 2820-10-13 15:00:00 | S |
| H.add.sep | All | 151,887 | 11.419 | 12.248 | +26.4891 | -1989-01-12 18:00:00 | P |
| H.add.sep | <−1000 | 30,382 | 11.909 | 12.995 | +26.4891 | -1989-01-12 18:00:00 | P |
| H.add.sep | −1000…−1 | 30,375 | 11.551 | 12.616 | +24.905 | -0352-02-08 07:00:00 | P |
| H.add.sep | 0…999 | 30,375 | 11.195 | 11.903 | +22.9005 | 0039-02-11 06:00:00 | N |
| H.add.sep | 1000…1699 | 21,266 | 11.186 | 11.826 | +20.0892 | 1081-02-19 01:00:00 | P |
| H.add.sep | 1700…1899 | 6,075 | 11.137 | 11.7 | +18.3357 | 1731-03-05 18:00:00 | N |
| H.add.sep | 1900…2100 | 6,106 | 11.127 | 11.695 | +18.4845 | 2038-10-25 06:00:00 | C |
| H.add.sep | ≥2101 | 27,308 | 11.289 | 11.911 | +21.2654 | 2950-11-05 13:00:00 | P |

</details>

<details><summary>R · parallax in arcseconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| R.linear.y | All | 1,826,251 | -0.08978 | 21.402 | +33.1562 | -1231-11-09 05:56:55 | C |
| R.linear.y | <−1000 | 365,272 | -0.090659 | 21.394 | +33.1562 | -1231-11-09 05:56:55 | C |
| R.linear.y | −1000…−1 | 365,242 | -0.089082 | 21.398 | +33.1409 | -0364-10-31 04:23:49 | N |
| R.linear.y | 0…999 | 365,244 | -0.09008 | 21.402 | +33.1299 | 0136-11-10 22:43:12 | Q |
| R.linear.y | 1000…1699 | 255,670 | -0.088856 | 21.405 | +33.1523 | 1585-01-16 05:22:46 | P |
| R.linear.y | 1700…1899 | 73,048 | -0.095719 | 21.404 | +33.083 | 1855-01-18 15:02:53 | Q |
| R.linear.y | 1900…2100 | 73,414 | -0.088817 | 21.41 | +33.1286 | 1990-12-02 07:24:09 | Q |
| R.linear.y | ≥2101 | 328,361 | -0.08886 | 21.409 | +33.1374 | 2193-11-09 03:55:50 | P |
| R.linear.x | All | 1,826,251 | -5.1177e-12 | 2.5492e-10 | +9.12336e-08 | 2980-10-17 22:21:57 | C |
| R.linear.x | <−1000 | 365,272 | -5.5064e-12 | 2.6465e-10 | -6.92496e-08 | -1410-04-25 12:03:26 | Q |
| R.linear.x | −1000…−1 | 365,242 | -5.2669e-12 | 2.5078e-10 | +6.82878e-08 | -0634-12-09 17:50:11 | P |
| R.linear.x | 0…999 | 365,244 | -5.2028e-12 | 2.3054e-10 | -5.53264e-08 | 0263-04-27 07:03:55 | P |
| R.linear.x | 1000…1699 | 255,670 | -5.4373e-12 | 2.1869e-10 | -3.46248e-08 | 1608-10-16 21:12:16 | P |
| R.linear.x | 1700…1899 | 73,048 | -3.6195e-12 | 2.3257e-10 | -2.64724e-08 | 1888-07-10 07:53:44 | C |
| R.linear.x | 1900…2100 | 73,414 | -5.3324e-12 | 2.1156e-10 | +1.6488e-08 | 1941-10-04 16:35:06 | Q |
| R.linear.x | ≥2101 | 328,361 | -4.4612e-12 | 3.085e-10 | +9.12336e-08 | 2980-10-17 22:21:57 | C |
| R.linear.sep | All | 1,826,251 | 19.683 | 21.402 | +33.1562 | -1231-11-09 05:56:55 | C |
| R.linear.sep | <−1000 | 365,272 | 19.672 | 21.394 | +33.1562 | -1231-11-09 05:56:55 | C |
| R.linear.sep | −1000…−1 | 365,242 | 19.678 | 21.398 | +33.1409 | -0364-10-31 04:23:49 | N |
| R.linear.sep | 0…999 | 365,244 | 19.686 | 21.402 | +33.1299 | 0136-11-10 22:43:12 | Q |
| R.linear.sep | 1000…1699 | 255,670 | 19.686 | 21.405 | +33.1523 | 1585-01-16 05:22:46 | P |
| R.linear.sep | 1700…1899 | 73,048 | 19.685 | 21.404 | +33.083 | 1855-01-18 15:02:53 | Q |
| R.linear.sep | 1900…2100 | 73,414 | 19.692 | 21.41 | +33.1286 | 1990-12-02 07:24:09 | Q |
| R.linear.sep | ≥2101 | 328,361 | 19.694 | 21.409 | +33.1374 | 2193-11-09 03:55:50 | P |
| R.sphere.y | All | 1,826,251 | -3.7858 | 5.2905 | -14.3591 | 1831-12-18 21:41:11 | N |
| R.sphere.y | <−1000 | 365,272 | -3.7728 | 5.2821 | -14.2923 | -1221-12-19 06:54:55 | N |
| R.sphere.y | −1000…−1 | 365,242 | -3.7778 | 5.2857 | -14.3387 | -0228-02-06 02:21:17 | N |
| R.sphere.y | 0…999 | 365,244 | -3.7867 | 5.2914 | -14.2857 | 0671-11-24 22:48:52 | N |
| R.sphere.y | 1000…1699 | 255,670 | -3.792 | 5.2947 | -14.2861 | 1611-07-10 10:28:48 | N |
| R.sphere.y | 1700…1899 | 73,048 | -3.79 | 5.2921 | -14.3591 | 1831-12-18 21:41:11 | N |
| R.sphere.y | 1900…2100 | 73,414 | -3.7977 | 5.2995 | -14.3238 | 2001-01-10 23:14:03 | N |
| R.sphere.y | ≥2101 | 328,361 | -3.7997 | 5.2986 | -14.3185 | 2320-02-23 21:23:26 | N |
| R.sphere.x | All | 1,826,251 | 0.00022935 | 23.52 | +18393.6 | 0957-07-06 08:24:13 | C |
| R.sphere.x | <−1000 | 365,272 | 0.021103 | 15.924 | +2907.74 | -1421-05-08 22:50:38 | C |
| R.sphere.x | −1000…−1 | 365,242 | -0.041369 | 19.446 | -7522.31 | -0634-12-09 17:50:11 | P |
| R.sphere.x | 0…999 | 365,244 | 0.044526 | 34.079 | +18393.6 | 0957-07-06 08:24:13 | C |
| R.sphere.x | 1000…1699 | 255,670 | -0.021507 | 14.167 | -1261.95 | 1500-04-12 05:54:34 | P |
| R.sphere.x | 1700…1899 | 73,048 | 0.098969 | 41.647 | +10459.9 | 1888-07-10 07:53:44 | C |
| R.sphere.x | 1900…2100 | 73,414 | 0.027359 | 15.222 | +1469.12 | 1937-09-27 21:41:28 | P |
| R.sphere.x | ≥2101 | 328,361 | -0.037099 | 22.096 | -8703.1 | 2906-09-02 01:47:32 | C |
| R.sphere.sep | All | 1,826,251 | 7.4102 | 8.5285 | +14.3663 | 2824-02-05 22:34:30 | N |
| R.sphere.sep | <−1000 | 365,272 | 7.4037 | 8.5216 | +14.3598 | -1221-12-19 06:54:55 | N |
| R.sphere.sep | −1000…−1 | 365,242 | 7.4068 | 8.5249 | +14.3408 | -0291-01-12 00:32:23 | N |
| R.sphere.sep | 0…999 | 365,244 | 7.4108 | 8.5291 | +14.3544 | 0231-01-06 01:32:04 | N |
| R.sphere.sep | 1000…1699 | 255,670 | 7.4128 | 8.5313 | +14.3288 | 1467-10-22 23:47:31 | N |
| R.sphere.sep | 1700…1899 | 73,048 | 7.4121 | 8.5306 | +14.3613 | 1831-12-18 21:41:11 | N |
| R.sphere.sep | 1900…2100 | 73,414 | 7.416 | 8.5347 | +14.3464 | 1937-12-17 21:10:49 | N |
| R.sphere.sep | ≥2101 | 328,361 | 7.4167 | 8.5355 | +14.3663 | 2824-02-05 22:34:30 | N |
| R.solar.y | All | 1,826,251 | 6.6406 | 6.95 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solar.y | <−1000 | 365,272 | 6.6421 | 6.9516 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solar.y | −1000…−1 | 365,242 | 6.6413 | 6.9508 | +8.95283 | -1000-11-12 18:01:12 | Q |
| R.solar.y | 0…999 | 365,244 | 6.6405 | 6.95 | +8.94858 | 0162-12-10 01:42:53 | Q |
| R.solar.y | 1000…1699 | 255,670 | 6.6399 | 6.9493 | +8.94719 | 1019-12-17 23:37:25 | Q |
| R.solar.y | 1700…1899 | 73,048 | 6.6397 | 6.9491 | +8.94458 | 1719-12-27 23:13:09 | Q |
| R.solar.y | 1900…2100 | 73,414 | 6.6393 | 6.9487 | +8.94359 | 1904-01-02 23:13:01 | Q |
| R.solar.y | ≥2101 | 328,361 | 6.639 | 6.9483 | +8.94216 | 2162-01-03 23:18:53 | Q |
| R.solar.x | All | 1,826,251 | -0.0001217 | 0.044825 | -21.4294 | -0489-11-20 19:45:57 | P |
| R.solar.x | <−1000 | 365,272 | -0.00022936 | 0.03813 | -1.92887 | -1245-11-18 23:23:11 | P |
| R.solar.x | −1000…−1 | 365,242 | -0.00031791 | 0.056163 | -21.4294 | -0489-11-20 19:45:57 | P |
| R.solar.x | 0…999 | 365,244 | -0.00024034 | 0.041003 | -2.6547 | 0963-01-20 19:37:42 | C |
| R.solar.x | 1000…1699 | 255,670 | -0.0003282 | 0.046682 | -5.95418 | 1689-05-19 06:52:43 | C |
| R.solar.x | 1700…1899 | 73,048 | -7.1563e-05 | 0.042886 | -5.43983 | 1772-05-19 06:52:50 | C |
| R.solar.x | 1900…2100 | 73,414 | 0.00017141 | 0.037099 | +2.17965 | 2051-01-21 19:09:27 | C |
| R.solar.x | ≥2101 | 328,361 | 0.00043238 | 0.042016 | +3.0227 | 2217-01-21 19:15:57 | C |
| R.solar.sep | All | 1,826,251 | 6.6406 | 6.95 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solar.sep | <−1000 | 365,272 | 6.6421 | 6.9516 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solar.sep | −1000…−1 | 365,242 | 6.6414 | 6.9508 | +8.95283 | -1000-11-12 18:01:12 | Q |
| R.solar.sep | 0…999 | 365,244 | 6.6406 | 6.95 | +8.94858 | 0162-12-10 01:42:53 | Q |
| R.solar.sep | 1000…1699 | 255,670 | 6.6399 | 6.9493 | +8.94719 | 1019-12-17 23:37:25 | Q |
| R.solar.sep | 1700…1899 | 73,048 | 6.6397 | 6.9491 | +8.94458 | 1719-12-27 23:13:09 | Q |
| R.solar.sep | 1900…2100 | 73,414 | 6.6393 | 6.9487 | +8.94359 | 1904-01-02 23:13:01 | Q |
| R.solar.sep | ≥2101 | 328,361 | 6.639 | 6.9484 | +8.94216 | 2162-01-03 23:18:53 | Q |
| R.linearH.y | All | 51,483 | 0.46572 | 1.2404 | +2.88558 | -0882-10-10 17:57:08 | Q |
| R.linearH.y | <−1000 | 10,294 | 0.46905 | 1.2325 | +2.84391 | -1434-05-22 08:37:15 | C |
| R.linearH.y | −1000…−1 | 10,375 | 0.47199 | 1.251 | +2.88558 | -0882-10-10 17:57:08 | Q |
| R.linearH.y | 0…999 | 10,242 | 0.46334 | 1.2409 | +2.84921 | 0287-11-22 16:11:28 | N |
| R.linearH.y | 1000…1699 | 7,243 | 0.46939 | 1.239 | +2.82476 | 1469-05-22 00:18:07 | Q |
| R.linearH.y | 1700…1899 | 2,063 | 0.47291 | 1.237 | +2.80981 | 1897-06-15 01:15:26 | N |
| R.linearH.y | 1900…2100 | 2,103 | 0.46278 | 1.2457 | +2.83896 | 2065-05-20 01:17:37 | N |
| R.linearH.y | ≥2101 | 9,163 | 0.4537 | 1.2372 | +2.83007 | 2941-05-02 19:13:19 | N |
| R.linearH.x | All | 51,483 | -6.7673e-12 | 9.6785e-11 | -4.58e-10 | 1184-08-31 17:49:00 | N |
| R.linearH.x | <−1000 | 10,294 | -6.4936e-12 | 9.5167e-11 | -4.122e-10 | -1050-01-21 16:44:42 | N |
| R.linearH.x | −1000…−1 | 10,375 | -7.999e-12 | 9.7245e-11 | -3.893e-10 | -0968-08-24 03:03:11 | N |
| R.linearH.x | 0…999 | 10,242 | -5.5338e-12 | 9.7157e-11 | -4.122e-10 | 0003-04-26 12:21:35 | N |
| R.linearH.x | 1000…1699 | 7,243 | -6.7786e-12 | 9.6837e-11 | -4.58e-10 | 1184-08-31 17:49:00 | N |
| R.linearH.x | 1700…1899 | 2,063 | -6.4715e-12 | 9.7745e-11 | +3.664e-10 | 1706-02-11 12:29:44 | N |
| R.linearH.x | 1900…2100 | 2,103 | -5.8257e-12 | 9.8303e-11 | +3.664e-10 | 1911-11-21 23:43:50 | Q |
| R.linearH.x | ≥2101 | 9,163 | -7.3326e-12 | 9.7041e-11 | -4.58e-10 | 2858-04-13 10:53:32 | N |
| R.linearH.sep | All | 51,483 | 1.0444 | 1.2404 | +2.88558 | -0882-10-10 17:57:08 | Q |
| R.linearH.sep | <−1000 | 10,294 | 1.0372 | 1.2325 | +2.84391 | -1434-05-22 08:37:15 | C |
| R.linearH.sep | −1000…−1 | 10,375 | 1.0562 | 1.251 | +2.88558 | -0882-10-10 17:57:08 | Q |
| R.linearH.sep | 0…999 | 10,242 | 1.0443 | 1.2409 | +2.84921 | 0287-11-22 16:11:28 | N |
| R.linearH.sep | 1000…1699 | 7,243 | 1.041 | 1.239 | +2.82476 | 1469-05-22 00:18:07 | Q |
| R.linearH.sep | 1700…1899 | 2,063 | 1.0402 | 1.237 | +2.80981 | 1897-06-15 01:15:26 | N |
| R.linearH.sep | 1900…2100 | 2,103 | 1.0508 | 1.2457 | +2.83896 | 2065-05-20 01:17:37 | N |
| R.linearH.sep | ≥2101 | 9,163 | 1.0415 | 1.2372 | +2.83007 | 2941-05-02 19:13:19 | N |
| R.sphereH.y | All | 51,483 | -3.0085 | 3.9359 | -7.46955 | 2415-12-16 13:18:49 | N |
| R.sphereH.y | <−1000 | 10,294 | -3.0066 | 3.939 | -7.45221 | -1119-06-06 01:46:49 | N |
| R.sphereH.y | −1000…−1 | 10,375 | -3.0152 | 3.9409 | -7.45078 | -0133-11-29 17:52:04 | N |
| R.sphereH.y | 0…999 | 10,242 | -3.0121 | 3.9333 | -7.40364 | 0796-07-11 17:55:03 | N |
| R.sphereH.y | 1000…1699 | 7,243 | -3.0092 | 3.9425 | -7.40294 | 1318-05-11 21:18:02 | N |
| R.sphereH.y | 1700…1899 | 2,063 | -3.0122 | 3.9581 | -7.40699 | 1897-06-15 01:15:26 | N |
| R.sphereH.y | 1900…2100 | 2,103 | -2.982 | 3.9204 | -7.44831 | 2065-05-20 01:17:37 | N |
| R.sphereH.y | ≥2101 | 9,163 | -3.0039 | 3.9227 | -7.46955 | 2415-12-16 13:18:49 | N |
| R.sphereH.x | All | 51,483 | -4.6036e-05 | 8.0788 | -12.1792 | 0901-03-28 17:11:13 | N |
| R.sphereH.x | <−1000 | 10,294 | 0.042041 | 8.05 | +12.1725 | -1625-03-22 03:07:14 | N |
| R.sphereH.x | −1000…−1 | 10,375 | 0.046439 | 8.0822 | -12.1756 | -0016-09-11 18:32:24 | N |
| R.sphereH.x | 0…999 | 10,242 | -0.070224 | 8.0912 | -12.1792 | 0901-03-28 17:11:13 | N |
| R.sphereH.x | 1000…1699 | 7,243 | -0.015511 | 8.077 | -12.1649 | 1144-10-05 15:48:40 | N |
| R.sphereH.x | 1700…1899 | 2,063 | 0.0039877 | 8.0351 | +12.1004 | 1878-08-29 04:49:55 | N |
| R.sphereH.x | 1900…2100 | 2,103 | 0.12203 | 8.066 | +12.1034 | 2006-10-06 15:03:51 | N |
| R.sphereH.x | ≥2101 | 9,163 | -0.038222 | 8.1076 | -12.1748 | 2236-09-16 03:57:39 | N |
| R.sphereH.sep | All | 51,483 | 8.0055 | 8.9851 | +14.1288 | 2236-09-16 03:57:39 | N |
| R.sphereH.sep | <−1000 | 10,294 | 7.9754 | 8.9606 | +14.1264 | -1625-03-22 03:07:14 | N |
| R.sphereH.sep | −1000…−1 | 10,375 | 8.0142 | 8.9903 | +14.1249 | -0016-09-11 18:32:24 | N |
| R.sphereH.sep | 0…999 | 10,242 | 8.0319 | 8.9951 | +14.1241 | 0901-03-28 17:11:13 | N |
| R.sphereH.sep | 1000…1699 | 7,243 | 7.991 | 8.9864 | +14.1142 | 1144-10-05 15:48:40 | N |
| R.sphereH.sep | 1700…1899 | 2,063 | 7.9259 | 8.9557 | +14.0401 | 1878-08-29 04:49:55 | N |
| R.sphereH.sep | 1900…2100 | 2,103 | 7.9567 | 8.9668 | +14.0703 | 2006-10-06 15:03:51 | N |
| R.sphereH.sep | ≥2101 | 9,163 | 8.0408 | 9.0052 | +14.1288 | 2236-09-16 03:57:39 | N |
| R.solarH.y | All | 51,010 | 8.7791 | 8.7798 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solarH.y | <−1000 | 9,915 | 8.7804 | 8.7812 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solarH.y | −1000…−1 | 10,107 | 8.7779 | 8.7786 | +8.95283 | -1000-11-12 18:01:12 | Q |
| R.solarH.y | 0…999 | 10,293 | 8.7781 | 8.7788 | +8.94858 | 0162-12-10 01:42:53 | Q |
| R.solarH.y | 1000…1699 | 7,209 | 8.7796 | 8.7802 | +8.94719 | 1019-12-17 23:37:25 | Q |
| R.solarH.y | 1700…1899 | 2,049 | 8.7801 | 8.7808 | +8.94458 | 1719-12-27 23:13:09 | Q |
| R.solarH.y | 1900…2100 | 2,063 | 8.7791 | 8.7798 | +8.94359 | 1904-01-02 23:13:01 | Q |
| R.solarH.y | ≥2101 | 9,374 | 8.7795 | 8.7801 | +8.94216 | 2162-01-03 23:18:53 | Q |
| R.solarH.x | All | 51,010 | 0.00027774 | 0.020845 | +0.0295033 | -1822-09-25 15:35:32 | N |
| R.solarH.x | <−1000 | 9,915 | 0.0004571 | 0.020777 | +0.0295033 | -1822-09-25 15:35:32 | N |
| R.solarH.x | −1000…−1 | 10,107 | 0.00042159 | 0.020769 | +0.0294198 | -0983-09-27 10:47:13 | N |
| R.solarH.x | 0…999 | 10,293 | 0.0001957 | 0.02081 | +0.0292896 | 0022-09-28 06:41:18 | N |
| R.solarH.x | 1000…1699 | 7,209 | 0.00024314 | 0.020911 | -0.0291409 | 1626-03-12 16:05:29 | N |
| R.solarH.x | 1700…1899 | 2,049 | 0.00019367 | 0.020952 | -0.0291768 | 1875-03-12 16:03:59 | N |
| R.solarH.x | 1900…2100 | 2,063 | 7.3405e-05 | 0.020928 | -0.0292007 | 2041-03-11 16:05:28 | N |
| R.solarH.x | ≥2101 | 9,374 | 0.00011295 | 0.020947 | -0.0293131 | 2963-03-13 17:13:24 | N |
| R.solarH.sep | All | 51,010 | 8.7791 | 8.7798 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solarH.sep | <−1000 | 9,915 | 8.7805 | 8.7812 | +8.95512 | -1884-10-27 23:08:44 | Q |
| R.solarH.sep | −1000…−1 | 10,107 | 8.7779 | 8.7786 | +8.95283 | -1000-11-12 18:01:12 | Q |
| R.solarH.sep | 0…999 | 10,293 | 8.7781 | 8.7788 | +8.94858 | 0162-12-10 01:42:53 | Q |
| R.solarH.sep | 1000…1699 | 7,209 | 8.7796 | 8.7803 | +8.94719 | 1019-12-17 23:37:25 | Q |
| R.solarH.sep | 1700…1899 | 2,049 | 8.7802 | 8.7808 | +8.94458 | 1719-12-27 23:13:09 | Q |
| R.solarH.sep | 1900…2100 | 2,063 | 8.7791 | 8.7798 | +8.94359 | 1904-01-02 23:13:01 | Q |
| R.solarH.sep | ≥2101 | 9,374 | 8.7795 | 8.7801 | +8.94216 | 2162-01-03 23:18:53 | Q |
| R.solarZ.y | All | 1,274 | 0.20122 | 0.21507 | +0.328033 | -1301-11-26 23:41:39 | P |
| R.solarZ.y | <−1000 | 281 | 0.21298 | 0.22322 | +0.328033 | -1301-11-26 23:41:39 | P |
| R.solarZ.y | −1000…−1 | 297 | 0.20266 | 0.21555 | +0.32693 | -0628-11-27 20:21:49 | P |
| R.solarZ.y | 0…999 | 287 | 0.20704 | 0.21994 | +0.326554 | 0128-11-29 17:38:05 | P |
| R.solarZ.y | 1000…1699 | 157 | 0.19216 | 0.2088 | +0.325552 | 1050-12-01 15:24:36 | P |
| R.solarZ.y | 1700…1899 | 40 | 0.18317 | 0.20079 | +0.310467 | 1725-05-31 06:52:44 | C |
| R.solarZ.y | 1900…2100 | 34 | 0.17496 | 0.19234 | +0.303934 | 1974-05-31 06:53:18 | C |
| R.solarZ.y | ≥2101 | 178 | 0.18791 | 0.20568 | +0.327298 | 2221-12-02 15:11:03 | P |
| R.solarZ.x | All | 1,274 | 0.098956 | 1.0414 | -21.4294 | -0489-11-20 19:45:57 | P |
| R.solarZ.x | <−1000 | 281 | 0.040611 | 0.70101 | -1.92887 | -1245-11-18 23:23:11 | P |
| R.solarZ.x | −1000…−1 | 297 | -0.0070778 | 1.5867 | -21.4294 | -0489-11-20 19:45:57 | P |
| R.solarZ.x | 0…999 | 287 | 0.16084 | 0.7285 | +2.45965 | 0350-11-21 17:02:31 | P |
| R.solarZ.x | 1000…1699 | 157 | -0.070854 | 1.1256 | -5.95418 | 1689-05-19 06:52:43 | C |
| R.solarZ.x | 1700…1899 | 40 | -0.063155 | 1.1302 | -5.43983 | 1772-05-19 06:52:50 | C |
| R.solarZ.x | 1900…2100 | 34 | 0.1503 | 0.54199 | -2.03912 | 1938-05-20 06:52:57 | C |
| R.solarZ.x | ≥2101 | 178 | 0.4446 | 0.6848 | +2.54015 | 2943-05-21 07:59:31 | C |
| R.solarZ.sep | All | 1,274 | 0.2017 | 0.21542 | +0.328226 | -1301-11-26 23:41:39 | P |
| R.solarZ.sep | <−1000 | 281 | 0.21348 | 0.22364 | +0.328226 | -1301-11-26 23:41:39 | P |
| R.solarZ.sep | −1000…−1 | 297 | 0.20327 | 0.21595 | +0.327034 | -0628-11-27 20:21:49 | P |
| R.solarZ.sep | 0…999 | 287 | 0.2075 | 0.22031 | +0.326587 | 0128-11-29 17:38:05 | P |
| R.solarZ.sep | 1000…1699 | 157 | 0.19268 | 0.20909 | +0.325552 | 1050-12-01 15:24:36 | P |
| R.solarZ.sep | 1700…1899 | 40 | 0.18366 | 0.20097 | +0.310469 | 1725-05-31 06:52:44 | C |
| R.solarZ.sep | 1900…2100 | 34 | 0.17523 | 0.19255 | +0.303943 | 1974-05-31 06:53:18 | C |
| R.solarZ.sep | ≥2101 | 178 | 0.18822 | 0.20592 | +0.327322 | 2221-12-02 15:11:03 | P |
| R.ball.sep | All | 1,826,251 | 15.942 | 18.913 | +86.4004 | -1990-01-05 09:03:01 | S |
| R.ball.sep | <−1000 | 365,272 | 25.574 | 30.987 | +86.4004 | -1990-01-05 09:03:01 | S |
| R.ball.sep | −1000…−1 | 365,242 | 13.467 | 14.373 | +31.1939 | -0921-10-07 01:17:23 | N |
| R.ball.sep | 0…999 | 365,244 | 13.481 | 14.33 | +29.6099 | 0727-02-15 06:20:11 | N |
| R.ball.sep | 1000…1699 | 255,670 | 13.511 | 14.336 | +28.709 | 1639-02-18 02:17:55 | N |
| R.ball.sep | 1700…1899 | 73,048 | 13.549 | 14.36 | +27.9179 | 1824-02-14 03:18:15 | N |
| R.ball.sep | 1900…2100 | 73,414 | 13.532 | 14.352 | +26.5204 | 2077-04-22 04:21:52 | N |
| R.ball.sep | ≥2101 | 328,361 | 13.681 | 14.532 | +28.3721 | 2504-05-14 04:13:22 | N |
| R.ell.sep | All | 1,826,251 | 13.485 | 16.866 | +84.1521 | -1990-01-06 23:51:32 | Q |
| R.ell.sep | <−1000 | 365,272 | 23.64 | 29.79 | +84.1521 | -1990-01-06 23:51:32 | Q |
| R.ell.sep | −1000…−1 | 365,242 | 10.851 | 11.552 | +24.2735 | -0643-11-07 20:25:45 | N |
| R.ell.sep | 0…999 | 365,244 | 10.884 | 11.488 | +21.7279 | 0820-02-21 13:16:09 | N |
| R.ell.sep | 1000…1699 | 255,670 | 10.931 | 11.493 | +20.4076 | 1081-02-02 19:58:01 | N |
| R.ell.sep | 1700…1899 | 73,048 | 10.977 | 11.523 | +19.4892 | 1825-03-04 01:46:20 | P |
| R.ell.sep | 1900…2100 | 73,414 | 10.962 | 11.514 | +19.172 | 1974-07-20 03:18:50 | C |
| R.ell.sep | ≥2101 | 328,361 | 11.119 | 11.736 | +21.1289 | 2521-11-16 00:40:11 | N |
| R.add.sep | All | 1,826,251 | 13.674 | 17.079 | +84.6017 | -1991-09-01 15:10:49 | N |
| R.add.sep | <−1000 | 365,272 | 23.768 | 30.035 | +84.6017 | -1991-09-01 15:10:49 | N |
| R.add.sep | −1000…−1 | 365,242 | 11.163 | 11.944 | +24.5081 | -0996-11-09 23:37:02 | S |
| R.add.sep | 0…999 | 365,244 | 11.038 | 11.609 | +20.0631 | 0839-02-20 10:40:29 | C |
| R.add.sep | 1000…1699 | 255,670 | 11.152 | 11.771 | +20.3528 | 1006-03-06 06:47:35 | Q |
| R.add.sep | 1700…1899 | 73,048 | 11.137 | 11.694 | +18.2144 | 1769-03-06 08:55:22 | C |
| R.add.sep | 1900…2100 | 73,414 | 11.128 | 11.692 | +18.7901 | 2038-10-29 13:32:15 | S |
| R.add.sep | ≥2101 | 328,361 | 11.271 | 11.889 | +21.1673 | 2968-11-12 13:39:38 | S |

</details>

<details><summary>Limb in degrees · H.pa, U.pa</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.pa | All | 151,887 | -0.0018681 | 3.5451 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa | <−1000 | 30,382 | 0.052513 | 3.5149 | +175.095 | -1957-02-27 17:00:00 | P |
| H.pa | −1000…−1 | 30,375 | -0.0033339 | 3.5314 | -163.276 | -0130-06-29 17:00:00 | C |
| H.pa | 0…999 | 30,375 | -0.035172 | 3.2495 | -163.3 | 0017-08-08 13:00:00 | P |
| H.pa | 1000…1699 | 21,266 | 0.0036389 | 3.248 | -143.087 | 1220-12-03 22:00:00 | P |
| H.pa | 1700…1899 | 6,075 | -0.045395 | 3.0371 | -111.792 | 1717-10-04 18:00:00 | N |
| H.pa | 1900…2100 | 6,106 | -0.018571 | 3.0642 | -98.5761 | 1954-06-30 13:00:00 | C |
| H.pa | ≥2101 | 27,308 | -0.014568 | 4.2633 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa.H | All | 3,941 | -0.039504 | 5.2717 | -163.276 | -0130-06-29 17:00:00 | C |
| H.pa.H | <−1000 | 817 | 0.42628 | 6.8741 | +124.071 | -1903-03-31 13:00:00 | C |
| H.pa.H | −1000…−1 | 796 | -0.36154 | 7.0565 | -163.276 | -0130-06-29 17:00:00 | C |
| H.pa.H | 0…999 | 818 | -0.14298 | 3.0225 | -28.39 | 0941-11-11 22:00:00 | P |
| H.pa.H | 1000…1699 | 538 | -0.079373 | 4.2055 | -49.0541 | 1127-11-27 22:00:00 | P |
| H.pa.H | 1700…1899 | 153 | -0.15375 | 3.6878 | -24.8463 | 1753-04-17 21:00:00 | P |
| H.pa.H | 1900…2100 | 144 | -0.05766 | 3.4981 | +26.394 | 2056-02-01 15:00:00 | N |
| H.pa.H | ≥2101 | 675 | -0.036576 | 3.9349 | -50.8192 | 2488-11-04 01:00:00 | C |
| H.pa.Z | All | 111 | 0.002194 | 0.18793 | -0.648161 | -0557-01-12 00:00:00 | C |
| H.pa.Z | <−1000 | 30 | -0.010458 | 0.13129 | -0.398953 | -1339-01-20 19:00:00 | P |
| H.pa.Z | −1000…−1 | 21 | -0.020797 | 0.24898 | -0.648161 | -0557-01-12 00:00:00 | C |
| H.pa.Z | 0…999 | 20 | 0.011744 | 0.16149 | +0.490536 | 0253-11-09 18:00:00 | P |
| H.pa.Z | 1000…1699 | 10 | -0.013148 | 0.26733 | -0.455646 | 1546-12-05 17:00:00 | P |
| H.pa.Z | 1700…1899 | 3 | 0.15736 | 0.25746 | +0.335066 | 1730-02-15 14:00:00 | P |
| H.pa.Z | 1900…2100 | 5 | -0.067072 | 0.17256 | -0.237291 | 1955-02-05 18:00:00 | C |
| H.pa.Z | ≥2101 | 22 | 0.034267 | 0.15335 | +0.306773 | 2892-07-14 06:00:00 | C |
| H.pa.V | All | 72,943 | 0.0030472 | 3.5186 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa.V | <−1000 | 14,575 | 0.050956 | 3.3879 | +175.095 | -1957-02-27 17:00:00 | P |
| H.pa.V | −1000…−1 | 14,590 | 0.035915 | 3.6051 | +155.973 | -0205-12-28 06:00:00 | C |
| H.pa.V | 0…999 | 14,563 | -0.02941 | 3.1394 | -163.3 | 0017-08-08 13:00:00 | P |
| H.pa.V | 1000…1699 | 10,226 | 0.0021558 | 3.1155 | +140.184 | 1537-11-27 03:00:00 | N |
| H.pa.V | 1700…1899 | 2,921 | -0.023469 | 2.577 | -56.0853 | 1750-01-08 11:00:00 | C |
| H.pa.V | 1900…2100 | 2,943 | -0.04815 | 3.324 | -98.5761 | 1954-06-30 13:00:00 | C |
| H.pa.V | ≥2101 | 13,125 | -0.032601 | 4.377 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa.B | All | 74,790 | -0.0047243 | 3.4619 | +159.933 | -1984-02-11 19:00:00 | P |
| H.pa.B | <−1000 | 14,945 | 0.033773 | 3.3673 | +159.933 | -1984-02-11 19:00:00 | P |
| H.pa.B | −1000…−1 | 14,939 | -0.022626 | 3.1638 | -144.557 | -0719-02-14 06:00:00 | N |
| H.pa.B | 0…999 | 14,951 | -0.035091 | 3.3693 | -157.132 | 0838-12-09 05:00:00 | C |
| H.pa.B | 1000…1699 | 10,478 | 0.0093706 | 3.3211 | -143.087 | 1220-12-03 22:00:00 | P |
| H.pa.B | 1700…1899 | 2,995 | -0.061475 | 3.3967 | -111.792 | 1717-10-04 18:00:00 | N |
| H.pa.B | 1900…2100 | 3,011 | 0.012303 | 2.7668 | +42.7099 | 2008-08-01 09:00:00 | P |
| H.pa.B | ≥2101 | 13,471 | 0.0039701 | 4.1716 | -147.746 | 2282-05-23 10:00:00 | P |
| H.pa.D | All | 102 | 0.027053 | 0.18872 | -0.628048 | -0549-11-26 05:00:00 | C |
| H.pa.D | <−1000 | 15 | 0.0061699 | 0.21875 | +0.471868 | -1687-11-13 06:00:00 | P |
| H.pa.D | −1000…−1 | 29 | 0.033668 | 0.22387 | -0.628048 | -0549-11-26 05:00:00 | C |
| H.pa.D | 0…999 | 23 | 0.057256 | 0.1409 | -0.318321 | 0783-10-25 21:00:00 | P |
| H.pa.D | 1000…1699 | 14 | -0.00073905 | 0.16702 | +0.351488 | 1329-11-17 17:00:00 | P |
| H.pa.D | 1700…1899 | 3 | -0.016744 | 0.13361 | +0.17059 | 1864-12-01 21:00:00 | C |
| H.pa.D | 1900…2100 | 3 | -0.032132 | 0.13705 | +0.156255 | 1919-10-14 20:00:00 | P |
| H.pa.D | ≥2101 | 15 | 0.035374 | 0.18342 | +0.38853 | 2981-04-01 08:00:00 | P |
| H.pa.A | All | 797 | -0.0031591 | 40.466 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa.A | <−1000 | 167 | 7.6645 | 39.249 | +175.095 | -1957-02-27 17:00:00 | P |
| H.pa.A | −1000…−1 | 151 | -0.51139 | 42.336 | -163.276 | -0130-06-29 17:00:00 | C |
| H.pa.A | 0…999 | 151 | -5.6259 | 35.108 | -163.3 | 0017-08-08 13:00:00 | P |
| H.pa.A | 1000…1699 | 91 | 1.7542 | 40.98 | -143.087 | 1220-12-03 22:00:00 | P |
| H.pa.A | 1700…1899 | 23 | -9.0995 | 35.123 | -111.792 | 1717-10-04 18:00:00 | N |
| H.pa.A | 1900…2100 | 29 | -4.0263 | 30.646 | -98.5761 | 1954-06-30 13:00:00 | C |
| H.pa.A | ≥2101 | 185 | -1.0235 | 45.478 | +179.46 | 2101-08-09 09:00:00 | P |
| H.pa.L | All | 14,743 | -0.0045153 | 5.9575 | -27.0224 | -1983-07-12 12:00:00 | N |
| H.pa.L | <−1000 | 3,046 | 0.11731 | 5.7762 | -27.0224 | -1983-07-12 12:00:00 | N |
| H.pa.L | −1000…−1 | 2,843 | 0.014952 | 5.6612 | -26.722 | -0551-08-29 12:00:00 | S |
| H.pa.L | 0…999 | 3,031 | -0.071971 | 6.2577 | -25.2313 | 0203-08-24 13:00:00 | P |
| H.pa.L | 1000…1699 | 1,938 | -0.027523 | 5.5781 | +23.5108 | 1513-03-02 01:00:00 | C |
| H.pa.L | 1700…1899 | 575 | -0.088543 | 6.5055 | -24.8463 | 1753-04-17 21:00:00 | P |
| H.pa.L | 1900…2100 | 616 | 0.043795 | 6.6274 | +26.394 | 2056-02-01 15:00:00 | N |
| H.pa.L | ≥2101 | 2,694 | -0.063468 | 6.0967 | +25.6882 | 2235-12-11 06:00:00 | N |
| H.pa.O | All | 136,347 | -0.0015743 | 0.76875 | -5.45473 | -1908-02-25 18:00:00 | N |
| H.pa.O | <−1000 | 27,169 | -0.0015393 | 0.77837 | -5.45473 | -1908-02-25 18:00:00 | N |
| H.pa.O | −1000…−1 | 27,381 | -0.0024308 | 0.78876 | +5.19191 | -0272-01-14 12:00:00 | N |
| H.pa.O | 0…999 | 27,193 | -2.5724e-05 | 0.76519 | +5.36205 | 0372-10-30 18:00:00 | N |
| H.pa.O | 1000…1699 | 19,237 | -0.0015028 | 0.76376 | +4.82849 | 1609-03-05 09:00:00 | S |
| H.pa.O | 1700…1899 | 5,477 | -0.002843 | 0.77922 | -5.03384 | 1777-09-16 15:00:00 | N |
| H.pa.O | 1900…2100 | 5,461 | -0.0043235 | 0.74573 | +4.46655 | 1913-07-19 03:00:00 | N |
| H.pa.O | ≥2101 | 24,429 | -0.0015346 | 0.7455 | -5.23635 | 2246-01-02 06:00:00 | N |
| H.pa.clear | All | 65,527 | -0.0028264 | 0.76955 | +5.36205 | 0372-10-30 18:00:00 | N |
| H.pa.clear | <−1000 | 13,033 | -0.0032273 | 0.77708 | +5.23783 | -1544-06-22 09:00:00 | N |
| H.pa.clear | −1000…−1 | 13,164 | -0.0040416 | 0.79323 | -4.94038 | -0233-06-12 06:00:00 | N |
| H.pa.clear | 0…999 | 13,031 | 0.00040549 | 0.77102 | +5.36205 | 0372-10-30 18:00:00 | N |
| H.pa.clear | 1000…1699 | 9,268 | -0.0070071 | 0.76736 | +4.73056 | 1531-03-14 03:00:00 | N |
| H.pa.clear | 1700…1899 | 2,630 | -0.0034719 | 0.77276 | +4.76416 | 1719-01-07 03:00:00 | N |
| H.pa.clear | 1900…2100 | 2,641 | 0.0020732 | 0.73955 | +4.27434 | 1988-11-10 10:00:00 | C |
| H.pa.clear | ≥2101 | 11,760 | -0.0022646 | 0.73965 | +4.9444 | 2884-09-11 13:00:00 | C |
| U.pa | All | 151,887 | -0.003374 | 3.6474 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa | <−1000 | 30,382 | 0.042003 | 3.5413 | -174.688 | -1957-02-27 17:00:00 | P |
| U.pa | −1000…−1 | 30,375 | -0.0024169 | 3.5362 | -163.359 | -0130-06-29 17:00:00 | C |
| U.pa | 0…999 | 30,375 | -0.036763 | 3.2822 | -162.499 | 0017-08-08 13:00:00 | P |
| U.pa | 1000…1699 | 21,266 | 0.0031914 | 3.2531 | -142.505 | 1220-12-03 22:00:00 | P |
| U.pa | 1700…1899 | 6,075 | -0.045394 | 3.037 | -111.763 | 1717-10-04 18:00:00 | N |
| U.pa | 1900…2100 | 6,106 | -0.018664 | 3.0649 | -98.5827 | 1954-06-30 13:00:00 | C |
| U.pa | ≥2101 | 27,308 | -0.01013 | 4.6644 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa.H | All | 3,941 | -0.046833 | 5.248 | -163.359 | -0130-06-29 17:00:00 | C |
| U.pa.H | <−1000 | 817 | 0.42378 | 6.6959 | +121.896 | -1903-03-31 13:00:00 | C |
| U.pa.H | −1000…−1 | 796 | -0.36044 | 7.0454 | -163.359 | -0130-06-29 17:00:00 | C |
| U.pa.H | 0…999 | 818 | -0.14329 | 3.0341 | -28.6089 | 0941-11-11 22:00:00 | P |
| U.pa.H | 1000…1699 | 538 | -0.079835 | 4.2468 | -50.6858 | 1127-11-27 22:00:00 | P |
| U.pa.H | 1700…1899 | 153 | -0.154 | 3.6886 | -24.8581 | 1753-04-17 21:00:00 | P |
| U.pa.H | 1900…2100 | 144 | -0.057094 | 3.4934 | +26.2867 | 2056-02-01 15:00:00 | N |
| U.pa.H | ≥2101 | 675 | -0.076944 | 4.0968 | -45.3897 | 2895-05-29 21:00:00 | S |
| U.pa.Z | All | 111 | -1.2872 | 7.3558 | -47.5189 | 2892-07-14 06:00:00 | C |
| U.pa.Z | <−1000 | 30 | 0.14486 | 2.1721 | -5.13357 | -1339-01-20 19:00:00 | P |
| U.pa.Z | −1000…−1 | 21 | -0.045101 | 0.75639 | -2.02048 | -0522-08-08 07:00:00 | P |
| U.pa.Z | 0…999 | 20 | -0.29873 | 0.77181 | -2.67677 | 0253-11-09 18:00:00 | P |
| U.pa.Z | 1000…1699 | 10 | 0.37275 | 1.1346 | +2.52508 | 1422-11-25 17:00:00 | P |
| U.pa.Z | 1700…1899 | 3 | 0.15986 | 0.23757 | +0.312819 | 1730-02-15 14:00:00 | P |
| U.pa.Z | 1900…2100 | 5 | -0.01855 | 0.17016 | +0.244855 | 2012-10-20 20:00:00 | P |
| U.pa.Z | ≥2101 | 22 | -6.5644 | 16.275 | -47.5189 | 2892-07-14 06:00:00 | C |
| U.pa.V | All | 72,943 | -0.0038407 | 3.5426 | -178.718 | 2101-08-09 09:00:00 | P |
| U.pa.V | <−1000 | 14,575 | 0.027615 | 3.4208 | -174.688 | -1957-02-27 17:00:00 | P |
| U.pa.V | −1000…−1 | 14,590 | 0.037075 | 3.5989 | +156.374 | -0205-12-28 06:00:00 | C |
| U.pa.V | 0…999 | 14,563 | -0.0301 | 3.1671 | -162.499 | 0017-08-08 13:00:00 | P |
| U.pa.V | 1000…1699 | 10,226 | 0.00055649 | 3.107 | +140.424 | 1537-11-27 03:00:00 | N |
| U.pa.V | 1700…1899 | 2,921 | -0.023452 | 2.5769 | -56.0648 | 1750-01-08 11:00:00 | C |
| U.pa.V | 1900…2100 | 2,943 | -0.048303 | 3.3256 | -98.5827 | 1954-06-30 13:00:00 | C |
| U.pa.V | ≥2101 | 13,125 | -0.044209 | 4.4438 | -178.718 | 2101-08-09 09:00:00 | P |
| U.pa.B | All | 74,790 | 0.0028415 | 3.5895 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa.B | <−1000 | 14,945 | 0.035504 | 3.4077 | +164.341 | -1575-02-22 10:00:00 | P |
| U.pa.B | −1000…−1 | 14,939 | -0.022335 | 3.1824 | -147.482 | -0719-02-14 06:00:00 | N |
| U.pa.B | 0…999 | 14,951 | -0.036947 | 3.4075 | -156.828 | 0838-12-09 05:00:00 | C |
| U.pa.B | 1000…1699 | 10,478 | 0.0099142 | 3.336 | -142.505 | 1220-12-03 22:00:00 | P |
| U.pa.B | 1700…1899 | 2,995 | -0.061475 | 3.3966 | -111.763 | 1717-10-04 18:00:00 | N |
| U.pa.B | 1900…2100 | 3,011 | 0.012195 | 2.7668 | +42.7074 | 2008-08-01 09:00:00 | P |
| U.pa.B | ≥2101 | 13,471 | 0.045393 | 4.6476 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa.D | All | 102 | -1.1509 | 16.273 | -159.397 | 2981-04-01 08:00:00 | P |
| U.pa.D | <−1000 | 15 | -0.50235 | 2.9604 | +9.20198 | -1816-02-26 00:00:00 | P |
| U.pa.D | −1000…−1 | 29 | 0.24771 | 1.1982 | +4.6194 | -0549-11-26 05:00:00 | C |
| U.pa.D | 0…999 | 23 | -0.11996 | 0.91283 | -3.27579 | 0121-09-14 21:00:00 | Q |
| U.pa.D | 1000…1699 | 14 | -0.1771 | 0.62444 | -0.984651 | 1515-12-03 17:00:00 | P |
| U.pa.D | 1700…1899 | 3 | -0.021323 | 0.1309 | +0.161278 | 1864-12-01 21:00:00 | C |
| U.pa.D | 1900…2100 | 3 | -0.069309 | 0.17916 | -0.235458 | 2045-09-14 22:00:00 | C |
| U.pa.D | ≥2101 | 15 | -7.4352 | 42.279 | -159.397 | 2981-04-01 08:00:00 | P |
| U.pa.A | All | 797 | -0.00062925 | 41.268 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa.A | <−1000 | 167 | 5.7821 | 39.586 | -174.688 | -1957-02-27 17:00:00 | P |
| U.pa.A | −1000…−1 | 151 | -0.3724 | 42.409 | -163.359 | -0130-06-29 17:00:00 | C |
| U.pa.A | 0…999 | 151 | -5.8424 | 35.706 | -162.499 | 0017-08-08 13:00:00 | P |
| U.pa.A | 1000…1699 | 91 | 1.611 | 41.057 | -142.505 | 1220-12-03 22:00:00 | P |
| U.pa.A | 1700…1899 | 23 | -9.0966 | 35.121 | -111.763 | 1717-10-04 18:00:00 | N |
| U.pa.A | 1900…2100 | 29 | -4.0885 | 30.65 | -98.5827 | 1954-06-30 13:00:00 | C |
| U.pa.A | ≥2101 | 185 | 0.82971 | 47.79 | +179.667 | 2786-10-29 12:00:00 | N |
| U.pa.L | All | 14,743 | -0.0022075 | 6.068 | +41.0455 | 2977-12-31 12:00:00 | N |
| U.pa.L | <−1000 | 3,046 | 0.11912 | 5.7954 | -27.7388 | -1983-07-12 12:00:00 | N |
| U.pa.L | −1000…−1 | 2,843 | 0.015804 | 5.662 | -25.8786 | -0551-08-29 12:00:00 | S |
| U.pa.L | 0…999 | 3,031 | -0.073251 | 6.2591 | +25.3584 | 0639-09-21 02:00:00 | C |
| U.pa.L | 1000…1699 | 1,938 | -0.026245 | 5.5827 | +23.8265 | 1420-02-23 01:00:00 | C |
| U.pa.L | 1700…1899 | 575 | -0.088541 | 6.5056 | -24.8581 | 1753-04-17 21:00:00 | P |
| U.pa.L | 1900…2100 | 616 | 0.047244 | 6.6297 | +26.2867 | 2056-02-01 15:00:00 | N |
| U.pa.L | ≥2101 | 2,694 | -0.054056 | 6.642 | +41.0455 | 2977-12-31 12:00:00 | N |
| U.pa.O | All | 136,347 | -0.0035162 | 0.94001 | -159.397 | 2981-04-01 08:00:00 | P |
| U.pa.O | <−1000 | 27,169 | -0.0019265 | 0.79108 | +9.20198 | -1816-02-26 00:00:00 | P |
| U.pa.O | −1000…−1 | 27,381 | -0.0022684 | 0.79071 | +5.17724 | -0272-01-14 12:00:00 | N |
| U.pa.O | 0…999 | 27,193 | -0.00045862 | 0.76644 | +5.30102 | 0372-10-30 18:00:00 | N |
| U.pa.O | 1000…1699 | 19,237 | -0.0014489 | 0.7649 | +4.8317 | 1609-03-05 09:00:00 | S |
| U.pa.O | 1700…1899 | 5,477 | -0.0028542 | 0.77922 | -5.03569 | 1777-09-16 15:00:00 | N |
| U.pa.O | 1900…2100 | 5,461 | -0.0044853 | 0.74587 | +4.46638 | 1913-07-19 03:00:00 | N |
| U.pa.O | ≥2101 | 24,429 | -0.011646 | 1.4697 | -159.397 | 2981-04-01 08:00:00 | P |
| U.pa.clear | All | 65,527 | -0.001266 | 0.80645 | -22.5036 | 2991-08-02 08:00:00 | C |
| U.pa.clear | <−1000 | 13,033 | -0.0024476 | 0.78296 | +5.19819 | -1544-06-22 09:00:00 | N |
| U.pa.clear | −1000…−1 | 13,164 | -0.0038614 | 0.79419 | -4.94647 | -0233-06-12 06:00:00 | N |
| U.pa.clear | 0…999 | 13,031 | 0.00063669 | 0.77159 | +5.30102 | 0372-10-30 18:00:00 | N |
| U.pa.clear | 1000…1699 | 9,268 | -0.0070778 | 0.76774 | +4.72563 | 1531-03-14 03:00:00 | N |
| U.pa.clear | 1700…1899 | 2,630 | -0.0034948 | 0.77277 | +4.76361 | 1719-01-07 03:00:00 | N |
| U.pa.clear | 1900…2100 | 2,641 | 0.0019523 | 0.73965 | +4.27433 | 1988-11-10 10:00:00 | C |
| U.pa.clear | ≥2101 | 11,760 | 0.0051966 | 0.92614 | -22.5036 | 2991-08-02 08:00:00 | C |

</details>

<details><summary>Limb in degrees · R.pa, R.geom, R.geo, R.shift</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| R.pa | All | 1,826,251 | -0.00037085 | 3.1853 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa | <−1000 | 365,272 | 0.0028453 | 3.1888 | -178.507 | -1230-08-02 09:00:31 | P |
| R.pa | −1000…−1 | 365,242 | 0.002193 | 3.1374 | +178.071 | -0438-01-17 15:26:36 | P |
| R.pa | 0…999 | 365,244 | 0.0025296 | 3.2001 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa | 1000…1699 | 255,670 | -0.0010314 | 3.2443 | -178.362 | 1093-04-04 20:58:24 | P |
| R.pa | 1700…1899 | 73,048 | -0.025586 | 3.0845 | -166.706 | 1833-12-26 21:10:32 | P |
| R.pa | 1900…2100 | 73,414 | -0.0016398 | 3.0822 | +171.217 | 1993-06-04 11:59:55 | C |
| R.pa | ≥2101 | 328,361 | -0.0036191 | 3.216 | +177.745 | 2712-04-13 18:48:43 | N |
| R.pa.H | All | 51,483 | 0.013737 | 3.9523 | +172.991 | -0235-08-17 11:03:30 | S |
| R.pa.H | <−1000 | 10,294 | 0.0038413 | 3.8109 | -109.654 | -1112-04-06 03:47:14 | S |
| R.pa.H | −1000…−1 | 10,375 | 0.036765 | 4.2607 | +172.991 | -0235-08-17 11:03:30 | S |
| R.pa.H | 0…999 | 10,242 | 0.027896 | 3.899 | +149.545 | 0414-10-01 02:34:07 | C |
| R.pa.H | 1000…1699 | 7,243 | 0.04326 | 3.9854 | -116.938 | 1009-10-12 21:35:46 | P |
| R.pa.H | 1700…1899 | 2,063 | -0.15179 | 4.2099 | +97.1229 | 1850-08-07 23:13:06 | Q |
| R.pa.H | 1900…2100 | 2,103 | -0.020064 | 3.2276 | -75.7401 | 1941-03-27 20:09:34 | S |
| R.pa.H | ≥2101 | 9,163 | 0.0046395 | 3.8689 | -108.073 | 2361-08-31 09:41:03 | P |
| R.pa.Z | All | 787 | -0.0038327 | 0.27165 | +2.51371 | 0957-07-06 08:24:13 | C |
| R.pa.Z | <−1000 | 173 | -0.0066156 | 0.37155 | -1.71247 | -1878-01-20 02:10:30 | C |
| R.pa.Z | −1000…−1 | 146 | 0.0082566 | 0.18577 | +0.796672 | -0863-12-03 19:23:33 | Q |
| R.pa.Z | 0…999 | 170 | -0.015999 | 0.27178 | +2.51371 | 0957-07-06 08:24:13 | C |
| R.pa.Z | 1000…1699 | 106 | -0.012726 | 0.1831 | -0.867471 | 1608-10-16 21:12:16 | P |
| R.pa.Z | 1700…1899 | 36 | 0.028886 | 0.20769 | +0.61286 | 1774-09-20 05:20:55 | Q |
| R.pa.Z | 1900…2100 | 31 | 0.026145 | 0.15441 | +0.486526 | 1910-11-03 16:04:14 | P |
| R.pa.Z | ≥2101 | 125 | -0.0068702 | 0.29327 | -2.04254 | 2906-09-02 01:47:32 | C |
| R.pa.V | All | 874,398 | 0.00014866 | 3.1683 | -178.507 | -1230-08-02 09:00:31 | P |
| R.pa.V | <−1000 | 174,832 | 0.0040088 | 3.2176 | -178.507 | -1230-08-02 09:00:31 | P |
| R.pa.V | −1000…−1 | 174,838 | -0.0015062 | 3.0993 | +176.204 | -0755-07-19 06:38:03 | S |
| R.pa.V | 0…999 | 174,911 | 0.0051193 | 3.1028 | -174.025 | 0683-10-14 10:31:44 | S |
| R.pa.V | 1000…1699 | 122,409 | -0.0050549 | 3.2699 | -178.362 | 1093-04-04 20:58:24 | P |
| R.pa.V | 1700…1899 | 34,947 | -0.019419 | 3.0366 | -128.243 | 1860-07-18 14:32:15 | N |
| R.pa.V | 1900…2100 | 35,140 | -0.0039996 | 3.0326 | -169.216 | 1983-06-11 05:21:31 | S |
| R.pa.V | ≥2101 | 157,321 | 0.0014938 | 3.2382 | +177.745 | 2712-04-13 18:48:43 | N |
| R.pa.B | All | 898,747 | -0.0016754 | 3.1552 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa.B | <−1000 | 179,790 | 0.0017212 | 3.1239 | +161.104 | -1120-08-30 07:24:05 | N |
| R.pa.B | −1000…−1 | 179,720 | 0.0037682 | 3.1003 | +178.071 | -0438-01-17 15:26:36 | P |
| R.pa.B | 0…999 | 179,760 | -0.0014037 | 3.2517 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa.B | 1000…1699 | 125,800 | 0.00032597 | 3.1737 | -174.983 | 1143-08-04 13:46:11 | Q |
| R.pa.B | 1700…1899 | 35,974 | -0.02442 | 3.057 | -166.706 | 1833-12-26 21:10:32 | P |
| R.pa.B | 1900…2100 | 36,106 | 0.0017778 | 3.1239 | +171.217 | 1993-06-04 11:59:55 | C |
| R.pa.B | ≥2101 | 161,597 | -0.0090769 | 3.1557 | +172.167 | 2612-03-09 11:30:47 | N |
| R.pa.D | All | 836 | -0.006822 | 0.48678 | -11.2649 | -1836-11-20 09:02:38 | C |
| R.pa.D | <−1000 | 183 | -0.051439 | 0.91034 | -11.2649 | -1836-11-20 09:02:38 | C |
| R.pa.D | −1000…−1 | 163 | 0.027483 | 0.33999 | +3.56749 | -0634-12-09 17:50:11 | P |
| R.pa.D | 0…999 | 161 | -0.013362 | 0.16526 | -0.565957 | 0263-04-27 07:03:55 | P |
| R.pa.D | 1000…1699 | 112 | 0.018522 | 0.18525 | +0.874655 | 1443-03-21 12:33:58 | P |
| R.pa.D | 1700…1899 | 28 | 0.0065088 | 0.14575 | +0.456849 | 1788-05-06 03:18:22 | P |
| R.pa.D | 1900…2100 | 34 | -0.077715 | 0.1771 | -0.702638 | 1937-09-27 21:41:28 | P |
| R.pa.D | ≥2101 | 155 | 0.011402 | 0.33789 | +3.47348 | 2893-02-17 12:29:23 | P |
| R.pa.A | All | 8,238 | -0.2038 | 36.099 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa.A | <−1000 | 1,643 | 0.4585 | 36.286 | -178.507 | -1230-08-02 09:00:31 | P |
| R.pa.A | −1000…−1 | 1,621 | -0.085983 | 35.297 | +178.071 | -0438-01-17 15:26:36 | P |
| R.pa.A | 0…999 | 1,682 | 0.76289 | 35.972 | +179.327 | 0735-12-23 02:13:47 | C |
| R.pa.A | 1000…1699 | 1,148 | 0.13186 | 37.387 | -178.362 | 1093-04-04 20:58:24 | P |
| R.pa.A | 1700…1899 | 325 | -6.9141 | 34.37 | -166.706 | 1833-12-26 21:10:32 | P |
| R.pa.A | 1900…2100 | 341 | -0.44325 | 33.786 | +171.217 | 1993-06-04 11:59:55 | C |
| R.pa.A | ≥2101 | 1,478 | -0.89928 | 36.768 | +177.745 | 2712-04-13 18:48:43 | N |
| R.pa.L | All | 177,862 | 0.0049174 | 6.0931 | +30.0431 | 2216-12-10 06:29:59 | N |
| R.pa.L | <−1000 | 35,592 | 0.012032 | 6.0712 | +28.6428 | -1097-05-21 08:18:16 | C |
| R.pa.L | −1000…−1 | 35,615 | 0.025828 | 6.1281 | +29.6611 | -0129-05-21 03:02:54 | C |
| R.pa.L | 0…999 | 35,549 | -0.013666 | 6.1098 | +29.842 | 0090-08-12 05:28:55 | N |
| R.pa.L | 1000…1699 | 24,886 | -0.017334 | 6.0785 | -28.749 | 1202-05-30 00:57:03 | N |
| R.pa.L | 1700…1899 | 7,113 | 0.047248 | 6.0821 | +29.2068 | 1773-10-16 01:15:48 | C |
| R.pa.L | 1900…2100 | 7,148 | 0.0010512 | 6.0363 | -29.3929 | 1918-11-18 05:51:37 | N |
| R.pa.L | ≥2101 | 31,959 | 0.0031336 | 6.0862 | +30.0431 | 2216-12-10 06:29:59 | N |
| R.pa.O | All | 1,640,151 | 7.7417e-05 | 0.85204 | -11.2649 | -1836-11-20 09:02:38 | C |
| R.pa.O | <−1000 | 328,037 | -0.00043358 | 0.85351 | -11.2649 | -1836-11-20 09:02:38 | C |
| R.pa.O | −1000…−1 | 328,006 | 6.2503e-05 | 0.85219 | -5.66278 | -0401-08-21 22:56:11 | N |
| R.pa.O | 0…999 | 328,013 | 0.0003859 | 0.84976 | -5.65807 | 0185-04-17 10:20:11 | S |
| R.pa.O | 1000…1699 | 229,636 | 7.096e-05 | 0.85247 | -5.63808 | 1259-03-17 03:27:46 | N |
| R.pa.O | 1700…1899 | 65,610 | 0.00063951 | 0.85485 | +5.49408 | 1871-05-04 06:52:33 | S |
| R.pa.O | 1900…2100 | 65,925 | 0.00035265 | 0.8508 | +5.59429 | 1965-02-15 08:25:04 | S |
| R.pa.O | ≥2101 | 294,924 | 0.00013775 | 0.85208 | -5.75935 | 2116-01-29 04:54:01 | N |
| R.pa.clear | All | 785,351 | -0.0004861 | 0.8521 | -5.75935 | 2116-01-29 04:54:01 | N |
| R.pa.clear | <−1000 | 156,986 | -0.0018558 | 0.85306 | +5.61875 | -1787-04-25 14:51:32 | N |
| R.pa.clear | −1000…−1 | 157,050 | 0.00098752 | 0.85356 | -5.66278 | -0401-08-21 22:56:11 | N |
| R.pa.clear | 0…999 | 157,124 | -0.0014024 | 0.84873 | +5.53947 | 0331-12-17 15:03:03 | N |
| R.pa.clear | 1000…1699 | 109,919 | -0.0017795 | 0.8532 | -5.63808 | 1259-03-17 03:27:46 | N |
| R.pa.clear | 1700…1899 | 31,393 | -0.0018537 | 0.85329 | -5.32507 | 1787-03-20 07:23:28 | S |
| R.pa.clear | 1900…2100 | 31,568 | 5.4387e-05 | 0.85412 | -5.15203 | 2000-08-28 16:05:06 | N |
| R.pa.clear | ≥2101 | 141,311 | 0.0016058 | 0.85155 | -5.75935 | 2116-01-29 04:54:01 | N |
| R.geom | All | 1,826,251 | -4.4133e-06 | 0.012927 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom | <−1000 | 365,272 | -2.0954e-05 | 0.024307 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom | −1000…−1 | 365,242 | 1.8734e-05 | 0.0076842 | +1.34382 | -0634-12-09 17:50:11 | P |
| R.geom | 0…999 | 365,244 | -1.2353e-05 | 0.0074075 | -2.03195 | 0957-07-06 08:24:13 | C |
| R.geom | 1000…1699 | 255,670 | 5.6651e-06 | 0.0067404 | -0.755471 | 1608-10-16 21:12:16 | P |
| R.geom | 1700…1899 | 73,048 | -4.8533e-06 | 0.011553 | -2.47582 | 1888-07-10 07:53:44 | C |
| R.geom | 1900…2100 | 73,414 | -3.5126e-05 | 0.006626 | +0.507074 | 1910-11-03 16:04:14 | P |
| R.geom | ≥2101 | 328,361 | -3.8113e-06 | 0.0084 | +2.58236 | 2893-02-17 12:29:23 | P |
| R.geom.H | All | 51,580 | 5.6376e-06 | 0.0031965 | -0.311571 | -1861-01-04 07:10:12 | S |
| R.geom.H | <−1000 | 10,399 | -1.6199e-05 | 0.00516 | -0.311571 | -1861-01-04 07:10:12 | S |
| R.geom.H | −1000…−1 | 10,354 | 1.9814e-06 | 0.0025435 | +0.0804878 | -0379-10-31 12:37:46 | S |
| R.geom.H | 0…999 | 10,235 | 1.1161e-05 | 0.0026267 | -0.121265 | 0306-07-28 08:59:31 | S |
| R.geom.H | 1000…1699 | 7,258 | 2.0675e-05 | 0.0024527 | +0.0429358 | 1260-10-27 19:17:29 | S |
| R.geom.H | 1700…1899 | 2,029 | 2.6698e-05 | 0.0020786 | +0.0307671 | 1750-12-13 05:51:30 | N |
| R.geom.H | 1900…2100 | 2,076 | 2.6767e-05 | 0.0023226 | +0.0526954 | 2078-05-11 17:38:30 | N |
| R.geom.H | ≥2101 | 9,229 | 7.0108e-06 | 0.002302 | -0.0776257 | 2154-10-07 07:59:28 | S |
| R.geom.Z | All | 819 | -0.0066839 | 0.25064 | -2.47582 | 1888-07-10 07:53:44 | C |
| R.geom.Z | <−1000 | 179 | -0.013067 | 0.37482 | -1.81443 | -1878-01-20 02:10:30 | C |
| R.geom.Z | −1000…−1 | 151 | 0.022109 | 0.17387 | +0.827502 | -0863-12-03 19:23:33 | Q |
| R.geom.Z | 0…999 | 173 | -0.021187 | 0.20412 | -2.03195 | 0957-07-06 08:24:13 | C |
| R.geom.Z | 1000…1699 | 116 | -0.0084039 | 0.14063 | -0.755471 | 1608-10-16 21:12:16 | P |
| R.geom.Z | 1700…1899 | 37 | -0.055015 | 0.44876 | -2.47582 | 1888-07-10 07:53:44 | C |
| R.geom.Z | 1900…2100 | 32 | 0.017203 | 0.13732 | +0.507074 | 1910-11-03 16:04:14 | P |
| R.geom.Z | ≥2101 | 131 | -0.002659 | 0.17868 | -0.83141 | 2980-10-17 22:21:57 | C |
| R.geom.V | All | 886,519 | 3.5516e-05 | 0.007407 | +0.891076 | -0362-06-13 05:24:42 | N |
| R.geom.V | <−1000 | 177,228 | 0.00021089 | 0.012479 | -0.785289 | -1297-09-06 20:36:34 | C |
| R.geom.V | −1000…−1 | 177,301 | -3.1128e-05 | 0.0061011 | +0.891076 | -0362-06-13 05:24:42 | N |
| R.geom.V | 0…999 | 177,335 | 1.7565e-05 | 0.0050452 | -0.192965 | 0474-01-20 09:33:15 | P |
| R.geom.V | 1000…1699 | 124,111 | 1.8937e-05 | 0.0053964 | +0.236705 | 1539-04-28 14:04:10 | N |
| R.geom.V | 1700…1899 | 35,446 | 7.6599e-05 | 0.0052378 | -0.182818 | 1707-10-11 10:27:11 | S |
| R.geom.V | 1900…2100 | 35,638 | -9.2414e-05 | 0.0050604 | -0.134113 | 2002-10-20 04:20:26 | Q |
| R.geom.V | ≥2101 | 159,460 | -3.2979e-05 | 0.005269 | -0.189714 | 2877-06-03 01:13:33 | S |
| R.geom.B | All | 886,524 | -3.1441e-05 | 0.0072717 | +0.431782 | -1295-07-31 10:53:48 | S |
| R.geom.B | <−1000 | 177,288 | -0.00019699 | 0.01239 | +0.431782 | -1295-07-31 10:53:48 | S |
| R.geom.B | −1000…−1 | 177,278 | 3.6707e-05 | 0.0053939 | -0.305688 | -0615-01-22 04:28:52 | Q |
| R.geom.B | 0…999 | 177,344 | -1.5705e-05 | 0.0052254 | +0.344781 | 0609-04-13 01:31:47 | P |
| R.geom.B | 1000…1699 | 124,079 | -1.8806e-05 | 0.0053406 | +0.21569 | 1190-07-25 19:20:37 | P |
| R.geom.B | 1700…1899 | 35,509 | -9.5661e-06 | 0.0050732 | -0.100225 | 1863-08-12 01:15:39 | P |
| R.geom.B | 1900…2100 | 35,635 | 6.1909e-05 | 0.0050988 | -0.107831 | 2049-05-31 14:03:02 | C |
| R.geom.B | ≥2101 | 159,391 | 2.3806e-05 | 0.0051822 | -0.154255 | 2548-02-10 22:39:38 | C |
| R.geom.D | All | 809 | -0.0080199 | 0.4415 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom.D | <−1000 | 178 | -0.042694 | 0.87275 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom.D | −1000…−1 | 158 | 0.015793 | 0.18102 | +1.34382 | -0634-12-09 17:50:11 | P |
| R.geom.D | 0…999 | 157 | -0.00822 | 0.1473 | -0.875248 | 0263-04-27 07:03:55 | P |
| R.geom.D | 1000…1699 | 106 | 0.021286 | 0.14157 | +0.68398 | 1443-03-21 12:33:58 | P |
| R.geom.D | 1700…1899 | 27 | -0.027725 | 0.12214 | -0.37727 | 1807-04-27 11:28:30 | C |
| R.geom.D | 1900…2100 | 33 | -0.063559 | 0.15271 | -0.405798 | 1953-07-05 22:42:51 | P |
| R.geom.D | ≥2101 | 150 | 0.00331 | 0.26116 | +2.58236 | 2893-02-17 12:29:23 | P |
| R.geom.A | All | 8,066 | -0.00041173 | 0.033868 | +0.891076 | -0362-06-13 05:24:42 | N |
| R.geom.A | <−1000 | 1,610 | -0.001185 | 0.048329 | -0.785289 | -1297-09-06 20:36:34 | C |
| R.geom.A | −1000…−1 | 1,621 | 0.00024674 | 0.039189 | +0.891076 | -0362-06-13 05:24:42 | N |
| R.geom.A | 0…999 | 1,617 | 0.000486 | 0.024793 | +0.344781 | 0609-04-13 01:31:47 | P |
| R.geom.A | 1000…1699 | 1,109 | -0.00040618 | 0.030209 | +0.236705 | 1539-04-28 14:04:10 | N |
| R.geom.A | 1700…1899 | 322 | -0.00032641 | 0.021119 | -0.182818 | 1707-10-11 10:27:11 | S |
| R.geom.A | 1900…2100 | 330 | -0.0024325 | 0.01897 | -0.107831 | 2049-05-31 14:03:02 | C |
| R.geom.A | ≥2101 | 1,457 | -0.0008515 | 0.022439 | -0.189714 | 2877-06-03 01:13:33 | S |
| R.geom.L | All | 178,184 | -9.8427e-06 | 0.0095852 | -0.695259 | -1952-12-09 04:11:32 | P |
| R.geom.L | <−1000 | 35,618 | -1.0884e-05 | 0.015701 | -0.695259 | -1952-12-09 04:11:32 | P |
| R.geom.L | −1000…−1 | 35,613 | 1.2079e-05 | 0.0077689 | +0.454038 | -0660-03-24 11:18:55 | Q |
| R.geom.L | 0…999 | 35,676 | 8.2597e-06 | 0.0069403 | +0.31774 | 0467-12-27 16:43:11 | P |
| R.geom.L | 1000…1699 | 24,966 | -4.5333e-06 | 0.0078579 | +0.378704 | 1207-11-12 18:18:29 | C |
| R.geom.L | 1700…1899 | 7,118 | -5.5655e-05 | 0.0076465 | -0.384496 | 1728-03-25 04:50:11 | Q |
| R.geom.L | 1900…2100 | 7,148 | -0.00011286 | 0.0063581 | -0.184615 | 1941-10-04 16:35:06 | Q |
| R.geom.L | ≥2101 | 32,045 | -2.4183e-05 | 0.0067865 | -0.239643 | 2315-06-19 04:01:29 | P |
| R.geom.O | All | 1,640,001 | -1.8201e-06 | 0.013056 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom.O | <−1000 | 328,044 | -1.6334e-05 | 0.024893 | -10.6901 | -1836-11-20 09:02:38 | C |
| R.geom.O | −1000…−1 | 328,008 | 1.833e-05 | 0.0071838 | +1.34382 | -0634-12-09 17:50:11 | P |
| R.geom.O | 0…999 | 327,951 | -1.7053e-05 | 0.0072691 | -2.03195 | 0957-07-06 08:24:13 | C |
| R.geom.O | 1000…1699 | 229,595 | 8.7634e-06 | 0.0062825 | -0.755471 | 1608-10-16 21:12:16 | P |
| R.geom.O | 1700…1899 | 65,608 | 2.2365e-06 | 0.011835 | -2.47582 | 1888-07-10 07:53:44 | C |
| R.geom.O | 1900…2100 | 65,936 | -1.47e-05 | 0.0065345 | +0.507074 | 1910-11-03 16:04:14 | P |
| R.geom.O | ≥2101 | 294,859 | 2.5914e-06 | 0.0084311 | +2.58236 | 2893-02-17 12:29:23 | P |
| R.geom.clear | All | 796,053 | 3.6459e-05 | 0.0068354 | -0.392597 | -1952-02-02 06:45:04 | C |
| R.geom.clear | <−1000 | 159,137 | 0.00021608 | 0.011836 | -0.392597 | -1952-02-02 06:45:04 | C |
| R.geom.clear | −1000…−1 | 159,228 | -2.9911e-05 | 0.0049137 | -0.142647 | -0901-01-27 21:37:18 | C |
| R.geom.clear | 0…999 | 159,254 | 1.1434e-05 | 0.0047267 | -0.112123 | 0578-02-02 13:52:03 | C |
| R.geom.clear | 1000…1699 | 111,447 | 1.1258e-05 | 0.0047661 | -0.110242 | 1007-02-21 11:23:14 | P |
| R.geom.clear | 1700…1899 | 31,825 | 7.654e-05 | 0.0049489 | +0.10122 | 1758-04-22 04:19:36 | Q |
| R.geom.clear | 1900…2100 | 32,004 | -6.799e-05 | 0.0048541 | -0.134113 | 2002-10-20 04:20:26 | Q |
| R.geom.clear | ≥2101 | 143,158 | -2.7496e-05 | 0.0048968 | -0.126125 | 2784-02-03 09:44:20 | Q |
| R.geo | All | 1,826,251 | -4.8512e-06 | 0.013107 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo | <−1000 | 365,272 | -2.1114e-05 | 0.024823 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo | −1000…−1 | 365,242 | 1.7804e-05 | 0.0076232 | +1.53653 | -0634-12-09 17:50:11 | P |
| R.geo | 0…999 | 365,244 | -1.2709e-05 | 0.0076435 | -2.08944 | 0957-07-06 08:24:13 | C |
| R.geo | 1000…1699 | 255,670 | 5.99e-06 | 0.0065639 | -0.704057 | 1608-10-16 21:12:16 | P |
| R.geo | 1700…1899 | 73,048 | -1.1635e-05 | 0.011486 | -2.40934 | 1888-07-10 07:53:44 | C |
| R.geo | 1900…2100 | 73,414 | -3.3512e-05 | 0.0065189 | +0.480425 | 1910-11-03 16:04:14 | P |
| R.geo | ≥2101 | 328,361 | -3.744e-06 | 0.0082417 | +2.48644 | 2893-02-17 12:29:23 | P |
| R.geo.H | All | 51,577 | 2.8265e-06 | 0.0033659 | -0.399826 | -1861-01-04 07:10:12 | S |
| R.geo.H | <−1000 | 10,399 | -2.3885e-05 | 0.0058266 | -0.399826 | -1861-01-04 07:10:12 | S |
| R.geo.H | −1000…−1 | 10,353 | 4.4507e-06 | 0.0024048 | +0.0507328 | -0379-10-31 12:37:46 | S |
| R.geo.H | 0…999 | 10,235 | 4.2254e-07 | 0.0029044 | -0.146392 | 0306-07-28 08:59:31 | S |
| R.geo.H | 1000…1699 | 7,258 | 1.5069e-05 | 0.0020783 | +0.0340473 | 1260-10-27 19:17:29 | S |
| R.geo.H | 1700…1899 | 2,029 | 2.9383e-05 | 0.0019871 | +0.0237702 | 1862-11-21 18:37:21 | S |
| R.geo.H | 1900…2100 | 2,076 | 1.132e-05 | 0.0021094 | -0.0310088 | 2010-12-21 08:56:13 | S |
| R.geo.H | ≥2101 | 9,227 | 1.6394e-05 | 0.0019888 | +0.0364944 | 2690-06-28 21:50:30 | S |
| R.geo.Z | All | 819 | -0.0074647 | 0.25245 | -2.40934 | 1888-07-10 07:53:44 | C |
| R.geo.Z | <−1000 | 179 | -0.013548 | 0.38076 | -1.83632 | -1878-01-20 02:10:30 | C |
| R.geo.Z | −1000…−1 | 151 | 0.020806 | 0.17103 | +0.800118 | -0863-12-03 19:23:33 | Q |
| R.geo.Z | 0…999 | 173 | -0.021619 | 0.20738 | -2.08944 | 0957-07-06 08:24:13 | C |
| R.geo.Z | 1000…1699 | 116 | -0.0089054 | 0.13948 | -0.704057 | 1608-10-16 21:12:16 | P |
| R.geo.Z | 1700…1899 | 37 | -0.057102 | 0.44042 | -2.40934 | 1888-07-10 07:53:44 | C |
| R.geo.Z | 1900…2100 | 32 | 0.017923 | 0.13692 | +0.480425 | 1910-11-03 16:04:14 | P |
| R.geo.Z | ≥2101 | 131 | -0.0039531 | 0.18235 | -0.915009 | 2980-10-17 22:21:57 | C |
| R.geo.V | All | 886,521 | 4.0692e-05 | 0.007462 | -0.963763 | -1297-09-06 20:36:34 | C |
| R.geo.V | <−1000 | 177,228 | 0.000217 | 0.012768 | -0.963763 | -1297-09-06 20:36:34 | C |
| R.geo.V | −1000…−1 | 177,302 | -2.7559e-05 | 0.0058633 | +0.681156 | -0362-06-13 05:24:42 | N |
| R.geo.V | 0…999 | 177,335 | 2.27e-05 | 0.0052295 | -0.242065 | 0300-05-21 12:34:59 | Q |
| R.geo.V | 1000…1699 | 124,111 | 2.2989e-05 | 0.0051766 | +0.188717 | 1539-04-28 14:04:10 | N |
| R.geo.V | 1700…1899 | 35,446 | 7.3254e-05 | 0.0056403 | -0.447029 | 1707-10-11 10:27:11 | S |
| R.geo.V | 1900…2100 | 35,638 | -8.586e-05 | 0.0049823 | -0.128794 | 2002-10-20 04:20:26 | Q |
| R.geo.V | ≥2101 | 159,461 | -2.4542e-05 | 0.0051247 | -0.160677 | 2959-01-16 01:53:45 | Q |
| R.geo.B | All | 886,525 | -3.6427e-05 | 0.0073444 | -0.494754 | 0828-07-05 04:03:34 | S |
| R.geo.B | <−1000 | 177,288 | -0.00020171 | 0.012628 | +0.47904 | -1295-07-31 10:53:48 | S |
| R.geo.B | −1000…−1 | 177,278 | 3.1826e-05 | 0.0053165 | -0.224153 | -0615-01-22 04:28:52 | Q |
| R.geo.B | 0…999 | 177,344 | -2.1005e-05 | 0.0055256 | -0.494754 | 0828-07-05 04:03:34 | S |
| R.geo.B | 1000…1699 | 124,079 | -2.165e-05 | 0.0051341 | +0.185948 | 1669-04-30 05:21:03 | P |
| R.geo.B | 1700…1899 | 35,509 | -1.8424e-05 | 0.0050438 | -0.103654 | 1855-05-02 04:19:29 | N |
| R.geo.B | 1900…2100 | 35,635 | 5.9767e-05 | 0.0049678 | +0.109773 | 2010-09-08 04:51:07 | Q |
| R.geo.B | ≥2101 | 159,392 | 1.7322e-05 | 0.0050513 | -0.123863 | 2743-11-10 21:24:58 | C |
| R.geo.D | All | 809 | -0.0082477 | 0.44991 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo.D | <−1000 | 178 | -0.043465 | 0.89194 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo.D | −1000…−1 | 158 | 0.016198 | 0.18898 | +1.53653 | -0634-12-09 17:50:11 | P |
| R.geo.D | 0…999 | 157 | -0.0076849 | 0.15033 | -0.934296 | 0263-04-27 07:03:55 | P |
| R.geo.D | 1000…1699 | 106 | 0.021587 | 0.14178 | +0.644664 | 1443-03-21 12:33:58 | P |
| R.geo.D | 1700…1899 | 27 | -0.027376 | 0.12483 | -0.406927 | 1807-04-27 11:28:30 | C |
| R.geo.D | 1900…2100 | 33 | -0.06446 | 0.1504 | -0.414948 | 1953-07-05 22:42:51 | P |
| R.geo.D | ≥2101 | 150 | 0.0019315 | 0.25373 | +2.48644 | 2893-02-17 12:29:23 | P |
| R.geo.A | All | 8,066 | -0.00044347 | 0.035067 | -0.963763 | -1297-09-06 20:36:34 | C |
| R.geo.A | <−1000 | 1,610 | -0.0011834 | 0.054111 | -0.963763 | -1297-09-06 20:36:34 | C |
| R.geo.A | −1000…−1 | 1,621 | 0.00018668 | 0.035776 | +0.681156 | -0362-06-13 05:24:42 | N |
| R.geo.A | 0…999 | 1,617 | 0.00029722 | 0.031467 | -0.494754 | 0828-07-05 04:03:34 | S |
| R.geo.A | 1000…1699 | 1,109 | -0.00032872 | 0.023651 | +0.188717 | 1539-04-28 14:04:10 | N |
| R.geo.A | 1700…1899 | 322 | -0.0013404 | 0.031058 | -0.447029 | 1707-10-11 10:27:11 | S |
| R.geo.A | 1900…2100 | 330 | -0.0022648 | 0.01511 | -0.0798731 | 1909-06-04 01:15:41 | S |
| R.geo.A | ≥2101 | 1,457 | -0.00062555 | 0.018936 | -0.160677 | 2959-01-16 01:53:45 | Q |
| R.geo.L | All | 178,184 | -9.2869e-06 | 0.0096468 | -0.703057 | -1952-12-09 04:11:32 | P |
| R.geo.L | <−1000 | 35,619 | -8.6567e-06 | 0.016054 | -0.703057 | -1952-12-09 04:11:32 | P |
| R.geo.L | −1000…−1 | 35,613 | 9.7371e-06 | 0.0075513 | +0.442836 | -0660-03-24 11:18:55 | Q |
| R.geo.L | 0…999 | 35,677 | 1.1261e-05 | 0.0073708 | +0.334045 | 0467-12-27 16:43:11 | P |
| R.geo.L | 1000…1699 | 24,967 | -3.5895e-06 | 0.0074492 | +0.401217 | 1207-11-12 18:18:29 | C |
| R.geo.L | 1700…1899 | 7,118 | -8.4757e-05 | 0.0080169 | -0.449702 | 1728-03-25 04:50:11 | Q |
| R.geo.L | 1900…2100 | 7,146 | -9.7137e-05 | 0.0061031 | -0.152635 | 1941-10-04 16:35:06 | Q |
| R.geo.L | ≥2101 | 32,044 | -2.2091e-05 | 0.0064274 | -0.216886 | 2315-06-19 04:01:29 | P |
| R.geo.O | All | 1,640,001 | -2.212e-06 | 0.013234 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo.O | <−1000 | 328,043 | -1.6762e-05 | 0.025373 | -10.9354 | -1836-11-20 09:02:38 | C |
| R.geo.O | −1000…−1 | 328,008 | 1.7846e-05 | 0.0072245 | +1.53653 | -0634-12-09 17:50:11 | P |
| R.geo.O | 0…999 | 327,950 | -1.6845e-05 | 0.0073671 | -2.08944 | 0957-07-06 08:24:13 | C |
| R.geo.O | 1000…1699 | 229,594 | 8.6485e-06 | 0.0062643 | -0.704057 | 1608-10-16 21:12:16 | P |
| R.geo.O | 1700…1899 | 65,608 | 2.8191e-06 | 0.011626 | -2.40934 | 1888-07-10 07:53:44 | C |
| R.geo.O | 1900…2100 | 65,938 | -1.545e-05 | 0.0064911 | +0.480425 | 1910-11-03 16:04:14 | P |
| R.geo.O | ≥2101 | 294,860 | 1.3224e-06 | 0.0083296 | +2.48644 | 2893-02-17 12:29:23 | P |
| R.geo.clear | All | 796,054 | 4.3e-05 | 0.0068818 | -0.396185 | -1952-02-02 06:45:04 | C |
| R.geo.clear | <−1000 | 159,136 | 0.00022309 | 0.011991 | -0.396185 | -1952-02-02 06:45:04 | C |
| R.geo.clear | −1000…−1 | 159,229 | -2.3431e-05 | 0.004868 | -0.137881 | -0901-01-27 21:37:18 | C |
| R.geo.clear | 0…999 | 159,254 | 1.8372e-05 | 0.0047641 | -0.115499 | 0578-02-02 13:52:03 | C |
| R.geo.clear | 1000…1699 | 111,446 | 1.6714e-05 | 0.0047682 | -0.115431 | 1007-02-21 11:23:14 | P |
| R.geo.clear | 1700…1899 | 31,825 | 8.4804e-05 | 0.0049492 | +0.098495 | 1827-03-26 16:34:50 | Q |
| R.geo.clear | 1900…2100 | 32,005 | -6.3123e-05 | 0.0048275 | -0.128794 | 2002-10-20 04:20:26 | Q |
| R.geo.clear | ≥2101 | 143,159 | -2.1016e-05 | 0.0048543 | -0.121995 | 2784-02-03 09:44:20 | Q |
| R.shift | All | 1,826,251 | -0.000366 | 3.1853 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift | <−1000 | 365,272 | 0.0028664 | 3.1886 | -178.462 | -1230-08-02 09:00:31 | P |
| R.shift | −1000…−1 | 365,242 | 0.0021752 | 3.1375 | +178.062 | -0438-01-17 15:26:36 | P |
| R.shift | 0…999 | 365,244 | 0.0025423 | 3.2 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift | 1000…1699 | 255,670 | -0.0010374 | 3.2444 | -178.331 | 1093-04-04 20:58:24 | P |
| R.shift | 1700…1899 | 73,048 | -0.025575 | 3.0847 | -166.785 | 1833-12-26 21:10:32 | P |
| R.shift | 1900…2100 | 73,414 | -0.0016063 | 3.0823 | +171.249 | 1993-06-04 11:59:55 | C |
| R.shift | ≥2101 | 328,361 | -0.0036153 | 3.2161 | +177.728 | 2712-04-13 18:48:43 | N |
| R.shift.H | All | 51,483 | 0.013749 | 3.9523 | +172.982 | -0235-08-17 11:03:30 | S |
| R.shift.H | <−1000 | 10,294 | 0.0039049 | 3.811 | -109.663 | -1112-04-06 03:47:14 | S |
| R.shift.H | −1000…−1 | 10,375 | 0.036797 | 4.26 | +172.982 | -0235-08-17 11:03:30 | S |
| R.shift.H | 0…999 | 10,242 | 0.027884 | 3.8991 | +149.591 | 0414-10-01 02:34:07 | C |
| R.shift.H | 1000…1699 | 7,243 | 0.043229 | 3.9855 | -116.936 | 1009-10-12 21:35:46 | P |
| R.shift.H | 1700…1899 | 2,063 | -0.15182 | 4.2103 | +97.1216 | 1850-08-07 23:13:06 | Q |
| R.shift.H | 1900…2100 | 2,103 | -0.020016 | 3.2277 | -75.7548 | 1941-03-27 20:09:34 | S |
| R.shift.H | ≥2101 | 9,163 | 0.0046368 | 3.869 | -108.067 | 2361-08-31 09:41:03 | P |
| R.shift.Z | All | 787 | 0.0036189 | 0.23624 | +4.60315 | 0957-07-06 08:24:13 | C |
| R.shift.Z | <−1000 | 173 | 0.0083839 | 0.11005 | +0.80124 | -1421-05-08 22:50:38 | C |
| R.shift.Z | −1000…−1 | 146 | -0.013638 | 0.11688 | -0.675507 | -0341-10-02 21:09:20 | Q |
| R.shift.Z | 0…999 | 170 | 0.0055005 | 0.37427 | +4.60315 | 0957-07-06 08:24:13 | C |
| R.shift.Z | 1000…1699 | 106 | -0.0035474 | 0.099869 | -0.530448 | 1155-05-10 07:07:12 | C |
| R.shift.Z | 1700…1899 | 36 | 0.086355 | 0.47167 | +2.72692 | 1888-07-10 07:53:44 | C |
| R.shift.Z | 1900…2100 | 31 | 0.0080185 | 0.068541 | +0.171265 | 1901-07-29 01:15:31 | P |
| R.shift.Z | ≥2101 | 125 | -0.0042207 | 0.23333 | -2.23476 | 2906-09-02 01:47:32 | C |
| R.shift.V | All | 874,398 | 0.00010708 | 3.1681 | -178.462 | -1230-08-02 09:00:31 | P |
| R.shift.V | <−1000 | 174,832 | 0.0037877 | 3.2171 | -178.462 | -1230-08-02 09:00:31 | P |
| R.shift.V | −1000…−1 | 174,838 | -0.00148 | 3.0994 | +176.176 | -0755-07-19 06:38:03 | S |
| R.shift.V | 0…999 | 174,911 | 0.005097 | 3.1025 | -174.028 | 0683-10-14 10:31:44 | S |
| R.shift.V | 1000…1699 | 122,409 | -0.0050774 | 3.2697 | -178.331 | 1093-04-04 20:58:24 | P |
| R.shift.V | 1700…1899 | 34,947 | -0.019492 | 3.0365 | -128.255 | 1860-07-18 14:32:15 | N |
| R.shift.V | 1900…2100 | 35,140 | -0.0039145 | 3.0325 | -169.21 | 1983-06-11 05:21:31 | S |
| R.shift.V | ≥2101 | 157,321 | 0.0015187 | 3.2382 | +177.728 | 2712-04-13 18:48:43 | N |
| R.shift.B | All | 898,747 | -0.0016393 | 3.1554 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift.B | <−1000 | 179,790 | 0.0019204 | 3.1242 | +161.305 | -1120-08-30 07:24:05 | N |
| R.shift.B | −1000…−1 | 179,720 | 0.0037367 | 3.1003 | +178.062 | -0438-01-17 15:26:36 | P |
| R.shift.B | 0…999 | 179,760 | -0.001383 | 3.2518 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift.B | 1000…1699 | 125,800 | 0.00034786 | 3.1741 | -174.963 | 1143-08-04 13:46:11 | Q |
| R.shift.B | 1700…1899 | 35,974 | -0.024404 | 3.0575 | -166.785 | 1833-12-26 21:10:32 | P |
| R.shift.B | 1900…2100 | 36,106 | 0.0017182 | 3.1241 | +171.249 | 1993-06-04 11:59:55 | C |
| R.shift.B | ≥2101 | 161,597 | -0.0090934 | 3.1559 | +172.256 | 2612-03-09 11:30:47 | N |
| R.shift.D | All | 836 | 0.00072525 | 0.13684 | +2.03095 | -0634-12-09 17:50:11 | P |
| R.shift.D | <−1000 | 183 | -0.011492 | 0.10768 | -0.677196 | -1105-03-03 21:37:25 | P |
| R.shift.D | −1000…−1 | 163 | 0.011697 | 0.18986 | +2.03095 | -0634-12-09 17:50:11 | P |
| R.shift.D | 0…999 | 161 | -0.0054503 | 0.10916 | -0.46518 | 0168-08-31 06:17:43 | C |
| R.shift.D | 1000…1699 | 112 | -0.0018605 | 0.1073 | -0.549764 | 1598-02-05 19:09:53 | C |
| R.shift.D | 1700…1899 | 28 | 0.035966 | 0.13883 | +0.477996 | 1788-05-06 03:18:22 | P |
| R.shift.D | 1900…2100 | 34 | -0.016595 | 0.11972 | -0.412718 | 1937-09-27 21:41:28 | P |
| R.shift.D | ≥2101 | 155 | 0.0093283 | 0.14859 | -1.00739 | 2207-11-20 18:44:55 | C |
| R.shift.A | All | 8,238 | -0.20326 | 36.1 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift.A | <−1000 | 1,643 | 0.45991 | 36.285 | -178.462 | -1230-08-02 09:00:31 | P |
| R.shift.A | −1000…−1 | 1,621 | -0.086121 | 35.298 | +178.062 | -0438-01-17 15:26:36 | P |
| R.shift.A | 0…999 | 1,682 | 0.76281 | 35.971 | +179.341 | 0735-12-23 02:13:47 | C |
| R.shift.A | 1000…1699 | 1,148 | 0.13233 | 37.389 | -178.331 | 1093-04-04 20:58:24 | P |
| R.shift.A | 1700…1899 | 325 | -6.9124 | 34.374 | -166.785 | 1833-12-26 21:10:32 | P |
| R.shift.A | 1900…2100 | 341 | -0.44124 | 33.787 | +171.249 | 1993-06-04 11:59:55 | C |
| R.shift.A | ≥2101 | 1,478 | -0.89882 | 36.771 | +177.728 | 2712-04-13 18:48:43 | N |
| R.shift.L | All | 177,862 | 0.0049197 | 6.0931 | +30.0454 | 2216-12-10 06:29:59 | N |
| R.shift.L | <−1000 | 35,592 | 0.01201 | 6.0711 | +28.6725 | -1097-05-21 08:18:16 | C |
| R.shift.L | −1000…−1 | 35,615 | 0.02582 | 6.1281 | +29.6687 | -0129-05-21 03:02:54 | C |
| R.shift.L | 0…999 | 35,549 | -0.013683 | 6.1097 | +29.8625 | 0090-08-12 05:28:55 | N |
| R.shift.L | 1000…1699 | 24,886 | -0.017334 | 6.0785 | -28.7469 | 1202-05-30 00:57:03 | N |
| R.shift.L | 1700…1899 | 7,113 | 0.047313 | 6.0822 | +29.2194 | 1773-10-16 01:15:48 | C |
| R.shift.L | 1900…2100 | 7,148 | 0.0011535 | 6.0363 | -29.4019 | 1918-11-18 05:51:37 | N |
| R.shift.L | ≥2101 | 31,959 | 0.003159 | 6.0862 | +30.0454 | 2216-12-10 06:29:59 | N |
| R.shift.O | All | 1,640,151 | 7.989e-05 | 0.85194 | -5.75677 | 2116-01-29 04:54:01 | N |
| R.shift.O | <−1000 | 328,037 | -0.00041482 | 0.85312 | +5.62258 | -1983-04-28 19:43:27 | S |
| R.shift.O | −1000…−1 | 328,006 | 4.4194e-05 | 0.85215 | -5.66254 | -0401-08-21 22:56:11 | N |
| R.shift.O | 0…999 | 328,013 | 0.0004022 | 0.84977 | -5.65894 | 0185-04-17 10:20:11 | S |
| R.shift.O | 1000…1699 | 229,636 | 6.193e-05 | 0.85245 | -5.63993 | 1259-03-17 03:27:46 | N |
| R.shift.O | 1700…1899 | 65,610 | 0.00063732 | 0.8549 | +5.49346 | 1871-05-04 06:52:33 | S |
| R.shift.O | 1900…2100 | 65,925 | 0.00036846 | 0.85077 | +5.59598 | 1965-02-15 08:25:04 | S |
| R.shift.O | ≥2101 | 294,924 | 0.00013684 | 0.85202 | -5.75677 | 2116-01-29 04:54:01 | N |
| R.shift.clear | All | 785,351 | -0.00052938 | 0.85195 | -5.75677 | 2116-01-29 04:54:01 | N |
| R.shift.clear | <−1000 | 156,986 | -0.00208 | 0.85288 | +5.61209 | -1787-04-25 14:51:32 | N |
| R.shift.clear | −1000…−1 | 157,050 | 0.0010108 | 0.85342 | -5.66254 | -0401-08-21 22:56:11 | N |
| R.shift.clear | 0…999 | 157,124 | -0.001421 | 0.84859 | +5.53894 | 0331-12-17 15:03:03 | N |
| R.shift.clear | 1000…1699 | 109,919 | -0.0017977 | 0.85307 | -5.63993 | 1259-03-17 03:27:46 | N |
| R.shift.clear | 1700…1899 | 31,393 | -0.0019369 | 0.85318 | -5.32738 | 1787-03-20 07:23:28 | S |
| R.shift.clear | 1900…2100 | 31,568 | 0.00011907 | 0.85399 | -5.14916 | 2000-08-28 16:05:06 | N |
| R.shift.clear | ≥2101 | 141,311 | 0.0016274 | 0.85143 | -5.75677 | 2116-01-29 04:54:01 | N |

</details>

<details><summary>Display quantities</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| H.lit | All | 69,980 | -1.2006e-05 | 0.001722 | -0.00384477 | -1092-11-07 10:00:00 |  |
| H.lit | <−1000 | 13,998 | -8.7665e-06 | 0.0017739 | -0.00384477 | -1092-11-07 10:00:00 |  |
| H.lit | −1000…−1 | 13,995 | -1.1742e-05 | 0.0017265 | -0.00345145 | -0995-03-26 07:00:00 |  |
| H.lit | 0…999 | 13,995 | -1.3086e-05 | 0.0017123 | -0.00350817 | 0254-08-19 21:00:00 |  |
| H.lit | 1000…1699 | 9,798 | -1.2926e-05 | 0.0017028 | +0.0031249 | 1078-04-17 22:00:00 |  |
| H.lit | 1700…1899 | 2,799 | -1.6452e-05 | 0.0016924 | +0.00302703 | 1846-02-21 23:00:00 |  |
| H.lit | 1900…2100 | 2,813 | -7.4436e-06 | 0.0016918 | -0.00306732 | 1998-11-07 14:00:00 |  |
| H.lit | ≥2101 | 12,582 | -1.4019e-05 | 0.0016972 | -0.00319083 | 2962-01-16 03:00:00 |  |
| H.lon | All | 69,980 | 0.32812 | 1.8788 | +9.35343 | -1279-12-13 20:00:00 |  |
| H.lon | <−1000 | 13,998 | 1.1903 | 2.8137 | +9.35343 | -1279-12-13 20:00:00 |  |
| H.lon | −1000…−1 | 13,995 | -0.011883 | 1.8644 | -8.05542 | -0356-02-22 05:00:00 |  |
| H.lon | 0…999 | 13,995 | 1.1735 | 1.7987 | +6.38739 | 0439-12-26 05:00:00 |  |
| H.lon | 1000…1699 | 9,798 | -0.78662 | 1.3759 | +5.10892 | 1595-10-05 09:00:00 |  |
| H.lon | 1700…1899 | 2,799 | -0.049183 | 0.998 | +5.24022 | 1736-02-26 16:00:00 |  |
| H.lon | 1900…2100 | 2,813 | 0.052428 | 0.96477 | +3.76525 | 1998-11-07 14:00:00 |  |
| H.lon | ≥2101 | 12,582 | -0.17953 | 1.2066 | +5.96604 | 2969-01-07 06:00:00 |  |
| H.cycle | All | 69,980 | 2.5318e-07 | 1.4497e-06 | +7.21715e-06 | -1279-12-13 20:00:00 |  |
| H.cycle | <−1000 | 13,998 | 9.1841e-07 | 2.1711e-06 | +7.21715e-06 | -1279-12-13 20:00:00 |  |
| H.cycle | −1000…−1 | 13,995 | -9.169e-09 | 1.4386e-06 | -6.2156e-06 | -0356-02-22 05:00:00 |  |
| H.cycle | 0…999 | 13,995 | 9.0548e-07 | 1.3879e-06 | +4.92854e-06 | 0439-12-26 05:00:00 |  |
| H.cycle | 1000…1699 | 9,798 | -6.0696e-07 | 1.0616e-06 | +3.94206e-06 | 1595-10-05 09:00:00 |  |
| H.cycle | 1700…1899 | 2,799 | -3.795e-08 | 7.7006e-07 | +4.04338e-06 | 1736-02-26 16:00:00 |  |
| H.cycle | 1900…2100 | 2,813 | 4.0454e-08 | 7.4442e-07 | +2.90528e-06 | 1998-11-07 14:00:00 |  |
| H.cycle | ≥2101 | 12,582 | -1.3852e-07 | 9.31e-07 | +4.60342e-06 | 2969-01-07 06:00:00 |  |
| H.prec | All | 69,980 | 0.31509 | 1.8321 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.prec | <−1000 | 13,998 | 1.1508 | 2.7381 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.prec | −1000…−1 | 13,995 | -0.012999 | 1.822 | -8.24497 | -0356-02-22 05:00:00 |  |
| H.prec | 0…999 | 13,995 | 1.1307 | 1.7538 | +6.34372 | 0267-08-08 09:00:00 |  |
| H.prec | 1000…1699 | 9,798 | -0.76959 | 1.352 | +5.13272 | 1595-10-05 09:00:00 |  |
| H.prec | 1700…1899 | 2,799 | -0.058874 | 0.97351 | +4.01097 | 1736-03-29 03:00:00 |  |
| H.prec | 1900…2100 | 2,813 | 0.044654 | 0.94736 | +3.70791 | 1998-11-07 14:00:00 |  |
| H.prec | ≥2101 | 12,582 | -0.16862 | 1.1747 | +5.98093 | 2969-01-07 06:00:00 |  |
| H.same | All | 69,980 | 0.31509 | 1.8321 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.same | <−1000 | 13,998 | 1.1508 | 2.7381 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.same | −1000…−1 | 13,995 | -0.012999 | 1.822 | -8.24497 | -0356-02-22 05:00:00 |  |
| H.same | 0…999 | 13,995 | 1.1307 | 1.7538 | +6.34372 | 0267-08-08 09:00:00 |  |
| H.same | 1000…1699 | 9,798 | -0.76959 | 1.352 | +5.13272 | 1595-10-05 09:00:00 |  |
| H.same | 1700…1899 | 2,799 | -0.058874 | 0.97351 | +4.01097 | 1736-03-29 03:00:00 |  |
| H.same | 1900…2100 | 2,813 | 0.044654 | 0.94736 | +3.70791 | 1998-11-07 14:00:00 |  |
| H.same | ≥2101 | 12,582 | -0.16862 | 1.1747 | +5.98093 | 2969-01-07 06:00:00 |  |
| H.fold | All | 69,980 | -0.026642 | 1.8321 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.fold | <−1000 | 13,998 | -0.013737 | 2.7381 | +8.36115 | -1059-03-27 18:00:00 |  |
| H.fold | −1000…−1 | 13,995 | -0.026247 | 1.822 | +8.24497 | -0356-02-22 05:00:00 |  |
| H.fold | 0…999 | 13,995 | -0.036277 | 1.7538 | +6.34372 | 0267-08-08 09:00:00 |  |
| H.fold | 1000…1699 | 9,798 | -0.020555 | 1.352 | +5.13272 | 1595-10-05 09:00:00 |  |
| H.fold | 1700…1899 | 2,799 | -0.055395 | 0.97351 | -4.01097 | 1736-03-29 03:00:00 |  |
| H.fold | 1900…2100 | 2,813 | -0.011693 | 0.94736 | -3.70791 | 1998-11-07 14:00:00 |  |
| H.fold | ≥2101 | 12,582 | -0.032406 | 1.1747 | -5.98093 | 2969-01-07 06:00:00 |  |
| H.moon | All | 69,980 | 0.025374 | 0.070359 | +0.13234 | 1260-10-20 03:00:00 |  |
| H.moon | <−1000 | 13,998 | 0.025231 | 0.070331 | +0.128301 | -1366-08-27 12:00:00 |  |
| H.moon | −1000…−1 | 13,995 | 0.025319 | 0.07032 | +0.129898 | -0572-09-12 06:00:00 |  |
| H.moon | 0…999 | 13,995 | 0.025382 | 0.07037 | +0.131275 | 0880-10-17 23:00:00 |  |
| H.moon | 1000…1699 | 9,798 | 0.025374 | 0.070355 | +0.13234 | 1260-10-20 03:00:00 |  |
| H.moon | 1700…1899 | 2,799 | 0.025593 | 0.07045 | +0.130002 | 1750-01-15 09:00:00 |  |
| H.moon | 1900…2100 | 2,813 | 0.025293 | 0.070296 | +0.129394 | 1927-02-08 19:00:00 |  |
| H.moon | ≥2101 | 12,582 | 0.025554 | 0.070417 | +0.132265 | 2394-11-01 15:00:00 |  |
| H.sun | All | 69,980 | 0.0096474 | 0.026 | +0.108219 | -1940-09-16 09:00:00 |  |
| H.sun | <−1000 | 13,998 | 0.022328 | 0.050859 | +0.108219 | -1940-09-16 09:00:00 |  |
| H.sun | −1000…−1 | 13,995 | 0.016154 | 0.023996 | +0.0600855 | -0992-10-06 02:00:00 |  |
| H.sun | 0…999 | 13,995 | 0.0098342 | 0.011858 | +0.0342857 | 0088-10-30 14:00:00 |  |
| H.sun | 1000…1699 | 9,798 | 0.0043336 | 0.0066254 | +0.0214736 | 1028-01-30 17:00:00 |  |
| H.sun | 1700…1899 | 2,799 | 0.0013308 | 0.0047995 | +0.015564 | 1833-01-19 07:00:00 |  |
| H.sun | 1900…2100 | 2,813 | 1.7752e-05 | 0.0046595 | +0.0140372 | 1912-02-14 01:00:00 |  |
| H.sun | ≥2101 | 12,582 | -0.0037635 | 0.0064083 | -0.0217274 | 2985-11-25 02:00:00 |  |
| R.lit | All | 1,826,251 | -1.2087e-05 | 0.00031785 | -0.00227791 | -1059-03-14 15:15:30 |  |
| R.lit | <−1000 | 365,272 | -1.0221e-05 | 0.0004785 | -0.00227791 | -1059-03-14 15:15:30 |  |
| R.lit | −1000…−1 | 365,242 | -1.147e-05 | 0.00031506 | -0.0019427 | -0790-08-06 09:20:54 |  |
| R.lit | 0…999 | 365,244 | -1.2315e-05 | 0.00030409 | -0.00147108 | 0422-12-23 06:07:13 |  |
| R.lit | 1000…1699 | 255,670 | -1.2735e-05 | 0.00023227 | +0.00128111 | 1292-10-11 01:23:58 |  |
| R.lit | 1700…1899 | 73,048 | -1.3601e-05 | 0.0001607 | -0.00090001 | 1860-12-21 05:51:24 |  |
| R.lit | 1900…2100 | 73,414 | -1.2799e-05 | 0.00016288 | -0.000846024 | 1998-10-11 03:49:47 |  |
| R.lit | ≥2101 | 328,361 | -1.3597e-05 | 0.00020056 | -0.00117467 | 2569-05-24 16:03:01 |  |
| R.lon | All | 1,826,251 | 0.32831 | 1.8781 | +11.5734 | -1327-12-18 17:12:01 |  |
| R.lon | <−1000 | 365,272 | 1.1922 | 2.8148 | +11.5734 | -1327-12-18 17:12:01 |  |
| R.lon | −1000…−1 | 365,242 | -0.01331 | 1.862 | +9.18685 | -0996-12-06 00:38:17 |  |
| R.lon | 0…999 | 365,244 | 1.1746 | 1.7996 | +8.23269 | 0311-01-21 16:07:43 |  |
| R.lon | 1000…1699 | 255,670 | -0.7878 | 1.3759 | -5.8522 | 1281-03-26 16:43:32 |  |
| R.lon | 1700…1899 | 73,048 | -0.050482 | 0.9765 | +5.53597 | 1736-02-25 20:39:59 |  |
| R.lon | 1900…2100 | 73,414 | 0.05472 | 0.98372 | +5.54392 | 2020-03-09 06:23:06 |  |
| R.lon | ≥2101 | 328,361 | -0.17948 | 1.201 | -6.5182 | 2460-12-29 13:21:47 |  |
| R.cycle | All | 1,826,251 | 2.5333e-07 | 1.4491e-06 | +8.93012e-06 | -1327-12-18 17:12:01 |  |
| R.cycle | <−1000 | 365,272 | 9.1988e-07 | 2.1719e-06 | +8.93012e-06 | -1327-12-18 17:12:01 |  |
| R.cycle | −1000…−1 | 365,242 | -1.027e-08 | 1.4367e-06 | +7.08862e-06 | -0996-12-06 00:38:17 |  |
| R.cycle | 0…999 | 365,244 | 9.0629e-07 | 1.3886e-06 | +6.35238e-06 | 0311-01-21 16:07:43 |  |
| R.cycle | 1000…1699 | 255,670 | -6.0787e-07 | 1.0616e-06 | -4.51559e-06 | 1281-03-26 16:43:32 |  |
| R.cycle | 1700…1899 | 73,048 | -3.8953e-08 | 7.5348e-07 | +4.27158e-06 | 1736-02-25 20:39:59 |  |
| R.cycle | 1900…2100 | 73,414 | 4.2222e-08 | 7.5904e-07 | +4.27771e-06 | 2020-03-09 06:23:06 |  |
| R.cycle | ≥2101 | 328,361 | -1.3848e-07 | 9.2671e-07 | -5.02948e-06 | 2460-12-29 13:21:47 |  |
| R.prec | All | 1,826,251 | 0.34898 | 44.348 | +26743.2 | -0477-12-19 12:02:51 |  |
| R.prec | <−1000 | 365,272 | 1.2331 | 68.744 | +26562.5 | -1630-06-13 15:54:57 |  |
| R.prec | −1000…−1 | 365,242 | 0.12894 | 60.526 | +26743.2 | -0477-12-19 12:02:51 |  |
| R.prec | 0…999 | 365,244 | 1.0703 | 37.967 | -22920.8 | 0556-03-29 03:12:10 |  |
| R.prec | 1000…1699 | 255,670 | -0.76066 | 1.3396 | -5.86555 | 1281-03-26 16:43:32 |  |
| R.prec | 1700…1899 | 73,048 | -0.048951 | 0.95188 | +5.43786 | 1736-02-25 20:39:59 |  |
| R.prec | 1900…2100 | 73,414 | 0.052157 | 0.95731 | +4.94622 | 2020-04-07 03:49:55 |  |
| R.prec | ≥2101 | 328,361 | -0.17322 | 1.1676 | -6.40706 | 2460-12-29 13:21:47 |  |
| R.same | All | 1,826,245 | 0.31664 | 1.828 | +10.8701 | -1326-01-16 14:38:48 |  |
| R.same | <−1000 | 365,269 | 1.1501 | 2.7394 | +10.8701 | -1326-01-16 14:38:48 |  |
| R.same | −1000…−1 | 365,240 | -0.012544 | 1.8133 | +8.98509 | -0996-12-06 00:38:17 |  |
| R.same | 0…999 | 365,243 | 1.1331 | 1.7517 | +7.97533 | 0311-01-21 16:07:43 |  |
| R.same | 1000…1699 | 255,670 | -0.76066 | 1.3396 | -5.86555 | 1281-03-26 16:43:32 |  |
| R.same | 1700…1899 | 73,048 | -0.048951 | 0.95188 | +5.43786 | 1736-02-25 20:39:59 |  |
| R.same | 1900…2100 | 73,414 | 0.052157 | 0.95731 | +4.94622 | 2020-04-07 03:49:55 |  |
| R.same | ≥2101 | 328,361 | -0.17322 | 1.1676 | -6.40706 | 2460-12-29 13:21:47 |  |
| R.fold | All | 1,826,251 | -0.02741 | 1.828 | +10.8701 | -1326-01-16 14:38:48 |  |
| R.fold | <−1000 | 365,272 | -0.022795 | 2.7394 | +10.8701 | -1326-01-16 14:38:48 |  |
| R.fold | −1000…−1 | 365,242 | -0.026642 | 1.8133 | -8.98509 | -0996-12-06 00:38:17 |  |
| R.fold | 0…999 | 365,244 | -0.028488 | 1.7517 | +7.97533 | 0311-01-21 16:07:43 |  |
| R.fold | 1000…1699 | 255,670 | -0.029134 | 1.3396 | +5.86555 | 1281-03-26 16:43:32 |  |
| R.fold | 1700…1899 | 73,048 | -0.031736 | 0.95188 | +5.43786 | 1736-02-25 20:39:59 |  |
| R.fold | 1900…2100 | 73,414 | -0.027326 | 0.95731 | +4.94622 | 2020-04-07 03:49:55 |  |
| R.fold | ≥2101 | 328,361 | -0.029912 | 1.1676 | +6.40706 | 2460-12-29 13:21:47 |  |
| R.moon | All | 1,826,251 | 0.02537 | 0.025676 | +0.047578 | 0240-01-24 07:38:17 |  |
| R.moon | <−1000 | 365,272 | 0.025234 | 0.025568 | +0.0475027 | -1789-09-28 19:58:31 |  |
| R.moon | −1000…−1 | 365,242 | 0.025305 | 0.02562 | +0.0473924 | -0804-01-08 23:42:51 |  |
| R.moon | 0…999 | 365,244 | 0.025372 | 0.025674 | +0.047578 | 0240-01-24 07:38:17 |  |
| R.moon | 1000…1699 | 255,670 | 0.025427 | 0.025719 | +0.0461471 | 1680-11-08 11:59:11 |  |
| R.moon | 1700…1899 | 73,048 | 0.025462 | 0.025746 | +0.0463497 | 1877-01-26 22:42:16 |  |
| R.moon | 1900…2100 | 73,414 | 0.025473 | 0.025761 | +0.0445383 | 2099-03-05 07:57:10 |  |
| R.moon | ≥2101 | 328,361 | 0.025505 | 0.02579 | +0.0451968 | 2833-02-23 04:43:08 |  |
| R.sun | All | 1,826,251 | 0.0096471 | 0.025998 | +0.109607 | -1940-10-03 05:38:42 |  |
| R.sun | <−1000 | 365,272 | 0.022324 | 0.050858 | +0.109607 | -1940-10-03 05:38:42 |  |
| R.sun | −1000…−1 | 365,242 | 0.016154 | 0.023995 | +0.0607802 | -0992-10-02 09:17:59 |  |
| R.sun | 0…999 | 365,244 | 0.0098333 | 0.011857 | +0.0353275 | 0088-11-07 11:36:51 |  |
| R.sun | 1000…1699 | 255,670 | 0.0043324 | 0.0066231 | +0.0222369 | 1028-01-15 04:43:06 |  |
| R.sun | 1700…1899 | 73,048 | 0.0013447 | 0.0047959 | +0.0159236 | 1833-01-11 13:00:19 |  |
| R.sun | 1900…2100 | 73,414 | 4.0206e-06 | 0.0046595 | +0.0144884 | 1912-01-28 22:42:33 |  |
| R.sun | ≥2101 | 328,361 | -0.0037587 | 0.0064067 | -0.0225629 | 2790-11-04 14:20:47 |  |
| H.triangle | All | 69,980 | -2.2287e-07 | 0.0016843 | +0.00247731 | -0352-01-07 20:00:00 |  |
| H.triangle | <−1000 | 13,998 | -2.3901e-07 | 0.0016843 | -0.00247583 | -1206-09-24 03:00:00 |  |
| H.triangle | −1000…−1 | 13,995 | -1.132e-07 | 0.0016844 | +0.00247731 | -0352-01-07 20:00:00 |  |
| H.triangle | 0…999 | 13,995 | 3.2055e-08 | 0.0016842 | -0.00247371 | 0707-11-07 15:00:00 |  |
| H.triangle | 1000…1699 | 9,798 | -1.0661e-06 | 0.0016842 | -0.00247063 | 1034-10-25 03:00:00 |  |
| H.triangle | 1700…1899 | 2,799 | 4.6134e-07 | 0.0016845 | +0.00247138 | 1788-02-03 01:00:00 |  |
| H.triangle | 1900…2100 | 2,813 | 2.1035e-06 | 0.0016843 | +0.00247399 | 1974-02-18 01:00:00 |  |
| H.triangle | ≥2101 | 12,582 | -6.2616e-07 | 0.0016843 | -0.00246957 | 2847-12-02 20:00:00 |  |
| H.reverse | All | 69,980 | -0.065335 | 0.07972 | -0.138206 | -1985-10-08 23:00:00 |  |
| H.reverse | <−1000 | 13,998 | -0.065342 | 0.079727 | -0.138206 | -1985-10-08 23:00:00 |  |
| H.reverse | −1000…−1 | 13,995 | -0.065326 | 0.079711 | -0.138082 | -0778-11-06 21:00:00 |  |
| H.reverse | 0…999 | 13,995 | -0.065332 | 0.079719 | -0.137626 | 0178-12-04 00:00:00 |  |
| H.reverse | 1000…1699 | 9,798 | -0.065339 | 0.079724 | -0.137042 | 1405-01-02 12:00:00 |  |
| H.reverse | 1700…1899 | 2,799 | -0.065337 | 0.079715 | -0.137109 | 1882-12-02 16:00:00 |  |
| H.reverse | 1900…2100 | 2,813 | -0.065343 | 0.079727 | -0.137148 | 2006-12-12 16:00:00 |  |
| H.reverse | ≥2101 | 12,582 | -0.065336 | 0.079718 | -0.137351 | 2441-01-15 16:00:00 |  |
| H.complement | All | 69,980 | -0.065347 | 0.079792 | -0.13768 | 0714-12-07 18:00:00 |  |
| H.complement | <−1000 | 13,998 | -0.06535 | 0.079796 | -0.13747 | -1468-10-11 03:00:00 |  |
| H.complement | −1000…−1 | 13,995 | -0.065338 | 0.079782 | -0.13761 | -0101-11-12 00:00:00 |  |
| H.complement | 0…999 | 13,995 | -0.065345 | 0.079792 | -0.13768 | 0714-12-07 18:00:00 |  |
| H.complement | 1000…1699 | 9,798 | -0.065352 | 0.079797 | -0.13743 | 1405-01-02 12:00:00 |  |
| H.complement | 1700…1899 | 2,799 | -0.065354 | 0.079792 | -0.13694 | 1882-12-02 16:00:00 |  |
| H.complement | 1900…2100 | 2,813 | -0.065351 | 0.079795 | -0.1372 | 2068-12-16 16:00:00 |  |
| H.complement | ≥2101 | 12,582 | -0.06535 | 0.079792 | -0.13737 | 2317-01-06 16:00:00 |  |
| R.retarded | All | 1,826,251 | 0.025373 | 0.070357 | +0.134052 | 2031-11-21 09:57:42 |  |
| R.retarded | <−1000 | 365,272 | 0.025235 | 0.07032 | +0.132374 | -1456-09-28 04:39:40 |  |
| R.retarded | −1000…−1 | 365,242 | 0.025308 | 0.070334 | +0.132191 | -0377-09-18 10:04:06 |  |
| R.retarded | 0…999 | 365,244 | 0.025375 | 0.070358 | +0.132169 | 0880-10-18 15:41:42 |  |
| R.retarded | 1000…1699 | 255,670 | 0.025429 | 0.07037 | +0.131716 | 1545-12-20 17:07:54 |  |
| R.retarded | 1700…1899 | 73,048 | 0.025452 | 0.070386 | +0.131881 | 1836-11-15 20:09:14 |  |
| R.retarded | 1900…2100 | 73,414 | 0.025475 | 0.070398 | +0.134052 | 2031-11-21 09:57:42 |  |
| R.retarded | ≥2101 | 328,361 | 0.025511 | 0.070399 | +0.133306 | 2694-10-17 20:49:37 |  |
| R.range | All | 1,826,251 | -10.472 | 10.59 | -17.3639 | -1789-09-29 10:47:02 |  |
| R.range | <−1000 | 365,272 | -10.41 | 10.533 | -17.3639 | -1789-09-29 10:47:02 |  |
| R.range | −1000…−1 | 365,242 | -10.442 | 10.561 | -17.1903 | -0804-01-08 23:42:51 |  |
| R.range | 0…999 | 365,244 | -10.473 | 10.589 | -17.209 | 0240-01-24 07:38:17 |  |
| R.range | 1000…1699 | 255,670 | -10.497 | 10.612 | -16.6131 | 1680-11-08 11:59:11 |  |
| R.range | 1700…1899 | 73,048 | -10.515 | 10.63 | -16.8678 | 1877-01-26 22:42:16 |  |
| R.range | 1900…2100 | 73,414 | -10.518 | 10.633 | -16.6539 | 1922-09-28 20:40:10 |  |
| R.range | ≥2101 | 328,361 | -10.533 | 10.648 | -16.7661 | 2267-09-26 20:50:08 |  |

</details>

<details><summary>Independent sector boundaries in seconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| D.edge | All | 494,741 | -0.64641 | 3.6991 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.edge | <−1000 | 98,954 | -2.347 | 5.5482 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.edge | −1000…−1 | 98,946 | 0.026131 | 3.6703 | -15.1935 | -0790-09-02 05:00:27 | 5 |
| D.edge | 0…999 | 98,947 | -2.3124 | 3.5484 | -13.5509 | 0422-12-23 06:13:58 | 6 |
| D.edge | 1000…1699 | 69,262 | 1.5509 | 2.7003 | +10.196 | 1284-06-18 18:06:51 | 7 |
| D.edge | 1700…1899 | 19,789 | 0.099516 | 1.9177 | -8.88513 | 1736-02-26 14:21:42 | 4 |
| D.edge | 1900…2100 | 19,889 | -0.108 | 1.9287 | -9.03001 | 2020-03-09 17:48:54 | 4 |
| D.edge | ≥2101 | 88,954 | 0.35331 | 2.3542 | -10.2461 | 2993-02-27 19:00:36 | 4 |
| D.even | All | 247,371 | -0.64639 | 3.6896 | -19.3953 | -1060-12-31 17:11:00 | 2 |
| D.even | <−1000 | 49,477 | -2.3471 | 5.5177 | -19.3953 | -1060-12-31 17:11:00 | 2 |
| D.even | −1000…−1 | 49,473 | 0.025928 | 3.6568 | -14.9711 | -0996-12-07 14:53:07 | 0 |
| D.even | 0…999 | 49,474 | -2.3125 | 3.5466 | -13.5509 | 0422-12-23 06:13:58 | 6 |
| D.even | 1000…1699 | 34,631 | 1.5513 | 2.7065 | +10.1845 | 1154-05-21 06:54:30 | 0 |
| D.even | 1700…1899 | 9,894 | 0.099068 | 1.9227 | -8.88513 | 1736-02-26 14:21:42 | 4 |
| D.even | 1900…2100 | 9,945 | -0.10803 | 1.949 | -9.03001 | 2020-03-09 17:48:54 | 4 |
| D.even | ≥2101 | 44,477 | 0.35361 | 2.3677 | -10.2461 | 2993-02-27 19:00:36 | 4 |
| D.odd | All | 247,370 | -0.64643 | 3.7085 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.odd | <−1000 | 49,477 | -2.347 | 5.5786 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.odd | −1000…−1 | 49,473 | 0.026333 | 3.6837 | -15.1935 | -0790-09-02 05:00:27 | 5 |
| D.odd | 0…999 | 49,473 | -2.3123 | 3.5501 | -13.402 | 0439-12-19 19:08:42 | 7 |
| D.odd | 1000…1699 | 34,631 | 1.5504 | 2.6941 | +10.196 | 1284-06-18 18:06:51 | 7 |
| D.odd | 1700…1899 | 9,895 | 0.099964 | 1.9127 | -7.27926 | 1879-10-18 19:52:54 | 1 |
| D.odd | 1900…2100 | 9,944 | -0.10796 | 1.9082 | -7.2684 | 1962-10-16 17:56:47 | 5 |
| D.odd | ≥2101 | 44,477 | 0.35302 | 2.3406 | -10.1653 | 2983-11-29 13:29:57 | 1 |
| D.k0 | All | 61,843 | -0.45392 | 3.6647 | +17.8037 | -1986-05-02 16:51:44 | 0 |
| D.k0 | <−1000 | 12,369 | -1.7673 | 5.3314 | +17.8037 | -1986-05-02 16:51:44 | 0 |
| D.k0 | −1000…−1 | 12,369 | 0.32073 | 3.7078 | -14.9711 | -0996-12-07 14:53:07 | 0 |
| D.k0 | 0…999 | 12,368 | -2.2093 | 3.5254 | -12.7939 | 0709-01-19 20:57:28 | 0 |
| D.k0 | 1000…1699 | 8,658 | 1.5254 | 2.7556 | +10.1845 | 1154-05-21 06:54:30 | 0 |
| D.k0 | 1700…1899 | 2,473 | 0.089343 | 2.0812 | -7.60282 | 1757-08-14 22:27:05 | 0 |
| D.k0 | 1900…2100 | 2,487 | -0.10861 | 2.0713 | -6.96987 | 2067-02-13 21:59:21 | 0 |
| D.k0 | ≥2101 | 11,119 | 0.35864 | 2.4746 | +9.28347 | 2822-06-10 18:42:13 | 0 |
| D.k1 | All | 61,843 | -0.79782 | 3.7237 | -19.0167 | -1059-03-26 18:51:44 | 1 |
| D.k1 | <−1000 | 12,369 | -2.6029 | 5.619 | -19.0167 | -1059-03-26 18:51:44 | 1 |
| D.k1 | −1000…−1 | 12,369 | -0.25243 | 3.6492 | -13.3248 | -0996-12-10 20:53:55 | 1 |
| D.k1 | 0…999 | 12,368 | -2.5349 | 3.6675 | -13.0494 | 0551-09-21 07:30:03 | 1 |
| D.k1 | 1000…1699 | 8,658 | 1.4268 | 2.5858 | +8.5936 | 1173-06-23 08:39:01 | 1 |
| D.k1 | 1700…1899 | 2,473 | 0.06132 | 1.9573 | -7.27926 | 1879-10-18 19:52:54 | 1 |
| D.k1 | 1900…2100 | 2,486 | -0.11788 | 1.8647 | -6.98854 | 2073-11-03 00:44:36 | 1 |
| D.k1 | ≥2101 | 11,120 | 0.46031 | 2.3207 | -10.1653 | 2983-11-29 13:29:57 | 1 |
| D.k2 | All | 61,843 | -0.34056 | 3.6497 | -19.3953 | -1060-12-31 17:11:00 | 2 |
| D.k2 | <−1000 | 12,369 | -2.0838 | 5.3643 | -19.3953 | -1060-12-31 17:11:00 | 2 |
| D.k2 | −1000…−1 | 12,368 | 0.30984 | 3.7062 | -13.8759 | -0776-12-13 11:42:14 | 2 |
| D.k2 | 0…999 | 12,369 | -2.0041 | 3.332 | -12.649 | 0472-01-05 14:12:20 | 2 |
| D.k2 | 1000…1699 | 8,658 | 1.9065 | 2.9629 | +9.57018 | 1237-06-09 05:42:21 | 2 |
| D.k2 | 1700…1899 | 2,473 | 0.44148 | 1.8895 | +8.31852 | 1860-12-20 06:10:06 | 2 |
| D.k2 | 1900…2100 | 2,486 | 0.20787 | 1.8757 | +6.44515 | 2083-06-23 02:54:47 | 2 |
| D.k2 | ≥2101 | 11,120 | 0.67942 | 2.4559 | +9.06955 | 2569-05-25 01:10:26 | 2 |
| D.k3 | All | 61,842 | -0.1317 | 3.5416 | -19.064 | -1060-12-05 21:30:22 | 3 |
| D.k3 | <−1000 | 12,369 | -1.7484 | 5.2506 | -19.064 | -1060-12-05 21:30:22 | 3 |
| D.k3 | −1000…−1 | 12,368 | 0.66551 | 3.6106 | -14.0704 | -0996-11-18 17:24:29 | 3 |
| D.k3 | 0…999 | 12,369 | -1.7213 | 3.1001 | -10.9671 | 0459-04-30 13:05:33 | 3 |
| D.k3 | 1000…1699 | 8,657 | 2.0433 | 2.9367 | +9.38639 | 1126-03-14 17:02:11 | 3 |
| D.k3 | 1700…1899 | 2,474 | 0.52124 | 1.9352 | +6.75611 | 1749-12-20 05:22:05 | 3 |
| D.k3 | 1900…2100 | 2,486 | 0.2677 | 1.8357 | +6.49274 | 1936-04-02 19:56:02 | 3 |
| D.k3 | ≥2101 | 11,119 | 0.62022 | 2.3663 | +9.2327 | 2529-04-20 17:50:13 | 3 |
| D.k4 | All | 61,842 | -0.83966 | 3.7771 | -19.1937 | -1327-12-19 08:59:16 | 4 |
| D.k4 | <−1000 | 12,369 | -2.8737 | 5.7244 | -19.1937 | -1327-12-19 08:59:16 | 4 |
| D.k4 | −1000…−1 | 12,368 | -0.23001 | 3.6784 | -14.2877 | -0996-11-22 19:58:54 | 4 |
| D.k4 | 0…999 | 12,369 | -2.4129 | 3.6432 | -12.9333 | 0310-01-03 10:27:35 | 4 |
| D.k4 | 1000…1699 | 8,657 | 1.4848 | 2.7074 | -10.0932 | 1072-02-12 20:37:24 | 4 |
| D.k4 | 1700…1899 | 2,474 | 0.067842 | 1.9496 | -8.88513 | 1736-02-26 14:21:42 | 4 |
| D.k4 | 1900…2100 | 2,486 | -0.12786 | 1.9686 | -9.03001 | 2020-03-09 17:48:54 | 4 |
| D.k4 | ≥2101 | 11,119 | 0.32424 | 2.3787 | -10.2461 | 2993-02-27 19:00:36 | 4 |
| D.k5 | All | 61,842 | -1.4405 | 3.9598 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.k5 | <−1000 | 12,369 | -3.7469 | 6.144 | -19.8222 | -1343-03-28 14:53:56 | 5 |
| D.k5 | −1000…−1 | 12,368 | -1.011 | 3.7499 | -15.1935 | -0790-09-02 05:00:27 | 5 |
| D.k5 | 0…999 | 12,368 | -3.051 | 4.0389 | -13.105 | 0422-12-19 03:41:49 | 5 |
| D.k5 | 1000…1699 | 8,658 | 1.0284 | 2.403 | +8.7398 | 1527-08-25 02:57:04 | 5 |
| D.k5 | 1700…1899 | 2,474 | -0.33677 | 1.8522 | -6.64008 | 1736-03-30 08:46:51 | 5 |
| D.k5 | 1900…2100 | 2,486 | -0.50001 | 1.9851 | -7.2684 | 1962-10-16 17:56:47 | 5 |
| D.k5 | ≥2101 | 11,119 | 0.060737 | 2.3004 | -10.1031 | 2995-12-02 08:20:29 | 5 |
| D.k6 | All | 61,843 | -0.9514 | 3.6656 | -19.0088 | -1059-04-13 04:24:35 | 6 |
| D.k6 | <−1000 | 12,370 | -2.6634 | 5.6401 | -19.0088 | -1059-04-13 04:24:35 | 6 |
| D.k6 | −1000…−1 | 12,368 | -0.29686 | 3.532 | -14.4989 | -0790-08-07 06:17:46 | 6 |
| D.k6 | 0…999 | 12,368 | -2.6236 | 3.6756 | -13.5509 | 0422-12-23 06:13:58 | 6 |
| D.k6 | 1000…1699 | 8,658 | 1.2882 | 2.3661 | +9.39351 | 1292-10-11 22:51:28 | 6 |
| D.k6 | 1700…1899 | 2,474 | -0.20226 | 1.7564 | -6.2548 | 1853-08-26 15:38:06 | 6 |
| D.k6 | 1900…2100 | 2,486 | -0.40353 | 1.8737 | -6.85162 | 1994-08-29 06:41:42 | 6 |
| D.k6 | ≥2101 | 11,119 | 0.052093 | 2.1471 | -8.97613 | 2981-02-18 04:22:19 | 6 |
| D.k7 | All | 61,843 | -0.21574 | 3.5948 | +19.786 | -1986-05-28 05:51:12 | 7 |
| D.k7 | <−1000 | 12,370 | -1.2899 | 5.2527 | +19.786 | -1986-05-28 05:51:12 | 7 |
| D.k7 | −1000…−1 | 12,368 | 0.70326 | 3.7234 | +13.3374 | -0356-02-21 08:51:55 | 7 |
| D.k7 | 0…999 | 12,368 | -1.9421 | 3.3225 | -13.402 | 0439-12-19 19:08:42 | 7 |
| D.k7 | 1000…1699 | 8,658 | 1.7034 | 2.8192 | +10.196 | 1284-06-18 18:06:51 | 7 |
| D.k7 | 1700…1899 | 2,474 | 0.15406 | 1.9045 | +6.96174 | 1767-03-26 18:24:41 | 7 |
| D.k7 | 1900…2100 | 2,486 | -0.081637 | 1.9435 | -6.84941 | 2003-02-27 07:06:16 | 7 |
| D.k7 | ≥2101 | 11,119 | 0.2708 | 2.3742 | -9.65426 | 2969-01-06 08:46:31 | 7 |

</details>

<details><summary>Almanac checks in seconds</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| G.edge | All | 247,319 | 453.85 | 762.33 | +2316.76 | -1999-07-30 17:53:00 | 2 |
| G.edge | <−1000 | 49,425 | 1537.7 | 1581.2 | +2316.76 | -1999-07-30 17:53:00 | 2 |
| G.edge | −1000…−1 | 49,473 | 585 | 616.7 | +1026.69 | -0999-09-20 06:58:00 | 2 |
| G.edge | 0…999 | 49,474 | 140.59 | 160.08 | +350.024 | 0005-10-12 01:57:00 | 6 |
| G.edge | 1000…1699 | 34,631 | 16.618 | 31.577 | +106.666 | 1019-08-09 15:27:00 | 0 |
| G.edge | 1700…1899 | 9,894 | 8.5481 | 20.952 | +58.795 | 1784-05-27 06:31:00 | 2 |
| G.edge | 1900…2100 | 9,945 | 3.6788 | 25.622 | -74.4412 | 2048-10-29 22:17:00 | 6 |
| G.edge | ≥2101 | 44,477 | -7.8244 | 27.192 | -97.5244 | 2972-11-27 00:51:00 | 0 |
| G.ut | All | 247,319 | 452.62 | 761.19 | +2298.58 | -1999-07-30 17:53:00 | 2 |
| G.ut | <−1000 | 49,425 | 1535.8 | 1579.2 | +2298.58 | -1999-07-30 17:53:00 | 2 |
| G.ut | −1000…−1 | 49,473 | 584.13 | 615.57 | +1009.32 | -0995-10-21 03:40:00 | 6 |
| G.ut | 0…999 | 49,474 | 139.96 | 158.6 | +327.234 | 0002-12-06 18:33:00 | 4 |
| G.ut | 1000…1699 | 34,631 | 16 | 26.569 | +80.9841 | 1050-05-07 18:03:00 | 2 |
| G.ut | 1700…1899 | 9,894 | -0.46036 | 17.954 | +45.2738 | 1705-09-03 08:55:00 | 4 |
| G.ut | 1900…2100 | 9,945 | -0.83253 | 18.166 | -46.3849 | 2048-10-29 22:17:00 | 6 |
| G.ut | ≥2101 | 44,477 | -7.3752 | 20.96 | -71.7793 | 2993-12-12 01:24:00 | 2 |
| G.clock | All | 247,319 | 1.2226 | 17.552 | +44.1179 | -1956-12-15 04:51:00 | 6 |
| G.clock | <−1000 | 49,425 | 1.8702 | 18.452 | +44.1179 | -1956-12-15 04:51:00 | 6 |
| G.clock | −1000…−1 | 49,473 | 0.87496 | 17.882 | +39.6841 | -0940-12-25 20:02:00 | 2 |
| G.clock | 0…999 | 49,474 | 0.63139 | 17.525 | +34.7725 | 0053-01-06 23:11:00 | 0 |
| G.clock | 1000…1699 | 34,631 | 0.61789 | 17.222 | +32.0644 | 1109-01-10 04:35:00 | 0 |
| G.clock | 1700…1899 | 9,894 | 9.0085 | 11.225 | +17.1306 | 1782-01-06 22:47:00 | 6 |
| G.clock | 1900…2100 | 9,945 | 4.5113 | 18.299 | +30.3653 | 2046-12-27 10:40:00 | 0 |
| G.clock | ≥2101 | 44,477 | -0.44919 | 17.422 | -33.4129 | 2972-01-07 17:15:00 | 0 |
| G.list | All | 247,319 | -454.5 | 763.16 | -2311.39 | -1999-07-30 17:53:00 | 2 |
| G.list | <−1000 | 49,425 | -1540 | 1582.9 | -2311.39 | -1999-07-30 17:53:00 | 2 |
| G.list | −1000…−1 | 49,473 | -584.98 | 616.9 | -1029.19 | -0986-08-13 04:33:00 | 6 |
| G.list | 0…999 | 49,474 | -142.91 | 162.35 | -351.005 | 0005-10-12 01:57:00 | 6 |
| G.list | 1000…1699 | 34,631 | -15.067 | 30.719 | -106.663 | 1019-08-09 15:27:00 | 0 |
| G.list | 1700…1899 | 9,894 | -8.4491 | 20.875 | -59.0365 | 1768-04-23 21:02:00 | 2 |
| G.list | 1900…2100 | 9,945 | -3.7868 | 25.555 | +76.0239 | 2048-10-29 22:17:00 | 6 |
| G.list | ≥2101 | 44,477 | 8.178 | 27.107 | +91.7136 | 2964-10-19 09:07:00 | 6 |
| I.edge | All | 202,894 | 124.74 | 188.84 | +605.954 | -2000-01-02 14:45:16 | 6 |
| I.edge | <−1000 | 49,477 | 343.78 | 355.46 | +605.954 | -2000-01-02 14:45:16 | 6 |
| I.edge | −1000…−1 | 49,473 | 127.89 | 135.1 | +244.066 | -0996-01-25 08:28:52 | 2 |
| I.edge | 0…999 | 49,474 | 28.889 | 34.41 | +106.781 | 0979-04-12 06:40:20 | 2 |
| I.edge | 1000…1699 | 34,631 | 15.697 | 25.25 | +93.4255 | 1002-03-14 18:50:28 | 6 |
| I.edge | 1700…1899 | 9,894 | 0.1826 | 2.4026 | -9.19613 | 1736-02-26 14:21:42 | 4 |
| I.edge | 1900…2100 | 9,945 | -0.1249 | 2.0212 | -9.42023 | 2020-03-09 17:48:54 | 4 |
| I.list | All | 202,894 | -125.61 | 189.68 | -596.755 | -2000-01-02 14:45:16 | 6 |
| I.list | <−1000 | 49,477 | -346.13 | 357.11 | -596.755 | -2000-01-02 14:45:16 | 6 |
| I.list | −1000…−1 | 49,473 | -127.87 | 135.26 | -247.54 | -0996-01-25 08:28:52 | 2 |
| I.list | 0…999 | 49,474 | -31.202 | 36.294 | -102.83 | 0982-03-25 14:41:38 | 6 |
| I.list | 1000…1699 | 34,631 | -14.146 | 24.054 | -89.4236 | 1000-09-14 12:45:19 | 2 |
| I.list | 1700…1899 | 9,894 | -0.083531 | 1.4254 | -4.39249 | 1708-09-21 20:42:39 | 2 |
| I.list | 1900…2100 | 9,945 | 0.016864 | 0.5309 | +2.13755 | 2098-03-24 18:29:03 | 6 |
| G.newUT | All | 61,830 | 453.43 | 761.83 | +2279.06 | -1993-10-15 03:44:00 | 0 |
| G.newUT | <−1000 | 12,356 | 1537 | 1580.4 | +2279.06 | -1993-10-15 03:44:00 | 0 |
| G.newUT | −1000…−1 | 12,369 | 584.99 | 616.36 | +1001.85 | -0995-09-29 04:05:00 | 0 |
| G.newUT | 0…999 | 12,368 | 140.89 | 159.41 | +325.11 | 0000-07-17 20:53:00 | 0 |
| G.newUT | 1000…1699 | 8,658 | 16.57 | 26.882 | +78.4355 | 1019-08-09 15:27:00 | 0 |
| G.newUT | 1700…1899 | 2,473 | 0.19301 | 18.101 | -44.1217 | 1821-10-26 00:37:00 | 0 |
| G.newUT | 1900…2100 | 2,487 | -0.65122 | 18.113 | -43.7503 | 2063-03-30 00:52:00 | 0 |
| G.newUT | ≥2101 | 11,119 | -6.8674 | 20.621 | -70.5983 | 2972-11-27 00:51:00 | 0 |
| G.ageUT | All | 61,830 | -453.43 | 761.83 | -2279.06 | -1993-10-15 03:44:00 | 0 |
| G.ageUT | <−1000 | 12,356 | -1537 | 1580.4 | -2279.06 | -1993-10-15 03:44:00 | 0 |
| G.ageUT | −1000…−1 | 12,369 | -584.99 | 616.36 | -1001.85 | -0995-09-29 04:05:00 | 0 |
| G.ageUT | 0…999 | 12,368 | -140.89 | 159.41 | -325.11 | 0000-07-17 20:53:00 | 0 |
| G.ageUT | 1000…1699 | 8,658 | -16.57 | 26.882 | -78.4355 | 1019-08-09 15:27:00 | 0 |
| G.ageUT | 1700…1899 | 2,473 | -0.19301 | 18.101 | +44.1217 | 1821-10-26 00:37:00 | 0 |
| G.ageUT | 1900…2100 | 2,487 | 0.65122 | 18.113 | +43.7503 | 2063-03-30 00:52:00 | 0 |
| G.ageUT | ≥2101 | 11,119 | 6.8674 | 20.621 | +70.5983 | 2972-11-27 00:51:00 | 0 |

</details>

<details><summary>New moons and age</summary>

| Measure | Era | N | Mean | RMS | Worst | TT at worst | Site or k |
|---|---|---|---|---|---|---|---|
| D.new | All | 61,843 | -0.4467 | 3.6634 | +17.8314 | -1986-05-02 16:51:44 | 0 |
| D.new | <−1000 | 12,369 | -1.7529 | 5.3288 | +17.8314 | -1986-05-02 16:51:44 | 0 |
| D.new | −1000…−1 | 12,369 | 0.33057 | 3.7089 | -15.0696 | -0996-12-07 14:53:07 | 0 |
| D.new | 0…999 | 12,368 | -2.204 | 3.5204 | -12.7499 | 0709-01-19 20:57:28 | 0 |
| D.new | 1000…1699 | 8,658 | 1.5289 | 2.759 | +10.2643 | 1154-05-21 06:54:30 | 0 |
| D.new | 1700…1899 | 2,473 | 0.092523 | 2.0817 | +7.49793 | 1813-12-22 19:14:21 | 0 |
| D.new | 1900…2100 | 2,487 | -0.10645 | 2.0706 | -7.00901 | 2067-02-13 21:59:21 | 0 |
| D.new | ≥2101 | 11,119 | 0.36206 | 2.4728 | +9.23709 | 2822-06-10 18:42:13 | 0 |
| D.age | All | 61,843 | 0.4467 | 3.6634 | -17.8314 | -1986-05-02 16:51:44 | 0 |
| D.age | <−1000 | 12,369 | 1.7529 | 5.3288 | -17.8314 | -1986-05-02 16:51:44 | 0 |
| D.age | −1000…−1 | 12,369 | -0.33057 | 3.7089 | +15.0696 | -0996-12-07 14:53:07 | 0 |
| D.age | 0…999 | 12,368 | 2.204 | 3.5204 | +12.7499 | 0709-01-19 20:57:28 | 0 |
| D.age | 1000…1699 | 8,658 | -1.5289 | 2.759 | -10.2643 | 1154-05-21 06:54:30 | 0 |
| D.age | 1700…1899 | 2,473 | -0.092523 | 2.0817 | -7.49794 | 1813-12-22 19:14:21 | 0 |
| D.age | 1900…2100 | 2,487 | 0.10645 | 2.0706 | +7.00903 | 2067-02-13 21:59:21 | 0 |
| D.age | ≥2101 | 11,119 | -0.36206 | 2.4728 | -9.23706 | 2822-06-10 18:42:13 | 0 |
| D.jump1 | All | 123,686 | -1.0266 | 18.227 | -29.8408 | -1868-11-11 22:15:53 | 0 |
| D.jump1 | <−1000 | 24,738 | -4.5132 | 19.372 | -29.8408 | -1868-11-11 22:15:53 | 0 |
| D.jump1 | −1000…−1 | 24,738 | 1.0195 | 18.514 | +29.8375 | -0399-12-11 14:53:03 | 0 |
| D.jump1 | 0…999 | 24,736 | -8.1159 | 18.63 | -29.835 | 0141-12-15 06:52:49 | 0 |
| D.jump1 | 1000…1699 | 17,316 | 6.6862 | 17.757 | -29.8335 | 1248-01-04 19:01:07 | 0 |
| D.jump1 | 1700…1899 | 4,946 | 0.45124 | 16.514 | -29.8315 | 1806-01-19 20:04:41 | 0 |
| D.jump1 | 1900…2100 | 4,974 | -0.66095 | 16.477 | -29.8298 | 1974-01-23 11:02:38 | 0 |
| D.jump1 | ≥2101 | 22,238 | 2.0455 | 17.211 | -29.8294 | 2151-01-17 20:13:19 | 0 |
| D.jump60 | All | 123,686 | 5.1682e-06 | 4.2402e-05 | -0.000206382 | -1986-06-01 07:35:10 | 0 |
| D.jump60 | <−1000 | 24,738 | 2.0277e-05 | 6.1682e-05 | -0.000206382 | -1986-06-01 07:35:10 | 0 |
| D.jump60 | −1000…−1 | 24,738 | -3.8231e-06 | 4.2932e-05 | +0.000174416 | -0996-12-07 14:53:07 | 0 |
| D.jump60 | 0…999 | 24,736 | 2.551e-05 | 4.0746e-05 | +0.000147569 | 0709-01-19 20:57:28 | 0 |
| D.jump60 | 1000…1699 | 17,316 | -1.7695e-05 | 3.1934e-05 | -0.0001188 | 1154-05-21 06:54:30 | 0 |
| D.jump60 | 1700…1899 | 4,946 | -1.0667e-06 | 2.4093e-05 | -8.67817e-05 | 1813-12-22 19:14:21 | 0 |
| D.jump60 | 1900…2100 | 4,974 | 1.2226e-06 | 2.3962e-05 | +8.11231e-05 | 2067-02-13 21:59:21 | 0 |
| D.jump60 | ≥2101 | 22,238 | -4.192e-06 | 2.8618e-05 | -0.00010691 | 2822-06-10 18:42:13 | 0 |
| G.new | All | 61,830 | 454.65 | 762.97 | +2291.58 | -1987-06-12 06:00:00 | 0 |
| G.new | <−1000 | 12,356 | 1538.9 | 1582.3 | +2291.58 | -1987-06-12 06:00:00 | 0 |
| G.new | −1000…−1 | 12,369 | 585.87 | 617.49 | +1013.72 | -0992-08-26 10:20:00 | 0 |
| G.new | 0…999 | 12,368 | 141.49 | 160.86 | +345.127 | 0023-08-03 07:34:00 | 0 |
| G.new | 1000…1699 | 8,658 | 17.211 | 31.887 | +106.59 | 1019-08-09 15:27:00 | 0 |
| G.new | 1700…1899 | 2,473 | 9.2033 | 21.461 | +53.1654 | 1768-07-14 01:50:00 | 0 |
| G.new | 1900…2100 | 2,487 | 3.8892 | 25.717 | +64.0872 | 1951-09-01 12:49:00 | 0 |
| G.new | ≥2101 | 11,119 | -7.3316 | 26.955 | -97.4622 | 2972-11-27 00:51:00 | 0 |
| G.age | All | 61,830 | -454.65 | 762.97 | -2291.58 | -1987-06-12 06:00:00 | 0 |
| G.age | <−1000 | 12,356 | -1538.9 | 1582.3 | -2291.58 | -1987-06-12 06:00:00 | 0 |
| G.age | −1000…−1 | 12,369 | -585.87 | 617.49 | -1013.72 | -0992-08-26 10:20:00 | 0 |
| G.age | 0…999 | 12,368 | -141.49 | 160.86 | -345.127 | 0023-08-03 07:34:00 | 0 |
| G.age | 1000…1699 | 8,658 | -17.211 | 31.887 | -106.59 | 1019-08-09 15:27:00 | 0 |
| G.age | 1700…1899 | 2,473 | -9.2033 | 21.461 | -53.1654 | 1768-07-14 01:50:00 | 0 |
| G.age | 1900…2100 | 2,487 | -3.8892 | 25.717 | -64.0872 | 1951-09-01 12:49:00 | 0 |
| G.age | ≥2101 | 11,119 | 7.3316 | 26.955 | +97.4621 | 2972-11-27 00:51:00 | 0 |
| G.jump1 | All | 123,658 | 9.5005 | 20.763 | +29.8335 | 1080-01-01 04:08:00 | 0 |
| G.jump1 | <−1000 | 24,710 | 14.747 | 20.869 | +29.8236 | -1160-11-19 03:24:00 | 0 |
| G.jump1 | −1000…−1 | 24,738 | 14.759 | 20.877 | +29.8328 | -0054-12-10 14:05:00 | 0 |
| G.jump1 | 0…999 | 24,736 | 14.703 | 20.876 | +29.8324 | 0141-12-15 06:49:00 | 0 |
| G.jump1 | 1000…1699 | 17,316 | 6.8484 | 20.625 | +29.8335 | 1080-01-01 04:08:00 | 0 |
| G.jump1 | 1700…1899 | 4,946 | 4.4253 | 20.554 | +29.8317 | 1788-01-08 12:03:00 | 0 |
| G.jump1 | 1900…2100 | 4,974 | 2.0873 | 20.539 | -29.8296 | 1974-01-23 11:03:00 | 0 |
| G.jump1 | ≥2101 | 22,238 | -3.1136 | 20.593 | -29.83 | 2151-01-17 20:14:00 | 0 |
| G.jump60 | All | 123,658 | 8.4834 | 15.924 | +29.8328 | -0054-12-10 14:05:00 | 0 |
| G.jump60 | <−1000 | 24,710 | 14.747 | 20.869 | +29.8236 | -1160-11-19 03:24:00 | 0 |
| G.jump60 | −1000…−1 | 24,738 | 14.759 | 20.877 | +29.8328 | -0054-12-10 14:05:00 | 0 |
| G.jump60 | 0…999 | 24,736 | 12.586 | 19.279 | +29.8324 | 0141-12-15 06:49:00 | 0 |
| G.jump60 | 1000…1699 | 17,316 | 0.82481 | 4.9449 | +29.832 | 1266-01-15 03:00:00 | 0 |
| G.jump60 | 1700…1899 | 4,946 | -0.00010665 | 0.00024843 | -0.00061534 | 1768-07-14 01:50:00 | 0 |
| G.jump60 | 1900…2100 | 4,974 | -0.00017455 | 1.0264 | -29.7798 | 1954-11-25 12:32:00 | 0 |
| G.jump60 | ≥2101 | 22,238 | -0.27256 | 2.9343 | -29.8254 | 2939-02-10 12:24:00 | 0 |
| I.new | All | 50,724 | 124.98 | 189.1 | +591.783 | -1983-10-23 17:08:33 | 0 |
| I.new | <−1000 | 12,369 | 344.38 | 355.92 | +591.783 | -1983-10-23 17:08:33 | 0 |
| I.new | −1000…−1 | 12,369 | 128.2 | 135.36 | +236.696 | -0997-04-27 06:52:16 | 0 |
| I.new | 0…999 | 12,368 | 28.993 | 34.506 | +105.078 | 0974-03-02 00:51:44 | 0 |
| I.new | 1000…1699 | 8,658 | 15.669 | 25.228 | +92.0858 | 1003-05-10 07:01:36 | 0 |
| I.new | 1700…1899 | 2,473 | 0.1713 | 2.5118 | +8.49748 | 1712-06-04 07:01:40 | 0 |
| I.new | 1900…2100 | 2,487 | -0.12449 | 2.1413 | -6.84309 | 2077-01-24 12:47:40 | 0 |
| I.age | All | 50,724 | -124.98 | 189.1 | -591.784 | -1983-10-23 17:08:33 | 0 |
| I.age | <−1000 | 12,369 | -344.38 | 355.92 | -591.784 | -1983-10-23 17:08:33 | 0 |
| I.age | −1000…−1 | 12,369 | -128.2 | 135.36 | -236.696 | -0997-04-27 06:52:16 | 0 |
| I.age | 0…999 | 12,368 | -28.993 | 34.506 | -105.078 | 0974-03-02 00:51:44 | 0 |
| I.age | 1000…1699 | 8,658 | -15.669 | 25.228 | -92.0858 | 1003-05-10 07:01:36 | 0 |
| I.age | 1700…1899 | 2,473 | -0.1713 | 2.5118 | -8.49747 | 1712-06-04 07:01:40 | 0 |
| I.age | 1900…2100 | 2,487 | 0.12449 | 2.1413 | +6.84309 | 2077-01-24 12:47:40 | 0 |
| I.jump1 | All | 101,448 | 12.653 | 20.355 | +29.8362 | -0399-12-11 14:51:11 | 0 |
| I.jump1 | <−1000 | 24,738 | 14.761 | 20.879 | +29.8354 | -1505-11-21 04:49:30 | 0 |
| I.jump1 | −1000…−1 | 24,738 | 14.764 | 20.88 | +29.8362 | -0399-12-11 14:51:11 | 0 |
| I.jump1 | 0…999 | 24,736 | 14.709 | 20.853 | +29.8344 | 0141-12-15 06:51:55 | 0 |
| I.jump1 | 1000…1699 | 17,316 | 10.981 | 19.872 | +29.8334 | 1248-01-04 19:00:57 | 0 |
| I.jump1 | 1700…1899 | 4,946 | 0.60595 | 17.215 | -29.832 | 1788-01-08 12:03:22 | 0 |
| I.jump1 | 1900…2100 | 4,974 | -0.74351 | 16.793 | -29.8298 | 1974-01-23 11:02:38 | 0 |
| I.jump60 | All | 101,448 | 7.4529 | 14.836 | +29.8362 | -0399-12-11 14:51:11 | 0 |
| I.jump60 | <−1000 | 24,738 | 14.761 | 20.879 | +29.8354 | -1505-11-21 04:49:30 | 0 |
| I.jump60 | −1000…−1 | 24,738 | 14.594 | 20.76 | +29.8362 | -0399-12-11 14:51:11 | 0 |
| I.jump60 | 0…999 | 24,736 | 0.62352 | 4.2944 | +29.8239 | 0001-01-11 13:57:33 | 0 |
| I.jump60 | 1000…1699 | 17,316 | 0.83562 | 4.9684 | +29.8238 | 1017-12-27 04:41:53 | 0 |
| I.jump60 | 1700…1899 | 4,946 | -1.9691e-06 | 2.9081e-05 | -9.83504e-05 | 1712-06-04 07:01:40 | 0 |
| I.jump60 | 1900…2100 | 4,974 | 1.4301e-06 | 2.4778e-05 | +7.92024e-05 | 2077-01-24 12:47:40 | 0 |
| D.solver | All | 61,843 | 0.0072278 | 0.086138 | +0.222664 | 2789-02-17 05:03:16 | 0 |
| D.solver | <−1000 | 12,369 | 0.014442 | 0.08398 | +0.219391 | -1024-02-24 21:47:04 | 0 |
| D.solver | −1000…−1 | 12,369 | 0.0098483 | 0.084903 | +0.221146 | -0476-02-01 15:03:18 | 0 |
| D.solver | 0…999 | 12,368 | 0.0052774 | 0.086331 | +0.220673 | 0893-12-16 05:12:14 | 0 |
| D.solver | 1000…1699 | 8,658 | 0.0034653 | 0.087587 | +0.220749 | 1176-12-10 05:38:02 | 0 |
| D.solver | 1700…1899 | 2,473 | 0.0031792 | 0.088386 | +0.219673 | 1856-10-28 21:55:10 | 0 |
| D.solver | 1900…2100 | 2,487 | 0.0021582 | 0.088981 | +0.222367 | 1983-01-14 05:08:40 | 0 |
| D.solver | ≥2101 | 11,119 | 0.0034209 | 0.087356 | +0.222664 | 2789-02-17 05:03:16 | 0 |
| D.self | All | 61,843 | -5151.9 | 1.1459e+05 | -2.57727e+06 | 0114-12-14 04:42:56 | 0 |
| D.self | <−1000 | 12,369 | -1851.3 | 68633 | -2.55722e+06 | -1545-01-21 22:26:38 | 0 |
| D.self | −1000…−1 | 12,369 | -1238.4 | 56229 | -2.56806e+06 | -0148-03-07 18:28:41 | 0 |
| D.self | 0…999 | 12,368 | -2473.9 | 79425 | -2.57727e+06 | 0114-12-14 04:42:56 | 0 |
| D.self | 1000…1699 | 8,658 | -3829.3 | 98825 | -2.57233e+06 | 1471-03-01 03:32:33 | 0 |
| D.self | 1700…1899 | 2,473 | -20598 | 2.2905e+05 | -2.56688e+06 | 1879-03-22 21:04:40 | 0 |
| D.self | 1900…2100 | 2,487 | -34824 | 2.9784e+05 | -2.57698e+06 | 1983-01-14 05:08:40 | 0 |
| D.self | ≥2101 | 11,119 | -7113.2 | 1.3472e+05 | -2.57455e+06 | 2220-12-25 19:07:03 | 0 |
| B.move | All | 61,843 | -4.3567e-10 | 4.6085e-07 | -4.57764e-05 | -1320-04-24 03:19:11 |  |
| B.move | <−1000 | 12,369 | 0 | 8e-07 | -4.57764e-05 | -1320-04-24 03:19:11 |  |
| B.move | −1000…−1 | 12,369 | -1.8504e-09 | 4.1728e-07 | -2.28882e-05 | -0014-03-27 04:39:20 |  |
| B.move | 0…999 | 12,368 | 1.2337e-09 | 4.1162e-07 | -1.52588e-05 | 0141-09-17 00:30:12 |  |
| B.move | 1000…1699 | 8,658 | -6.609e-10 | 2.1204e-07 | +7.62939e-06 | 1073-08-12 06:37:27 |  |
| B.move | 1700…1899 | 2,473 | 1.5425e-09 | 1.4027e-07 | +2.86102e-06 | 1787-11-09 21:25:59 |  |
| B.move | 1900…2100 | 2,487 | 2.8685e-10 | 4.9662e-08 | +7.15256e-07 | 2054-08-03 17:49:30 |  |
| B.move | ≥2101 | 11,119 | -1.6296e-09 | 2.1725e-07 | -1.14441e-05 | 2939-12-02 04:09:30 |  |
| B.seed | All | 61,843 | 8.2418e-08 | 8.6202e-07 | +1.52588e-05 | -1996-07-20 23:10:03 |  |
| B.seed | <−1000 | 12,369 | 9.6223e-08 | 1.2117e-06 | +1.52588e-05 | -1996-07-20 23:10:03 |  |
| B.seed | −1000…−1 | 12,369 | 9.3139e-08 | 1.1417e-06 | +1.52588e-05 | -0998-02-08 06:28:59 |  |
| B.seed | 0…999 | 12,368 | 7.9576e-08 | 7.6238e-07 | +7.62939e-06 | 0007-08-29 10:52:38 |  |
| B.seed | 1000…1699 | 8,658 | 7.5563e-08 | 4.8896e-07 | +3.8147e-06 | 1003-11-03 03:54:06 |  |
| B.seed | 1700…1899 | 2,473 | 7.4235e-08 | 2.734e-07 | +1.90735e-06 | 1701-10-02 02:02:23 |  |
| B.seed | 1900…2100 | 2,487 | 4.7966e-08 | 1.3198e-07 | +4.76837e-07 | 1900-04-29 05:23:13 |  |
| B.seed | ≥2101 | 11,119 | 7.3162e-08 | 4.4307e-07 | +3.8147e-06 | 2545-10-07 05:06:27 |  |

</details>

<details><summary>Counts by era</summary>

| D.oct | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 494741 | 375349 | 7000 | 0 | 0 | 0 |
| <−1000 | 98954 | 86268 | 6197 | 0 | 0 | 0 |
| −1000…−1 | 98946 | 77592 | 613 | 0 | 0 | 0 |
| 0…999 | 98947 | 78835 | 181 | 0 | 0 | 0 |
| 1000…1699 | 69262 | 49988 | 5 | 0 | 0 | 0 |
| 1700…1899 | 19789 | 11800 | 0 | 0 | 0 | 0 |
| 1900…2100 | 19889 | 11834 | 0 | 0 | 0 | 0 |
| ≥2101 | 88954 | 59032 | 4 | 0 | 0 | 0 |

| D.miss | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 61843 | 47122 | 740 | 0 | 0 | 0 |
| <−1000 | 12369 | 10644 | 635 | 0 | 0 | 0 |
| −1000…−1 | 12369 | 9722 | 76 | 0 | 0 | 0 |
| 0…999 | 12368 | 9844 | 26 | 0 | 0 | 0 |
| 1000…1699 | 8658 | 6262 | 3 | 0 | 0 | 0 |
| 1700…1899 | 2473 | 1547 | 0 | 0 | 0 | 0 |
| 1900…2100 | 2487 | 1549 | 0 | 0 | 0 | 0 |
| ≥2101 | 11119 | 7554 | 0 | 0 | 0 | 0 |

| G.oct | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 247319 | 244472 | 220014 | 143570 | 71348 | 0 |
| <−1000 | 49425 | 49425 | 49425 | 49425 | 49425 | 0 |
| −1000…−1 | 49473 | 49473 | 49473 | 49473 | 21923 | 0 |
| 0…999 | 49474 | 49437 | 49046 | 41840 | 0 | 0 |
| 1000…1699 | 34631 | 33760 | 26318 | 1911 | 0 | 0 |
| 1700…1899 | 9894 | 9560 | 6592 | 0 | 0 | 0 |
| 1900…2100 | 9945 | 9634 | 7072 | 35 | 0 | 0 |
| ≥2101 | 44477 | 43183 | 32088 | 886 | 0 | 0 |

| G.miss | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 61829 | 61150 | 54975 | 35979 | 17847 | 0 |
| <−1000 | 12355 | 12355 | 12355 | 12355 | 12355 | 0 |
| −1000…−1 | 12369 | 12369 | 12369 | 12369 | 5492 | 0 |
| 0…999 | 12368 | 12363 | 12260 | 10544 | 0 | 0 |
| 1000…1699 | 8658 | 8447 | 6587 | 486 | 0 | 0 |
| 1700…1899 | 2473 | 2396 | 1669 | 0 | 0 | 0 |
| 1900…2100 | 2487 | 2406 | 1784 | 6 | 0 | 0 |
| ≥2101 | 11119 | 10814 | 7951 | 219 | 0 | 0 |

| I.oct | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 202894 | 192639 | 157561 | 102396 | 1 | 0 |
| <−1000 | 49477 | 49477 | 49477 | 49477 | 1 | 0 |
| −1000…−1 | 49473 | 49473 | 49473 | 48862 | 0 | 0 |
| 0…999 | 49474 | 49324 | 43495 | 2095 | 0 | 0 |
| 1000…1699 | 34631 | 31590 | 15116 | 1962 | 0 | 0 |
| 1700…1899 | 9894 | 6628 | 0 | 0 | 0 | 0 |
| 1900…2100 | 9945 | 6147 | 0 | 0 | 0 | 0 |

| I.miss | N | 1 s | 10 s | 60 s | 600 s | 3600 s |
|---|---|---|---|---|---|---|
| All | 50724 | 48204 | 39410 | 25607 | 0 | 0 |
| <−1000 | 12369 | 12369 | 12369 | 12369 | 0 | 0 |
| −1000…−1 | 12369 | 12369 | 12369 | 12226 | 0 | 0 |
| 0…999 | 12368 | 12335 | 10897 | 522 | 0 | 0 |
| 1000…1699 | 8658 | 7841 | 3775 | 490 | 0 | 0 |
| 1700…1899 | 2473 | 1681 | 0 | 0 | 0 | 0 |
| 1900…2100 | 2487 | 1609 | 0 | 0 | 0 | 0 |

| Era | H.oct | H.flip | R.oct | R.flip | D.branch | D.notZero | D.atWrong | D.before | D.after | B.changed |
|---|---|---|---|---|---|---|---|---|---|---|
| All | 1/69980 | 0/69980 | 14/1826251 | 6/1826251 | 94364/247370 | 245/61843 | 125/61843 | 0/61843 | 0/61843 | 1632/61843 |
| <−1000 | 0/13998 | 0/13998 | 3/365272 | 3/365272 | 21542/49476 | 17/12369 | 9/12369 | 0/12369 | 0/12369 | 78/12369 |
| −1000…−1 | 0/13995 | 0/13995 | 6/365242 | 2/365242 | 19471/49474 | 11/12369 | 6/12369 | 0/12369 | 0/12369 | 88/12369 |
| 0…999 | 0/13995 | 0/13995 | 2/365244 | 1/365244 | 19767/49474 | 24/12368 | 12/12368 | 0/12368 | 0/12368 | 140/12368 |
| 1000…1699 | 0/9798 | 0/9798 | 1/255670 | 0/255670 | 12596/34630 | 30/8658 | 13/8658 | 0/8658 | 0/8658 | 230/8658 |
| 1700…1899 | 0/2799 | 0/2799 | 0/73048 | 0/73048 | 3019/9894 | 36/2473 | 20/2473 | 0/2473 | 0/2473 | 213/2473 |
| 1900…2100 | 0/2813 | 0/2813 | 0/73414 | 0/73414 | 2961/9946 | 64/2487 | 34/2487 | 0/2487 | 0/2487 | 451/2487 |
| ≥2101 | 1/12582 | 0/12582 | 2/328361 | 0/328361 | 15008/44476 | 63/11119 | 31/11119 | 0/11119 | 0/11119 | 432/11119 |

</details>
