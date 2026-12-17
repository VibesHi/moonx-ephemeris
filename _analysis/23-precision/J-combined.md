# J · Combined Sun, Moon, frame and event precision

2026-12-17 · [Complete candidate source](../23-probes/J/src/) · [Reproduction](#reproduction) · [Detailed results](#detailed-results)

## What this means

**I recommend the 216-frequency solar fit, Q304 Moon and all 77 lunisolar terms with polynomial arguments for review.** On the same TT clock the largest miss among 247,415 principal phases fell from 25.63 s to 1.85 s. The largest of 60,012 solar boundary errors fell from 188.59 s to 1.31 s or less. All five timed calls fit the limits in both native and Node measurements. The closest native limit was the Moon call at 1.911×. Use 144 solar frequencies and Q176 if that timing margin is too narrow. Both builds use the same frame, nutation and solvers.

**This is a probe.** The current repository suite compiled and **22 of 168 cases failed** against this candidate. Some expectations explicitly encode the old models. There is also a lunar-eclipse comparison outside its existing NASA band. See [integration risks](#integration-risks) before adopting either build. Production sources, tests, documentation and the earlier probes were left in place.

## Combined accuracy

The two numbers in a cell give RMS and largest absolute error. Angular errors use arcseconds, ranges use km and event errors use seconds. Positions cover every Gregorian day at 12 h TT, −2000 through all of +3000. Event counts come from independent reference searches across that same calendar interval. The seasons are already in the solar 30° row. The site is 45° N, 0° E, sea level. The lunar-day check has a shorter upper limit explained below.

| RMS / largest absolute error | N | Today | Candidate | Fallback |
| --- | --- | --- | --- | --- |
| Sun λ ″ | 1,826,578 | 1.5839 / 8.0178 | 0.010968 / 0.05556 | 0.026491 / 0.1303 |
| Sun β ″ | 1,826,578 | 1.5441 / 9.5545 | 0.003935 / 0.020525 | 0.0097726 / 0.038608 |
| Sun km | 1,826,578 | 4021.3 / 16638 | 4.8612 / 27.894 | 12.454 / 73.82 |
| Moon λ ″ | 1,826,578 | 1.5223 / 9.7541 | 0.14536 / 1.0647 | 0.23996 / 1.7069 |
| Moon β ″ | 1,826,578 | 0.42263 / 1.7836 | 0.069053 / 0.54185 | 0.099291 / 0.70712 |
| Moon km | 1,826,578 | 10.59 / 17.409 | 0.18747 / 1.1016 | 0.30285 / 1.8265 |
| Principal phases | 247,415 | 4.3249 / 25.629 | 0.28207 / 1.8473 | 0.48335 / 2.8194 |
| Odd octants | 247,415 | 4.3307 / 22.84 | 0.28689 / 1.569 | 0.46416 / 2.5599 |
| Sun 30° | 60,012 | 38.572 / 188.59 | 0.26592 / 1.3046 | 0.64398 / 2.8709 |
| Seasons | 20,004 | 38.516 / 172 | 0.26535 / 1.3046 | 0.64295 / 2.8709 |
| Moon 30° | 802,257 | 2.7605 / 15.719 | 0.26159 / 1.6319 | 0.43274 / 2.6051 |
| Sunrise | 1,826,578 | 1.205 / 6.8035 | 0.00083479 / 0.0050493 | 0.0020468 / 0.011786 |
| Sunset | 1,826,579 | 1.2127 / 6.5888 | 0.00082387 / 0.0049738 | 0.0019614 / 0.010622 |
| Moonrise | 1,764,725 | 1.2375 / 6.5382 | 0.011953 / 0.11106 | 0.019166 / 0.16598 |
| Moonset | 1,764,725 | 1.2337 / 6.6393 | 0.011946 / 0.10553 | 0.019265 / 0.15701 |
| Lunar-day API | 1,826,220 | 133.59 / 91378 | 0.056745 / 1.8473 | 0.094788 / 2.6007 |
| Separate new moon | 61,842 | 3.6631 / 17.831 | 0.30168 / 1.8473 | 0.50482 / 2.6007 |
| Separate moonrise | 1,764,378 | 1.2376 / 6.5382 | 0.011951 / 0.11106 | 0.019164 / 0.16598 |

The main gain for phases comes from improving both orbits and the search together. For sunrise and moonrise the old orientation of the sky was a larger error than either orbital fit alone. These are agreements with an idealized horizon at fixed refraction. Local terrain and weather can readily move an actual rise by much more. The tables make no claim about predictability of Earth's rotation thousands of years away.

## Combined budget

The byte gates apply to native **text plus all constants** and to the core WASM file. All other rows are ns per public call. Ratios use unrounded timings. The baseline was rebuilt from `21337aac4d523573d39427ce4d64e463f5de81be`, in the same checkout and toolchain. The fallback changes just the two fitted series.

| Measure | Today | Candidate | Fallback |
| --- | --- | --- | --- |
| Native text B | 26,484 | 39,568 (1.494×) | 39,560 (1.494×) |
| Native constants B | 9,720 | 29,024 (2.986×) | 24,224 (2.492×) |
| Native total B | 36,204 | 68,592 (1.895×) | 63,784 (1.762×) |
| WASM core B | 40,622 | 65,876 (1.622×) | 61,005 (1.502×) |
| Native mdcSunEcliptic | 321 | 503 (1.567×) | 423 (1.320×) |
| Native mdcMoonEcliptic | 357 | 682 (1.911×) | 580 (1.625×) |
| Native mdcNextPhaseAfter | 3,256 | 4,270 (1.311×) | 3,444 (1.058×) |
| Native mdcSunRiseSet | 7,892 | 9,311 (1.180×) | 7,959 (1.008×) |
| Native mdcMoonRiseSet | 8,600 | 12,059 (1.402×) | 10,714 (1.246×) |
| Node mdcSunEcliptic | 831 | 1,552 (1.868×) | 1,231 (1.481×) |
| Node mdcMoonEcliptic | 1,572 | 2,775 (1.765×) | 2,402 (1.528×) |
| Node mdcNextPhaseAfter | 11,414 | 18,235 (1.598×) | 15,034 (1.317×) |
| Node mdcSunRiseSet | 17,119 | 26,221 (1.532×) | 21,273 (1.243×) |
| Node mdcMoonRiseSet | 30,577 | 45,885 (1.501×) | 40,196 (1.315×) |

- Native arm64, Apple clang 21.0.0. Used `MDC_CORE_SRCS`, C++17, `-Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared` and `size -m`. Counted `__text`, `__TEXT,__const` and `__DATA_CONST,__const`, including the latter's 304 B in every build. No segment padding, harness, SOFA or optional modules. Bytes for the rebuilt denominator differ from the historical README.
- Used [PN's harness](../23-probes/PN/bench.cpp), direct linking at `-O2`, no LTO. Three passes in rotating order, each with 2,000 warmups and the best of seven batches of 20,000 varying calls. Reported the median of those three minima. Start 820454464, step 0.027321582 d, Minsk coordinates for scans. Performance is machine-specific. Small differences between runs are noise.
- [Split gate](../../tests/check_wasm_split.sh) in isolated copies, Emscripten 6.0.3 `-Oz -fno-exceptions -fno-rtti` and a private copy of the supplied cache. All three builds passed byte identity with all sources linked and only core exports. [Node v24.13.0](../23-probes/J/web.cjs) used these same core binaries, schedule and coordinates, with a JS call and one output read per iteration. No comparison across different optimization levels enters a ratio.
- [Builds](../23-probes/J/build.sh) used `-Wall -Wextra -Werror -pedantic-errors` on native C++17. NDK 28.0.13004108 compiled and linked all modules for `aarch64-linux-android21` and `x86_64-linux-android21` with `-O2 -fno-exceptions -shared -Wl,--no-undefined`. Both ELF targets passed for all three builds. No Android execution or phone timing is implied.

### Other event searches

[Search cost](../23-probes/J/search.cpp) in native ns for the entire call, including the changed positions. Median of three best-of-five passes, each batch 2,000 calls after 2,000 warmups, 13-day stride, same origin and site. Longitude targets were 0°, with model 0 for sidereal calls. The phase enumeration and age wrappers reuse the measured phase and previous-new-moon searches. Lunar-day numbering still counts the hourly grid.

| Measure | Today | Candidate | Fallback |
| --- | --- | --- | --- |
| mdcMostRecentNewMoon | 5,062 | 3,807 (0.752×) | 3,048 (0.602×) |
| mdcNextOctantAfter | 8,373 | 9,231 (1.102×) | 7,454 (0.890×) |
| mdcNextZodiacIngress | 1,901 | 3,373 (1.774×) | 2,967 (1.560×) |
| mdcNextMoonLongitude | 2,959 | 4,997 (1.689×) | 4,397 (1.486×) |
| mdcNextSunLongitude | 2,555 | 3,366 (1.317×) | 2,854 (1.117×) |
| mdcNextMoonLongitudeSidereal | 4,938 | 3,681 (0.745×) | 3,075 (0.623×) |
| mdcNextSunLongitudeSidereal | 4,450 | 2,339 (0.526×) | 1,836 (0.413×) |
| mdcNextMoonZodiacConstellation | 5,768 | 4,669 (0.809×) | 4,032 (0.699×) |
| mdcNextSunZodiacConstellation | 5,744 | 3,491 (0.608×) | 2,942 (0.512×) |
| mdcMoonNextRise | 5,742 | 7,756 (1.351×) | 6,906 (1.203×) |
| mdcNextLunarDayStart | 10,870 | 11,714 (1.078×) | 10,065 (0.926×) |
| mdcNextLunarEclipse | 34,261 | 35,482 (1.036×) | 28,629 (0.836×) |
| mdcNextSolarEclipse | 51,488 | 74,248 (1.442×) | 61,311 (1.191×) |

## Decisions

### 1. Sun

Use the [PS direct fit](PS-sun.md) on the mean ecliptic of date, after barycentric light time and aberration. Fit the retarded distance too. Preserve the existing heliocentric Earth series for planetary deflection. Fit the longitude residual after subtracting 4.895 + 6283.32 times TT millennia, the latitude and the range minus 1 au. Use common frequencies, Legendre polynomial amplitudes and PS's extended frequency selection. The selected 216 include two additional spectral peaks. Compute the terrestrial tilt at reception only.

The PS training grid starts 0.371 d after midnight on −2000-01-01 and repeats every ten days (182,658 epochs). [Training](../23-probes/J/train.py) reuses the PS normal equations, ranks by weighted coefficient energy, refits the selected frequencies and retargets the range. PS C720's own compiled output with its five linear terms gives **0.27200″ RMS and 1.11806″ worst** against 06A on J's daily epochs. Removing its nutation residual leaves 0.003326″ RMS. Adding the chosen nutation instead gives 0.003431″ RMS. This last number is an angular substitution only. The original C720 executable is a comparison input, outside the three J builds.

### 2. Moon

[PM's Q family](PM-moon.md) corrects the existing fitted Improved Lunar Ephemeris. Train on 1,826,250 TT days at half-integer offsets from J2000, starting at −1460999.5 d. Fit slow terms, then demodulate residual peaks in 50 one-century blocks and revisit peaks after subtracting each batch. Use the first 304, or 176 in the fallback. Replace weak time dependence with the mean below PM's 0.005 weighted threshold. The correction targets apparent direction before nutation and **geometric reception range**. The series already accounts for the direction change from light time and aberration. Do not shift it a second time. The raw series with explicit offsets remains available. The planet observer still uses the geometric lunar series for the Moon's share of the barycentre.

### 3. Shared nutation

Use the full 77 rows already stored for the public 2000B function, with the IERS polynomial Delaunay arguments, constant planetary offsets and the IAU 2006 adjustment for positions. This is a compact approximation to 06A. The public `mdcNutation` continues to evaluate the original 77 linear-argument 2000B terms in the original order. Both of its nutation components agreed with SOFA 00B within 0.000001″ at every supported daily call.

| Model | Daily Δψ RMS ″ | Daily Δε RMS ″ |
| --- | --- | --- |
| Linear 5 | 0.27203 | 0.14631 |
| Linear 77 | 0.261112 | 0.144016 |
| Polynomial 5 | 0.076295 | 0.026013 |
| Polynomial 12 | 0.016655 | 0.005171 |
| Polynomial 24 | 0.004940 | 0.001701 |
| Polynomial 34 | 0.002524 | 0.000928 |
| Polynomial 40 | 0.001755 | 0.000807 |
| Polynomial 77 | 0.000608 | 0.000477 |

The long-range error is chiefly in the arguments. The last terms also matter for rates. With 34 terms the 2019–2026 Horizons station regression missed Pluto by as much as 141.7 s in the existing 15 cases. With 77 the worst was 36.4 s, inside the 40 s band. All eight planetary Horizons station checks passed again. This is why the fallback keeps 77 terms too.

[The generator](../23-probes/J/generate.py) builds 22 intermediate angle differences from five sine/cosine pairs and the identity. Each of the 77 arguments is then one more angle difference. Index tables reuse the original integer amplitudes. Direct summation of the polynomial arguments in [the audit](../23-probes/J/audit.py) agreed with both compiled outputs to under 0.0000001″ on all days. Each body evaluates nutation once per epoch. Phase and elongation subtract the two pre-nutation longitudes, so the common rotation cancels exactly. The same cancellation is used for sidereal and constellation searches.

### 4. Frame, planets and astro

Use Fukushima–Williams (FW) throughout for ecliptic-of-date positions. [The shared rotation](../23-probes/J/src/math/frames.cpp) uses the astro module's IAU 2006 angles. It removes the J2000 bias for inputs already in mean J2000. Across the daily grid, every element of the bias-precession matrix after rotation to the mean ecliptic agreed with `iauEcm06` to within 6.7 × 10⁻¹⁶. The direct fits already include this choice of axes.

**Use the shared nutation for the planets too.** It drops out of Sun–planet longitude differences at a common TT. The table changes the frame and the nutation separately. Today and FW + shared are measured through the compiled paths. The two middle columns swap just Δψ at fixed TT, an additive rotation about the ecliptic pole. They preserve the observer calculation of the corresponding frame. Planet coordinates were identical between candidate and fallback on every day. Mercury through Pluto exclude Earth. Mars and the outer planets are system barycentres.

| λ ″, RMS / largest absolute error | N | Today | Old frame + shared | FW + linear | FW + shared |
| --- | --- | --- | --- | --- | --- |
| Mercury | 1,826,578 | 0.28251 / 1.5748 | 0.10534 / 0.69754 | 0.2628 / 1.0685 | 0.029667 / 0.31789 |
| Venus | 1,826,578 | 0.28593 / 1.8158 | 0.11397 / 0.99172 | 0.26399 / 1.1631 | 0.038939 / 0.52564 |
| Mars | 1,826,578 | 0.29081 / 2.0463 | 0.12578 / 1.2916 | 0.26222 / 1.0718 | 0.023937 / 0.34957 |
| Jupiter | 1,826,578 | 0.27988 / 1.448 | 0.098641 / 0.56256 | 0.2616 / 0.96972 | 0.016254 / 0.097348 |
| Saturn | 1,826,578 | 0.2784 / 1.5259 | 0.093771 / 0.59465 | 0.26123 / 0.95664 | 0.0083025 / 0.068043 |
| Uranus | 1,826,578 | 0.27796 / 1.3631 | 0.093444 / 0.45364 | 0.26117 / 0.96381 | 0.0049872 / 0.023087 |
| Neptune | 1,826,578 | 0.27501 / 1.3681 | 0.083176 / 0.46698 | 0.26119 / 0.96191 | 0.0036302 / 0.0144 |
| Pluto | 1,826,578 | 0.41645 / 2.992 | 0.32151 / 2.26 | 0.26111 / 0.95714 | 0.0020156 / 0.012704 |

β also benefits. Jupiter's β RMS falls from 1.499″ to 0.00150″. The remaining errors include ephemeris compression, light-path and deflection differences. The reference keeps bending for rays behind the Sun, matching the library's continuous convention. Chiron has no DE441 body. For it, [R's cached Horizons comparison](R-chain.md#chiron-by-civil-century) covers 65,744 epochs every five days from JD 2305448.5 through 2634163.5 TT within the stored 1600–2500 orbit. Reprocessing Q1 and Q20 with the same bending rule and SOFA gives λ RMS / worst **0.0044395 / 0.020043″ today and 0.0012263 / 0.0097846″ with either fit**. Directly using Q45 gives 0.015053 / 2.1267″ with the candidate, including rays for which Horizons suppresses bending.

- **Ayanamsa.** Retain the Lahiri origin and published P03 general precession polynomial. This scalar has no matrix rotation. Moving only the axes changes it by zero. Replacing the added Δψ changes true Lahiri by 0.26111″ RMS and up to 0.95763″. Against the identical mean convention plus 06A, its RMS falls to 0.000608″. This tests the frame component only.
- **Constellations.** Carry mean directions back to B1875 with FW at both ends and remove the position Δψ from true inputs. Keep the existing Roman boundaries. Over 13 starts × 1,826,578 dates, the change in mean start longitude is 2.5635″ RMS, largest 35.109″. With nutation included it is 2.5774″ RMS, largest 35.818″ at the Scorpius parallel. On **unchanged reference rays** the returned constellation differs on 11 solar and 19 lunar dates. These are sensitivities to the axes and boundary geometry. They do not establish which historical boundary convention is physically correct.
- **Chart and clocks.** Chart angles, houses, node, ayanamsa and constellation paths follow the bodies. Standalone `mdcGast` and `mdcLast` retain their 2000B definition, as does `mdcNutation`. The chart meridian can therefore differ from standalone LAST. Mean GMST/LMST are unchanged.

### 5. Searches and the horizon

- The mean lunation grid still identifies the event. [Core](../23-probes/J/src/core.cpp) now uses the mean rate for one step and the local secant rate thereafter. New moons, quarters and odd octants share a 0.01 s step limit, including the final correction. Today the phase solver alone leaves 2.507 s RMS. Its candidate residual is below 0.000056 s at the measured principal roots.
- Tropical and sidereal longitude searches, sign changes and the 13 moving constellation boundaries use a 0.01 s final step. Evaluating a sidereal return uses the same conversion to centuries and back as the published longitude. Small rounding differences in that conversion could otherwise cause an immediate return. The repository's 514 paired sidereal return cases now pass.
- Rise/set and next-rise searches use a bracketed secant with a 0.0001 s step or bracket limit and midpoint fallback. A rounded endpoint is allowed. Discarding it for a midpoint caused sporadic second-scale misses during development. Lunar-day starts reuse this refinement and the new-moon solver. The hourly counting rule and polar NaN policy are unchanged.
- True obliquity and apparent sidereal time are needed for meaningful horizon accuracy. Use the actual solar β. To keep the core independent of astro, [fit GAST minus ERA](../23-probes/J/rotation.cpp) from `iauGst06` with `iauPn06a` at the PS training epochs. Regress on a degree-10 polynomial in normalized TT and degree-5 polynomials multiplying Δψ, Δε, sin Ω and cos Ω. Add ERA at the actual UT. The daily GAST residual is 0.001525″ RMS, 0.01424″ worst, including position nutation. With exact 06A inputs the approximation alone gives 0.001427″ RMS.
- Eclipse peak searches use a golden-section bracket down to 120 s and bounded parabolic corrections of **squared** shadow-axis distance with half-widths 120, 45 and, if needed, 30 s. A 0.001 s correction stops the polish. Distance is invariant under the common rotation, so only the classification and central-path calculations need the pole. Central-path endpoints are bisected to a 0.001 s bracket. An independent five-point derivative/curvature estimate at ±90 and ±180 s gave a largest remaining time correction below 0.00078 s across 11,893 solar and 12,071 lunar peaks returned by the candidate. This is a solver check on its own trajectories. It does not validate the list or physical peak times.

### 6. Portability and selection

Use only standard C++17 in the candidate. The large solar terms and slow lunar terms use double precision. For the other harmonics reduce angle in double, evaluate PM's sine and cosine polynomials over half a turn in float and group independent terms into ordinary arrays of eight. Each output in each group has its own power-of-two scale for signed 16-bit integers. All accuracy results use the rounded compiled code. No explicit vector types, half types, intrinsics, target-specific flags or fast math. No new shipping translation unit or runtime data file.

The speed limits set the frequency counts. A trial with 232 solar frequencies and Q336 at 77 terms measured 731 ns for the Moon, already above twice the final 357 ns baseline. I left some margin and chose similar RMS for solar and lunar boundary times. The smaller build saves 4,808 native bytes and 4,871 WASM bytes. This is a measured choice among variants on this machine. A different CPU, compiler or choice of weights can give a different trade-off.

## Method and coverage

[Daily reference](../23-probes/J/daily.cpp) uses [R's reference chain](../23-probes/R/refchain.cpp). At geocentric TT use SOFA `iauDtdb` for the TDB argument of the DE Chebyshev polynomials. Earth is EMB less the geocentric Moon divided by 82.3005682214972154, including velocity. Hold the observer at reception, iterate target emission time until light time changes by less than 10⁻¹⁴ d, apply finite-distance solar light bending with `iauLd` where applicable, then `iauAb` and the true equator from `iauPn06a`. Rotate by true obliquity to get true ecliptic coordinates. This is equivalent to `iauEcm06` plus reception `iauNut06a` Δψ. Compare wrapped longitude without a cos β factor. Lunar range uses the geometric vector, solar range the retarded vector. PM's fit omits ray bending on the short lunar path. Validation uses R's full chain. The solar API discards β, so take it from `ApparentSunEcliptic`. Both training grids are disjoint from the daily validation times. They sample the same orbits, and selection used the validation results. This measures interpolation within the stated range.

[Roots](../23-probes/J/roots.cpp) scan the full interval from −2000-01-01 inclusive to +3001-01-01 exclusive in TT. Unwrap each angular advance, checking that it is positive and less than one target interval at every daily step. Scan altitude every six hours at this non-grazing site. Refine sign changes by safeguarded secants, reevaluating DE states at trial times. Interpolate only the two 06A nutation angles and TDB−TT on ten adjacent days, following PM. Both the final residual divided by local slope at every root and direct SOFA checks every hundredth root were below 0.000068 s. Use a five-second forward difference for the reference slope.

Reference horizon rotation uses `iauPn06` with 06A and `iauGst06`. For the Sun solve altitude −50′. For the Moon subtract asin(6378 km / range) times cos altitude and add 34′ and asin(1737.4 km / range). Both builds and reference use these same conventional thresholds. There is no separate WGS84 station vector, terrain, polar motion, diurnal aberration or weather model. The observed minima between consecutive rises were 0.9986 d for the Sun and 1.0101 d for the Moon. Results are specific to this site and search protocol.

[Measurement](../23-probes/J/measure.cpp) calls the public searches 12 h before each phase and lunar ingress, 14 d before each solar crossing and 2 h before each rise or set. Solar starts at the end are capped at the public upper limit. Check status, phase kind and ingress boundary, finite answer and pairing within 500 s. All pairs passed. Measuring a targeted window for each event leaves open whether every arbitrary user window, especially a polar one, finds all events.

Public engine time runs from −40 through +10 Julian centuries relative to the engine epoch. The end falls in early January 3000. Use the internal path for the last 357 of 1,826,578 daily positions and the search starts outside the public interval. Those data test the short extrapolation required to include the full calendar year. They do not extend the public contract.

| Reference event | Total | Internal starts |
| --- | --- | --- |
| Principal phases | 247415 | 48 |
| Odd octants | 247415 | 49 |
| Sun 30° | 60012 | 0 |
| Seasons | 20004 | 0 |
| Moon 30° | 802257 | 157 |
| Sunrise | 1826578 | 357 |
| Sunset | 1826579 | 358 |
| Moonrise | 1764725 | 345 |
| Moonset | 1764725 | 345 |

[Additional checks](../23-probes/J/aux.cpp) compare the lunar-day API to the time-ordered union of new moons and moonrises through two days before the supported upper bound. This margin keeps its bounded next-rise and separate new-moon checks in range. Start 2 h before each boundary or halfway from the previous boundary if that is later. Also test the corresponding event explicitly. **Four of today's calls returned a different event more than a day later** when a new moon lay within 13 seconds after a moonrise. Its computed new moon had already passed the query. These four misses are included in the large API RMS. The two separate rows show the timing error without that choice. Neither new build had a day-scale miss on those starts.

**Clock separation.** Invert TT = UT + model ΔT by five fixed-point steps and pass `86400 UT + 64` to the API. Compare at the same TT. The daily inversion differed by at most 0.000011 s. For events Earth rotation uses UT on both sides. Converting the paired differences between TT and model UT changed them by under 0.00016 s. This isolates orbit, frame, horizon and search errors from the choice of ΔT. A one-second increase in assumed ΔT moves the UT assigned to a fixed TT crossing about one second earlier. For a rise the Earth's rotation and the body's motion enter separately. No historical or future UTC accuracy is inferred.

## Integration risks

The [unchanged native suite](../../tests/run_tests.sh) in a scratch copy built with the repository flags. **146 of 168 cases passed.** Of 27,596 failed assertions, 25,974 check constellation starts against the public linear 2000B offset. Other failures cover the former chart/clock identity, mean node and ayanamsa offsets, lunar equatorial rotation, characterization values, transcription comparisons and planet goldens for the previous frame, rates, cycles and boundaries. The test-only astronomy-engine comparisons serve only as compatibility checks. No external accuracy estimate here uses that software.

One failure needs separate physical review. In the repository's NASA lunar eclipse check for 1000–1020, all 50 events and kinds matched, but the largest peak difference was **14.17 s** against a **13 s** limit. Millisecond refinement did not fix that discrepancy. Keep the existing test intact until the sky and shadow conventions are reviewed. Adoption would also require an explicit decision about changing the lunar direction from the old simultaneous series to apparent and decoupling the position frame from the public 2000B and sidereal-clock identities.

## Inputs and provenance

- [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), shared slice dated 2026-12-16, records 125225–182977, byte range 1019848688–1490189119, 470,340,432 B, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. [Full range](https://ssd.jpl.nasa.gov/planets/eph_export.html) JD −3100015.5 to 8000016.5, approximately −13200…+17191. The slice covers the requested five millennia with padding. Going farther would extrapolate the series and the library's clock contract.
- [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), shared zip fetched 2026-12-17, 3,686,708 B, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. The supplied `t_sofa_c` passed before use. Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical Union Standards of Fundamental Astronomy. The long-term figures measure agreement with this realization of IAU conventions. They are not uncertainty limits for the physical axes.
- [CDS VI/81, VSOP87B.ear](https://vizier.cfa.harvard.edu/ftp/cats/6/81/VSOP87B.ear), PS cache fetched 2026-12-17, 343,406 B, SHA-256 `30a05a74b8bf65aeffffea7d329934b648dfbe186a06f6cce12b0d9403f896bb`. Included [480 source rows](../23-probes/J/VSOP87B.subset) for PS frequency selection, 63,360 B, SHA-256 `67624a866042e3d167262df0390a21d6abb2646f56db1f0ba764485b8a1bb7ee`. These supply the initial frequencies only.
- [JPL Horizons Chiron response](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2305448.5%27&STOP_TIME=%27JD2634166.5%27&STEP_SIZE=%275%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES), R cache dated 2026-12-17, 7,897,861 B, SHA-256 `8d49b2c0665a17c202218aca9dfe3ce8b23582d80921812e482f8c3585af9fe3`. Existing [Horizons station](../../tests/planets_tests.cpp) and [NASA eclipse](../../tests/astro_eclipses_tests.cpp) results above are repository regression checks only.
- PS's 2026-12-17 `C720.dylib`, 107,832 B, SHA-256 `3930f997c9c416d410584ac15871e2c6cd0e0f30e652533964f0f26a0b82ccc2`, is used only to remeasure the original PS result. No previous fit binary is needed to generate the candidate coefficients.

## Reproduction

From the repository root with the shared inputs in the README locations, Python 3.12.12, NumPy 2.4.2 and the compilers above, run `bash _analysis/23-probes/J/run.sh`. It expects a fresh `p23/J/replay` and puts all outputs there. The standalone [training script](../23-probes/J/train.sh) in that driver rebuilds the two training grids, frequency selections, amplitudes, rotation fit and nutation indices, then compares the four generated includes byte for byte. I verified those comparisons locally. Coefficients can differ in their last digits across math or BLAS libraries. The fallback is a copy with 144, 176 and 77 passed to `generate.py`. The [driver](../23-probes/J/run.sh) uses the read-only PS, PN, PM and R probes and the shared SOFA build. It reads two earlier artifacts for the supplementary PS and Chiron comparisons. The narrative records this run. Raw results are under `$TMPDIR/p23/J/`.

Compare with `diff -ru src _analysis/23-probes/J/src`. No change has been applied to the library.

## Detailed results

Each line gives starting astronomical year and N, then **signed mean / RMS / signed largest absolute residual @ JD TT** for each named column. Dates are the reference epochs or the query epochs for the auxiliary solver grid. Signs are library minus reference, positive times late. Longitude differences take the shortest arc. Each era starts January 1 and excludes the next start. The last 500-year group includes all of +3000. In the century tables +3000 stands alone. Maxima are the largest values observed on these grids.

<details>
<summary>Sun by Gregorian century</summary>

~~~text
Today    λ ″    β ″    km
  all  1826578    +0.095523 / 1.58387 / +8.01785 @ 1013350    +0.012117 / 1.54405 / +9.55452 @ 993562    -1479.2 / 4021.29 / -16637.9 @ 1012740
-2000    36525    +2.8089 / 3.21066 / +8.01785 @ 1013350    +0.11807 / 5.61717 / +9.55452 @ 993562    -3786.3 / 10416 / -16637.9 @ 1012740
-1900    36524    +2.6259 / 3.00513 / +7.54636 @ 1059976    +0.093152 / 4.83188 / +8.24608 @ 1034840    -3703.5 / 9747.47 / -15513 @ 1051454
-1800    36524    +1.1125 / 1.95441 / +6.14657 @ 1067043    +0.074702 / 4.17205 / +7.34606 @ 1066974    -3614.2 / 9103.64 / -14681.7 @ 1090167
-1700    36524    +0.11654 / 1.41955 / +5.00819 @ 1107852    +0.063227 / 3.55788 / -6.41141 @ 1108436    -3530.2 / 8427.22 / -14051.9 @ 1116479
-1600    36525    -0.92388 / 1.73841 / -5.4917 @ 1172674    +0.045293 / 3.05947 / -5.60329 @ 1138751    -3445.8 / 7828.87 / -13097.9 @ 1142407
-1500    36524    -2.1699 / 2.56719 / -6.45807 @ 1201652    +0.038201 / 2.59325 / +4.9281 @ 1173259    -3345.9 / 7254.56 / -12692.3 @ 1181505
-1400    36524    -2.09 / 2.48458 / -7.82852 @ 1213468    +0.028691 / 2.19036 / +4.36124 @ 1212347    -3272 / 6735.07 / -11407.1 @ 1229374
-1300    36524    -2.8114 / 3.07729 / -7.44325 @ 1253893    +0.020448 / 1.84376 / -3.75327 @ 1251246    -3169.2 / 6264.64 / -10755.3 @ 1255274
-1200    36525    -2.1464 / 2.52432 / -6.68601 @ 1288205    +0.01346 / 1.53297 / -3.433 @ 1285943    -3083.2 / 5815.77 / -10156.4 @ 1293959
-1100    36524    -1.6985 / 2.07878 / -6.60443 @ 1322545    +0.011117 / 1.28822 / +2.82123 @ 1327404    -3001.3 / 5428.78 / -9998.4 @ 1333086
-1000    36524    -1.3599 / 1.8576 / -6.01097 @ 1374786    +0.0053055 / 1.06241 / -2.51339 @ 1360094    -2900.7 / 4999.52 / -9229.42 @ 1359014
 -900    36524    -0.020896 / 1.2503 / +4.18474 @ 1406252    +0.0029263 / 0.902766 / +2.23311 @ 1398627    -2816.8 / 4622.87 / -8994.58 @ 1406883
 -800    36525    -0.030668 / 1.275 / +4.06408 @ 1462868    +0.0053407 / 0.7583 / +1.90232 @ 1433689    -2723 / 4267.45 / -8446.09 @ 1433194
 -700    36524    +1.1725 / 1.75591 / +5.00326 @ 1489181    +0.00084367 / 0.640958 / -1.81507 @ 1472223    -2631.5 / 3899.88 / -7550.78 @ 1472293
 -600    36524    +1.4091 / 1.89966 / +5.10373 @ 1528723    +0.0016397 / 0.568444 / -1.58527 @ 1502549    -2533.4 / 3635.65 / -7121.03 @ 1510566
 -500    36524    +1.8029 / 2.18033 / +5.6455 @ 1563418    +0.0023985 / 0.47254 / -1.32776 @ 1546375    -2450.3 / 3360.14 / -6544.6 @ 1545265
 -400    36525    +2.3457 / 2.58482 / +5.45276 @ 1574992    +0.00014501 / 0.439551 / +1.41105 @ 1584910    -2351.5 / 3143.47 / -6191.39 @ 1584776
 -300    36524    +1.9036 / 2.15324 / +4.96899 @ 1631637    +0.0010278 / 0.390879 / -1.21105 @ 1617598    -2249.1 / 2946.16 / -6297.48 @ 1623875
 -200    36524    +2.2841 / 2.4824 / +5.74941 @ 1666688    +0.0024883 / 0.366908 / -1.12437 @ 1649731    -2174.5 / 2768.62 / -6084.39 @ 1649803
 -100    36524    +1.3974 / 1.68871 / +4.88818 @ 1705788    +0.0012929 / 0.350663 / -1.12041 @ 1697594    -2057.8 / 2576.3 / -5441.19 @ 1688074
    0    36525    +1.0785 / 1.40463 / +4.54138 @ 1740839    +0.003159 / 0.337527 / -0.9744 @ 1723895    -1970.3 / 2424.61 / -5334.32 @ 1753513
  100    36524    +0.37136 / 1.05747 / +3.77429 @ 1761277    +0.0043033 / 0.319628 / +1.02971 @ 1762418    -1877 / 2242.21 / -5095.54 @ 1762284
  200    36524    -0.57621 / 1.03558 / -3.66877 @ 1806872    +0.0042209 / 0.312675 / -0.89107 @ 1827262    -1769.5 / 2073.07 / -4691.22 @ 1827311
  300    36524    -0.67627 / 1.10944 / -3.94252 @ 1859442    +0.004877 / 0.299118 / -0.907089 @ 1836012    -1678.3 / 1958.88 / -4217.88 @ 1840482
  400    36525    -1.4589 / 1.68827 / -4.43299 @ 1892696    +0.0058206 / 0.284636 / +0.942904 @ 1874437    -1578.1 / 1818.62 / -4470.36 @ 1892723
  500    36524    -1.1302 / 1.39394 / -4.08023 @ 1934006    +0.0051437 / 0.278263 / +0.78513 @ 1939935    -1482.6 / 1690.73 / -3707.01 @ 1931005
  600    36524    -1.1104 / 1.35063 / -4.16464 @ 1968316    +0.0054308 / 0.270661 / +0.766182 @ 1954433    -1374 / 1608.96 / -3765.25 @ 1956933
  700    36524    -0.82571 / 1.15448 / -4.21868 @ 1980143    +0.0063292 / 0.260274 / +0.758279 @ 2005337    -1286.2 / 1503.07 / -3483.67 @ 1997732
  800    36525    -0.23172 / 0.771098 / -3.02317 @ 2020569    +0.0042499 / 0.255691 / +0.774096 @ 2043179    -1175.8 / 1379.98 / -3830.31 @ 2044303
  900    36524    -0.22722 / 0.800789 / -3.21644 @ 2054894    +0.0057293 / 0.253481 / -0.841616 @ 2078922    -1075.3 / 1329.81 / -3567.19 @ 2070231
 1000    36524    +0.35163 / 0.858664 / -2.77192 @ 2112609    +0.0034565 / 0.239711 / +0.727928 @ 2117346    -987.12 / 1244.42 / -3363.88 @ 2096543
 1100    36524    +0.17803 / 0.832374 / -2.94887 @ 2129771    +0.0047341 / 0.244103 / +0.711255 @ 2158229    -869.59 / 1125.81 / -2752.55 @ 2141841
 1200    36525    +0.40766 / 0.914823 / +2.88331 @ 2161352    +0.0033464 / 0.233242 / +0.753993 @ 2182845    -785.75 / 1106.74 / -3151.3 @ 2175223
 1300    36524    +0.31844 / 0.828505 / +2.73431 @ 2196431    +0.0030703 / 0.232927 / -0.686939 @ 2230139    -674.17 / 1023.69 / -2809.48 @ 2207324
 1400    36524    +0.2617 / 0.767702 / +2.50028 @ 2239138    +0.0029685 / 0.223342 / -0.736275 @ 2256429    -571.79 / 913.03 / -2616.9 @ 2247739
 1500    36524    +0.28826 / 0.717475 / -2.29071 @ 2302934    +0.00052217 / 0.233621 / -0.707197 @ 2304305    -474.59 / 906.734 / -2586.67 @ 2281475
 1600    36525    +0.17614 / 0.62188 / +2.41224 @ 2325917    +0.00088684 / 0.216719 / -0.646896 @ 2321843    -362.75 / 835.775 / -2908.58 @ 2313162
 1700    36524    +0.12404 / 0.587304 / -2.11815 @ 2377825    -0.0017941 / 0.230496 / -0.672615 @ 2368450    -262.62 / 735.688 / -2540.31 @ 2352721
 1800    36524    +0.034553 / 0.579446 / -2.02493 @ 2403624    -0.00084514 / 0.225495 / +0.684129 @ 2386649    -155.63 / 759.188 / -2402.02 @ 2390561
 1900    36524    -0.13116 / 0.587236 / -2.18679 @ 2437934    -0.0042309 / 0.228962 / -0.685241 @ 2425170    -59.781 / 776.184 / -2191.59 @ 2419430
 2000    36525    -0.23477 / 0.638316 / -2.57759 @ 2452687    -0.0011511 / 0.221364 / -0.753381 @ 2481824    +59.546 / 667.106 / -2112.98 @ 2451559
 2100    36524    -0.25438 / 0.654711 / -2.46492 @ 2494580    -0.0020584 / 0.229196 / -0.7414 @ 2499350    +152.12 / 814.292 / +2553.93 @ 2497475
 2200    36524    -0.2807 / 0.682466 / -2.76122 @ 2539268    -0.0031235 / 0.214002 / -0.644605 @ 2538479    +259.9 / 789.318 / +2227.97 @ 2549716
 2300    36524    +0.032681 / 0.615857 / -2.42428 @ 2562913    +0.00029289 / 0.225543 / +0.641841 @ 2564183    +383.24 / 798.642 / +2434.2 @ 2562886
 2400    36525    +0.20746 / 0.653317 / +2.49826 @ 2619923    -0.0025507 / 0.220986 / +0.666933 @ 2603285    +467.1 / 897.612 / +2959.49 @ 2627115
 2500    36524    +0.45675 / 0.780925 / +2.85374 @ 2648815    -0.00023094 / 0.225948 / -0.696032 @ 2668120    +590.65 / 971.571 / +2614.81 @ 2635862
 2600    36524    +0.73856 / 0.972518 / +3.23633 @ 2677724    +0.0012663 / 0.221379 / -0.678605 @ 2676885    +694.4 / 979.434 / +3014.31 @ 2701284
 2700    36524    +0.51111 / 0.839653 / +2.74142 @ 2735425    +0.0042896 / 0.239667 / -0.808443 @ 2724760    +797.08 / 1129.24 / +3486.43 @ 2740395
 2800    36525    +0.62121 / 0.944318 / +2.99388 @ 2752616    +0.0057303 / 0.231876 / +0.664803 @ 2772043    +906.25 / 1202.03 / +3371.01 @ 2766322
 2900    36524    +0.029516 / 0.775392 / -2.82334 @ 2805833    +0.012527 / 0.260374 / +0.843805 @ 2807121    +1015.5 / 1271.79 / +3326.21 @ 2811639
 3000      365    -0.063713 / 0.695644 / -2.19982 @ 2817150    -0.016314 / 0.194504 / +0.403772 @ 2816979    +1018 / 1157.85 / +1884.15 @ 2817106

Candidate    λ ″    β ″    km
  all  1826578    -0.00019497 / 0.010968 / -0.0555603 @ 1801691    -5.7824e-08 / 0.00393497 / +0.0205247 @ 1047078    +0.00023873 / 4.8612 / -27.8944 @ 1807934
-2000    36525    -0.00019281 / 0.0128549 / -0.0444212 @ 1005715    -1.7092e-05 / 0.00398148 / -0.0153289 @ 1022665    +0.0029034 / 5.2669 / -24.0987 @ 993115
-1900    36524    +0.00023685 / 0.0118763 / -0.0463875 @ 1051162    +2.595e-05 / 0.00400939 / +0.0205247 @ 1047078    +0.00064219 / 5.02451 / -20.9393 @ 1035015
-1800    36524    -0.00012817 / 0.0106944 / -0.0435764 @ 1090688    -2.1176e-05 / 0.00395363 / -0.0145512 @ 1076315    +0.0024339 / 4.8734 / +21.7871 @ 1069286
-1700    36524    -0.00080371 / 0.0102302 / -0.0479121 @ 1116565    +1.2831e-05 / 0.00402242 / +0.0186038 @ 1121230    -0.026189 / 4.52511 / -19.1993 @ 1114678
-1600    36525    -0.00078216 / 0.0110676 / +0.0438513 @ 1155558    -3.5247e-06 / 0.00402287 / +0.0174293 @ 1138756    +0.0021228 / 5.05978 / -20.4716 @ 1162154
-1500    36524    -0.00067776 / 0.0120118 / -0.0480952 @ 1174947    -1.0637e-05 / 0.00396168 / +0.0158838 @ 1184928    +0.013115 / 5.32962 / -22.9582 @ 1201238
-1400    36524    +0.0017108 / 0.0113568 / +0.0462319 @ 1214726    +2.3502e-05 / 0.00394744 / -0.016493 @ 1214090    -0.019364 / 5.06295 / -22.3651 @ 1215836
-1300    36524    -0.00045581 / 0.0101648 / -0.0462819 @ 1263706    -1.7489e-05 / 0.00390597 / -0.0155975 @ 1275425    +0.0090112 / 4.67369 / -23.2072 @ 1263719
-1200    36525    -0.0010886 / 0.0108478 / +0.0409663 @ 1311693    -6.1193e-06 / 0.00400495 / +0.0152798 @ 1316264    +0.016163 / 4.79197 / -21.9222 @ 1311602
-1100    36524    -0.0010902 / 0.0117692 / +0.0474999 @ 1333176    +2.3854e-05 / 0.00402462 / +0.0164384 @ 1325021    +0.00144 / 5.03322 / -24.0026 @ 1333149
-1000    36524    +0.0014131 / 0.0101454 / -0.0343628 @ 1365229    -2.2433e-05 / 0.00396308 / +0.0148924 @ 1390418    -0.034379 / 4.72747 / -22.2898 @ 1364154
 -900    36524    +6.5139e-05 / 0.00938743 / +0.0344391 @ 1410111    +7.3406e-06 / 0.00388679 / -0.0153303 @ 1415651    +0.042203 / 4.41154 / -17.8581 @ 1423719
 -800    36525    -0.00059293 / 0.0102505 / -0.052275 @ 1450034    +3.7782e-06 / 0.00387941 / -0.0154561 @ 1437109    +0.012603 / 4.49971 / -23.5928 @ 1441228
 -700    36524    -0.0018598 / 0.0114344 / -0.0430759 @ 1467201    -3.5361e-06 / 0.00401893 / +0.0166341 @ 1467505    -0.036724 / 4.93608 / +20.2419 @ 1494922
 -600    36524    -0.0013837 / 0.0108227 / -0.0443466 @ 1524894    +8.1608e-06 / 0.00400609 / -0.0156971 @ 1509559    -0.0045538 / 5.01023 / -19.4044 @ 1532901
 -500    36524    +0.00035748 / 0.0101634 / -0.0420913 @ 1540590    -1.4988e-05 / 0.00394897 / +0.019683 @ 1541657    -0.016706 / 4.66479 / -17.9544 @ 1550431
 -400    36525    +0.001144 / 0.0106221 / -0.0425809 @ 1611375    +1.207e-05 / 0.0038401 / +0.014032 @ 1577914    +0.018849 / 4.63594 / -22.7091 @ 1598304
 -300    36524    +0.00029701 / 0.0104146 / -0.050842 @ 1645006    -2.9795e-06 / 0.00387987 / +0.016777 @ 1645013    -0.0085071 / 4.76548 / -21.7859 @ 1633335
 -200    36524    -0.0027062 / 0.0115517 / -0.0485128 @ 1657147    -1.5634e-05 / 0.00401768 / -0.0145205 @ 1649113    +0.051256 / 4.9847 / -20.5606 @ 1684139
 -100    36524    -0.00072816 / 0.0114614 / -0.0512803 @ 1698726    +3.0141e-05 / 0.00403358 / +0.0177441 @ 1719165    -0.030867 / 5.10243 / +22.4381 @ 1688827
    0    36525    +0.0024866 / 0.0106186 / +0.0433448 @ 1743659    -8.8517e-06 / 0.00393871 / +0.0186057 @ 1751286    -0.0050677 / 4.71091 / -20.8936 @ 1723891
  100    36524    +0.0022128 / 0.0102033 / -0.036834 @ 1784562    -2.098e-05 / 0.00382508 / +0.0162325 @ 1762974    +0.0043022 / 4.54347 / -24.5178 @ 1784580
  200    36524    -0.0030203 / 0.0123041 / -0.0555603 @ 1801691    +1.3433e-05 / 0.00387399 / -0.0170415 @ 1826621    +0.035502 / 5.11619 / -27.8944 @ 1807934
  300    36524    -0.0035855 / 0.0121736 / -0.0540869 @ 1830978    -7.0959e-06 / 0.00396556 / -0.0174602 @ 1844146    -0.042161 / 5.2403 / -18.8586 @ 1847060
  400    36525    +0.0007539 / 0.0114466 / -0.0445301 @ 1888245    +1.6605e-05 / 0.00397129 / -0.0156526 @ 1886178    -0.019911 / 5.16742 / -25.7855 @ 1873331
  500    36524    +0.0032299 / 0.0109594 / +0.048168 @ 1928107    -5.3687e-06 / 0.00393617 / -0.0184179 @ 1918299    +0.012088 / 4.80192 / +22.6466 @ 1917098
  600    36524    +0.00065653 / 0.0103298 / -0.0382554 @ 1961045    -7.4165e-06 / 0.00385297 / +0.0168843 @ 1946319    +0.0094031 / 4.57106 / -20.4925 @ 1967927
  700    36524    -0.0011942 / 0.0117831 / +0.0486279 @ 2000547    +1.5607e-05 / 0.00389006 / -0.0155261 @ 1996060    -0.0075121 / 5.02375 / -20.9775 @ 2000448
  800    36525    -0.0014342 / 0.0117596 / -0.0443497 @ 2022764    -2.1727e-05 / 0.00395855 / +0.0160091 @ 2020472    +0.015921 / 5.35271 / -23.7112 @ 2039163
  900    36524    -0.00063609 / 0.0107917 / +0.0460808 @ 2061354    +3.959e-06 / 0.00396049 / -0.0149232 @ 2078281    +0.001935 / 4.92419 / -22.5548 @ 2053762
 1000    36524    +0.00019484 / 0.0101254 / -0.0427329 @ 2111014    +2.151e-05 / 0.00393914 / +0.015991 @ 2100463    +0.00994 / 4.56191 / -20.2323 @ 2104559
 1100    36524    +0.0013525 / 0.0101513 / +0.0381782 @ 2130854    -2.1581e-05 / 0.00390357 / +0.014888 @ 2123827    -0.023622 / 4.54143 / -24.1473 @ 2139597
 1200    36525    -0.0021431 / 0.0114025 / -0.0477518 @ 2186377    -3.06e-06 / 0.00392209 / -0.0156678 @ 2193323    -0.013063 / 4.97799 / -23.4362 @ 2162956
 1300    36524    -0.00071156 / 0.0108809 / +0.042335 @ 2196258    +1.7005e-05 / 0.00387994 / -0.0143911 @ 2212552    +0.0090106 / 5.0284 / -24.1287 @ 2228360
 1400    36524    -0.00034551 / 0.0100161 / -0.0475245 @ 2251435    -9.3059e-06 / 0.00392422 / +0.0167597 @ 2262292    -0.013125 / 4.5318 / -19.9339 @ 2233075
 1500    36524    +0.0021919 / 0.0105965 / -0.0422638 @ 2294500    +1.0102e-06 / 0.0039246 / +0.0153685 @ 2304254    -0.010604 / 4.60807 / +22.4783 @ 2291435
 1600    36525    -3.3274e-05 / 0.0106843 / +0.0418844 @ 2337418    +1.9827e-06 / 0.00393297 / +0.0173702 @ 2331696    +0.069217 / 4.66114 / -21.565 @ 2317105
 1700    36524    -0.0013431 / 0.0108059 / +0.0431575 @ 2377466    -1.785e-06 / 0.00394437 / +0.0162513 @ 2343383    -0.037954 / 4.90223 / -22.2639 @ 2377396
 1800    36524    -0.0012573 / 0.0107629 / -0.0398704 @ 2384170    +5.9265e-06 / 0.00385109 / +0.0152006 @ 2407007    -0.0026361 / 4.69951 / -26.913 @ 2411703
 1900    36524    +0.000893 / 0.0100275 / +0.0472853 @ 2420975    -1.6312e-05 / 0.00387482 / -0.0176685 @ 2424556    +0.019596 / 4.60874 / -23.5097 @ 2423385
 2000    36525    +0.00032774 / 0.010314 / -0.0462081 @ 2459563    +1.671e-05 / 0.00392865 / -0.0163742 @ 2471267    +0.012393 / 4.5923 / -20.4597 @ 2459589
 2100    36524    +0.00053107 / 0.010862 / -0.0413886 @ 2516265    -3.9616e-06 / 0.00397911 / -0.0182885 @ 2516233    -0.038842 / 4.76993 / +18.8938 @ 2516207
 2200    36524    -0.00046539 / 0.0112839 / -0.0452665 @ 2537774    -1.2722e-05 / 0.0039404 / +0.015696 @ 2526729    +0.0025498 / 5.11997 / +21.634 @ 2537733
 2300    36524    -5.8213e-05 / 0.0102955 / -0.0401291 @ 2593583    +2.3427e-05 / 0.00386174 / -0.0148917 @ 2579799    -0.0019294 / 4.82132 / -21.2269 @ 2571700
 2400    36525    +0.00011323 / 0.0102562 / +0.0546984 @ 2602028    -1.745e-05 / 0.00382259 / -0.0167532 @ 2602063    -0.026423 / 4.55891 / -20.245 @ 2602691
 2500    36524    -0.00018701 / 0.0105436 / -0.0484957 @ 2649892    -1.2116e-06 / 0.00390178 / +0.0156135 @ 2664580    +0.042763 / 4.68709 / -22.2947 @ 2645859
 2600    36524    +0.00029985 / 0.0117298 / -0.0408934 @ 2697992    +1.574e-05 / 0.0039937 / -0.0160338 @ 2696661    +0.010487 / 5.32472 / -20.2396 @ 2672133
 2700    36524    -6.265e-05 / 0.0115801 / -0.0493927 @ 2715342    -2.2886e-05 / 0.00395075 / -0.0172159 @ 2720024    -0.0066715 / 5.0831 / -24.6185 @ 2737532
 2800    36525    -0.001506 / 0.010636 / +0.0406666 @ 2770174    +2.6707e-05 / 0.00387265 / +0.0142302 @ 2764940    +0.0068837 / 4.59036 / -23.9038 @ 2746286
 2900    36524    +0.00016706 / 0.0125854 / +0.051154 @ 2799736    -1.0962e-05 / 0.00390337 / -0.0152481 @ 2800016    -0.0033028 / 5.20689 / +21.0993 @ 2788362
 3000      365    +0.0087934 / 0.0175298 / +0.0397711 @ 2816844    -0.00018568 / 0.00339729 / +0.00927931 @ 2816962    +0.7321 / 6.25207 / +17.1777 @ 2816929

Fallback    λ ″    β ″    km
  all  1826578    -0.00019774 / 0.0264912 / -0.1303 @ 2240023    +3.9018e-08 / 0.00977261 / -0.0386079 @ 2613752    +0.00017607 / 12.4541 / -73.8201 @ 1633336
-2000    36525    -0.0005035 / 0.0266028 / -0.101281 @ 1017871    -1.147e-06 / 0.0098224 / -0.0329869 @ 1002164    +0.040934 / 12.7053 / -50.7036 @ 1017884
-1900    36524    +9.0138e-05 / 0.0262735 / +0.109595 @ 1046464    +2.1758e-05 / 0.00995802 / +0.0382588 @ 1047078    -0.10727 / 12.5405 / -59.6641 @ 1046438
-1800    36524    +0.0019223 / 0.0250083 / -0.0971683 @ 1092733    -1.9697e-05 / 0.00988664 / -0.0328936 @ 1076316    +0.023287 / 12.156 / +55.0079 @ 1080977
-1700    36524    -0.0021345 / 0.0266736 / +0.108952 @ 1116060    +1.1871e-05 / 0.00992443 / +0.0361092 @ 1121231    +0.10178 / 12.6218 / +51.4023 @ 1132436
-1600    36525    -0.0024896 / 0.0278562 / -0.116816 @ 1138746    -2.0962e-06 / 0.00998241 / +0.0355157 @ 1153351    -0.047859 / 13.1715 / +46.0116 @ 1161300
-1500    36524    -0.00075739 / 0.0269664 / +0.112779 @ 1185478    -7.6015e-06 / 0.00983986 / +0.0319103 @ 1176715    -0.075495 / 12.9971 / -57.2789 @ 1189560
-1400    36524    +0.0043355 / 0.0271926 / +0.117938 @ 1236294    +1.033e-05 / 0.00998205 / +0.0347117 @ 1245029    +0.058281 / 12.6832 / +50.5241 @ 1236307
-1300    36524    +0.0017912 / 0.0265465 / -0.0929656 @ 1281217    -1.3647e-05 / 0.0098021 / +0.0364686 @ 1250869    +0.035773 / 12.4486 / -56.4933 @ 1260797
-1200    36525    -0.0055872 / 0.0270587 / -0.100602 @ 1300205    -4.2571e-06 / 0.00993711 / -0.0345352 @ 1288786    -0.039852 / 12.4396 / -55.7447 @ 1312241
-1100    36524    -0.0036702 / 0.0289488 / -0.109707 @ 1334305    +1.719e-05 / 0.00986625 / +0.0380214 @ 1325022    +0.0096722 / 12.9704 / +51.1404 @ 1346162
-1000    36524    +0.0031578 / 0.0252747 / +0.101072 @ 1368888    -3.1298e-05 / 0.00981508 / +0.0358113 @ 1365278    +0.0016303 / 12.1219 / -47.5058 @ 1363375
 -900    36524    +0.0070474 / 0.026241 / +0.103911 @ 1398230    +1.0256e-05 / 0.00990335 / +0.0349118 @ 1399174    -0.044306 / 12.032 / -49.764 @ 1403275
 -800    36525    -0.0039524 / 0.0263528 / -0.107763 @ 1455805    +1.3475e-05 / 0.00972201 / +0.034796 @ 1439430    +0.013012 / 11.9688 / -50.194 @ 1441228
 -700    36524    -0.007731 / 0.0277215 / -0.125322 @ 1471585    -1.383e-06 / 0.00992589 / +0.0349298 @ 1467506    +0.032473 / 12.7142 / +53.3271 @ 1472199
 -600    36524    +0.0011323 / 0.0274011 / -0.11341 @ 1507658    +1.5057e-05 / 0.00985006 / -0.0325326 @ 1537000    +0.013286 / 12.6785 / -54.6692 @ 1518306
 -500    36524    +0.004889 / 0.026153 / +0.095788 @ 1547316    -2.756e-05 / 0.00984032 / +0.0375831 @ 1541658    -0.09173 / 12.109 / -60.7772 @ 1570857
 -400    36525    +0.0025422 / 0.0256676 / +0.102128 @ 1591310    +1.4837e-05 / 0.00982125 / +0.0336049 @ 1587756    +0.080365 / 12.2563 / +51.1737 @ 1594185
 -300    36524    -0.0087047 / 0.0281156 / -0.11935 @ 1640222    +7.9681e-06 / 0.00977364 / -0.0360507 @ 1634518    +0.036947 / 12.6308 / -73.8201 @ 1633336
 -200    36524    -0.00066382 / 0.0283287 / -0.101008 @ 1657385    -1.6536e-05 / 0.00985915 / -0.03314 @ 1657870    -0.055814 / 13.3518 / +49.1793 @ 1676525
 -100    36524    +0.0031185 / 0.0274623 / -0.105746 @ 1698722    +3.1041e-05 / 0.00987327 / -0.0317204 @ 1714507    +0.0056785 / 12.7889 / -57.1579 @ 1698746
    0    36525    +0.0044338 / 0.0272449 / +0.111683 @ 1744832    -9.7557e-06 / 0.00983313 / -0.0354948 @ 1726183    +0.04637 / 12.407 / -50.4479 @ 1732656
  100    36524    -0.0009552 / 0.0250883 / -0.121905 @ 1784560    -3.0662e-05 / 0.00975016 / -0.0327414 @ 1782827    -0.07492 / 12.2132 / -58.3913 @ 1784573
  200    36524    -0.0055029 / 0.0273722 / -0.112583 @ 1801693    +6.0276e-06 / 0.00977579 / -0.0328768 @ 1826620    +0.034174 / 12.7216 / -49.3577 @ 1796256
  300    36524    +0.00068969 / 0.0278114 / +0.124563 @ 1853218    -2.7791e-06 / 0.009807 / -0.0338031 @ 1844145    +0.049733 / 12.8996 / +52.6871 @ 1847653
  400    36525    -0.0012305 / 0.0265934 / -0.112994 @ 1888246    +1.786e-05 / 0.00977502 / -0.0343631 @ 1900773    -0.028405 / 12.5835 / -55.8679 @ 1873331
  500    36524    +0.0032294 / 0.0263421 / -0.105982 @ 1905434    -4.8452e-07 / 0.00977125 / -0.0381274 @ 1935823    -0.086638 / 12.3054 / -49.5564 @ 1905446
  600    36524    -0.00091952 / 0.0255555 / +0.110328 @ 1944587    -1.2198e-05 / 0.00976396 / +0.0325935 @ 1940482    +0.089094 / 12.3188 / -48.2556 @ 1962089
  700    36524    +0.0016916 / 0.0273009 / -0.116805 @ 1991988    +4.3295e-06 / 0.00971964 / -0.0360869 @ 1992451    -0.0038609 / 12.4447 / +65.6206 @ 1991961
  800    36525    -0.00034296 / 0.0274552 / +0.105665 @ 2036259    -5.6415e-06 / 0.00983885 / +0.0366027 @ 2043207    -0.09167 / 13.0101 / -60.3894 @ 2039163
  900    36524    -0.0033791 / 0.0260313 / -0.0952176 @ 2077101    +1.0242e-05 / 0.00976745 / -0.0356271 @ 2084129    +0.081602 / 12.1226 / -60.8182 @ 2053762
 1000    36524    -0.00033585 / 0.0239784 / -0.102438 @ 2118042    +1.236e-05 / 0.00972019 / -0.0346336 @ 2089971    +0.060899 / 11.7274 / -48.1835 @ 2105204
 1100    36524    -0.00044241 / 0.0261761 / +0.107947 @ 2130863    -1.7725e-05 / 0.00980518 / -0.0326146 @ 2158282    -0.10506 / 12.4382 / -58.7473 @ 2130842
 1200    36525    +0.0035221 / 0.0276774 / -0.107953 @ 2170593    +7.5507e-06 / 0.00967322 / -0.0347358 @ 2181651    -0.0048984 / 12.6497 / +53.7444 @ 2170568
 1300    36524    -0.0017563 / 0.0268195 / -0.112968 @ 2205394    +1.5421e-05 / 0.00974041 / -0.0351481 @ 2214927    +0.081675 / 12.6902 / +58.0138 @ 2203851
 1400    36524    -0.0028359 / 0.0246093 / -0.1303 @ 2240023    -1.4897e-05 / 0.00967531 / -0.0328116 @ 2255804    -0.039927 / 11.8448 / -50.5548 @ 2268115
 1500    36524    +0.0009538 / 0.0265333 / +0.118238 @ 2279178    -1.0782e-06 / 0.00972947 / +0.0321754 @ 2274525    -0.060728 / 12.345 / -53.6618 @ 2279152
 1600    36525    +0.0019833 / 0.0265268 / -0.107213 @ 2317098    -7.5745e-06 / 0.00969727 / +0.032756 @ 2331694    +0.11609 / 12.5128 / -55.3189 @ 2317110
 1700    36524    +0.0026953 / 0.0273594 / -0.106992 @ 2360884    -1.7385e-07 / 0.0096965 / -0.0349578 @ 2356251    -0.052313 / 12.7448 / -51.2124 @ 2369663
 1800    36524    -0.0069138 / 0.0275993 / -0.105378 @ 2411686    +7.6133e-06 / 0.00967281 / -0.0344407 @ 2379599    -0.034437 / 12.4912 / -59.2134 @ 2411708
 1900    36524    +0.00054415 / 0.0253224 / +0.107912 @ 2423982    -1.6957e-05 / 0.00959787 / +0.0365657 @ 2424505    +0.039906 / 12.0761 / -56.9201 @ 2417543
 2000    36525    +0.00077848 / 0.0250009 / -0.0996889 @ 2464627    +1.3226e-05 / 0.00970777 / -0.0338821 @ 2453751    +0.037787 / 12.1252 / -52.7796 @ 2485861
 2100    36524    +0.0043065 / 0.0270713 / -0.103039 @ 2522357    +7.1708e-07 / 0.00966922 / -0.0378891 @ 2516232    -0.073705 / 12.6435 / +59.2737 @ 2516207
 2200    36524    -0.0016904 / 0.0266056 / -0.105486 @ 2534060    -1.4437e-05 / 0.0096747 / -0.0333122 @ 2533750    -0.014597 / 12.6196 / -53.3103 @ 2551262
 2300    36524    -0.0015202 / 0.0263326 / +0.0973904 @ 2585587    +1.8916e-05 / 0.00968069 / -0.0349504 @ 2590385    +0.080358 / 12.6094 / -49.9873 @ 2585540
 2400    36525    -0.00040946 / 0.0257777 / +0.113767 @ 2631612    +7.8264e-07 / 0.00962905 / -0.0386079 @ 2613752    -0.04449 / 11.9204 / -50.6723 @ 2603815
 2500    36524    +0.00018569 / 0.0246532 / -0.115423 @ 2654935    -3.9096e-06 / 0.00961681 / -0.0338312 @ 2658707    -0.051523 / 11.9791 / +56.121 @ 2654896
 2600    36524    +0.0018294 / 0.0265421 / -0.108107 @ 2683800    +1.1519e-05 / 0.00970123 / -0.0346435 @ 2682056    +0.068209 / 12.726 / -63.2163 @ 2672134
 2700    36524    -0.00076808 / 0.0241139 / -0.100896 @ 2741502    -1.3767e-05 / 0.00954233 / -0.036929 @ 2737549    +0.054261 / 11.8867 / -59.9253 @ 2737532
 2800    36525    -0.0005401 / 0.0248012 / +0.0968406 @ 2752484    +1.8105e-05 / 0.00963929 / +0.0338055 @ 2764939    -0.099702 / 11.8097 / -50.0825 @ 2763482
 2900    36524    -0.0010102 / 0.0252262 / -0.0967427 @ 2787513    -1.8028e-05 / 0.00955645 / -0.0373516 @ 2811701    -0.015843 / 12.1771 / +53.1524 @ 2781362
 3000      365    -0.0011307 / 0.0283219 / -0.0583077 @ 2817048    -0.00012123 / 0.00849342 / -0.0188048 @ 2817015    +6.0606 / 13.2168 / +31.0643 @ 2816860
~~~

</details>

<details>
<summary>Moon by Gregorian century</summary>

~~~text
Today    λ ″    β ″    km
  all  1826578    +0.42415 / 1.52226 / +9.75409 @ 1040079    -6.5109e-06 / 0.422629 / -1.78362 @ 1047267    -10.472 / 10.5896 / -17.4086 @ 1146163
-2000    36525    +1.6785 / 2.48248 / +8.74969 @ 1025507    +0.0021708 / 0.607693 / +1.60746 @ 993402    -10.395 / 10.5218 / -17.12 @ 1006985
-1900    36524    +3.6446 / 3.97361 / +9.75409 @ 1040079    -0.00070964 / 0.57491 / -1.78362 @ 1047267    -10.394 / 10.5167 / -16.6688 @ 1061326
-1800    36524    -0.99857 / 1.69793 / -6.29227 @ 1090175    -0.0006117 / 0.45463 / -1.357 @ 1069258    -10.409 / 10.5374 / -17.3185 @ 1067912
-1700    36524    +1.1928 / 1.93769 / +6.78435 @ 1133159    +0.00022371 / 0.418802 / -1.38294 @ 1121418    -10.403 / 10.5247 / -16.8553 @ 1119383
-1600    36525    +0.90943 / 2.10227 / -7.07885 @ 1170688    -0.00083675 / 0.422978 / -1.39066 @ 1136686    -10.403 / 10.5249 / -17.4086 @ 1146163
-1500    36524    -1.7711 / 2.10791 / -6.57306 @ 1177852    +0.0011523 / 0.373639 / -1.20993 @ 1207502    -10.42 / 10.5456 / -16.5029 @ 1184026
-1400    36524    +1.3529 / 1.86233 / +7.19215 @ 1236764    -0.0017258 / 0.387641 / -1.1765 @ 1246244    -10.412 / 10.5356 / -17.0644 @ 1210806
-1300    36524    -0.36097 / 1.57865 / -5.65378 @ 1276086    +0.001329 / 0.398368 / -1.26043 @ 1252800    -10.418 / 10.5374 / -16.4034 @ 1278756
-1200    36525    -0.69507 / 1.50223 / -6.25132 @ 1293995    -0.0016848 / 0.403725 / -1.35216 @ 1297658    -10.426 / 10.5515 / -17.1137 @ 1316618
-1100    36524    +1.7974 / 2.08222 / +6.67282 @ 1324637    +0.0001257 / 0.450471 / -1.38837 @ 1340121    -10.419 / 10.5374 / -16.5503 @ 1349599
-1000    36524    -0.5638 / 1.31698 / -5.09533 @ 1377404    +0.0015675 / 0.468084 / -1.5778 @ 1384980    -10.432 / 10.5566 / -16.3107 @ 1362770
 -900    36524    +0.57934 / 1.52678 / +6.21368 @ 1427414    -0.0017134 / 0.467065 / -1.27926 @ 1411046    -10.432 / 10.5487 / -17.024 @ 1427412
 -800    36525    +1.4477 / 1.79543 / +6.48987 @ 1432763    +0.001056 / 0.500652 / +1.39301 @ 1460539    -10.428 / 10.5502 / -16.671 @ 1461997
 -700    36524    -0.40231 / 1.07005 / -5.17747 @ 1484261    -5.1504e-05 / 0.486579 / +1.45386 @ 1480320    -10.442 / 10.5606 / -16.5811 @ 1487132
 -600    36524    +1.6454 / 2.00052 / +6.20813 @ 1537166    +0.0011127 / 0.501372 / -1.51624 @ 1530771    -10.439 / 10.5585 / -16.7614 @ 1533225
 -500    36524    +1.4474 / 1.75064 / +5.7392 @ 1540666    -0.00065751 / 0.508759 / -1.39449 @ 1569045    -10.444 / 10.5624 / -16.3082 @ 1553419
 -400    36525    +0.8157 / 1.38377 / +5.07908 @ 1610046    -8.9815e-05 / 0.493666 / -1.47861 @ 1575630    -10.448 / 10.5633 / -16.3171 @ 1604920
 -300    36524    +2.5027 / 2.66109 / +7.66452 @ 1644021    +0.0012833 / 0.52786 / +1.42744 @ 1634330    -10.444 / 10.564 / -16.1288 @ 1631233
 -200    36524    +1.5886 / 1.8741 / +7.23212 @ 1657192    -0.0029583 / 0.51175 / +1.36652 @ 1681298    -10.459 / 10.5785 / -16.7007 @ 1665818
 -100    36524    +1.7101 / 1.96709 / +6.36901 @ 1705964    +0.0019706 / 0.509338 / +1.41359 @ 1707610    -10.455 / 10.5682 / -16.4474 @ 1686012
    0    36525    +2.2363 / 2.40037 / +6.57049 @ 1744264    -0.00042896 / 0.518131 / -1.47144 @ 1729260    -10.451 / 10.5723 / -16.8429 @ 1737045
  100    36524    +1.0883 / 1.39136 / +5.31987 @ 1760135    -0.00046415 / 0.490797 / -1.42427 @ 1766309    -10.472 / 10.5862 / -16.6294 @ 1760749
  200    36524    +1.2664 / 1.51933 / +5.61634 @ 1821499    -0.00033034 / 0.481635 / -1.44119 @ 1795956    -10.462 / 10.5787 / -17.0008 @ 1808741
  300    36524    +1.1305 / 1.43945 / +6.44742 @ 1834670    -0.0003774 / 0.472117 / -1.34988 @ 1850735    -10.463 / 10.5792 / -15.9206 @ 1859188
  400    36525    +0.41568 / 0.917556 / +4.79255 @ 1883442    +0.00062145 / 0.455497 / -1.44497 @ 1895594    -10.477 / 10.5924 / -16.3657 @ 1889861
  500    36524    +0.67248 / 1.05052 / +5.70308 @ 1921993    -0.001879 / 0.446425 / -1.33387 @ 1916112    -10.47 / 10.5883 / -16.478 @ 1930416
  600    36524    +0.31797 / 0.913844 / +4.64568 @ 1957594    +0.0018465 / 0.447255 / -1.45201 @ 1969745    -10.478 / 10.5935 / -16.0883 @ 1961089
  700    36524    +0.045443 / 0.816464 / +3.89788 @ 1987214    +7.5238e-05 / 0.426356 / -1.25446 @ 1993191    -10.482 / 10.5982 / -16.4107 @ 2012561
  800    36525    +0.1228 / 0.845507 / +4.56104 @ 2038107    -0.00078737 / 0.420744 / +1.23006 @ 2044919    -10.479 / 10.5938 / -16.6762 @ 2025347
  900    36524    -0.3371 / 0.893219 / -4.41433 @ 2077841    +0.001268 / 0.411135 / -1.33758 @ 2067341    -10.492 / 10.6103 / -16.1787 @ 2063008
 1000    36524    -0.61461 / 0.989053 / -4.40433 @ 2118372    -0.00019251 / 0.377942 / +1.42558 @ 2101725    -10.488 / 10.6006 / -16.2098 @ 2118374
 1100    36524    -0.65013 / 1.03422 / -4.87561 @ 2149892    +0.00066239 / 0.384111 / -1.23817 @ 2149687    -10.489 / 10.6061 / -16.149 @ 2131160
 1200    36525    -0.79421 / 1.15041 / -5.15237 @ 2189022    -0.0014423 / 0.353981 / -1.13077 @ 2173565    -10.501 / 10.6164 / -16.2336 @ 2164525
 1300    36524    -0.64182 / 1.015 / -4.79016 @ 2199493    +0.001648 / 0.360759 / -1.25675 @ 2216383    -10.494 / 10.6114 / -16.6671 @ 2229168
 1400    36524    -0.38452 / 0.868462 / -4.85702 @ 2250964    -0.00070935 / 0.367892 / +1.33115 @ 2244181    -10.503 / 10.6163 / -16.0536 @ 2263753
 1500    36524    -0.30021 / 0.851413 / +4.49778 @ 2303869    -0.0012045 / 0.357992 / +1.27005 @ 2298551    -10.506 / 10.6208 / -15.9097 @ 2283947
 1600    36525    -0.14712 / 0.782165 / +3.89311 @ 2338891    +0.0018195 / 0.375822 / -1.36335 @ 2319355    -10.5 / 10.6099 / -16.6138 @ 2334980
 1700    36524    +0.082698 / 0.767742 / +3.97866 @ 2355176    -0.001676 / 0.379265 / -1.23595 @ 2353507    -10.519 / 10.6364 / -16.6264 @ 2358684
 1800    36524    -0.025239 / 0.77114 / -4.10675 @ 2392842    +0.00029177 / 0.375316 / -1.34825 @ 2393891    -10.512 / 10.6232 / -16.8299 @ 2406646
 1900    36524    -0.077807 / 0.781896 / +4.7632 @ 2445747    -0.00031715 / 0.376527 / +1.3135 @ 2448001    -10.507 / 10.6202 / -16.3826 @ 2423327
 2000    36525    -0.17636 / 0.80259 / +4.40973 @ 2458918    -0.00084098 / 0.371738 / +1.38208 @ 2484875    -10.53 / 10.6455 / -16.3415 @ 2487767
 2100    36524    -0.40861 / 0.898532 / -4.30296 @ 2498269    +0.00047677 / 0.349712 / +1.40139 @ 2522152    -10.52 / 10.6368 / -16.2047 @ 2505494
 2200    36524    -0.316 / 0.83356 / -3.9493 @ 2538799    -0.00054604 / 0.351838 / -1.14245 @ 2536347    -10.519 / 10.6309 / -16.5211 @ 2549333
 2300    36524    -0.34429 / 0.878029 / -4.98893 @ 2570349    +0.0015186 / 0.321923 / -1.27696 @ 2591126    -10.534 / 10.6517 / -16.5745 @ 2562504
 2400    36525    -0.36691 / 0.866407 / -4.16205 @ 2619920    -0.00080344 / 0.296789 / +1.0819 @ 2625480    -10.528 / 10.6418 / -16.4998 @ 2600805
 2500    36524    -0.16586 / 0.797953 / +4.21506 @ 2636425    +0.00086367 / 0.283189 / +1.24032 @ 2662354    -10.536 / 10.6536 / -15.7931 @ 2660914
 2600    36524    +0.019288 / 0.76879 / -4.20806 @ 2671392    -0.000224 / 0.249013 / +1.16291 @ 2675140    -10.536 / 10.6466 / -16.3458 @ 2682973
 2700    36524    +0.30647 / 0.838557 / +4.68495 @ 2724326    -0.00045191 / 0.245611 / +1.01778 @ 2723718    -10.535 / 10.6524 / -16.3875 @ 2739983
 2800    36525    +0.50057 / 0.955415 / +4.45073 @ 2759348    +0.0014294 / 0.240885 / +0.959753 @ 2774748    -10.55 / 10.6669 / -16.3992 @ 2779111
 2900    36524    +1.2218 / 1.46138 / +5.26585 @ 2813904    -0.0010613 / 0.256658 / +1.01911 @ 2809772    -10.541 / 10.6526 / -16.4251 @ 2804626
 3000      365    +1.5345 / 1.73438 / +3.74702 @ 2816985    -0.0062361 / 0.197999 / -0.580089 @ 2816996    -10.553 / 10.6311 / -13.6798 @ 2816861

Candidate    λ ″    β ″    km
  all  1826578    -0.00013899 / 0.145356 / -1.06471 @ 1588416    -2.1987e-05 / 0.0690533 / +0.541852 @ 1319318    -4.1998e-05 / 0.187467 / +1.1016 @ 2303901
-2000    36525    -0.023818 / 0.159628 / +0.724722 @ 1012331    -0.00035252 / 0.0831887 / +0.468891 @ 1016024    +0.00039329 / 0.193612 / +0.946347 @ 991917
-1900    36524    +0.0271 / 0.166228 / -0.940166 @ 1056996    +0.000404 / 0.0786199 / +0.425258 @ 1033550    +0.0054171 / 0.198479 / +0.926238 @ 1046696
-1800    36524    -0.033316 / 0.160192 / -0.91667 @ 1074879    -0.00051366 / 0.0751156 / -0.454586 @ 1096123    -0.0041762 / 0.197945 / +1.06324 @ 1092844
-1700    36524    +0.01961 / 0.147391 / -0.795509 @ 1120647    -0.00013797 / 0.0755665 / -0.401005 @ 1114033    +0.003397 / 0.190573 / +1.03093 @ 1108060
-1600    36525    +0.010975 / 0.151126 / +0.932042 @ 1155644    -2.7724e-05 / 0.0723386 / -0.402045 @ 1172728    +0.0026328 / 0.192546 / +0.940047 @ 1138728
-1500    36524    -6.2928e-05 / 0.14799 / -0.897061 @ 1207471    +0.00076959 / 0.0695795 / +0.451558 @ 1193503    -0.0050128 / 0.190877 / +0.939826 @ 1183444
-1400    36524    -0.022529 / 0.159103 / +0.983442 @ 1236736    -0.00026144 / 0.0737893 / +0.458837 @ 1245167    +0.0051965 / 0.194525 / +1.06162 @ 1234067
-1300    36524    -0.0091864 / 0.150113 / -0.935575 @ 1282315    -0.0001054 / 0.0700901 / +0.475528 @ 1262693    -0.0018208 / 0.189909 / -0.882132 @ 1263045
-1200    36525    +0.025464 / 0.141412 / -1.05004 @ 1293995    -0.0003265 / 0.0698165 / -0.408961 @ 1314164    -0.0030589 / 0.186602 / +1.01545 @ 1311880
-1100    36524    -0.004552 / 0.152827 / +0.857373 @ 1339708    +0.00028247 / 0.0779115 / +0.541852 @ 1319318    +0.0057576 / 0.193061 / +1.04964 @ 1346903
-1000    36524    +0.0014741 / 0.149015 / -0.846255 @ 1371808    +0.00032682 / 0.0707054 / +0.442755 @ 1379827    -0.0052401 / 0.192768 / +0.972534 @ 1387264
 -900    36524    +0.004247 / 0.142563 / -0.924921 @ 1397766    -0.00046072 / 0.0712085 / +0.472167 @ 1422645    +0.001599 / 0.187882 / -0.915343 @ 1400219
 -800    36525    -0.0069976 / 0.147555 / +0.927051 @ 1450256    -1.4826e-05 / 0.072741 / +0.383868 @ 1453978    +0.0026076 / 0.186595 / +0.899767 @ 1450674
 -700    36524    -0.036042 / 0.15479 / -0.955041 @ 1500710    +0.00017695 / 0.0698979 / +0.466455 @ 1471503    -0.0064479 / 0.196645 / -0.919534 @ 1478032
 -600    36524    +0.015 / 0.139139 / +0.828281 @ 1513883    -0.00029251 / 0.0699071 / -0.476639 @ 1530771    +0.0045772 / 0.186213 / +0.990933 @ 1503408
 -500    36524    +0.030301 / 0.147577 / +0.930011 @ 1553421    +0.00031094 / 0.0707907 / +0.404993 @ 1540664    -0.0014027 / 0.188283 / +0.952096 @ 1574636
 -400    36525    +0.00036411 / 0.158195 / -1.06471 @ 1588416    -0.00031034 / 0.0690062 / +0.385307 @ 1587618    -0.0042593 / 0.200452 / -1.03859 @ 1587237
 -300    36524    +0.0011191 / 0.149232 / -0.804414 @ 1634155    -0.0003719 / 0.0694261 / -0.397836 @ 1611892    +0.0057688 / 0.188635 / +0.841511 @ 1626107
 -200    36524    -0.022546 / 0.156316 / -0.901315 @ 1654930    -0.00032278 / 0.0676513 / +0.4918 @ 1683120    -0.0044044 / 0.194793 / +0.870203 @ 1680886
 -100    36524    -0.00849 / 0.147379 / -1.0478 @ 1714422    +0.00011612 / 0.0680763 / +0.465853 @ 1700617    -0.00061948 / 0.190516 / +0.97969 @ 1715859
    0    36525    -0.0081189 / 0.143672 / -0.790536 @ 1729082    +0.00020308 / 0.0678715 / +0.427583 @ 1757271    +0.0036286 / 0.186652 / -0.804874 @ 1737713
  100    36524    +0.022945 / 0.140934 / +0.756224 @ 1760135    +0.00051661 / 0.0671227 / -0.386509 @ 1783805    -0.0068269 / 0.185396 / +0.896281 @ 1793672
  200    36524    +0.023968 / 0.144756 / -0.885695 @ 1812656    -0.00047511 / 0.0659063 / +0.446293 @ 1817780    +0.0036504 / 0.187325 / -0.892294 @ 1801516
  300    36524    -0.010775 / 0.144802 / +0.905804 @ 1834670    +0.00031126 / 0.0658208 / +0.456162 @ 1860598    -0.00061481 / 0.187043 / +0.969451 @ 1848451
  400    36525    -0.0035969 / 0.1417 / +0.978606 @ 1878509    -0.00031542 / 0.065509 / +0.426722 @ 1886940    -0.0048418 / 0.185035 / +0.991634 @ 1883473
  500    36524    -0.031388 / 0.143639 / -0.815682 @ 1931030    -0.00012207 / 0.0666678 / +0.465304 @ 1934750    +0.0052894 / 0.186196 / +0.85284 @ 1919679
  600    36524    -0.0052976 / 0.140127 / -0.742928 @ 1945248    +0.00018114 / 0.0663454 / -0.408622 @ 1951199    -0.0044671 / 0.183908 / -0.9038 @ 1941534
  700    36524    +0.019996 / 0.140561 / +0.761379 @ 1980050    +0.00032245 / 0.0669126 / -0.39758 @ 1986221    -0.0013364 / 0.182013 / +0.913399 @ 1981043
  800    36525    +0.027399 / 0.14566 / -0.924269 @ 2048989    -0.00013019 / 0.0658981 / +0.399635 @ 2020580    +0.0034894 / 0.185572 / +0.84848 @ 2036671
  900    36524    -0.012823 / 0.14175 / -1.06083 @ 2077841    -0.00032019 / 0.064509 / +0.399315 @ 2064419    -0.0061715 / 0.18428 / -0.772805 @ 2066701
 1000    36524    -0.003975 / 0.130576 / +0.784479 @ 2112642    +0.00020573 / 0.0650876 / +0.422697 @ 2121044    +0.0018192 / 0.179666 / +0.941264 @ 2111206
 1100    36524    -0.00552 / 0.147975 / +0.801645 @ 2141463    -0.00022659 / 0.0662711 / +0.42644 @ 2138570    +0.001363 / 0.188986 / +0.895703 @ 2136286
 1200    36525    -0.026604 / 0.146423 / -0.771279 @ 2164111    -0.00035317 / 0.065064 / -0.345845 @ 2186736    -0.0057507 / 0.189196 / +1.00153 @ 2162678
 1300    36524    +0.015937 / 0.137046 / +0.755355 @ 2222805    +0.00023069 / 0.0671982 / -0.391941 @ 2216383    +0.0043689 / 0.181801 / -0.774467 @ 2196826
 1400    36524    +0.016404 / 0.142914 / +0.820026 @ 2234518    -8.3792e-05 / 0.0655245 / +0.407499 @ 2255733    -0.0017362 / 0.18658 / -0.86773 @ 2256966
 1500    36524    +0.021102 / 0.138728 / +0.888378 @ 2303897    -0.00011381 / 0.066202 / +0.496573 @ 2281026    -0.0033825 / 0.184755 / +1.1016 @ 2303901
 1600    36525    -0.030605 / 0.13246 / +0.657622 @ 2322195    +0.00017321 / 0.0677586 / +0.39994 @ 2337680    +0.0054605 / 0.178245 / +0.784633 @ 2317072
 1700    36524    -0.010203 / 0.144442 / -0.717714 @ 2371466    +0.00054194 / 0.0681811 / +0.417526 @ 2372703    -0.005097 / 0.186054 / +0.933198 @ 2366498
 1800    36524    +0.016805 / 0.140779 / +0.805595 @ 2407641    -0.00059689 / 0.0675045 / -0.393049 @ 2406678    +0.00072046 / 0.182136 / +0.952702 @ 2379285
 1900    36524    -0.0092404 / 0.134905 / -0.770156 @ 2417972    +0.0003937 / 0.0699705 / +0.440885 @ 2441007    +0.0039261 / 0.179428 / +0.799549 @ 2436493
 2000    36525    +0.015384 / 0.132649 / +0.659198 @ 2458918    -0.00062498 / 0.0671141 / +0.414411 @ 2484846    -0.0062284 / 0.180993 / +0.805055 @ 2486719
 2100    36524    -0.011975 / 0.138058 / -0.883294 @ 2498268    -0.00016818 / 0.0696481 / +0.376832 @ 2515159    +0.005212 / 0.183716 / +0.90284 @ 2507721
 2200    36524    +0.014863 / 0.1355 / +0.759674 @ 2544365    +0.00072974 / 0.0674561 / -0.36311 @ 2549133    +0.0007637 / 0.178819 / +0.767368 @ 2548084
 2300    36524    -0.019922 / 0.136988 / -0.861383 @ 2567649    -0.00027171 / 0.0671951 / -0.40171 @ 2579801    -0.004541 / 0.182456 / +0.954382 @ 2583105
 2400    36525    +0.0064027 / 0.136643 / -0.826936 @ 2619920    +5.2103e-05 / 0.0660694 / +0.359261 @ 2602010    +0.007139 / 0.184201 / -0.813634 @ 2617253
 2500    36524    +0.0020238 / 0.13632 / +0.736149 @ 2654945    -3.3399e-05 / 0.0641275 / +0.379955 @ 2662354    -0.0035753 / 0.180995 / -0.79768 @ 2643418
 2600    36524    -0.0061953 / 0.139951 / -0.952464 @ 2706443    -0.0002468 / 0.0632988 / +0.502769 @ 2701482    -0.00017341 / 0.183302 / -0.860568 @ 2677393
 2700    36524    +0.0087125 / 0.13757 / +0.845306 @ 2724325    -0.00054246 / 0.06563 / +0.510146 @ 2718979    +0.0063181 / 0.183557 / +0.988795 @ 2724328
 2800    36525    -0.0088596 / 0.142862 / -0.719164 @ 2752513    +0.00045317 / 0.0693534 / -0.379598 @ 2752954    -0.0052296 / 0.181137 / +0.806276 @ 2772906
 2900    36524    +0.016686 / 0.165656 / +1.01891 @ 2813904    +0.00046941 / 0.070406 / +0.371098 @ 2812835    +0.0042169 / 0.197926 / +0.901066 @ 2802142
 3000      365    +0.1406 / 0.289242 / +0.848237 @ 2817152    -0.014773 / 0.0807732 / +0.218118 @ 2817078    -0.039814 / 0.27453 / -0.888493 @ 2816956

Fallback    λ ″    β ″    km
  all  1826578    -0.00017953 / 0.239964 / +1.70693 @ 1834670    -1.4548e-05 / 0.0992909 / +0.707124 @ 1683120    -4.3024e-05 / 0.302851 / +1.8265 @ 2303901
-2000    36525    -0.026909 / 0.255651 / +1.19965 @ 1012302    -8.4519e-05 / 0.109955 / +0.610994 @ 1016025    +0.00041226 / 0.31803 / +1.70552 @ 1019307
-1900    36524    +0.03067 / 0.270491 / -1.50052 @ 1056969    +0.00034762 / 0.107571 / +0.572873 @ 1033550    +0.0054539 / 0.32534 / +1.72458 @ 1046696
-1800    36524    -0.036146 / 0.252345 / -1.55378 @ 1074880    -0.00066568 / 0.103514 / -0.584263 @ 1093838    -0.0041933 / 0.31496 / +1.62505 @ 1099429
-1700    36524    +0.02008 / 0.246988 / +1.1562 @ 1132994    +0.00011956 / 0.104978 / -0.514401 @ 1107009    +0.0033737 / 0.31343 / +1.68613 @ 1108060
-1600    36525    +0.0098836 / 0.246688 / +1.25327 @ 1170885    -0.00017734 / 0.101271 / -0.57335 @ 1172728    +0.0026516 / 0.311979 / +1.75016 @ 1170657
-1500    36524    -0.0010096 / 0.242046 / -1.35714 @ 1177852    +0.00077042 / 0.100168 / -0.562125 @ 1203396    -0.0050531 / 0.308715 / +1.66505 @ 1179288
-1400    36524    -0.021098 / 0.25128 / +1.6243 @ 1236736    -0.00011086 / 0.102167 / +0.592981 @ 1245167    +0.0052647 / 0.314326 / +1.60952 @ 1220896
-1300    36524    -0.013286 / 0.242224 / -1.40249 @ 1282286    -0.0003235 / 0.100271 / +0.601369 @ 1262693    -0.0019101 / 0.308253 / +1.52193 @ 1250516
-1200    36525    +0.030871 / 0.24309 / -1.65282 @ 1293995    -0.00016298 / 0.102216 / +0.545582 @ 1301821    -0.0030793 / 0.308679 / -1.64991 @ 1293997
-1100    36524    -0.0093983 / 0.246828 / +1.18357 @ 1324665    +0.00026286 / 0.105191 / +0.698619 @ 1319318    +0.0059083 / 0.30994 / +1.61961 @ 1324667
-1000    36524    +0.0072724 / 0.242859 / -1.32609 @ 1391564    +0.00014695 / 0.103267 / -0.583276 @ 1370790    -0.0053529 / 0.311986 / +1.57249 @ 1391619
 -900    36524    -0.0019599 / 0.245745 / -1.56438 @ 1397766    -0.00021112 / 0.101525 / -0.527863 @ 1407216    +0.0016047 / 0.30945 / +1.5345 @ 1394897
 -800    36525    -8.476e-05 / 0.240138 / -1.21027 @ 1441218    -0.00021125 / 0.104191 / -0.495426 @ 1446783    +0.0027055 / 0.305408 / +1.6497 @ 1439734
 -700    36524    -0.04089 / 0.251542 / -1.47395 @ 1500710    +0.00014612 / 0.101649 / +0.604246 @ 1479300    -0.0065612 / 0.314332 / -1.3842 @ 1471476
 -600    36524    +0.018787 / 0.236264 / -1.45811 @ 1512446    -4.3837e-05 / 0.102251 / +0.648819 @ 1523138    +0.0045819 / 0.30885 / +1.63431 @ 1528488
 -500    36524    +0.027865 / 0.236791 / +1.33515 @ 1553421    +2.9275e-05 / 0.101153 / -0.601728 @ 1574610    -0.0013092 / 0.30702 / +1.46653 @ 1554879
 -400    36525    +0.0020948 / 0.251936 / -1.53325 @ 1575245    -0.000179 / 0.101649 / -0.555295 @ 1579984    -0.0043545 / 0.317104 / +1.6464 @ 1595439
 -300    36524    +0.0034127 / 0.241894 / -1.41156 @ 1633302    -0.00020987 / 0.10076 / -0.503571 @ 1611892    +0.0057657 / 0.307096 / +1.57887 @ 1626107
 -200    36524    -0.026439 / 0.25097 / +1.4971 @ 1657192    -0.00063448 / 0.0990218 / +0.707124 @ 1683120    -0.0042964 / 0.314095 / -1.47092 @ 1657161
 -100    36524    -0.0034053 / 0.252725 / -1.57804 @ 1714422    +0.0003755 / 0.099943 / +0.586039 @ 1709461    -0.00072861 / 0.310675 / +1.54846 @ 1715859
    0    36525    -0.014055 / 0.241721 / -1.33284 @ 1737838    +0.00017742 / 0.0981593 / +0.533539 @ 1739745    +0.0036648 / 0.308709 / +1.37265 @ 1755421
  100    36524    +0.029342 / 0.248439 / +1.29932 @ 1778844    +0.00030944 / 0.0994075 / -0.583938 @ 1783805    -0.0067805 / 0.310108 / +1.48899 @ 1768592
  200    36524    +0.0154 / 0.241768 / +1.31902 @ 1819628    -0.00021222 / 0.0964053 / -0.575708 @ 1808743    +0.0035676 / 0.305132 / +1.57081 @ 1807891
  300    36524    -0.0042673 / 0.252984 / +1.70693 @ 1834670    +0.00014646 / 0.0984357 / +0.61973 @ 1860599    -0.00057634 / 0.309001 / +1.68789 @ 1848451
  400    36525    -0.010034 / 0.242729 / +1.40975 @ 1878509    -0.00038274 / 0.0964451 / +0.602671 @ 1886940    -0.0048347 / 0.303823 / +1.60372 @ 1883474
  500    36524    -0.02605 / 0.229054 / +1.35583 @ 1908822    +6.1439e-05 / 0.0992083 / +0.560632 @ 1934750    +0.0052932 / 0.297441 / -1.39468 @ 1938227
  600    36524    -0.0096205 / 0.237855 / -1.19105 @ 1945248    -2.547e-05 / 0.0971349 / -0.575639 @ 1943787    -0.0044248 / 0.298753 / -1.38559 @ 1963344
  700    36524    +0.021694 / 0.231276 / +1.25341 @ 2009034    +0.0004406 / 0.0992351 / +0.584792 @ 1996114    -0.0014294 / 0.296639 / +1.33725 @ 1981044
  800    36525    +0.02887 / 0.228191 / +1.34956 @ 2038107    -8.0017e-05 / 0.0968216 / -0.482141 @ 2032319    +0.0035353 / 0.294594 / -1.54004 @ 2038105
  900    36524    -0.01487 / 0.2346 / -1.39596 @ 2060315    -0.00049498 / 0.0970266 / -0.568226 @ 2067342    -0.0061093 / 0.297556 / +1.4501 @ 2057474
 1000    36524    -0.00071696 / 0.221443 / +1.34247 @ 2112642    +0.00045389 / 0.0966976 / +0.5921 @ 2103547    +0.0016735 / 0.291863 / +1.57239 @ 2111206
 1100    36524    -0.011033 / 0.240306 / -1.19188 @ 2149893    -0.00036476 / 0.0961892 / -0.549975 @ 2128706    +0.0014287 / 0.299827 / +1.45469 @ 2126422
 1200    36525    -0.018818 / 0.241905 / -1.21172 @ 2169873    -0.00040012 / 0.0969709 / -0.542672 @ 2172545    -0.0056409 / 0.301508 / +1.54265 @ 2175848
 1300    36524    +0.0091047 / 0.235352 / -1.15188 @ 2199492    +0.00047656 / 0.0977357 / +0.605848 @ 2199934    +0.0041804 / 0.296978 / +1.42358 @ 2196652
 1400    36524    +0.023586 / 0.236816 / -1.22229 @ 2267442    -0.00036219 / 0.0965302 / +0.528992 @ 2263529    -0.0016062 / 0.299062 / +1.43212 @ 2243798
 1500    36524    +0.014242 / 0.231876 / +1.46092 @ 2303897    -2.9942e-05 / 0.0964181 / +0.687489 @ 2281026    -0.0033174 / 0.296442 / +1.8265 @ 2303901
 1600    36525    -0.023541 / 0.230591 / -1.21356 @ 2335774    +0.00033584 / 0.0983869 / +0.549767 @ 2307367    +0.005317 / 0.292259 / +1.47116 @ 2335830
 1700    36524    -0.01473 / 0.235141 / -1.23475 @ 2377000    +0.00021013 / 0.0965664 / +0.540911 @ 2355206    -0.0050649 / 0.293352 / +1.70084 @ 2366498
 1800    36524    +0.018704 / 0.23924 / -1.1522 @ 2394526    -0.0003745 / 0.0974316 / -0.631355 @ 2406678    +0.00078909 / 0.29398 / +1.35804 @ 2379669
 1900    36524    -0.011483 / 0.230443 / -1.07233 @ 2429684    +0.0004246 / 0.0983868 / +0.530709 @ 2441007    +0.0038382 / 0.292286 / +1.46714 @ 2427862
 2000    36525    +0.015428 / 0.227198 / +1.3999 @ 2458918    -0.00088723 / 0.0960273 / +0.567497 @ 2484846    -0.0062072 / 0.290928 / +1.27774 @ 2457482
 2100    36524    -0.011908 / 0.234891 / -1.40473 @ 2498268    +0.00014604 / 0.0982444 / -0.515298 @ 2504439    +0.0052289 / 0.2979 / +1.54977 @ 2499090
 2200    36524    +0.012376 / 0.220044 / -1.05466 @ 2530808    +0.00059229 / 0.0956065 / -0.521535 @ 2549133    +0.00071923 / 0.284702 / +1.27362 @ 2531633
 2300    36524    -0.017377 / 0.222898 / +1.19669 @ 2580599    -0.00036488 / 0.0964854 / -0.567188 @ 2579801    -0.0044864 / 0.287294 / +1.41655 @ 2570318
 2400    36525    +0.0033002 / 0.223247 / -1.34693 @ 2619920    +0.00030955 / 0.0948405 / +0.509591 @ 2620361    +0.0070961 / 0.288378 / -1.33869 @ 2625921
 2500    36524    +0.0054076 / 0.219985 / +1.15542 @ 2636425    -0.00024976 / 0.0939474 / -0.503846 @ 2642186    -0.003533 / 0.285109 / -1.2823 @ 2662352
 2600    36524    -0.0094516 / 0.224489 / -1.31134 @ 2706443    -0.00016993 / 0.0935854 / +0.693509 @ 2701482    -0.00016412 / 0.286124 / +1.32711 @ 2706803
 2700    36524    +0.011734 / 0.227525 / +1.49147 @ 2724325    -0.00044428 / 0.0945138 / +0.646735 @ 2718979    +0.006231 / 0.291296 / +1.77145 @ 2724328
 2800    36525    -0.010863 / 0.234477 / +1.11577 @ 2775603    +0.00024829 / 0.0973829 / -0.556354 @ 2752954    -0.0051645 / 0.29192 / +1.37985 @ 2778060
 2900    36524    +0.018221 / 0.267997 / +1.53056 @ 2813904    +0.00064736 / 0.0987696 / -0.512683 @ 2783621    +0.0042517 / 0.311206 / +1.5849 @ 2802142
 3000      365    +0.21226 / 0.400176 / +1.27157 @ 2817152    -0.0048291 / 0.0859242 / +0.210466 @ 2817078    -0.051049 / 0.361973 / -1.24764 @ 2816955
~~~

</details>

<details>
<summary>Events by era, including the phase kinds and individual seasons</summary>

~~~text
Principal phases    Today    Candidate    Fallback
  all   247415    -0.21137 / 4.32491 / -25.6288 @ 1334268.2159685    -0.00021718 / 0.282068 / +1.84729 @ 2077840.3260711    -0.00010065 / 0.483351 / -2.81936 @ 1236735.8744882
-2000    24737    +0.37619 / 5.62759 / +23.4413 @ 995839.8160883    -0.00075284 / 0.30682 / +1.54998 @ 1074878.7505018    +0.00048461 / 0.515283 / +2.64151 @ 1074878.7505018
-1500    24736    -3.8323 / 6.0792 / -25.6288 @ 1334268.2159685    +0.0038873 / 0.29376 / -1.71542 @ 1236735.8744882    +0.0043121 / 0.491608 / -2.81936 @ 1236735.8744882
-1000    24737    -0.050062 / 4.56044 / -18.5305 @ 1357619.1202173    +0.0076683 / 0.285424 / +1.56765 @ 1500709.3691859    +0.00626 / 0.485179 / +2.64018 @ 1397765.8712663
 -500    24736    +1.1112 / 4.20552 / +18.1252 @ 1577917.4162693    -0.0012947 / 0.295215 / +1.79966 @ 1714422.2948976    -0.0013994 / 0.493983 / +2.74983 @ 1714422.2948976
    0    24737    -2.506 / 4.26242 / -19.2289 @ 1899726.9727237    -0.010235 / 0.276869 / -1.6162 @ 1878509.2864508    -0.0076797 / 0.494098 / -2.77012 @ 1834671.019269
  500    24737    -1.3659 / 3.80257 / -17.8858 @ 1922347.5472458    +0.0010526 / 0.27658 / +1.84729 @ 2077840.3260711    +2.4425e-05 / 0.469807 / -2.35011 @ 1908822.1722447
 1000    24736    +2.1552 / 3.87383 / +16.8888 @ 2142689.7878473    +0.00046322 / 0.272519 / -1.35119 @ 2112642.359301    -0.0022458 / 0.475546 / -2.19926 @ 2112642.359301
 1500    24737    +0.71719 / 3.1688 / +14.3274 @ 2334402.2423887    +0.004931 / 0.26835 / -1.50088 @ 2303897.0088982    +0.0056823 / 0.46955 / -2.44867 @ 2303897.0088982
 2000    24736    +0.74938 / 3.15588 / -16.9288 @ 2458918.2422893    -0.0020907 / 0.262577 / +1.34475 @ 2567649.4676671    -0.00075879 / 0.456569 / -2.34661 @ 2458918.2422893
 2500    24786    +0.52993 / 3.50934 / -18.088 @ 2814289.2920829    -0.0057904 / 0.279635 / +1.61469 @ 2706443.1101082    -0.0056753 / 0.479316 / -2.4494 @ 2724324.0390434

0° phase    Today    Candidate    Fallback
  all    61854    -0.27169 / 4.59604 / +23.4413 @ 995839.8160883    +0.004128 / 0.301781 / +1.84729 @ 2077840.3260711    +0.0043572 / 0.504952 / +2.60069 @ 1056968.4106885
-2000     6184    +0.6113 / 6.00814 / +23.4413 @ 995839.8160883    -0.011936 / 0.327494 / +1.48082 @ 1092020.8934708    -0.066188 / 0.533704 / +2.60069 @ 1056968.4106885
-1500     6184    -3.6685 / 6.22259 / -20.4488 @ 1317664.0998478    -0.022473 / 0.31091 / +1.66803 @ 1282315.7110859    -0.034754 / 0.505318 / +2.31785 @ 1282286.2583741
-1000     6185    +0.0072214 / 4.86624 / -18.5305 @ 1357619.1202173    +0.023379 / 0.312268 / -1.50276 @ 1450256.4294151    +0.032952 / 0.514139 / +2.4081 @ 1414878.5970048
 -500     6184    +1.1043 / 4.44552 / +18.1252 @ 1577917.4162693    +0.029055 / 0.322199 / +1.73469 @ 1593539.0469126    +0.050193 / 0.505342 / +2.20887 @ 1592770.8285951
    0     6184    -2.5898 / 4.54593 / -16.5623 @ 1830315.4832446    -0.017439 / 0.300241 / -1.6162 @ 1878509.2864508    +0.00011585 / 0.524588 / -2.34973 @ 1878509.2864508
  500     6184    -1.5487 / 4.12947 / -16.7843 @ 1911436.0041532    -0.0080025 / 0.301883 / +1.84729 @ 2077840.3260711    +0.0018691 / 0.500206 / +2.22252 @ 2077840.3260711
 1000     6184    +1.9712 / 4.06926 / +16.8888 @ 2142689.7878473    +0.029668 / 0.286987 / -1.21888 @ 2171304.6508188    +0.058164 / 0.490306 / +1.94695 @ 2181581.4732048
 1500     6184    +0.52228 / 3.51159 / +14.3274 @ 2334402.2423887    +0.0069635 / 0.276975 / -1.50088 @ 2303897.0088982    +0.06051 / 0.492452 / -2.44867 @ 2303897.0088982
 2000     6184    +0.50609 / 3.45813 / +14.4039 @ 2614588.5838544    +0.020922 / 0.276756 / +1.30807 @ 2498267.3786367    +0.038855 / 0.479937 / +2.03893 @ 2499065.031008
 2500     6197    +0.3663 / 3.79751 / +14.2079 @ 2740595.6354986    -0.0088316 / 0.29754 / -1.44637 @ 2812827.6422296    -0.097934 / 0.50123 / -2.4494 @ 2724324.0390434

90° phase    Today    Candidate    Fallback
  all    61854    +0.36211 / 4.0793 / -25.6288 @ 1334268.2159685    +0.013073 / 0.257108 / +1.30969 @ 1744861.7364481    +0.012166 / 0.459925 / -2.04778 @ 2222399.4319429
-2000     6184    +1.0581 / 5.362 / +20.6654 @ 994518.543301    +0.018137 / 0.285556 / +1.15922 @ 1017287.3026619    +0.074796 / 0.503381 / +1.90671 @ 1017462.9404543
-1500     6184    -3.1944 / 5.4903 / -25.6288 @ 1334268.2159685    +0.041111 / 0.277116 / -1.00557 @ 1196566.3024185    +0.049367 / 0.479609 / +1.77279 @ 1228076.5269528
-1000     6184    +0.5481 / 4.42772 / -16.9568 @ 1437625.2047038    +0.0036513 / 0.250931 / +0.978309 @ 1363562.8964256    -0.012161 / 0.442059 / +1.49381 @ 1412140.6718807
 -500     6184    +1.6901 / 4.19856 / +17.4514 @ 1592010.4100963    -0.016472 / 0.260316 / -1.12497 @ 1675405.2237279    -0.036082 / 0.461558 / -1.74896 @ 1598360.332555
    0     6185    -1.9518 / 3.71152 / -16.7925 @ 1828816.748552    +0.016468 / 0.250316 / +1.30969 @ 1744861.7364481    +0.0073435 / 0.455946 / +1.61858 @ 1761339.7836353
  500     6184    -0.80711 / 3.34801 / -12.6671 @ 1961409.046995    +0.03264 / 0.248259 / +0.908354 @ 1914189.7168406    +0.019659 / 0.438303 / -1.56438 @ 1980307.9293703
 1000     6184    +2.6915 / 3.96875 / +12.6834 @ 2089866.5862719    -0.0058315 / 0.249044 / +0.9327 @ 2165288.6209866    -0.045699 / 0.467088 / -2.04778 @ 2222399.4319429
 1500     6184    +1.252 / 2.98841 / +13.802 @ 2298648.1969635    +0.023826 / 0.251899 / +1.03997 @ 2414024.8517935    -0.031903 / 0.44197 / -1.82064 @ 2293627.165889
 2000     6184    +1.2629 / 3.02923 / +12.3628 @ 2613650.5629516    -0.0045431 / 0.241043 / -1.02813 @ 2501641.3326622    -0.017661 / 0.437777 / +1.7154 @ 2563095.2171249
 2500     6197    +1.0707 / 3.38362 / +14.9277 @ 2689426.4969877    +0.021722 / 0.253212 / +1.01824 @ 2801730.4501206    +0.11378 / 0.467195 / +1.71239 @ 2813425.5683948

180° phase    Today    Candidate    Fallback
  all    61853    -0.69845 / 4.64111 / -21.8964 @ 1236735.8744882    +0.0057071 / 0.308088 / +1.79966 @ 1714422.2948976    +0.0057523 / 0.506623 / -2.81936 @ 1236735.8744882
-2000     6184    -0.66838 / 5.81121 / +19.4779 @ 991543.216207    +0.0015526 / 0.328071 / +1.54998 @ 1074878.7505018    -0.057556 / 0.528945 / +2.64151 @ 1074878.7505018
-1500     6184    -4.6679 / 6.75534 / -21.8964 @ 1236735.8744882    -0.016495 / 0.315278 / -1.71542 @ 1236735.8744882    -0.026345 / 0.512478 / -2.81936 @ 1236735.8744882
-1000     6184    -0.71008 / 4.77118 / -17.8787 @ 1357368.4171006    +0.030416 / 0.321211 / +1.56765 @ 1500709.3691859    +0.045672 / 0.525648 / +2.64018 @ 1397765.8712663
 -500     6184    +0.57266 / 4.33275 / +16.1473 @ 1589448.7479376    +0.031234 / 0.328818 / +1.79966 @ 1714422.2948976    +0.053025 / 0.520488 / +2.74983 @ 1714422.2948976
    0     6184    -2.9139 / 4.74877 / -19.2289 @ 1899726.9727237    -0.021865 / 0.300613 / -1.42961 @ 1834671.019269    -0.010522 / 0.522535 / -2.77012 @ 1834671.019269
  500     6185    -1.6934 / 4.23314 / -17.8858 @ 1922347.5472458    -0.013505 / 0.300438 / +1.46219 @ 2060698.1631989    -0.0083507 / 0.491796 / -2.35011 @ 1908822.1722447
 1000     6184    +1.8506 / 4.04361 / +14.8733 @ 2189599.0534963    +0.026474 / 0.297948 / -1.35119 @ 2112642.359301    +0.058758 / 0.488345 / -2.19926 @ 2112642.359301
 1500     6184    +0.46429 / 3.45453 / -13.2056 @ 2407446.4338033    +0.0064151 / 0.29291 / +1.26733 @ 2429653.4738163    +0.066992 / 0.4929 / +2.0891 @ 2376999.9789811
 2000     6184    +0.55427 / 3.39192 / -16.9288 @ 2458918.2422893    +0.023445 / 0.283403 / +1.34475 @ 2567649.4676671    +0.041871 / 0.47271 / -2.34661 @ 2458918.2422893
 2500     6196    +0.22578 / 3.7699 / -18.088 @ 2814289.2920829    -0.010565 / 0.308766 / +1.61469 @ 2706443.1101082    -0.1058 / 0.507199 / +2.25989 @ 2706443.1101082

270° phase    Today    Candidate    Fallback
  all    61854    -0.23747 / 3.93893 / -19.7396 @ 1139292.6418448    -0.023776 / 0.257206 / -1.21053 @ 2605573.5920458    -0.022678 / 0.459714 / -2.03087 @ 1116583.0647183
-2000     6185    +0.50372 / 5.29722 / -19.7396 @ 1139292.6418448    -0.010763 / 0.283073 / -1.10273 @ 1131761.0692967    +0.050879 / 0.49402 / -2.03087 @ 1116583.0647183
-1500     6184    -3.7983 / 5.77303 / -19.1981 @ 1316357.9185044    +0.013407 / 0.268925 / -1.0878 @ 1205912.4720095    +0.02898 / 0.467661 / +1.85982 @ 1249086.1536413
-1000     6184    -0.045499 / 4.14014 / -17.5757 @ 1448950.1912306    -0.026775 / 0.249422 / -0.886507 @ 1515983.5819784    -0.041427 / 0.453353 / -1.86431 @ 1537009.8446405
 -500     6184    +1.0778 / 3.81867 / +16.4275 @ 1580685.4255975    -0.048995 / 0.262505 / -1.08467 @ 1593058.966076    -0.072734 / 0.486582 / -1.80743 @ 1568961.9373638
    0     6184    -2.5686 / 3.96003 / -16.8499 @ 1833556.4053711    -0.018106 / 0.251906 / -1.01145 @ 1729696.331824    -0.027659 / 0.469482 / -1.74353 @ 1746470.0529349
  500     6184    -1.4144 / 3.41413 / -16.5694 @ 1934019.3811319    -0.0069189 / 0.250908 / +0.977037 @ 1991279.1106916    -0.013078 / 0.445749 / +1.7413 @ 2077685.1634567
 1000     6184    +2.1075 / 3.3713 / +14.9208 @ 2190138.0571352    -0.048458 / 0.2528 / -1.0494 @ 2150123.2398131    -0.080206 / 0.455549 / -1.6057 @ 2263402.8522909
 1500     6185    +0.63023 / 2.6401 / +11.4606 @ 2368030.3033761    -0.017477 / 0.249168 / -0.867893 @ 2364044.222133    -0.072857 / 0.44846 / -1.5718 @ 2409815.9785283
 2000     6184    +0.67424 / 2.68299 / +11.4132 @ 2597394.4130939    -0.048187 / 0.246523 / -1.21053 @ 2605573.5920458    -0.0661 / 0.434024 / -1.60352 @ 2555372.2054989
 2500     6196    +0.45689 / 3.0298 / +15.4044 @ 2648866.2243579    -0.025491 / 0.254562 / -0.933092 @ 2722958.1061534    +0.067248 / 0.438432 / +1.9842 @ 2797199.0211981

Odd octants    Today    Candidate    Fallback
  all   247415    -0.02449 / 4.33075 / +22.8404 @ 995835.7438878    -1.4643e-05 / 0.286887 / +1.56897 @ 1654929.8086193    +2.441e-05 / 0.464159 / +2.55987 @ 1654929.8086193
-2000    24736    +0.72 / 5.65629 / +22.8404 @ 995835.7438878    -0.00075621 / 0.30883 / +1.54859 @ 1056994.6467626    -0.0010568 / 0.492988 / +2.41045 @ 1056994.6467626
-1500    24737    -3.4953 / 5.88721 / -22.7713 @ 1334249.6115588    +0.0034991 / 0.294276 / -1.30524 @ 1239189.9333256    +0.0035895 / 0.480187 / +2.10341 @ 1291511.8074269
-1000    24737    +0.20949 / 4.57334 / +18.0477 @ 1480499.8021974    +0.008027 / 0.28818 / -1.53373 @ 1432762.708651    +0.0067543 / 0.480587 / +2.27677 @ 1356538.2343185
 -500    24736    +1.338 / 4.29889 / +17.8293 @ 1592383.5325162    -0.00067222 / 0.298386 / +1.56897 @ 1654929.8086193    -0.00045867 / 0.483736 / +2.55987 @ 1654929.8086193
    0    24737    -2.3311 / 4.19756 / -16.0077 @ 1816336.3893291    -0.010037 / 0.285046 / -1.39307 @ 1836741.04431    -0.0072422 / 0.477937 / +2.37904 @ 1737836.9869955
  500    24736    -1.226 / 3.80559 / -18.606 @ 1923384.740061    +0.00097386 / 0.282968 / -1.38571 @ 2066674.9756198    +0.00017869 / 0.447323 / -1.95264 @ 1997299.3296177
 1000    24737    +2.2467 / 3.97824 / +14.6285 @ 2116152.3246064    +0.0010855 / 0.279392 / -1.43217 @ 2234518.0819013    -0.00089284 / 0.451348 / +1.88929 @ 2164110.9235292
 1500    24736    +0.79054 / 3.2415 / +14.2497 @ 2282225.493702    +0.0049229 / 0.274068 / -1.35164 @ 2451124.9306379    +0.0069781 / 0.448427 / +1.99596 @ 2335772.3268963
 2000    24737    +0.85602 / 3.24686 / +14.5096 @ 2625333.5659573    -0.0012965 / 0.268248 / +1.25586 @ 2616865.4322973    +0.00047612 / 0.430037 / -2.01048 @ 2570546.6012897
 2500    24786    +0.64547 / 3.54112 / +14.3521 @ 2665893.8502416    -0.0058814 / 0.287289 / -1.40658 @ 2816958.5550501    -0.0080658 / 0.444566 / -1.97123 @ 2816766.387146

45° phase    Today    Candidate    Fallback
  all    61854    -0.35704 / 4.30079 / +22.2199 @ 995814.3028948    -0.010351 / 0.286382 / +1.32984 @ 2371466.1076128    -0.032037 / 0.458787 / -2.31169 @ 1745093.0314417
-2000     6184    +0.21474 / 5.72624 / +22.2199 @ 995814.3028948    -0.01098 / 0.30383 / +1.20607 @ 1074748.687319    +0.0054083 / 0.491272 / -1.79673 @ 1036596.3374707
-1500     6184    -4.0289 / 6.1786 / -19.9876 @ 1334323.6521715    -0.023948 / 0.294927 / -1.10199 @ 1259994.1617237    -0.072914 / 0.477013 / -1.74211 @ 1213631.560551
-1000     6185    -0.34368 / 4.52433 / +18.0477 @ 1480499.8021974    -0.017926 / 0.283963 / +1.29006 @ 1495175.5427436    -0.10538 / 0.460834 / -1.66611 @ 1399201.2889753
 -500     6184    +0.85918 / 4.07152 / +15.2344 @ 1577920.6380147    -0.0067926 / 0.287711 / -1.05655 @ 1565192.8345952    -0.098988 / 0.46048 / -1.79959 @ 1565163.3858258
    0     6184    -2.7763 / 4.34682 / -15.073 @ 1893101.1028381    -0.00077106 / 0.280918 / +1.11764 @ 1841480.696807    -0.061379 / 0.47553 / -2.31169 @ 1745093.0314417
  500     6184    -1.5746 / 3.79768 / -14.9543 @ 1968463.166153    -0.0061187 / 0.286981 / -1.15465 @ 2061365.4619505    -0.010231 / 0.440845 / -1.8342 @ 1982667.0382595
 1000     6184    +1.9847 / 3.69525 / +13.3523 @ 2179311.4105266    -0.031387 / 0.295289 / +1.21943 @ 2262262.376609    +0.012147 / 0.452996 / -1.7697 @ 2266160.7899251
 1500     6184    +0.64582 / 3.04502 / +14.2497 @ 2282225.493702    -0.017223 / 0.272862 / +1.32984 @ 2371466.1076128    +0.022574 / 0.446301 / -1.8293 @ 2407641.3284069
 2000     6184    +0.77533 / 3.07525 / +11.8271 @ 2573987.5530089    +0.010657 / 0.271286 / +1.25586 @ 2616865.4322973    +0.0033946 / 0.432265 / -1.83401 @ 2621354.2769302
 2500     6197    +0.67112 / 3.35698 / +12.7347 @ 2677758.0449823    +0.00095503 / 0.284467 / -1.22768 @ 2812830.843753    -0.015024 / 0.44706 / +1.56733 @ 2746179.82871

135° phase    Today    Candidate    Fallback
  all    61854    +0.67716 / 4.42744 / -20.8781 @ 1334242.3960903    -0.0088089 / 0.287719 / +1.43693 @ 1087691.6531076    +0.010741 / 0.473674 / +2.37904 @ 1737836.9869955
-2000     6184    +1.5637 / 5.58306 / +19.6391 @ 994876.473728    -0.014938 / 0.313201 / +1.43693 @ 1087691.6531076    -0.036096 / 0.519151 / +2.20307 @ 1074904.9933985
-1500     6184    -2.5723 / 5.28253 / -20.8781 @ 1334242.3960903    +0.0082019 / 0.27977 / +1.18263 @ 1178675.5428822    +0.052245 / 0.496259 / +2.10341 @ 1291511.8074269
-1000     6184    +1.103 / 4.66443 / +17.6361 @ 1480389.0579336    +0.011949 / 0.295744 / +1.32578 @ 1362384.9755571    +0.094967 / 0.503648 / +2.27677 @ 1356538.2343185
 -500     6184    +2.1962 / 4.72093 / +17.5557 @ 1592781.9242607    -0.015931 / 0.31994 / +1.41488 @ 1572790.5297075    +0.077956 / 0.490523 / +2.14716 @ 1666609.2331503
    0     6185    -1.5312 / 3.95779 / -15.2289 @ 1899753.1271425    -0.037991 / 0.278157 / +1.37916 @ 1776610.7060508    +0.026672 / 0.447727 / +2.37904 @ 1737836.9869955
  500     6184    -0.49497 / 3.85136 / -15.4108 @ 1934746.8812984    -0.010278 / 0.284213 / +1.2118 @ 2054582.0327359    -0.012944 / 0.453022 / -1.78302 @ 1982556.5175663
 1000     6184    +2.8725 / 4.52402 / +14.6285 @ 2116152.3246064    +0.015639 / 0.270892 / +1.3448 @ 2164110.9235292    -0.036691 / 0.470922 / +1.88929 @ 2164110.9235292
 1500     6184    +1.3288 / 3.6705 / +12.9312 @ 2339344.5510394    +0.011549 / 0.271444 / +1.29717 @ 2390994.5721634    -0.024807 / 0.463328 / +1.99596 @ 2335772.3268963
 2000     6184    +1.3042 / 3.62032 / +13.1641 @ 2504479.7490851    -0.028742 / 0.268105 / +1.17161 @ 2584567.370831    -0.016838 / 0.437407 / +1.55011 @ 2517001.5834917
 2500     6197    +1.0013 / 3.92035 / +14.3521 @ 2665893.8502416    -0.027502 / 0.290749 / -1.25388 @ 2817150.3889824    -0.016994 / 0.447448 / -1.97123 @ 2816766.387146

225° phase    Today    Candidate    Fallback
  all    61853    -1.0269 / 4.34332 / -22.7713 @ 1334249.6115588    +0.009028 / 0.286324 / -1.53373 @ 1432762.708651    -0.010888 / 0.462376 / -2.19136 @ 1170885.4628427
-2000     6184    -1.0686 / 5.50247 / +19.0771 @ 991458.1986125    +0.023908 / 0.313158 / -1.33966 @ 1028784.4170307    +0.039681 / 0.476518 / -2.19136 @ 1170885.4628427
-1500     6184    -5.131 / 6.79622 / -22.7713 @ 1334249.6115588    +0.0028413 / 0.305345 / -1.30524 @ 1239189.9333256    -0.039163 / 0.476626 / -1.88096 @ 1335193.6120231
-1000     6184    -1.1733 / 4.48571 / +17.4426 @ 1486243.2667863    +0.0048436 / 0.282427 / -1.53373 @ 1432762.708651    -0.07444 / 0.473208 / -2.13668 @ 1513883.2736672
 -500     6184    +0.1376 / 3.82004 / +16.2581 @ 1585732.038745    +0.014451 / 0.284894 / -1.50868 @ 1697947.3853973    -0.078675 / 0.493666 / -1.92468 @ 1623412.1908056
    0     6184    -3.3478 / 4.65021 / -16.0077 @ 1816336.3893291    +0.013253 / 0.299679 / -1.39307 @ 1836741.04431    -0.051944 / 0.507435 / -1.91203 @ 1836741.04431
  500     6184    -2.0822 / 3.95445 / -18.606 @ 1923384.740061    +0.0049143 / 0.275257 / +1.21443 @ 1950316.1574721    +0.0013804 / 0.444293 / -1.95264 @ 1997299.3296177
 1000     6185    +1.5587 / 3.4566 / +13.1983 @ 2203393.5968878    -0.016914 / 0.274957 / -1.43217 @ 2234518.0819013    +0.035064 / 0.437349 / -1.8104 @ 2118019.8701514
 1500     6184    +0.20893 / 2.92501 / -12.0109 @ 2447168.7044576    -0.0034105 / 0.271702 / -1.35164 @ 2451124.9306379    +0.042694 / 0.441317 / -1.7919 @ 2395961.7565077
 2000     6184    +0.40612 / 3.00437 / +11.0776 @ 2504605.4262445    +0.027241 / 0.269882 / +1.22209 @ 2521555.3598639    +0.018768 / 0.427067 / -2.01048 @ 2570546.6012897
 2500     6196    +0.21922 / 3.2694 / +12.2665 @ 2665399.6641166    +0.019136 / 0.282409 / -1.35994 @ 2654945.1182631    -0.0022691 / 0.439068 / -1.8453 @ 2709724.3020918

315° phase    Today    Candidate    Fallback
  all    61854    +0.60884 / 4.24948 / +22.8404 @ 995835.7438878    +0.010074 / 0.287122 / +1.56897 @ 1654929.8086193    +0.032281 / 0.461661 / +2.55987 @ 1654929.8086193
-2000     6184    +2.1701 / 5.80833 / +22.8404 @ 995835.7438878    -0.001015 / 0.305007 / +1.54859 @ 1056994.6467626    -0.01322 / 0.483958 / +2.41045 @ 1056994.6467626
-1500     6185    -2.249 / 5.13515 / -17.1569 @ 1242210.4007299    +0.026898 / 0.296485 / +1.11546 @ 1228566.546304    +0.074179 / 0.47046 / +2.09496 @ 1308653.9204594
-1000     6184    +1.2521 / 4.61667 / +16.0139 @ 1489026.471757    +0.033246 / 0.290392 / +1.14326 @ 1400021.9683125    +0.11189 / 0.483636 / +2.11417 @ 1374064.5745106
 -500     6184    +2.1589 / 4.5238 / +17.8293 @ 1592383.5325162    +0.0055838 / 0.299722 / +1.56897 @ 1654929.8086193    +0.097872 / 0.489533 / +2.55987 @ 1654929.8086193
    0     6184    -1.6693 / 3.78087 / -14.6784 @ 1738560.1299598    -0.014634 / 0.280913 / -1.17118 @ 1876025.4808409    +0.057677 / 0.479188 / +2.01969 @ 1729080.9313862
  500     6184    -0.75234 / 3.6107 / -13.7694 @ 1933993.6113321    +0.015378 / 0.285275 / -1.38571 @ 2066674.9756198    +0.02251 / 0.451022 / +1.76385 @ 2075356.8136844
 1000     6184    +2.5711 / 4.15168 / +14.1642 @ 2204906.6008463    +0.037008 / 0.275792 / -1.0247 @ 2222802.6378312    -0.014097 / 0.443414 / +1.86593 @ 2149507.9563633
 1500     6184    +0.97862 / 3.27551 / +12.5743 @ 2269548.9993159    +0.028776 / 0.28017 / +1.25216 @ 2417941.1253148    -0.012548 / 0.442411 / +1.91691 @ 2395320.6967666
 2000     6185    +0.93841 / 3.2524 / +14.5096 @ 2625333.5659573    -0.01434 / 0.263659 / -0.986604 @ 2473960.7371628    -0.0034202 / 0.423276 / +1.65946 @ 2459579.0620102
 2500     6196    +0.6902 / 3.58198 / -13.7827 @ 2797497.5283131    -0.016112 / 0.291423 / -1.40658 @ 2816958.5550501    +0.0020258 / 0.444634 / -1.8965 @ 2816958.5550501

Sun 30°    Today    Candidate    Fallback
  all    60012    -2.3249 / 38.5723 / -188.591 @ 1013363.2337736    +0.004759 / 0.265919 / +1.30456 @ 1801679.043067    +0.0048255 / 0.643976 / +2.87086 @ 1471588.2659007
-2000     6000    -27.947 / 57.8542 / -188.591 @ 1013363.2337736    +0.0082019 / 0.274971 / +1.07624 @ 1034182.0176237    +0.015201 / 0.645066 / -2.6161 @ 1116058.4245063
-1500     6000    +53.159 / 62.3478 / +172.001 @ 1213452.8338761    +0.0076991 / 0.272076 / +1.10203 @ 1322326.2708499    +0.01885 / 0.662756 / -2.5294 @ 1236283.4747249
-1000     6000    -5.6978 / 39.8326 / +137.11 @ 1374769.4430904    +0.011597 / 0.252944 / +1.07241 @ 1450038.9346089    +0.0018454 / 0.647046 / +2.87086 @ 1471588.2659007
 -500     6000    -47.397 / 54.7126 / -142.249 @ 1563417.3322001    +0.0079014 / 0.263942 / +1.13556 @ 1657161.2717605    -0.0058114 / 0.658688 / +2.67482 @ 1646174.3614395
    0     6000    +6.1436 / 31.2035 / -97.9024 @ 1740924.8048439    +0.0056366 / 0.275876 / +1.30456 @ 1801679.043067    +0.012499 / 0.651697 / -2.74819 @ 1853237.68247
  500     6000    +17.163 / 27.3059 / +95.8272 @ 1980158.1255118    -0.0029891 / 0.271169 / -1.13411 @ 2000549.5573381    -0.0013418 / 0.646681 / +2.59394 @ 1992000.3372604
 1000     6000    -7.3944 / 20.5735 / -69.7617 @ 2161349.4689752    +0.0080582 / 0.254081 / +1.01054 @ 2182380.3399918    +0.0090383 / 0.629863 / +2.56121 @ 2205390.6361504
 1500     6000    -2.3956 / 15.097 / +54.1998 @ 2331824.3148478    -0.0021848 / 0.256635 / -1.1521 @ 2420973.9339464    +0.0035866 / 0.649434 / +2.52268 @ 2286020.5687197
 2000     6000    +2.5815 / 15.7967 / +63.0099 @ 2539252.0850217    -0.0021812 / 0.257394 / -1.2162 @ 2602014.8205004    -0.0071648 / 0.635536 / -2.31392 @ 2511523.5602252
 2500     6012    -11.446 / 21.1155 / -73.4082 @ 2694786.4539958    +0.0058491 / 0.27843 / +1.138 @ 2649891.0749198    +0.0015591 / 0.611501 / +2.57933 @ 2683799.5082433

Seasons    Today    Candidate    Fallback
  all    20004    -2.2311 / 38.5158 / +172.001 @ 1213452.8338761    +0.0048249 / 0.265347 / +1.30456 @ 1801679.043067    +0.0049286 / 0.642949 / +2.87086 @ 1471588.2659007
-2000     2000    -26.833 / 56.3114 / -171.898 @ 1033573.7043377    +0.010676 / 0.270426 / +1.0459 @ 1116572.2057132    +0.0055217 / 0.630651 / +2.189 @ 1017868.2612405
-1500     2000    +53.964 / 62.408 / +172.001 @ 1213452.8338761    +0.0073037 / 0.277778 / -1.04031 @ 1259016.9122471    +0.014788 / 0.670387 / -2.5294 @ 1236283.4747249
-1000     2000    -5.2677 / 38.5612 / +122.668 @ 1357632.4894661    +0.013122 / 0.248957 / +1.07241 @ 1450038.9346089    +0.0010397 / 0.642972 / +2.87086 @ 1471588.2659007
 -500     2000    -47.262 / 55.041 / -121.371 @ 1666718.2077241    +0.010443 / 0.275456 / +1.00819 @ 1644990.0153469    -0.0065507 / 0.675781 / +2.67482 @ 1646174.3614395
    0     2000    +6.0899 / 32.0564 / +96.7373 @ 1898922.4302275    +0.0073411 / 0.276907 / +1.30456 @ 1801679.043067    +0.0128 / 0.648649 / +2.58821 @ 1801679.043067
  500     2000    +16.996 / 28.2429 / +95.5198 @ 1968318.5812349    -0.0035417 / 0.271565 / -1.13411 @ 2000549.5573381    +0.00053841 / 0.646171 / -2.15282 @ 1915723.6145291
 1000     2000    -7.6097 / 21.9405 / -69.7617 @ 2161349.4689752    +0.0053658 / 0.256709 / +0.932896 @ 2186368.559413    +0.013257 / 0.639939 / -2.17529 @ 2130851.6463769
 1500     2000    -2.6682 / 15.3136 / +54.1998 @ 2331824.3148478    -0.0034773 / 0.25042 / -0.958045 @ 2377479.6163899    +0.00794 / 0.642229 / -2.32989 @ 2354562.2946583
 2000     2000    +2.2136 / 15.76 / -52.5016 @ 2619911.7082634    -0.0020791 / 0.251076 / -1.2162 @ 2602014.8205004    -0.004391 / 0.634976 / -2.31392 @ 2511523.5602252
 2500     2004    -11.915 / 21.5627 / -73.4082 @ 2694786.4539958    +0.003099 / 0.271782 / -1.02262 @ 2741991.527375    +0.0043444 / 0.594355 / -2.09059 @ 2682914.5275877

0° Sun    Today    Candidate    Fallback
  all     5001    -3.9531 / 39.4693 / +172.001 @ 1213452.8338761    +0.0038268 / 0.258853 / -1.13411 @ 2000549.5573381    +0.0040801 / 0.602881 / -2.31392 @ 2511523.5602252
-2000      500    -8.8184 / 46.1357 / -129.647 @ 991385.7323633    +0.0082388 / 0.236279 / +0.777465 @ 1035214.7568509    +0.039233 / 0.591486 / -1.7745 @ 1149535.48805
-1500      500    +63.367 / 71.2611 / +172.001 @ 1213452.8338761    +0.003611 / 0.269084 / -0.925885 @ 1207974.2095459    -0.049475 / 0.62508 / +2.15189 @ 1334347.931447
-1000      500    -15.603 / 41.5184 / +114.379 @ 1357723.4264229    +0.0077094 / 0.242362 / -0.767085 @ 1461452.1598269    -0.0068929 / 0.605404 / +1.86003 @ 1455608.2861754
 -500      500    -56.944 / 61.837 / -121.371 @ 1666718.2077241    +0.0041754 / 0.258665 / +0.934686 @ 1687902.2493507    -0.023863 / 0.600974 / +1.661 @ 1688267.4982403
    0      500    -6.5112 / 31.1695 / +88.2144 @ 1893168.3540283    +0.0055918 / 0.248291 / +0.838338 @ 1849339.2879596    +0.068377 / 0.60694 / -1.87517 @ 1865409.9389019
  500      500    +8.5328 / 23.1497 / +72.6846 @ 1997262.3831018    +0.0057051 / 0.27194 / -1.13411 @ 2000549.5573381    +0.0579 / 0.650801 / +2.01327 @ 2023194.5905542
 1000      500    -13.77 / 21.3545 / -57.8153 @ 2121809.9869013    +0.00043497 / 0.238273 / +0.831357 @ 2182805.4478324    -0.10833 / 0.561018 / -1.86707 @ 2177692.0463614
 1500      500    -5.418 / 15.7125 / +54.1998 @ 2331824.3148478    +0.00038396 / 0.264489 / -0.958045 @ 2377479.6163899    +0.058483 / 0.609509 / +2.05232 @ 2395376.4899097
 2000      500    +4.2902 / 15.7649 / -52.1179 @ 2591146.3981464    +0.0039127 / 0.259337 / +0.929746 @ 2516271.7138432    +0.0021135 / 0.58622 / -2.31392 @ 2511523.5602252
 2500      501    -8.647 / 19.1704 / -63.8759 @ 2677708.8626128    -0.001485 / 0.294189 / -1.02262 @ 2741991.527375    +0.0032571 / 0.587037 / +1.89509 @ 2730303.7759732

90° Sun    Today    Candidate    Fallback
  all     5001    -10.964 / 39.0574 / +148.58 @ 1213547.1293519    +0.0052759 / 0.241322 / +0.989112 @ 2793217.4933773    +0.0056464 / 0.610467 / -2.32989 @ 2354562.2946583
-2000      500    -28.96 / 54.9704 / -142.631 @ 991480.0105022    +0.016756 / 0.276573 / +0.953284 @ 1005724.4495493    -0.014842 / 0.595904 / -1.96382 @ 1133193.9040656
-1500      500    +46.083 / 54.4619 / +148.58 @ 1213547.1293519    -0.00095461 / 0.22822 / +0.666301 @ 1248610.3610121    +0.047576 / 0.588469 / +1.75911 @ 1278194.9434287
-1000      500    -19.57 / 43.2753 / -105.27 @ 1528750.8458622    +0.017505 / 0.20998 / +0.705136 @ 1465198.7770586    +0.0030674 / 0.553052 / +1.7763 @ 1455702.4799771
 -500      500    -60.771 / 65.4009 / -121.204 @ 1572214.610115    -0.0010601 / 0.243448 / -0.702712 @ 1703336.4111967    +0.0039986 / 0.596257 / -1.90961 @ 1674482.3067952
    0      500    -2.689 / 27.1706 / +81.8119 @ 1876460.9762093    +0.0010495 / 0.242125 / -0.743639 @ 1778210.9696399    -0.067239 / 0.612449 / -2.17071 @ 1761044.6016237
  500      500    +8.1016 / 21.5834 / +81.1123 @ 1963023.2635727    -0.0041739 / 0.236306 / +0.910385 @ 1921750.9485489    -0.03413 / 0.574332 / +2.06646 @ 1921750.9485489
 1000      500    -24.805 / 28.9137 / -69.7617 @ 2161349.4689752    +0.015695 / 0.237907 / -0.82312 @ 2175959.1332786    +0.1509 / 0.645887 / +2.00694 @ 2211022.3259199
 1500      500    -6.7638 / 16.2369 / -48.3736 @ 2269826.2356829    -0.0043638 / 0.244927 / +0.815418 @ 2377207.2794002    -0.062061 / 0.669212 / -2.32989 @ 2354562.2946583
 2000      500    -1.899 / 14.6646 / +45.5542 @ 2526225.871429    -0.0010981 / 0.20937 / +0.638511 @ 2551062.2894636    +0.031385 / 0.651952 / -1.94668 @ 2495545.5665184
 2500      501    -18.347 / 24.4953 / -60.6493 @ 2677070.658159    +0.013388 / 0.27478 / +0.989112 @ 2793217.4933773    -0.0021713 / 0.60738 / -2.09059 @ 2682914.5275877

180° Sun    Today    Candidate    Fallback
  all     5001    -5.6758 / 36.921 / -171.898 @ 1033573.7043377    +0.0060089 / 0.273313 / +1.30456 @ 1801679.043067    +0.0058979 / 0.689828 / +2.70739 @ 1507658.8110136
-2000      500    -42.874 / 65.6427 / -171.898 @ 1033573.7043377    +0.012367 / 0.280329 / +0.90943 @ 1162504.4292066    +0.022866 / 0.703336 / +2.189 @ 1017868.2612405
-1500      500    +41.511 / 49.4233 / +127.276 @ 1265868.1330038    +0.02334 / 0.315548 / -0.972817 @ 1214734.1519237    -0.001726 / 0.771604 / -2.5294 @ 1236283.4747249
-1000      500    -4.3141 / 33.301 / +89.6179 @ 1369597.0716009    +0.010827 / 0.268434 / -0.783309 @ 1493414.3428404    +0.026389 / 0.703629 / +2.70739 @ 1507658.8110136
 -500      500    -50.461 / 55.1968 / -120.976 @ 1574863.4525198    +0.023425 / 0.288504 / +1.00819 @ 1644990.0153469    -0.039467 / 0.795734 / -2.21941 @ 1676035.6365285
    0      500    +6.3017 / 28.4781 / +81.9306 @ 1859387.3521134    +0.0041905 / 0.282738 / +1.30456 @ 1801679.043067    +0.079782 / 0.687543 / +2.58821 @ 1801679.043067
  500      500    +17.017 / 25.0535 / +75.5943 @ 1905407.887157    -0.0070937 / 0.282648 / -0.922405 @ 2061366.3547364    +0.032927 / 0.693043 / +2.05578 @ 2009136.718869
 1000      500    -4.942 / 16.0778 / -50.5093 @ 2194679.7789015    +0.0041542 / 0.266656 / +0.776323 @ 2178609.1197023    -0.1257 / 0.660584 / -2.1379 @ 2218420.5108799
 1500      500    -0.47229 / 15.3424 / +51.2845 @ 2437931.0248293    -0.010192 / 0.24103 / +0.775226 @ 2353925.3440885    +0.078254 / 0.668037 / +1.98162 @ 2406885.4500269
 2000      500    -0.23805 / 15.7828 / -49.3321 @ 2631144.0244201    -0.0020205 / 0.242375 / -0.661766 @ 2548599.3453295    -0.017206 / 0.615686 / -2.15499 @ 2498195.9579246
 2500      501    -18.26 / 23.3307 / -59.74 @ 2700174.7304701    +0.0011012 / 0.256503 / -0.841858 @ 2671320.6318061    +0.0028629 / 0.570831 / -1.9224 @ 2770301.1744895

270° Sun    Today    Candidate    Fallback
  all     5001    +11.668 / 38.5669 / -158.229 @ 1059959.5715747    +0.004188 / 0.285824 / -1.2162 @ 2602014.8205004    +0.0040902 / 0.66448 / +2.87086 @ 1471588.2659007
-2000      500    -26.679 / 56.7863 / -158.229 @ 1059959.5715747    +0.0053407 / 0.285687 / +1.0459 @ 1116572.2057132    -0.02517 / 0.625497 / +1.92636 @ 1161131.8358674
-1500      500    +64.897 / 71.3593 / +149.855 @ 1253903.5131451    +0.0032181 / 0.290827 / -1.04031 @ 1259016.9122471    +0.062779 / 0.682114 / -2.05078 @ 1219935.9322718
-1000      500    +18.417 / 35.2476 / +122.668 @ 1357632.4894661    +0.016447 / 0.270243 / +1.07241 @ 1450038.9346089    -0.018404 / 0.697264 / +2.87086 @ 1471588.2659007
 -500      500    -20.874 / 31.1493 / -81.4558 @ 1601249.4914482    +0.015232 / 0.30675 / +0.968391 @ 1657131.6528656    +0.033129 / 0.69053 / +2.67482 @ 1646174.3614395
    0      500    +27.258 / 39.8707 / +96.7373 @ 1898922.4302275    +0.018532 / 0.326338 / +1.09685 @ 1830987.2629989    -0.02972 / 0.683227 / +1.88987 @ 1822586.6746443
  500      500    +34.333 / 39.5123 / +95.5198 @ 1968318.5812349    -0.0086044 / 0.292075 / -0.965877 @ 1916454.0958567    -0.054543 / 0.660637 / -2.15282 @ 1915723.6145291
 1000      500    +13.078 / 19.3656 / +63.5296 @ 2129755.9122808    +0.0011788 / 0.281279 / +0.932896 @ 2186368.559413    +0.13616 / 0.685423 / -2.17529 @ 2130851.6463769
 1500      500    +1.9812 / 13.8604 / -46.4639 @ 2325891.3061491    +0.00026264 / 0.250602 / +0.7651 @ 2355841.2177728    -0.042916 / 0.61985 / -2.01628 @ 2400035.5901284
 2000      500    +6.7013 / 16.7582 / -52.5016 @ 2619911.7082634    -0.0091105 / 0.286914 / -1.2162 @ 2602014.8205004    -0.033856 / 0.68192 / -2.26337 @ 2631599.4693526
 2500      501    -2.4052 / 18.6537 / -73.4082 @ 2694786.4539958    -0.00060778 / 0.26003 / +0.691127 @ 2637078.1190077    +0.013429 / 0.611279 / +1.88123 @ 2645843.9333846

Moon 30°    Today    Candidate    Fallback
  all   802257    -0.77257 / 2.76049 / -15.7185 @ 1040079.5674094    +0.00024812 / 0.261593 / +1.63188 @ 1293995.0685343    +0.00032189 / 0.43274 / -2.60514 @ 1834670.9024064
-2000    80210    -2.3412 / 4.66466 / -15.7185 @ 1040079.5674094    -0.00020704 / 0.282998 / +1.43164 @ 1074878.5371683    +0.00087191 / 0.460523 / +2.37647 @ 1056969.1065291
-1500    80210    -0.11772 / 3.3382 / +10.9393 @ 1179383.5127662    +0.003952 / 0.270901 / +1.63188 @ 1293995.0685343    +0.0050684 / 0.442181 / +2.57198 @ 1293995.0685343
-1000    80210    -0.98591 / 2.86281 / -10.975 @ 1432763.1486727    +0.0081249 / 0.263464 / +1.49187 @ 1500710.0099368    +0.0061397 / 0.437959 / +2.50874 @ 1397766.7961754
 -500    80209    -2.9378 / 3.58141 / -11.9774 @ 1644020.9614029    -0.00027794 / 0.273241 / +1.62062 @ 1581830.1345902    -0.0012903 / 0.444956 / +2.41253 @ 1714421.8726011
    0    80210    -2.2357 / 2.92074 / -10.257 @ 1744263.7587187    -0.008902 / 0.257651 / -1.45803 @ 1878508.5655637    -0.0059743 / 0.442733 / -2.60514 @ 1834670.9024064
  500    80210    -0.2993 / 1.63914 / -9.01185 @ 1921992.8270001    +0.00076317 / 0.256058 / +1.49608 @ 2077839.803197    -1.8863e-05 / 0.418581 / +2.18673 @ 2060315.162206
 1000    80209    +1.1239 / 1.83244 / +7.94207 @ 2149891.8136617    +0.0013653 / 0.254172 / -1.40214 @ 2234517.2841688    -0.0007742 / 0.425002 / +1.96701 @ 2267442.4021232
 1500    80210    +0.17036 / 1.42996 / -7.10629 @ 2303868.9170708    +0.0044171 / 0.249115 / -1.37327 @ 2303896.3719789    +0.0061173 / 0.42118 / -2.27431 @ 2303896.3719789
 2000    80210    +0.58729 / 1.54333 / +7.52526 @ 2570348.089276    -0.0017334 / 0.244553 / +1.39797 @ 2499093.1982002    -0.00066463 / 0.406789 / +2.13107 @ 2498268.6064138
 2500    80369    -0.68989 / 1.81249 / -8.33457 @ 2813903.8505648    -0.0050105 / 0.261427 / -1.6028 @ 2813903.8505648    -0.0062433 / 0.424888 / -2.39537 @ 2813903.8505648

Sunrise    Today    Candidate    Fallback
  all  1826578    +0.22369 / 1.20503 / +6.8035 @ 994575.3597158    +5.5012e-07 / 0.000834794 / -0.00504926 @ 1801690.850263    +4.6312e-07 / 0.0020468 / -0.0117858 @ 2240011.7833822
-2000   182622    +2.4244 / 2.82624 / +6.8035 @ 994575.3597158    -7.6195e-06 / 0.000902484 / -0.00440553 @ 1051155.2896672    -1.8192e-05 / 0.00208123 / -0.010521 @ 1138745.1574328
-1500   182621    +0.042927 / 0.913039 / +2.63507 @ 1177956.2279997    -7.6712e-06 / 0.00086937 / -0.00432506 @ 1237351.0823607    -5.2577e-05 / 0.00211855 / +0.0112049 @ 1236294.1203812
-1000   182621    -0.2662 / 0.883689 / -2.19001 @ 1391044.9446078    +5.3808e-06 / 0.0008138 / -0.0042446 @ 1449981.0155074    +2.7607e-05 / 0.00206839 / -0.0104003 @ 1455816.003458
 -500   182621    -0.036109 / 0.831409 / -1.82104 @ 1546997.8661289    -1.1279e-05 / 0.000831136 / -0.00476763 @ 1645011.9120548    +3.4618e-05 / 0.00211403 / -0.0109635 @ 1645011.9120548
    0   182622    +0.0011847 / 0.828757 / +1.69389 @ 1749549.9359844    +1.5954e-06 / 0.000862968 / -0.00504926 @ 1801690.850263    -1.477e-05 / 0.0020632 / +0.0116576 @ 1853231.8755352
  500   182621    +0.067805 / 0.833278 / +1.60349 @ 2034815.8475999    +1.7962e-05 / 0.000839605 / +0.00437535 @ 1928107.8529371    +1.9286e-05 / 0.00202774 / -0.0104858 @ 1991987.7971532
 1000   182621    +0.13153 / 0.842918 / +1.66988 @ 2116261.8327038    -1.0493e-05 / 0.000801995 / -0.00376683 @ 2111009.7300578    -2.0246e-05 / 0.00200067 / -0.0117858 @ 2240011.7833822
 1500   182621    +0.054449 / 0.836807 / +1.56625 @ 2293032.8207952    +1.4923e-05 / 0.000791367 / -0.00390764 @ 2384170.6855109    -1.6283e-06 / 0.00205745 / -0.0105769 @ 2411686.7899826
 2000   182622    -0.051791 / 0.841466 / -1.63788 @ 2601088.6893112    -5.67e-07 / 0.000797742 / +0.00413647 @ 2602709.8034243    +1.5782e-05 / 0.00201259 / -0.00955537 @ 2522356.7960894
 2500   182986    -0.13057 / 0.853741 / -1.72541 @ 2791382.7227445    +3.2643e-06 / 0.000830652 / +0.00361595 @ 2720608.7572659    +1.4724e-05 / 0.00191649 / -0.00938438 @ 2654921.7939213

Sunset    Today    Candidate    Fallback
  all  1826579    +0.23638 / 1.21267 / +6.58876 @ 994399.8602325    +5.5145e-07 / 0.000823871 / +0.00497382 @ 2602027.1999891    +2.256e-07 / 0.0019614 / +0.0106215 @ 1046463.6939594
-2000   182622    +2.4551 / 2.85224 / +6.58876 @ 994399.8602325    -6.5165e-06 / 0.000867909 / -0.00472739 @ 1116573.6336659    -2.5968e-05 / 0.00195272 / +0.0106215 @ 1046463.6939594
-1500   182622    +0.070247 / 0.921 / +2.57995 @ 1178133.7279901    -7.965e-06 / 0.000847248 / +0.00444576 @ 1333175.5001729    -3.686e-05 / 0.00200841 / +0.00957549 @ 1211954.6094159
-1000   182621    -0.23202 / 0.882186 / -2.22562 @ 1370404.4692565    -4.0421e-06 / 0.000771898 / -0.00442564 @ 1450062.4423049    +2.8961e-05 / 0.0019574 / -0.00988729 @ 1471587.4164019
 -500   182621    -0.01737 / 0.83826 / -1.95348 @ 1547174.3775504    -9.4651e-06 / 0.000811174 / -0.00421442 @ 1657162.3497273    +1.3755e-05 / 0.00198027 / -0.010189 @ 1646174.3329326
    0   182622    +0.013922 / 0.831474 / +1.68378 @ 1762872.4343109    -1.3122e-06 / 0.000840559 / -0.00438541 @ 1805455.3053693    -6.7908e-06 / 0.00198877 / +0.0104707 @ 1744832.3309047
  500   182621    +0.071744 / 0.834817 / +1.72096 @ 2062015.3482104    +1.6597e-05 / 0.000826652 / +0.0041943 @ 2000541.2892327    +1.5269e-05 / 0.00198158 / -0.00922848 @ 1992450.2393573
 1000   182621    +0.13358 / 0.844295 / +1.77932 @ 2204825.3308082    +1.2429e-06 / 0.000787944 / -0.00465196 @ 2251434.2275256    -2.3967e-05 / 0.001932 / -0.00934666 @ 2205393.2098791
 1500   182621    +0.055124 / 0.837375 / +1.63949 @ 2293210.3279903    +1.7338e-05 / 0.000801104 / +0.00412704 @ 2420974.2857469    +1.7395e-05 / 0.00196505 / +0.0101564 @ 2279178.2122266
 2000   182622    -0.053612 / 0.842302 / -1.64399 @ 2546844.1870269    -3.4449e-06 / 0.000802551 / +0.00497382 @ 2602027.1999891    +6.0273e-06 / 0.0019522 / +0.00932151 @ 2631621.2106903
 2500   182986    -0.13224 / 0.854909 / -1.76544 @ 2730199.2118849    +3.0776e-06 / 0.000875176 / -0.00459664 @ 2715342.3001439    +1.4407e-05 / 0.00189332 / -0.00902731 @ 2799999.2420204

Moonrise    Today    Candidate    Fallback
  all  1764725    +0.27179 / 1.23751 / +6.53821 @ 994598.312853    +1.3134e-05 / 0.0119532 / +0.111059 @ 2813904.2026779    -0.00024531 / 0.0191664 / +0.165982 @ 1834670.2329763
-2000   176438    +2.5526 / 2.92309 / +6.53821 @ 994598.312853    -3.4137e-05 / 0.0129933 / -0.0804059 @ 1086616.2519973    -0.00018082 / 0.0202452 / -0.130436 @ 1092021.2316577
-1500   176437    +0.22956 / 0.919538 / +2.66901 @ 1178309.2026151    -8.3177e-05 / 0.0123982 / +0.096821 @ 1241475.1599141    -0.00029052 / 0.0195699 / +0.157332 @ 1236764.5106934
-1000   176437    -0.22205 / 0.870804 / -2.10393 @ 1397767.5307366    -0.00029072 / 0.0121896 / +0.0916712 @ 1450255.9215779    -0.00048858 / 0.0194737 / -0.138935 @ 1414877.9718203
 -500   176437    -0.037961 / 0.843019 / -1.79712 @ 1601587.4133508    +8.5169e-05 / 0.012376 / -0.0891767 @ 1651241.965139    -9.6023e-06 / 0.0196346 / +0.136752 @ 1657191.314579
    0   176438    +0.12059 / 0.852803 / +1.83743 @ 1740983.7330001    +0.00035889 / 0.0116294 / +0.087316 @ 1834670.2329763    -0.00013048 / 0.0194042 / +0.165982 @ 1834670.2329763
  500   176437    +0.14158 / 0.862164 / +1.84366 @ 1999391.1575971    -5.8311e-05 / 0.0116086 / -0.101227 @ 2077840.8175433    -0.00023434 / 0.0185657 / +0.122299 @ 1908822.2670606
 1000   176437    +0.08169 / 0.858281 / +1.78383 @ 2210176.9870489    -4.5399e-05 / 0.0116468 / +0.0850227 @ 2141463.1355067    -0.00029318 / 0.018915 / -0.131738 @ 2181581.825896
 1500   176436    +0.050342 / 0.858948 / +1.73119 @ 2400470.9367545    -0.0001407 / 0.011455 / +0.0908439 @ 2303896.7386776    -0.00054624 / 0.0187691 / +0.141844 @ 2303896.7386776
 2000   176438    -0.062682 / 0.863735 / -1.80685 @ 2575288.0285034    +7.0668e-05 / 0.0113083 / -0.0762097 @ 2516178.1926352    -0.00023702 / 0.0181886 / -0.137949 @ 2516178.1926352
 2500   176790    -0.13492 / 0.875032 / -1.84489 @ 2643209.0547209    +0.00026854 / 0.0118221 / +0.111059 @ 2813904.2026779    -4.2732e-05 / 0.0188106 / +0.161335 @ 2813904.2026779

Moonset    Today    Candidate    Fallback
  all  1764725    +0.25767 / 1.23369 / +6.63931 @ 994776.837661    -9.1871e-06 / 0.011946 / -0.105532 @ 1588415.981748    +0.0002419 / 0.0192648 / +0.15701 @ 1236735.1758794
-2000   176439    +2.5363 / 2.90857 / +6.63931 @ 994776.837661    -6.0863e-05 / 0.0130031 / -0.0996776 @ 1080282.1544302    +3.6479e-05 / 0.0205114 / -0.152665 @ 1074879.2966167
-1500   176437    +0.21498 / 0.915571 / +2.56657 @ 1178323.1835797    -0.00010559 / 0.0124083 / +0.099577 @ 1236735.1758794    +3.5311e-05 / 0.0197431 / +0.15701 @ 1236735.1758794
-1000   176436    -0.23648 / 0.871833 / -2.07299 @ 1397782.5116658    -0.00033417 / 0.0120306 / +0.0913896 @ 1513883.1206341    -9.5248e-05 / 0.0196325 / -0.145684 @ 1397766.0611771
 -500   176437    -0.051959 / 0.842464 / -1.82504 @ 1581493.450438    +1.7578e-05 / 0.012335 / -0.105532 @ 1588415.981748    +0.00039674 / 0.0197923 / -0.144849 @ 1575244.952012
    0   176438    +0.10726 / 0.85131 / +1.81278 @ 1843097.06081    +0.00036705 / 0.011806 / +0.0880301 @ 1878125.2798614    +0.00040451 / 0.0197047 / +0.125326 @ 1878125.2798614
  500   176437    +0.12772 / 0.861722 / +1.87957 @ 1911046.0080284    -6.2524e-05 / 0.0116959 / -0.089574 @ 1956957.8929571    +0.00034261 / 0.0187658 / -0.136421 @ 2060314.8633054
 1000   176437    +0.067975 / 0.856793 / +1.77827 @ 2135300.9838462    +5.3062e-06 / 0.0114856 / +0.0878013 @ 2234517.9213835    +0.00035164 / 0.0187486 / -0.121177 @ 2149893.1234669
 1500   176437    +0.037005 / 0.856448 / +1.79041 @ 2373081.9599251    -0.00015532 / 0.0114797 / +0.0824478 @ 2298522.1573385    +7.452e-05 / 0.0186906 / -0.126015 @ 2376999.7830936
 2000   176438    -0.07648 / 0.864152 / -1.73013 @ 2548116.3907665    +8.5693e-07 / 0.011256 / -0.088313 @ 2567649.8159186    +0.0003255 / 0.018137 / -0.122921 @ 2508988.3492897
 2500   176789    -0.14881 / 0.878574 / -1.89037 @ 2752073.0497579    +0.00023532 / 0.0118563 / -0.0839766 @ 2706442.822908    +0.00054637 / 0.0188002 / +0.127972 @ 2793100.2262605

Lunar-day API    Today    Candidate    Fallback
  all  1826220    +0.44509 / 133.586 / +91377.9 @ 2801339.7922687    +0.00015359 / 0.0567451 / +1.84729 @ 2077840.3260711    -8.6515e-05 / 0.0947881 / +2.60069 @ 1056968.4106885
-2000   182622    +2.9777 / 213.044 / +91033.9 @ 1036828.223983    -0.00043717 / 0.0616029 / +1.48082 @ 1092020.8934708    -0.002416 / 0.100206 / +2.60069 @ 1056968.4106885
-1500   182621    +0.58508 / 211.586 / +90417.4 @ 1341850.0625594    -0.00084136 / 0.0584964 / +1.66803 @ 1282315.7110859    -0.0014575 / 0.0949562 / +2.31785 @ 1282286.2583741
-1000   182622    -0.22299 / 1.12595 / -15.0696 @ 1357619.1202173    +0.00051092 / 0.058703 / -1.50276 @ 1450256.4294151    +0.00064397 / 0.0965348 / +2.4081 @ 1414878.5970048
 -500   182621    -0.005829 / 1.04076 / +13.062 @ 1591088.1029985    +0.0010661 / 0.0605254 / +1.73469 @ 1593539.0469126    +0.0016904 / 0.0949734 / +2.20887 @ 1592770.8285951
    0   182622    +0.02341 / 1.09626 / -12.3733 @ 1881757.7900454    -0.0002438 / 0.0564195 / -1.6162 @ 1878509.2864508    -0.00012214 / 0.0983993 / -2.34973 @ 1878509.2864508
  500   182621    +0.5634 / 206.318 / +88167.3 @ 1954550.7893076    -0.00032732 / 0.0567116 / +1.84729 @ 2077840.3260711    -0.00016311 / 0.0938382 / +2.22252 @ 2077840.3260711
 1000   182621    +0.13977 / 1.0007 / +10.2643 @ 2142689.7878473    +0.00096077 / 0.0540373 / -1.21888 @ 2171304.6508188    +0.0016863 / 0.0921206 / +1.94695 @ 2181581.4732048
 1500   182620    +0.060829 / 0.933072 / -7.86991 @ 2303897.0088982    +9.9869e-05 / 0.0521972 / -1.50088 @ 2303897.0088982    +0.0015213 / 0.0924789 / -2.44867 @ 2303897.0088982
 2000   182622    -0.046412 / 0.940466 / +7.86702 @ 2571503.735385    +0.00077676 / 0.0521267 / +1.30807 @ 2498267.3786367    +0.0010867 / 0.090108 / +2.03893 @ 2499065.031008
 2500   182628    +0.37592 / 213.827 / +91377.9 @ 2801339.7922687    -2.8943e-05 / 0.0557924 / -1.44637 @ 2812827.6422296    -0.0033349 / 0.0938345 / -2.4494 @ 2724324.0390434

Separate new moon    Today    Candidate    Fallback
  all    61842    -0.44691 / 3.66306 / +17.8314 @ 995810.2025963    +0.0042274 / 0.301684 / +1.84729 @ 2077840.3260711    +0.0045292 / 0.504823 / +2.60069 @ 1056968.4106885
-2000     6184    +0.386 / 4.98341 / +17.8314 @ 995810.2025963    -0.011936 / 0.327494 / +1.48082 @ 1092020.8934708    -0.066188 / 0.533704 / +2.60069 @ 1056968.4106885
-1500     6184    -3.894 / 5.65144 / -17.6114 @ 1236720.8355317    -0.022473 / 0.31091 / +1.66803 @ 1282315.7110859    -0.034754 / 0.505318 / +2.31785 @ 1282286.2583741
-1000     6185    -0.24971 / 3.97502 / -15.0696 @ 1357619.1202173    +0.023379 / 0.312268 / -1.50276 @ 1450256.4294151    +0.032952 / 0.514139 / +2.4081 @ 1414878.5970048
 -500     6184    +0.91093 / 3.42214 / +13.062 @ 1591088.1029985    +0.029055 / 0.322199 / +1.73469 @ 1593539.0469126    +0.050193 / 0.505342 / +2.20887 @ 1592770.8285951
    0     6184    -2.7491 / 3.83928 / -12.3733 @ 1881757.7900454    -0.017439 / 0.300241 / -1.6162 @ 1878509.2864508    +0.00011585 / 0.524588 / -2.34973 @ 1878509.2864508
  500     6184    -1.659 / 3.16966 / -12.7499 @ 1980035.3732357    -0.0080025 / 0.301883 / +1.84729 @ 2077840.3260711    +0.0018691 / 0.500206 / +2.22252 @ 2077840.3260711
 1000     6184    +1.7968 / 2.92491 / +10.2643 @ 2142689.7878473    +0.029668 / 0.286987 / -1.21888 @ 2171304.6508188    +0.058164 / 0.490306 / +1.94695 @ 2181581.4732048
 1500     6184    +0.36002 / 2.15881 / -7.86991 @ 2303897.0088982    +0.0069635 / 0.276975 / -1.50088 @ 2303897.0088982    +0.06051 / 0.492452 / -2.44867 @ 2303897.0088982
 2000     6184    +0.41833 / 2.1984 / +7.86702 @ 2571503.735385    +0.020922 / 0.276756 / +1.30807 @ 2498267.3786367    +0.038855 / 0.479937 / +2.03893 @ 2499065.031008
 2500     6185    +0.2105 / 2.65706 / +9.23708 @ 2751935.2793179    -0.0078636 / 0.296555 / -1.44637 @ 2812827.6422296    -0.096412 / 0.499921 / -2.4494 @ 2724324.0390434

Separate moonrise    Today    Candidate    Fallback
  all  1764378    +0.27175 / 1.23759 / +6.53821 @ 994598.312853    +1.0799e-05 / 0.0119505 / +0.111059 @ 2813904.2026779    -0.0002483 / 0.0191639 / +0.165982 @ 1834670.2329763
-2000   176438    +2.5526 / 2.92309 / +6.53821 @ 994598.312853    -3.4138e-05 / 0.0129933 / -0.0804059 @ 1086616.2519973    -0.00018082 / 0.0202452 / -0.130436 @ 1092021.2316577
-1500   176437    +0.22956 / 0.919538 / +2.66901 @ 1178309.2026151    -8.3178e-05 / 0.0123982 / +0.096821 @ 1241475.1599141    -0.00029051 / 0.0195699 / +0.157332 @ 1236764.5106934
-1000   176437    -0.22205 / 0.870804 / -2.10393 @ 1397767.5307366    -0.00029072 / 0.0121896 / +0.0916712 @ 1450255.9215779    -0.00048858 / 0.0194737 / -0.138935 @ 1414877.9718203
 -500   176437    -0.037961 / 0.843019 / -1.79712 @ 1601587.4133508    +8.5167e-05 / 0.012376 / -0.0891767 @ 1651241.965139    -9.6001e-06 / 0.0196346 / +0.136752 @ 1657191.314579
    0   176438    +0.12059 / 0.852803 / +1.83743 @ 1740983.7330001    +0.00035889 / 0.0116294 / +0.087316 @ 1834670.2329763    -0.00013048 / 0.0194042 / +0.165982 @ 1834670.2329763
  500   176437    +0.14158 / 0.862164 / +1.84366 @ 1999391.1575971    -5.8311e-05 / 0.0116086 / -0.101227 @ 2077840.8175433    -0.00023434 / 0.0185657 / +0.122299 @ 1908822.2670606
 1000   176437    +0.08169 / 0.858281 / +1.78383 @ 2210176.9870489    -4.5399e-05 / 0.0116468 / +0.0850227 @ 2141463.1355067    -0.00029318 / 0.018915 / -0.131738 @ 2181581.825896
 1500   176436    +0.050342 / 0.858948 / +1.73119 @ 2400470.9367545    -0.0001407 / 0.011455 / +0.0908439 @ 2303896.7386776    -0.00054624 / 0.0187691 / +0.141844 @ 2303896.7386776
 2000   176438    -0.062682 / 0.863735 / -1.80685 @ 2575288.0285034    +7.0667e-05 / 0.0113083 / -0.0762097 @ 2516178.1926352    -0.00023702 / 0.0181886 / -0.137949 @ 2516178.1926352
 2500   176443    -0.13618 / 0.87539 / -1.84489 @ 2643209.0547209    +0.00024569 / 0.0117945 / +0.111059 @ 2813904.2026779    -7.2219e-05 / 0.0187848 / +0.161335 @ 2813904.2026779
~~~

</details>

The first solver rows give the signed residual of the library's own event equation at its answer divided by the reference rate, in seconds. The five additional angular checks evaluate the target at the returned time, in arcseconds, for 182,584 starts ten days apart across the range ending early enough to allow a full solar revolution. The two peak rows give the independent local time corrections described above. The FW component is dimensionless.

<details>
<summary>Residuals at returned roots and additional search checks</summary>

~~~text
Principal phases    Today    Candidate    Fallback
  all   247415    +0.43559 / 2.50674 / -9.16537 @ 1128446.9062659    -2.0578e-08 / 8.32912e-06 / -5.5719e-05 @ 1066492.0579821    -2.4138e-08 / 8.34125e-06 / +5.3013e-05 @ 1270474.1342729
-2000    24737    +0.6469 / 2.76864 / -9.16537 @ 1128446.9062659    -5.2751e-09 / 1.45755e-05 / -5.5719e-05 @ 1066492.0579821    -7.5154e-08 / 1.45675e-05 / +5.22784e-05 @ 1013750.0452338
-1500    24736    +0.59293 / 2.71396 / -9.05516 @ 1196396.723471    +1.5789e-08 / 1.38982e-05 / -5.35533e-05 @ 1282109.9397192    -1.5184e-07 / 1.37554e-05 / +5.3013e-05 @ 1270474.1342729
-1000    24737    +0.55481 / 2.60121 / +9.03958 @ 1453756.1199504    -8.9853e-08 / 1.09758e-05 / +4.21968e-05 @ 1390117.4156036    -1.1937e-08 / 1.12004e-05 / -4.21295e-05 @ 1366958.2255885
 -500    24736    +0.45436 / 2.50157 / +8.97608 @ 1550941.2389163    -9.049e-08 / 8.29208e-06 / +4.13963e-05 @ 1547832.2270704    +1.6417e-08 / 8.25559e-06 / -3.58017e-05 @ 1581564.1161979
    0    24737    +0.40784 / 2.4605 / +9.08768 @ 1738312.7471029    -4.3331e-08 / 7.26026e-06 / +2.72478e-05 @ 1803021.1457957    -1.9366e-08 / 7.33469e-06 / +2.99884e-05 @ 1821988.0316152
  500    24737    +0.3451 / 2.41904 / +9.03207 @ 1960678.0054521    +1.6897e-09 / 4.89441e-06 / +2.2093e-05 @ 1906488.859876    +2.3757e-08 / 4.93547e-06 / -2.11333e-05 @ 1922340.5057164
 1000    24736    +0.34194 / 2.398 / -8.87328 @ 2099855.7173122    -6.1999e-09 / 3.12679e-06 / -1.53209e-05 @ 2157735.5185334    +6.1027e-09 / 3.13822e-06 / +1.33292e-05 @ 2130213.5772772
 1500    24737    +0.33942 / 2.38705 / +9.05253 @ 2420646.3978028    -4.9021e-09 / 1.19441e-06 / +6.6132e-06 @ 2270077.8387855    +2.3011e-10 / 1.19386e-06 / +6.16001e-06 @ 2280332.3216484
 2000    24736    +0.32356 / 2.3813 / +9.05389 @ 2626533.6736124    +4.2672e-09 / 1.18409e-06 / -6.68752e-06 @ 2632676.0514771    -4.6674e-09 / 1.20269e-06 / -6.46503e-06 @ 2632093.5310966
 2500    24786    +0.34922 / 2.39971 / +8.83889 @ 2767970.5696993    +1.2464e-08 / 3.12342e-06 / +3.51281e-05 @ 2757908.2702979    -2.493e-08 / 3.1585e-06 / +4.27317e-05 @ 2757908.2702979

Odd octants    Today    Candidate    Fallback
  all   247415    +0.62249 / 2.47782 / +8.08112 @ 1158549.7174106    +2.2941e-08 / 8.33501e-06 / -5.58504e-05 @ 1266956.9230775    +4.5513e-09 / 8.27511e-06 / -5.83273e-05 @ 1026754.7113959
-2000    24736    +0.99016 / 2.53759 / +8.08112 @ 1158549.7174106    +1.2792e-08 / 1.47126e-05 / -5.32579e-05 @ 1120913.2885757    +6.7384e-08 / 1.4528e-05 / -5.83273e-05 @ 1026754.7113959
-1500    24737    +0.93014 / 2.51313 / +8.01635 @ 1277971.3353149    +6.8942e-08 / 1.37703e-05 / -5.58504e-05 @ 1266956.9230775    -6.2684e-08 / 1.37366e-05 / -5.74598e-05 @ 1207422.422676
-1000    24737    +0.8145 / 2.51028 / +7.97557 @ 1383173.9796909    +4.3892e-08 / 1.10548e-05 / -4.64446e-05 @ 1392756.538227    +7.9631e-08 / 1.09683e-05 / -4.66828e-05 @ 1402265.3604402
 -500    24736    +0.68014 / 2.49321 / +7.97316 @ 1644667.2088168    +1.0576e-09 / 8.2669e-06 / -4.14072e-05 @ 1551638.4130438    +1.6318e-08 / 8.16843e-06 / +3.39273e-05 @ 1549195.3477253
    0    24737    +0.58141 / 2.47873 / +7.93732 @ 1777259.5116478    +4.497e-08 / 7.23864e-06 / -2.89104e-05 @ 1730305.9938611    -6.6245e-08 / 7.19608e-06 / +2.73761e-05 @ 1725847.5069435
  500    24736    +0.48592 / 2.47652 / +7.85214 @ 2078213.4517755    +1.3383e-08 / 4.89907e-06 / +2.17366e-05 @ 1923517.1948535    +1.3916e-08 / 4.91507e-06 / -2.07543e-05 @ 1919714.9042756
 1000    24737    +0.43539 / 2.44244 / -7.90455 @ 2257951.4177754    +2.8462e-08 / 3.07219e-06 / +1.44109e-05 @ 2120065.3424821    -1.6152e-08 / 3.10299e-06 / -1.3304e-05 @ 2119592.7473361
 1500    24736    +0.41268 / 2.43231 / +7.81329 @ 2348935.0975681    +6.4411e-09 / 1.18143e-06 / -6.62445e-06 @ 2272443.1292435    +1.4974e-08 / 1.19992e-06 / +7.10954e-06 @ 2297898.4111496
 2000    24737    +0.42943 / 2.43798 / +7.8573 @ 2515391.204085    +1.27e-08 / 1.17923e-06 / -6.3674e-06 @ 2591277.8022505    -1.4966e-08 / 1.1714e-06 / -6.60869e-06 @ 2600262.7982437
 2500    24786    +0.46545 / 2.4537 / +7.77341 @ 2773990.5871821    -3.1775e-09 / 3.09669e-06 / -1.536e-05 @ 2808792.6799028    +1.3323e-08 / 3.11834e-06 / -1.50887e-05 @ 2759631.2838488

Sun 30°    Today    Candidate    Fallback
  all    60012    +2.3092e-08 / 1.11983e-05 / -8.55643e-05 @ 1247359.0106276    -1.1853e-08 / 1.09359e-05 / +7.48694e-05 @ 1247483.2325369    +2.2625e-08 / 1.08407e-05 / -7.2402e-05 @ 1221916.3129085
-2000     6000    +6.4043e-07 / 2.02893e-05 / -8.21892e-05 @ 1139308.7171084    +1.1462e-07 / 1.93435e-05 / +7.15182e-05 @ 1097155.4166787    -1.4286e-07 / 1.9233e-05 / -6.96461e-05 @ 1130757.7721109
-1500     6000    -4.1563e-08 / 1.85176e-05 / -8.55643e-05 @ 1247359.0106276    -2.5628e-07 / 1.79368e-05 / +7.48694e-05 @ 1247483.2325369    +3.596e-08 / 1.77185e-05 / -7.2402e-05 @ 1221916.3129085
-1000     6000    -3.1196e-07 / 1.37276e-05 / -5.29569e-05 @ 1445079.0199827    +1.3187e-07 / 1.41956e-05 / -5.78674e-05 @ 1383718.4089404    +9.3347e-08 / 1.38634e-05 / +5.79384e-05 @ 1375470.5426438
 -500     6000    -1.027e-07 / 1.15274e-05 / +4.64321e-05 @ 1710609.7452747    -6.3899e-08 / 1.13752e-05 / -4.45543e-05 @ 1678710.5915658    -5.1414e-08 / 1.14445e-05 / -5.16202e-05 @ 1616501.1026787
    0     6000    -5.2476e-08 / 9.7514e-06 / -4.46686e-05 @ 1854577.8282682    -1.0927e-07 / 9.45342e-06 / +3.71838e-05 @ 1809379.0101438    +1.7547e-07 / 9.49288e-06 / +3.5478e-05 @ 1852355.029623
  500     6000    -4.8322e-08 / 6.53326e-06 / +5.70266e-05 @ 2040089.2427949    +1.0271e-07 / 6.45199e-06 / +2.76874e-05 @ 1926102.3535286    +9.0214e-08 / 6.37992e-06 / -2.58337e-05 @ 1931399.6374317
 1000     6000    +3.6138e-08 / 4.21308e-06 / -3.13472e-05 @ 2202987.0182522    -2.9558e-08 / 3.99147e-06 / -2.06311e-05 @ 2117762.1245504    +3.3729e-08 / 3.97882e-06 / -1.77013e-05 @ 2149873.7307383
 1500     6000    +2.8788e-08 / 1.53383e-06 / -8.53731e-06 @ 2269919.6625427    -1.7471e-08 / 1.68697e-06 / +2.38129e-05 @ 2294904.7734739    +2.1434e-08 / 1.66696e-06 / -1.66415e-05 @ 2284832.5955704
 2000     6000    -2.3653e-09 / 1.66297e-06 / +3.15809e-05 @ 2603323.2822714    +7.7057e-09 / 1.70442e-06 / +1.80521e-05 @ 2543423.6631528    -1.2741e-08 / 1.68156e-06 / -1.49237e-05 @ 2623899.7375501
 2500     6012    +8.4822e-08 / 4.20733e-06 / -3.4774e-05 @ 2811876.2187665    +1.0219e-09 / 4.08177e-06 / -1.67871e-05 @ 2744794.9919235    -1.681e-08 / 4.01615e-06 / +2.44009e-05 @ 2737855.387783

Seasons    Today    Candidate    Fallback
  all    20004    +1.6044e-08 / 1.12759e-05 / -8.21892e-05 @ 1139308.7171084    -1.3189e-07 / 1.10061e-05 / +6.75723e-05 @ 1069002.2586924    -1.2403e-08 / 1.09826e-05 / -6.38025e-05 @ 1244957.9322121
-2000     2000    +8.0546e-07 / 2.06823e-05 / -8.21892e-05 @ 1139308.7171084    +2.8641e-08 / 1.99355e-05 / +6.75723e-05 @ 1069002.2586924    -1.0854e-07 / 1.97209e-05 / -6.11016e-05 @ 1142416.0725723
-1500     2000    -3.6104e-07 / 1.88867e-05 / -7.86977e-05 @ 1185058.2535685    -6.074e-07 / 1.8115e-05 / +6.60535e-05 @ 1254819.4707979    -2.8254e-08 / 1.79706e-05 / -6.38025e-05 @ 1244957.9322121
-1000     2000    -1.5661e-07 / 1.34827e-05 / -5.02351e-05 @ 1386942.7853172    -3.3585e-07 / 1.39336e-05 / +5.5643e-05 @ 1402011.9311761    +3.6048e-08 / 1.41027e-05 / +4.83882e-05 @ 1379181.8171313
 -500     2000    -1.865e-07 / 1.14353e-05 / +4.22437e-05 @ 1636037.8784763    -2.0094e-08 / 1.11216e-05 / +3.85306e-05 @ 1567101.2368201    -2.8728e-07 / 1.14362e-05 / -5.16202e-05 @ 1616501.1026787
    0     2000    -7.2404e-08 / 9.53579e-06 / -3.10436e-05 @ 1839477.7523705    -4.3607e-07 / 9.46672e-06 / +3.14238e-05 @ 1835735.4255759    +2.9579e-07 / 9.45493e-06 / +3.5478e-05 @ 1852355.029623
  500     2000    -2.6168e-07 / 6.5647e-06 / +5.70266e-05 @ 2040089.2427949    +9.1351e-08 / 6.43832e-06 / +2.55059e-05 @ 1949509.3163953    +1.0607e-07 / 6.2765e-06 / -2.20093e-05 @ 2046298.3544371
 1000     2000    +6.0206e-08 / 4.24957e-06 / -3.13472e-05 @ 2202987.0182522    -1.3649e-08 / 4.00118e-06 / -1.68184e-05 @ 2129666.6602004    +2.682e-09 / 3.87246e-06 / +1.53873e-05 @ 2261790.9242668
 1500     2000    +7.2537e-08 / 1.49423e-06 / -8.53731e-06 @ 2269919.6625427    -2.9979e-08 / 1.63737e-06 / -1.3517e-05 @ 2394738.8651766    -1.3253e-08 / 1.68027e-06 / -1.53732e-05 @ 2383781.6317129
 2000     2000    -2.1481e-08 / 1.5541e-06 / -1.00663e-05 @ 2634065.9580736    -5.0396e-08 / 1.51631e-06 / -8.73716e-06 @ 2625479.1922595    -6.6436e-08 / 1.56915e-06 / -1.13593e-05 @ 2593795.5633339
 2500     2004    +2.8143e-07 / 4.23326e-06 / +1.93361e-05 @ 2750212.8767728    +5.4207e-08 / 4.01064e-06 / +1.67385e-05 @ 2764182.5599834    -6.0755e-08 / 3.97266e-06 / +1.70687e-05 @ 2809472.6287197

Moon 30°    Today    Candidate    Fallback
  all   802257    -7.4123e-07 / 3.37501e-05 / +0.00538266 @ 2574198.2498629    +2.256e-08 / 9.95081e-06 / +9.38664e-05 @ 1013314.1334847    +3.0408e-08 / 9.94956e-06 / -7.92375e-05 @ 1005873.4748333
-2000    80210    -7.014e-07 / 4.21356e-05 / +0.00473693 @ 1039877.6187998    +5.9512e-08 / 1.87709e-05 / +9.38664e-05 @ 1013314.1334847    +1.6879e-07 / 1.87961e-05 / -7.92375e-05 @ 1005873.4748333
-1500    80210    -6.9404e-07 / 3.51994e-05 / -0.00392292 @ 1208200.4357024    +1.5053e-07 / 1.675e-05 / -7.38646e-05 @ 1179228.5432388    +5.4926e-09 / 1.66979e-05 / -7.51847e-05 @ 1206215.0846577
-1000    80210    -4.621e-07 / 3.67085e-05 / +0.00513502 @ 1510921.9204567    +2.0134e-08 / 1.14115e-05 / +4.67826e-05 @ 1374771.2949121    -1.5653e-09 / 1.14257e-05 / +5.22014e-05 @ 1398934.880304
 -500    80209    -7.5375e-07 / 3.13085e-05 / +0.00410511 @ 1665688.8193225    -4.0005e-09 / 9.42718e-06 / -4.17837e-05 @ 1660355.0159943    +6.3746e-08 / 9.4697e-06 / -4.2005e-05 @ 1693917.2832416
    0    80210    -8.4374e-07 / 3.08896e-05 / -0.00424122 @ 1757205.5805425    +2.2097e-08 / 8.93857e-06 / +4.26487e-05 @ 1752926.663752    +4.7703e-08 / 8.90695e-06 / +4.50496e-05 @ 1752316.2162622
  500    80210    -8.8515e-07 / 3.10582e-05 / -0.00377446 @ 1944430.3568579    +3.4105e-09 / 5.26728e-06 / -2.33616e-05 @ 1914260.8195241    +1.6056e-08 / 5.2499e-06 / -2.67686e-05 @ 2079173.7647402
 1000    80209    -7.4338e-07 / 3.06974e-05 / -0.0050896 @ 2112458.0551219    -1.19e-08 / 3.6672e-06 / +1.80549e-05 @ 2131722.5105268    -5.8974e-09 / 3.67171e-06 / +2.03094e-05 @ 2132382.6458033
 1500    80210    -8.4608e-07 / 3.29907e-05 / -0.00384787 @ 2372002.5901702    -1.2436e-08 / 1.39373e-06 / +9.72454e-06 @ 2275365.7791251    -8.626e-10 / 1.38844e-06 / -9.16203e-06 @ 2275276.4169228
 2000    80210    -7.4162e-07 / 3.95073e-05 / +0.00538266 @ 2574198.2498629    -2.6828e-09 / 1.37866e-06 / +8.9275e-06 @ 2625275.0759674    +1.1574e-09 / 1.39181e-06 / -1.03438e-05 @ 2604146.8761232
 2500    80369    -7.4105e-07 / 2.32256e-05 / +0.00350953 @ 2736706.099198    +9.8573e-10 / 3.66302e-06 / -2.08537e-05 @ 2762480.3398033    +9.5014e-09 / 3.67821e-06 / -2.17078e-05 @ 2811132.6103268

Sunrise    Today    Candidate    Fallback
  all  1826578    +3.2286e-08 / 6.92523e-06 / -6.84096e-05 @ 1159775.1508728    +2.0743e-08 / 5.85936e-06 / -3.64511e-05 @ 1062151.3108431    +2.1923e-08 / 5.86211e-06 / +3.62567e-05 @ 1178509.0865679
-2000   182622    +5.0569e-08 / 1.21925e-05 / -6.84096e-05 @ 1159775.1508728    +1.1401e-07 / 9.67306e-06 / -3.64511e-05 @ 1062151.3108431    +1.003e-07 / 9.66764e-06 / +3.58835e-05 @ 1158054.0993168
-1500   182621    +8.9185e-08 / 1.14021e-05 / +6.60522e-05 @ 1200875.1531241    +4.6789e-08 / 9.65347e-06 / +3.61861e-05 @ 1239139.0468714    +4.2567e-08 / 9.67279e-06 / +3.62567e-05 @ 1178509.0865679
-1000   182621    +2.1676e-08 / 8.76729e-06 / -4.42693e-05 @ 1361913.0204982    +2.9025e-08 / 8.03698e-06 / -3.62498e-05 @ 1399561.0261169    +6.5905e-08 / 8.04799e-06 / +3.44511e-05 @ 1375690.9573051
 -500   182621    +5.7879e-08 / 7.55915e-06 / -4.44201e-05 @ 1610848.8981271    +2.598e-08 / 6.6098e-06 / +2.50976e-05 @ 1611685.8457621    +1.6292e-08 / 6.59943e-06 / +2.4662e-05 @ 1628452.8269616
    0   182622    +3.9789e-08 / 5.91655e-06 / +3.11067e-05 @ 1722076.8834919    +2.2031e-08 / 4.87715e-06 / +1.7112e-05 @ 1807384.7887193    +1.2577e-08 / 4.88397e-06 / +1.70713e-05 @ 1843268.7841239
  500   182621    +3.6195e-08 / 4.07336e-06 / +1.9464e-05 @ 1909022.7727437    -5.6095e-09 / 3.69766e-06 / +1.64109e-05 @ 1915131.7550774    -1.4157e-09 / 3.69049e-06 / +1.54979e-05 @ 1910057.736529
 1000   182621    +6.1716e-09 / 2.56559e-06 / +1.2574e-05 @ 2100468.7766085    -1.197e-08 / 2.18202e-06 / -8.54259e-06 @ 2130328.6963252    -5.466e-09 / 2.18278e-06 / +8.64453e-06 @ 2169334.7064878
 1500   182621    +3.6764e-09 / 1.05043e-06 / +8.26635e-06 @ 2275921.780305    -1.8181e-09 / 8.29178e-07 / +4.10355e-06 @ 2286670.7010734    -2.5055e-09 / 8.26335e-07 / +4.17443e-06 @ 2300536.6906873
 2000   182622    +4.7957e-09 / 1.04818e-06 / +8.36762e-06 @ 2620207.7746294    -3.1079e-09 / 8.26939e-07 / -4.22568e-06 @ 2609641.7971941    -5.1827e-09 / 8.26125e-07 / +4.11932e-06 @ 2602836.7611567
 2500   182986    +1.296e-08 / 2.57237e-06 / +1.23e-05 @ 2752756.7690191    -7.8448e-09 / 2.17887e-06 / -8.24226e-06 @ 2726965.8390591    -3.7876e-09 / 2.17968e-06 / +8.34118e-06 @ 2762261.7780185

Sunset    Today    Candidate    Fallback
  all  1826579    -5.17e-08 / 6.9427e-06 / -6.90541e-05 @ 1247986.5893878    -2.4338e-08 / 5.86166e-06 / +3.65295e-05 @ 996787.7296361    -3.2171e-08 / 5.86063e-06 / -3.64479e-05 @ 1349433.620955
-2000   182622    -1.1479e-07 / 1.22026e-05 / -6.83337e-05 @ 1028840.7423513    -8.7239e-08 / 9.67772e-06 / +3.65295e-05 @ 996787.7296361    -1.0602e-07 / 9.65774e-06 / -3.62915e-05 @ 1033463.8231373
-1500   182622    -1.1675e-07 / 1.14856e-05 / -6.90541e-05 @ 1247986.5893878    -1.0516e-07 / 9.68017e-06 / -3.60844e-05 @ 1335618.5697674    -9.2017e-08 / 9.68989e-06 / -3.64479e-05 @ 1349433.620955
-1000   182621    -1.0388e-07 / 8.79449e-06 / -4.39907e-05 @ 1536164.4275991    -2.4024e-08 / 8.04481e-06 / -3.58943e-05 @ 1371349.6080869    -3.8949e-08 / 8.0516e-06 / -3.62185e-05 @ 1400631.5331141
 -500   182621    -7.257e-08 / 7.53358e-06 / -4.28911e-05 @ 1600228.4134604    -1.4794e-08 / 6.61159e-06 / +2.64055e-05 @ 1560698.3695119    -2.5e-08 / 6.58607e-06 / +2.59762e-05 @ 1637412.3379282
    0   182622    -5.3355e-08 / 5.91757e-06 / -3.16137e-05 @ 1810827.3210086    -8.798e-09 / 4.84485e-06 / +1.68791e-05 @ 1849942.2739797    -2.1226e-08 / 4.86631e-06 / +1.66296e-05 @ 1781717.3152459
  500   182621    -3.9325e-08 / 4.09949e-06 / -2.69664e-05 @ 1926024.3043026    +4.3501e-09 / 3.68166e-06 / -1.60227e-05 @ 1915936.3802814    -1.8787e-08 / 3.69243e-06 / -1.57499e-05 @ 1906021.3801429
 1000   182621    -1.9622e-08 / 2.56241e-06 / +1.26196e-05 @ 2135492.2828288    +6.5597e-10 / 2.16966e-06 / +8.33234e-06 @ 2184012.3306294    -1.6096e-08 / 2.17427e-06 / +8.33062e-06 @ 2143917.2498775
 1500   182621    +3.2154e-09 / 1.05258e-06 / +9.15075e-06 @ 2289839.2757985    -1.0751e-09 / 8.27977e-07 / +4.19033e-06 @ 2316350.1963872    +4.9583e-09 / 8.26424e-07 / +4.09713e-06 @ 2279350.3217926
 2000   182622    +5.353e-09 / 1.05198e-06 / +8.41168e-06 @ 2625647.2879892    -1.1933e-09 / 8.28461e-07 / -4.22067e-06 @ 2584341.3208355    +1.4336e-09 / 8.26609e-07 / +4.18027e-06 @ 2614881.2671757
 2500   182986    -5.3672e-09 / 2.56277e-06 / -1.30225e-05 @ 2759361.2646264    -6.1355e-09 / 2.17869e-06 / +8.6064e-06 @ 2736255.3604155    -1.0051e-08 / 2.17927e-06 / +8.44838e-06 @ 2731507.3594519

Moonrise    Today    Candidate    Fallback
  all  1764725    +4.2498e-09 / 7.02061e-06 / -8.11972e-05 @ 1172289.3042368    -1.4276e-08 / 5.84209e-06 / -3.70058e-05 @ 1249183.1909233    -1.4552e-08 / 5.84104e-06 / +3.70053e-05 @ 1122451.6167032
-2000   176438    +3.8573e-08 / 1.22872e-05 / -8.11972e-05 @ 1172289.3042368    -1.0844e-09 / 9.62576e-06 / +3.65475e-05 @ 1005647.3148555    -3.0416e-08 / 9.60775e-06 / +3.70053e-05 @ 1122451.6167032
-1500   176437    +8.8978e-09 / 1.1614e-05 / -6.9637e-05 @ 1277002.1391178    -5.2301e-08 / 9.62174e-06 / -3.70058e-05 @ 1249183.1909233    -4.6509e-08 / 9.64799e-06 / +3.59325e-05 @ 1324327.6176468
-1000   176437    -2.3198e-08 / 8.90659e-06 / -4.38344e-05 @ 1366819.5784692    -1.6907e-08 / 8.02943e-06 / +3.51442e-05 @ 1372581.6701285    -8.0787e-09 / 8.01474e-06 / -3.57847e-05 @ 1360002.7762153
 -500   176437    -5.5641e-09 / 7.65752e-06 / -4.41121e-05 @ 1619012.5143831    -2.9985e-08 / 6.62159e-06 / +2.49354e-05 @ 1602087.4112125    -1.1747e-08 / 6.60705e-06 / -2.50452e-05 @ 1638456.0117892
    0   176438    -5.735e-09 / 5.99708e-06 / -2.66619e-05 @ 1722108.6268611    -2.8531e-08 / 4.8455e-06 / -1.70486e-05 @ 1805556.5043756    -3.6424e-08 / 4.85706e-06 / -1.69858e-05 @ 1892027.6421433
  500   176437    +3.1418e-09 / 4.16414e-06 / +2.00912e-05 @ 1917783.7501686    -4.7575e-09 / 3.68174e-06 / -1.64931e-05 @ 1904705.9805751    +6.5522e-09 / 3.68856e-06 / +1.63991e-05 @ 1904259.7746597
 1000   176437    +1.1303e-08 / 2.60462e-06 / -1.3173e-05 @ 2098820.2061209    -1.6713e-09 / 2.17314e-06 / -8.50833e-06 @ 2163199.3297098    -7.782e-09 / 2.16595e-06 / -8.4155e-06 @ 2129952.4502979
 1500   176436    +1.7252e-09 / 1.06148e-06 / +7.66682e-06 @ 2282816.9394658    -2.4255e-09 / 8.23303e-07 / +4.26532e-06 @ 2296236.2804223    +1.8185e-09 / 8.24526e-07 / +4.12457e-06 @ 2273781.9155897
 2000   176438    +3.2827e-09 / 1.07177e-06 / +7.10289e-06 @ 2631466.3365779    -3.9791e-09 / 8.26404e-07 / -4.18854e-06 @ 2590709.0279335    -3.1512e-09 / 8.25915e-07 / -4.33039e-06 @ 2582932.7981389
 2500   176790    +1.0059e-08 / 2.60461e-06 / +1.29712e-05 @ 2816231.0866095    -1.1478e-09 / 2.16597e-06 / +8.77077e-06 @ 2816935.8943751    -9.7957e-09 / 2.16913e-06 / +8.34077e-06 @ 2813361.9212498

Moonset    Today    Candidate    Fallback
  all  1764725    -6.8763e-09 / 7.02457e-06 / -6.98128e-05 @ 1089654.5746729    -2.1896e-08 / 5.83485e-06 / -3.70892e-05 @ 1096002.6098556    -2.2639e-08 / 5.83112e-06 / +3.63026e-05 @ 1078996.6218821
-2000   176439    -5.7779e-08 / 1.23242e-05 / -6.98128e-05 @ 1089654.5746729    -5.7176e-08 / 9.6079e-06 / -3.70892e-05 @ 1096002.6098556    -1.1847e-07 / 9.6306e-06 / +3.63026e-05 @ 1078996.6218821
-1500   176437    -1.5557e-08 / 1.16073e-05 / -6.49939e-05 @ 1211990.1366401    -8.6269e-08 / 9.61648e-06 / +3.65724e-05 @ 1276610.3057487    -5.2811e-08 / 9.5949e-06 / -3.5674e-05 @ 1243814.909743
-1000   176436    -1.4781e-08 / 8.92339e-06 / -5.74049e-05 @ 1393963.2395214    -2.2296e-08 / 8.01218e-06 / -3.60426e-05 @ 1391704.8617824    -3.9148e-08 / 8.00929e-06 / -3.22431e-05 @ 1359922.5402472
 -500   176437    +5.3037e-09 / 7.62736e-06 / -4.29917e-05 @ 1649585.2834143    -2.1951e-08 / 6.61326e-06 / -2.58788e-05 @ 1598556.4036738    -1.0209e-08 / 6.57835e-06 / +2.66539e-05 @ 1581958.1792976
    0   176438    +1.1047e-09 / 6.01015e-06 / -3.43335e-05 @ 1807737.7772918    -1.0023e-08 / 4.85002e-06 / -1.68058e-05 @ 1851853.7436444    -4.2297e-09 / 4.84473e-06 / -1.67815e-05 @ 1797371.8398019
  500   176437    +1.2974e-08 / 4.14011e-06 / +2.20338e-05 @ 1916994.5615713    +1.9217e-09 / 3.67174e-06 / +1.69425e-05 @ 1916107.5158705    +1.3025e-08 / 3.68364e-06 / -1.65644e-05 @ 1922341.6502492
 1000   176437    -4.5667e-09 / 2.60887e-06 / -1.55034e-05 @ 2102957.7933385    -1.1383e-08 / 2.16768e-06 / +8.23324e-06 @ 2090077.6575849    -7.7649e-09 / 2.16822e-06 / -8.49149e-06 @ 2110505.4476008
 1500   176437    +3.8651e-09 / 1.06277e-06 / +7.79246e-06 @ 2291217.9021579    -2.2856e-09 / 8.24764e-07 / -4.0954e-06 @ 2281351.8421579    +8.5748e-10 / 8.27571e-07 / -4.23455e-06 @ 2292793.2819509
 2000   176438    +9.3069e-10 / 1.0689e-06 / +8.75553e-06 @ 2612890.7792293    -1.3677e-09 / 8.23983e-07 / +4.08627e-06 @ 2623654.257444    -1.3674e-09 / 8.23884e-07 / +4.06749e-06 @ 2603043.2496925
 2500   176789    -2.6986e-10 / 2.60197e-06 / +1.29426e-05 @ 2745739.5242512    -8.1522e-09 / 2.17527e-06 / -8.3063e-06 @ 2770734.9847801    -6.2993e-09 / 2.17672e-06 / -8.34571e-06 @ 2792817.6781186

Moon target ″    Today    Candidate    Fallback
  all   182584    -3.3489e-07 / 3.5236e-05 / +0.0129082 @ 1577685.1776915    -3.9118e-09 / 5.4286e-06 / -4.64465e-05 @ 1212695.3811124    +1.4608e-08 / 5.45856e-06 / +4.32507e-05 @ 1248115.3583882
-2000    18263    -4.1671e-07 / 1.39352e-05 / -0.000708107 @ 1033675.5066235    -8.5724e-09 / 1.01281e-05 / -4.34206e-05 @ 1148375.424159    +1.0627e-07 / 1.02546e-05 / +4.32426e-05 @ 1074905.4761399
-1500    18262    -3.1643e-07 / 1.29388e-05 / -0.000525661 @ 1332375.3071297    +2.7117e-08 / 9.15111e-06 / -4.64465e-05 @ 1212695.3811124    +6.6501e-09 / 9.25753e-06 / +4.32507e-05 @ 1248115.3583882
-1000    18262    -3.0787e-07 / 1.08088e-05 / -0.000522039 @ 1511915.2110583    -1.4552e-08 / 6.25291e-06 / +2.46461e-05 @ 1355915.2935139    -5.7759e-08 / 6.23208e-06 / +2.41765e-05 @ 1385115.277052
 -500    18262    +3.458e-07 / 9.71114e-05 / +0.0129082 @ 1577685.1776915    -3.555e-08 / 5.23854e-06 / -2.12103e-05 @ 1552845.1903888    +2.2003e-08 / 5.14293e-06 / +2.06711e-05 @ 1681085.1351654
    0    18262    -4.8544e-07 / 1.05056e-05 / -0.00061513 @ 1736775.1167744    -2.3782e-08 / 4.92963e-06 / -2.09068e-05 @ 1860135.0790054    +1.671e-08 / 4.92266e-06 / -2.11182e-05 @ 1723765.1208919
  500    18262    -4.3662e-07 / 1.12553e-05 / -0.000722539 @ 1909305.0635913    +3.5835e-08 / 2.8511e-06 / -1.17103e-05 @ 1914115.0620945    +5.0583e-08 / 2.85246e-06 / -1.16217e-05 @ 1969825.0453738
 1000    18262    -3.2977e-07 / 2.35495e-05 / +0.00231121 @ 2188805.0054219    -1.5486e-08 / 2.02529e-06 / -1.25486e-05 @ 2130545.010881    +8.2487e-09 / 2.01518e-06 / +1.02835e-05 @ 2123865.0117279
 1500    18262    -5.6581e-07 / 2.67715e-05 / -0.00271402 @ 2400484.9993485    +9.476e-09 / 7.71806e-07 / +4.86532e-06 @ 2286045.001048    -1.9584e-10 / 7.67048e-07 / +4.48173e-06 @ 2299365.0007501
 2000    18263    -3.5297e-07 / 8.58127e-06 / -0.000377798 @ 2458805.0000869    +6.1293e-09 / 7.57011e-07 / -4.48712e-06 @ 2599145.0116628    -1.0653e-09 / 7.7335e-07 / -4.79288e-06 @ 2615015.0136126
 2500    18224    -4.8336e-07 / 3.04008e-05 / -0.00391337 @ 2682845.0235226    -1.9767e-08 / 2.01967e-06 / -9.65812e-06 @ 2815995.0504054    -5.4094e-09 / 2.03474e-06 / -1.19243e-05 @ 2751465.0361475

Sun sidereal ″    Today    Candidate    Fallback
  all   182584    -5.2452e-09 / 5.91598e-07 / +0.000155382 @ 2785495.0433783    -1.4247e-09 / 4.69959e-07 / +3.46669e-06 @ 1240835.3630019    +1.7967e-09 / 4.67437e-07 / -3.26078e-06 @ 1149915.4231015
-2000    18263    -1.0639e-08 / 7.93381e-07 / +3.48336e-06 @ 1056345.4897455    -1.1921e-08 / 8.41889e-07 / +3.35714e-06 @ 1103575.4554989    +1.8232e-08 / 8.43789e-07 / -3.26078e-06 @ 1149915.4231015
-1500    18262    +3.3545e-09 / 7.21761e-07 / -2.93212e-06 @ 1263365.3488189    -1.2206e-08 / 7.64794e-07 / +3.46669e-06 @ 1240835.3630019    -5.3017e-10 / 7.63168e-07 / +3.158e-06 @ 1240135.3634471
-1000    18262    -1.2668e-08 / 5.23679e-07 / -2.32646e-06 @ 1371915.284435    +1.1812e-08 / 6.07746e-07 / +2.37207e-06 @ 1370935.284987    -1.4714e-08 / 5.9102e-07 / +2.26234e-06 @ 1421315.2573009
 -500    18262    -3.668e-09 / 4.45381e-07 / -1.71768e-06 @ 1567685.1826521    +8.1044e-09 / 4.94561e-07 / +2.00494e-06 @ 1679625.1356793    +2.493e-09 / 4.89199e-07 / +1.84977e-06 @ 1681505.1350179
    0    18262    -3.5452e-10 / 3.90296e-07 / +1.52807e-06 @ 1770845.1063022    -9.8672e-09 / 3.92391e-07 / -1.58834e-06 @ 1806325.0955777    +1.4707e-08 / 3.93228e-07 / +1.47716e-06 @ 1853715.081014
  500    18262    -1.1141e-08 / 2.54119e-07 / -1.2396e-06 @ 1942845.0533221    +7.5044e-10 / 2.79975e-07 / -1.12105e-06 @ 1945625.0524888    -1.1325e-09 / 2.75668e-07 / -1.22219e-06 @ 1906965.0643225
 1000    18262    -3.2386e-09 / 1.67028e-07 / -7.60892e-07 @ 2093925.0161745    +4.8802e-09 / 1.7384e-07 / +8.59414e-07 @ 2129675.0109884    -4.5134e-09 / 1.78365e-07 / +8.2377e-07 @ 2105395.0143425
 1500    18262    -6.2389e-09 / 6.87853e-08 / -6.35979e-07 @ 2341704.9993621    -1.6366e-09 / 6.62977e-08 / -7.44788e-07 @ 2450544.9999822    +1.7716e-09 / 6.76543e-08 / -3.64453e-07 @ 2291385.0009167
 2000    18263    -7.0505e-09 / 6.99203e-08 / -5.17838e-07 @ 2627655.0152657    -1.411e-09 / 6.76199e-08 / -6.15197e-07 @ 2554005.0068814    -9.2298e-11 / 6.78931e-08 / -7.0785e-07 @ 2462235.0001518
 2500    18224    -7.9904e-10 / 1.2748e-06 / +0.000155382 @ 2785495.0433783    -2.7553e-09 / 1.70361e-07 / +1.29596e-06 @ 2741655.0341824    +1.7442e-09 / 1.7297e-07 / -7.4812e-07 @ 2753965.0366568

Moon sidereal ″    Today    Candidate    Fallback
  all   182584    -5.3459e-07 / 9.44626e-05 / -0.032003 @ 2041135.026672    +6.3007e-09 / 5.4768e-06 / -4.27572e-05 @ 1249195.3577062    +2.0235e-08 / 5.46001e-06 / -0.000105421 @ 2603525.012187
-2000    18263    -3.7096e-07 / 1.45892e-05 / -0.000821912 @ 1104515.4548299    +1.5659e-08 / 1.02705e-05 / +3.95855e-05 @ 1085695.4683181    +4.7028e-08 / 1.02593e-05 / -4.73806e-05 @ 1145675.4260162
-1500    18262    +3.5355e-08 / 0.000145673 / +0.0183396 @ 1330175.3084179    +3.3536e-08 / 9.25117e-06 / -4.27572e-05 @ 1249195.3577062    +4.176e-08 / 9.20184e-06 / +4.1813e-05 @ 1238655.3643892
-1000    18262    -4.2675e-07 / 1.8826e-05 / -0.00215108 @ 1503265.2152764    +7.943e-09 / 6.31324e-06 / +3.07329e-05 @ 1375165.2826082    +5.3246e-08 / 6.24943e-06 / +2.66955e-05 @ 1394395.2719193
 -500    18262    -2.6307e-07 / 8.86604e-06 / +0.00015032 @ 1599075.1676812    -2.5544e-08 / 5.21709e-06 / +2.11677e-05 @ 1553005.1903028    -4.3442e-09 / 5.21525e-06 / -2.33353e-05 @ 1694105.1306644
    0    18262    -4.2305e-07 / 3.49106e-05 / -0.00380422 @ 1888145.0701973    +2.2678e-08 / 4.89347e-06 / +1.98332e-05 @ 1840665.0850717    +4.5715e-08 / 4.8713e-06 / -2.47881e-05 @ 1810785.0942251
  500    18262    -1.8908e-06 / 0.000237545 / -0.032003 @ 2041135.026672    +6.1499e-09 / 2.91871e-06 / -1.2059e-05 @ 1904005.0652506    -1.9984e-08 / 2.84908e-06 / +1.38041e-05 @ 1908305.0639035
 1000    18262    -1.8708e-07 / 2.30281e-05 / +0.00294935 @ 2179095.006123    +2.5053e-08 / 2.01221e-06 / -9.74645e-06 @ 2127925.0112071    +2.5285e-08 / 2.04099e-06 / -9.84123e-06 @ 2101585.0149331
 1500    18262    -3.9241e-07 / 7.58958e-06 / -0.000328884 @ 2285875.0010525    +4.1847e-09 / 7.88057e-07 / -4.49543e-06 @ 2292055.0009013    +1.6116e-09 / 7.69291e-07 / -5.5037e-06 @ 2282825.001134
 2000    18263    -1.0294e-06 / 9.50698e-05 / -0.0128029 @ 2603525.012187    -8.9858e-10 / 7.74262e-07 / -4.95496e-06 @ 2602865.0121073    +9.2081e-10 / 1.09936e-06 / -0.000105421 @ 2603525.012187
 2500    18224    -3.9738e-07 / 8.64779e-06 / -0.000466716 @ 2696355.0258015    -2.582e-08 / 2.00527e-06 / -1.01006e-05 @ 2800235.0467098    +1.1093e-08 / 2.01641e-06 / -1.01869e-05 @ 2764655.0388738

Sun constellation ″    Today    Candidate    Fallback
  all   182584    -1.1192e-08 / 4.57015e-07 / +3.62681e-06 @ 1244835.3604633    +1.3685e-09 / 4.50854e-07 / -3.34129e-06 @ 1168705.4103047    +6.9258e-10 / 4.48282e-07 / +3.34807e-06 @ 1130695.436394
-2000    18263    -3.9004e-09 / 8.3073e-07 / -3.4775e-06 @ 1059935.4870989    +1.219e-09 / 7.98921e-07 / -3.34129e-06 @ 1168705.4103047    -6.8086e-09 / 7.89446e-07 / +3.34807e-06 @ 1130695.436394
-1500    18262    -3.2449e-09 / 7.53976e-07 / +3.62681e-06 @ 1244835.3604633    +3.7496e-11 / 7.40415e-07 / +3.32196e-06 @ 1278595.339391    -2.4204e-10 / 7.4137e-07 / -3.34083e-06 @ 1192085.3946557
-1000    18262    -1.0804e-09 / 5.57846e-07 / -2.23957e-06 @ 1514485.209813    -5.6621e-10 / 5.76377e-07 / +2.79966e-06 @ 1399215.2692724    +6.2201e-09 / 5.717e-07 / -2.67307e-06 @ 1382785.2783481
 -500    18262    -1.3219e-08 / 4.68282e-07 / -2.2584e-06 @ 1613875.1611809    +4.0483e-09 / 4.78637e-07 / -2.25446e-06 @ 1677965.1362661    +4.9572e-09 / 4.72263e-07 / -2.03993e-06 @ 1592845.1705178
    0    18262    -1.4555e-08 / 3.979e-07 / -1.94613e-06 @ 1731885.1183121    +5.0888e-09 / 3.85437e-07 / -1.77741e-06 @ 1849995.0821744    +3.0279e-10 / 3.85325e-07 / -1.63531e-06 @ 1730995.1185932
  500    18262    -1.3474e-08 / 2.62395e-07 / -1.34267e-06 @ 1916305.0614158    +1.3315e-09 / 2.64738e-07 / -1.27342e-06 @ 1904425.0651187    +3.3971e-09 / 2.67403e-07 / -1.31574e-06 @ 1954705.0497884
 1000    18262    -1.614e-08 / 1.71871e-07 / -9.76639e-07 @ 2113085.0132043    +7.6381e-10 / 1.67154e-07 / +9.83784e-07 @ 2251775.00217    +5.1626e-10 / 1.6799e-07 / +1.01456e-06 @ 2118195.0124873
 1500    18262    -1.4939e-08 / 7.68084e-08 / -6.32498e-07 @ 2347704.999379    -9.6522e-10 / 6.86342e-08 / +8.01958e-07 @ 2380844.9994033    +1.8829e-10 / 6.84191e-08 / +1.1236e-06 @ 2393204.9993225
 2000    18263    -1.4099e-08 / 7.63165e-08 / -6.62886e-07 @ 2598485.0115848    +8.6019e-10 / 6.88709e-08 / +9.29923e-07 @ 2587615.0103339    -4.7231e-10 / 6.96167e-08 / +8.56643e-07 @ 2576675.0091413
 2500    18224    -1.7282e-08 / 1.75296e-07 / -2.89566e-06 @ 2684385.0237772    +1.8689e-09 / 1.68758e-07 / +1.20129e-06 @ 2785515.0433827    -1.1363e-09 / 1.69537e-07 / +1.00907e-06 @ 2689665.0246603

Moon constellation ″    Today    Candidate    Fallback
  all   182584    -2.4893e-06 / 9.61e-06 / -0.000598204 @ 2532915.0050353    +5.6269e-08 / 5.43753e-06 / +4.5317e-05 @ 1194685.3929342    +5.8847e-08 / 5.4299e-06 / +4.93043e-05 @ 1236765.3655941
-2000    18263    -2.5196e-06 / 1.31527e-05 / +0.000184941 @ 995095.5360028    +1.6029e-07 / 1.02106e-05 / -4.36314e-05 @ 1111385.4499552    +1.26e-07 / 1.01912e-05 / -4.51476e-05 @ 1056035.4899744
-1500    18262    -2.5037e-06 / 1.24085e-05 / +0.000334593 @ 1276095.3409297    +5.8293e-08 / 9.16393e-06 / +4.5317e-05 @ 1194685.3929342    +1.2061e-07 / 9.18941e-06 / +4.93043e-05 @ 1236765.3655941
-1000    18262    -2.4921e-06 / 9.94763e-06 / -0.000184332 @ 1417975.2590928    +5.5035e-08 / 6.21818e-06 / +2.23757e-05 @ 1362265.2898937    +8.3049e-08 / 6.21703e-06 / +2.34942e-05 @ 1380475.2796362
 -500    18262    -2.4493e-06 / 9.46572e-06 / +0.000205106 @ 1551835.190933    +1.097e-07 / 5.171e-06 / -2.13615e-05 @ 1546365.1939219    +6.4767e-08 / 5.16739e-06 / +2.38873e-05 @ 1698605.1291413
    0    18262    -2.4687e-06 / 8.84568e-06 / -0.000157075 @ 1768085.1071395    +7.8509e-08 / 4.9346e-06 / +2.11887e-05 @ 1783275.1025425    +6.9471e-08 / 4.86027e-06 / +2.13915e-05 @ 1810585.0942858
  500    18262    -2.4575e-06 / 7.89297e-06 / -0.000204044 @ 1996345.0379437    +4.168e-08 / 2.87859e-06 / +1.23819e-05 @ 1916645.0613106    +3.8567e-08 / 2.87589e-06 / +1.12346e-05 @ 2001455.036568
 1000    18262    -2.4795e-06 / 8.33288e-06 / +0.000498179 @ 2095155.0159702    +1.6607e-08 / 2.00263e-06 / +9.97148e-06 @ 2122095.0119609    +3.3081e-08 / 2.01275e-06 / -9.66764e-06 @ 2096395.0157663
 1500    18262    -2.5014e-06 / 7.39195e-06 / +0.000205281 @ 2363934.9994316    +7.0409e-09 / 7.82153e-07 / +6.45993e-06 @ 2273805.0013986    +1.7611e-08 / 7.66231e-07 / -4.46623e-06 @ 2274695.0013711
 2000    18263    -2.5102e-06 / 8.8234e-06 / -0.000598204 @ 2532915.0050353    +1.3617e-08 / 7.68128e-07 / -4.94017e-06 @ 2626475.0151076    +1.939e-09 / 7.56889e-07 / +4.52431e-06 @ 2614965.0136063
 2500    18224    -2.5116e-06 / 8.09117e-06 / -0.000381766 @ 2729215.0317674    +2.1838e-08 / 2.03062e-06 / -1.08647e-05 @ 2747905.0354282    +3.3322e-08 / 2.00466e-06 / -9.87484e-06 @ 2769435.0398857

solar peak, s    candidate
  all    11893    -5.9312e-07 / 7.44567e-05 / +0.000735958 @ 1537342.2655663
-2000     1200    +1.0973e-06 / 0.000110873 / -0.00063634 @ 1102887.9724082
-1500     1200    -3.1356e-06 / 0.000118028 / +0.000563214 @ 1268022.9972601
-1000     1192    +1.552e-06 / 0.000121415 / +0.000735958 @ 1537342.2655663
 -500     1180    -2.5387e-06 / 6.84623e-05 / -0.000356045 @ 1549331.7680627
    0     1168    -3.8702e-06 / 6.16619e-05 / -0.000357217 @ 1755572.9361682
  500     1184    +1.2984e-06 / 5.23683e-05 / +0.000242426 @ 1928504.0663253
 1000     1187    -4.0999e-07 / 3.37728e-05 / -0.000128942 @ 2104418.0872991
 1500     1192    +4.203e-07 / 2.01363e-05 / +9.26581e-05 @ 2310305.6176859
 2000     1194    +3.2156e-07 / 2.0798e-05 / -9.57023e-05 @ 2616715.2093616
 2500     1196    -7.3372e-07 / 3.32231e-05 / -0.000186658 @ 2783444.3982681

lunar peak, s    candidate
  all    12071    -2.9149e-07 / 7.56278e-05 / -0.000777598 @ 1523507.0198237
-2000     1223    -4.3513e-07 / 0.000112478 / -0.000542283 @ 1046706.2524086
-1500     1211    -2.2852e-06 / 0.000113893 / -0.000561838 @ 1262161.7218778
-1000     1202    -5.3423e-07 / 0.000129376 / -0.000777598 @ 1523507.0198237
 -500     1191    +4.9204e-07 / 6.94071e-05 / +0.000334916 @ 1551561.2395684
    0     1190    +1.6247e-06 / 6.11841e-05 / +0.000298793 @ 1740143.5363465
  500     1205    -2.2654e-06 / 5.52638e-05 / -0.000254046 @ 1923823.9535633
 1000     1217    +4.3235e-07 / 3.52082e-05 / +0.000163063 @ 2176191.9503291
 1500     1216    -5.8766e-07 / 2.08741e-05 / -9.07343e-05 @ 2295229.8274003
 2000     1208    +4.1113e-07 / 2.15648e-05 / -0.000105726 @ 2600458.3080067
 2500     1208    +2.6928e-07 / 3.23946e-05 / +0.000162949 @ 2797161.2027182

FW and horizon checks    max matrix error    GAST ″    GAST with 06A inputs ″
  all  1826578    +1.3918e-16 / 1.54235e-16 / +6.66134e-16 @ 1048513    -0.00018221 / 0.00152523 / +0.0142388 @ 1007600    -2.4809e-08 / 0.00142675 / +0.0136514 @ 1001015
-2000   182622    +1.4577e-16 / 1.59141e-16 / +6.66134e-16 @ 1048513    -0.00020836 / 0.00351478 / +0.0142388 @ 1007600    +2.9968e-06 / 0.00348724 / +0.0136514 @ 1001015
-1500   182621    +1.4539e-16 / 1.58777e-16 / +6.66134e-16 @ 1326790    -0.00017199 / 0.00234812 / +0.00909307 @ 1177445    -8.8347e-06 / 0.00230081 / +0.00958369 @ 1174760
-1000   182621    +1.4437e-16 / 1.57922e-16 / +5.55112e-16 @ 1356581    -0.00046229 / 0.00157132 / +0.00616807 @ 1414856    +9.4289e-06 / 0.0014249 / +0.00593944 @ 1368094
 -500   182621    +1.3816e-16 / 1.52306e-16 / +5.55112e-16 @ 1543044    -0.0001486 / 0.000951583 / -0.00470251 @ 1540659    -7.161e-06 / 0.000802823 / +0.00338885 @ 1544141
    0   182622    +1.3539e-16 / 1.50286e-16 / +5.55112e-16 @ 1745516    -0.00021205 / 0.00066938 / -0.00351995 @ 1744479    +6.4914e-06 / 0.000399885 / +0.00178335 @ 1725549
  500   182621    +1.3631e-16 / 1.51745e-16 / +5.55112e-16 @ 1923499    -0.00010592 / 0.000564497 / -0.00272994 @ 2085861    -4.6554e-06 / 0.000173972 / +0.000857418 @ 1908536
 1000   182621    +1.3649e-16 / 1.52537e-16 / +5.55112e-16 @ 2092548    -0.00025378 / 0.000599645 / -0.00304566 @ 2092446    +2.0947e-06 / 7.75522e-05 / +0.000299928 @ 2091168
 1500   182621    +1.3681e-16 / 1.53422e-16 / +6.66134e-16 @ 2299483    -0.00013411 / 0.000529588 / -0.00302183 @ 2351045    +6.0651e-07 / 9.94984e-05 / -0.000239293 @ 2324008
 2000   182622    +1.3669e-16 / 1.53307e-16 / +5.55112e-16 @ 2461221    +0.00014827 / 0.000525789 / +0.00260025 @ 2535961    -2.7038e-06 / 7.92339e-05 / -0.000242748 @ 2633233
 2500   182986    +1.3647e-16 / 1.52616e-16 / +6.66134e-16 @ 2734141    -0.0002731 / 0.000584953 / -0.00271451 @ 2690352    +1.4855e-06 / 0.000135431 / -0.000667856 @ 2813263
~~~

</details>

<details>
<summary>PS C720 controls</summary>

~~~text
C720 λ    
  all  1826578    -0.00054204 / 0.271997 / +1.11806 @ 992099
-2000   182622    +0.00037935 / 0.574887 / +1.11806 @ 992099
-1500   182621    +9.2557e-05 / 0.439773 / +0.940698 @ 1175808
-1000   182621    -0.0034493 / 0.324631 / +0.744788 @ 1373043
 -500   182621    -0.0032428 / 0.228502 / +0.592079 @ 1542888
    0   182622    -0.0019621 / 0.152822 / +0.468579 @ 1733182
  500   182621    -0.0017923 / 0.103093 / +0.361095 @ 1909584
 1000   182621    -0.0012183 / 0.080597 / +0.305628 @ 2106463
 1500   182621    +0.001826 / 0.0759364 / -0.270561 @ 2285993
 2000   182622    +0.0027972 / 0.0758439 / +0.273267 @ 2452355
 2500   182986    +0.0011459 / 0.0804326 / +0.291566 @ 2799708

C720 λ before nutation    
  all  1826578    +3.1771e-05 / 0.00332561 / -0.0190228 @ 2809721
-2000   182622    +0.001144 / 0.00395502 / +0.0179876 @ 993141
-1500   182621    +0.00025995 / 0.00325774 / -0.0137071 @ 1184809
-1000   182621    -0.0013275 / 0.00329642 / -0.0127726 @ 1475638
 -500   182621    -3.6143e-05 / 0.00271305 / +0.0128536 @ 1581879
    0   182622    +0.0011119 / 0.00322847 / -0.0122899 @ 1846639
  500   182621    -0.00027328 / 0.00337488 / +0.0116337 @ 1950452
 1000   182621    -0.0010177 / 0.00304609 / -0.0131059 @ 2185292
 1500   182621    +0.00092032 / 0.00298779 / +0.0119272 @ 2429679
 2000   182622    +0.00080209 / 0.00330084 / +0.0142467 @ 2602681
 2500   182986    -0.0012633 / 0.00389776 / -0.0190228 @ 2809721

C720 λ + shared    
  all  1826578    -0.00016403 / 0.00343119 / -0.0190582 @ 2809721
-2000   182622    +0.00093171 / 0.00396498 / +0.0190076 @ 1010274
-1500   182621    +8.5214e-05 / 0.00324739 / -0.0140494 @ 1184810
-1000   182621    -0.0018358 / 0.0036362 / -0.013826 @ 1474077
 -500   182621    -0.00018975 / 0.00276066 / +0.0130428 @ 1581878
    0   182622    +0.00087389 / 0.00320665 / -0.0119737 @ 1846638
  500   182621    -0.00038374 / 0.00357289 / -0.0121492 @ 2054482
 1000   182621    -0.0012968 / 0.00319234 / -0.0136737 @ 2185292
 1500   182621    +0.00077348 / 0.00302989 / +0.0117859 @ 2308652
 2000   182622    +0.00096659 / 0.00338825 / +0.0144694 @ 2602682
 2500   182986    -0.0015623 / 0.00408796 / -0.0190582 @ 2809721

C720 β    
  all  1826578    +4.498e-08 / 0.000698088 / +0.00428142 @ 1055264
-2000   182622    +9.6636e-07 / 0.000923766 / +0.00428142 @ 1055264
-1500   182621    +1.1683e-07 / 0.000750097 / +0.00378454 @ 1201240
-1000   182621    -8.8915e-07 / 0.00062621 / +0.0035472 @ 1364150
 -500   182621    +1.7389e-07 / 0.000597271 / +0.00287099 @ 1541656
    0   182622    +1.8686e-07 / 0.000589447 / +0.00241113 @ 1725014
  500   182621    +9.8168e-08 / 0.000584421 / -0.00229662 @ 1915380
 1000   182621    -3.0015e-07 / 0.000604388 / -0.00278594 @ 2196242
 1500   182621    -4.0243e-08 / 0.000607753 / -0.0029398 @ 2370831
 2000   182622    -9.3703e-08 / 0.000712042 / -0.00319309 @ 2622497
 2500   182986    +2.3056e-07 / 0.000881575 / +0.00380713 @ 2811716

C720 km    
  all  1826578    +1.6493e-05 / 1.57847 / -8.3936 @ 2781262
-2000   182622    +0.0015932 / 1.87765 / -7.91662 @ 1034939
-1500   182621    -0.0039715 / 1.5825 / -6.36837 @ 1225234
-1000   182621    +0.00063512 / 1.51044 / -6.10992 @ 1529990
 -500   182621    +0.0014713 / 1.45559 / -5.59011 @ 1643709
    0   182622    -0.00073393 / 1.4276 / +5.71894 @ 1807089
  500   182621    +0.00035812 / 1.43757 / +5.52414 @ 1949809
 1000   182621    +0.0005029 / 1.47875 / -5.73371 @ 2222923
 1500   182621    +0.0024088 / 1.50272 / -6.13649 @ 2325783
 2000   182622    +0.00070503 / 1.60117 / -7.26841 @ 2619818
 2500   182986    -0.0027985 / 1.83588 / -8.3936 @ 2781262
~~~

</details>

<details>
<summary>Nutation against 06A in arcseconds</summary>

~~~text
Linear 5    Δψ    Δε
  all  1826578    -0.00057381 / 0.272026 / +1.11935 @ 992099    -0.00061165 / 0.146312 / +0.58335 @ 990668
-2000   182622    -0.00076463 / 0.574997 / +1.11935 @ 992099    -0.00094943 / 0.316012 / +0.58335 @ 990668
-1500   182621    -0.00016739 / 0.439752 / +0.938859 @ 1175808    -4.9354e-05 / 0.241242 / +0.464706 @ 1187766
-1000   182621    -0.0021217 / 0.324629 / +0.745741 @ 1373043    +0.00098643 / 0.175132 / +0.366616 @ 1357611
 -500   182621    -0.0032066 / 0.228521 / +0.597547 @ 1542888    +0.00016268 / 0.11986 / +0.281646 @ 1548042
    0   182622    -0.003074 / 0.152895 / +0.470911 @ 1733182    -0.00083417 / 0.0766706 / +0.204612 @ 1738336
  500   182621    -0.001519 / 0.103092 / +0.361781 @ 1930417    -0.0011366 / 0.0458171 / +0.154072 @ 1908181
 1000   182621    -0.00020066 / 0.0806287 / +0.300743 @ 2106463    -0.0015921 / 0.0295337 / +0.116493 @ 2098831
 1500   182621    +0.00090569 / 0.0759823 / -0.269931 @ 2285993    -0.00086361 / 0.0256658 / +0.0921308 @ 2296065
 2000   182622    +0.0019951 / 0.0758584 / +0.268223 @ 2452355    -0.0011527 / 0.025506 / +0.0936571 @ 2622230
 2500   182986    +0.0024092 / 0.0804626 / +0.287306 @ 2799708    -0.00068751 / 0.0292487 / +0.118472 @ 2792075

Linear 77    Δψ    Δε
  all  1826578    +0.00036122 / 0.261112 / -0.95786 @ 995685    +0.00021967 / 0.144016 / -0.524997 @ 994075
-2000   182622    +0.0023827 / 0.569847 / -0.95786 @ 995685    -0.0012612 / 0.314932 / -0.524997 @ 994075
-1500   182621    +0.003065 / 0.432977 / -0.747464 @ 1179204    +5.236e-05 / 0.23982 / +0.406547 @ 1174064
-1000   182621    +0.00089558 / 0.315396 / -0.556157 @ 1355988    +0.0014906 / 0.173173 / +0.298991 @ 1357583
 -500   182621    -0.00067149 / 0.215266 / -0.393754 @ 1539533    +0.0010221 / 0.116993 / -0.208939 @ 1544673
    0   182622    -0.0012515 / 0.132428 / -0.252055 @ 1723052    +0.00030661 / 0.0721233 / +0.135244 @ 1724662
  500   182621    -0.00056948 / 0.0694901 / -0.144051 @ 1906588    +0.00018237 / 0.0378009 / -0.0771469 @ 1905004
 1000   182621    -0.000209 / 0.0270254 / -0.0652059 @ 2090132    -0.00021111 / 0.0144766 / +0.0337976 @ 2091906
 1500   182621    -5.8627e-05 / 0.00493842 / -0.0167763 @ 2273838    +0.00045841 / 0.00266659 / +0.00846745 @ 2275231
 2000   182622    +0.00015605 / 0.00504172 / -0.0172345 @ 2633839    -1.1191e-05 / 0.00266567 / +0.00891089 @ 2628950
 2500   182986    -0.00012615 / 0.0278501 / -0.0664689 @ 2810763    +0.0001679 / 0.014881 / -0.0353442 @ 2815906

Polynomial 5    Δψ    Δε
  all  1826578    -0.0011264 / 0.0762947 / +0.270141 @ 1990320    -0.00059264 / 0.0260125 / +0.0954069 @ 1143470
-2000   182622    -0.003377 / 0.0771308 / -0.252911 @ 1103324    +0.00081242 / 0.026863 / +0.0954069 @ 1143470
-1500   182621    -0.0034036 / 0.0769686 / +0.26275 @ 1331050    -0.00010309 / 0.0266586 / +0.093455 @ 1198249
-1000   182621    -0.0035109 / 0.0767888 / -0.264957 @ 1503995    -8.8076e-05 / 0.0264669 / +0.092506 @ 1408271
 -500   182621    -0.0026714 / 0.0765577 / -0.267224 @ 1565359    -0.00069951 / 0.0262798 / +0.0923405 @ 1632895
    0   182622    -0.0020474 / 0.0763401 / +0.267541 @ 1731721    -0.00099571 / 0.0260986 / +0.0896724 @ 1721649
  500   182621    -0.0010523 / 0.0761311 / +0.270141 @ 1990320    -0.00091323 / 0.0259036 / +0.0857698 @ 2067541
 1000   182621    -0.00026776 / 0.0759665 / -0.268402 @ 2224629    -0.0014306 / 0.0257408 / +0.086077 @ 2268676
 1500   182621    +0.00081786 / 0.0758239 / +0.269306 @ 2390991    -0.00085075 / 0.0255334 / +0.0869327 @ 2323455
 2000   182622    +0.0020039 / 0.0756989 / +0.268216 @ 2452355    -0.0011028 / 0.0253653 / +0.0864234 @ 2594841
 2500   182986    +0.0022383 / 0.0755235 / +0.265709 @ 2649590    -0.00055513 / 0.0251614 / +0.0886992 @ 2758101

Polynomial 12    Δψ    Δε
  all  1826578    -0.0011273 / 0.0166552 / +0.0623933 @ 2549129    -0.00059182 / 0.00517129 / +0.0207892 @ 1116079
-2000   182622    -0.0033811 / 0.0167248 / -0.0620129 @ 1155207    +0.00081295 / 0.0051896 / +0.0207892 @ 1116079
-1500   182621    -0.003402 / 0.016751 / -0.0615628 @ 1352442    -0.00010137 / 0.00512309 / +0.019949 @ 1181374
-1000   182621    -0.0035116 / 0.016803 / -0.0620932 @ 1413806    -8.6508e-05 / 0.00512597 / +0.0198359 @ 1385002
 -500   182621    -0.0026723 / 0.0166752 / -0.061348 @ 1617243    -0.00069855 / 0.00514749 / +0.0191481 @ 1700843
    0   182622    -0.002044 / 0.0165953 / -0.0621775 @ 1814477    -0.00099529 / 0.00520413 / +0.0185488 @ 1738748
  500   182621    -0.0010549 / 0.0165154 / -0.0614386 @ 1937206    -0.0009136 / 0.00517547 / +0.0183238 @ 2040150
 1000   182621    -0.00026826 / 0.0165219 / -0.060605 @ 2134441    -0.0014308 / 0.00527897 / +0.0182285 @ 2101514
 1500   182621    +0.00081677 / 0.0165599 / +0.0604091 @ 2351894    -0.00084984 / 0.00514496 / +0.0184801 @ 2350846
 2000   182622    +0.0019998 / 0.0166824 / +0.0623933 @ 2549129    -0.0011015 / 0.0052072 / +0.0182263 @ 2577933
 2500   182986    +0.0022379 / 0.0167205 / +0.0623005 @ 2807728    -0.00055383 / 0.0051139 / +0.0186553 @ 2686222

Polynomial 24    Δψ    Δε
  all  1826578    -0.0001956 / 0.00493996 / +0.0200719 @ 1020568    +0.00024672 / 0.00170065 / +0.00694273 @ 1412585
-2000   182622    -0.00021009 / 0.00492789 / +0.0200719 @ 1020568    +0.00053097 / 0.00180362 / +0.00648261 @ 1066693
-1500   182621    -0.00017603 / 0.00493259 / +0.0186516 @ 1217803    +2.1114e-05 / 0.00170121 / +0.00621266 @ 1348117
-1000   182621    -0.00050852 / 0.00497848 / +0.0182211 @ 1482603    +0.00043061 / 0.00175373 / +0.00694273 @ 1412585
 -500   182621    -0.00015358 / 0.00495443 / +0.0190916 @ 1679838    +0.00016912 / 0.00169909 / +0.00653014 @ 1698573
    0   182622    -0.00023352 / 0.00494514 / +0.0183392 @ 1741202    +0.00014824 / 0.00168491 / +0.00646378 @ 1734377
  500   182621    -0.00011389 / 0.00495026 / -0.0185482 @ 2079277    +0.00040685 / 0.00169929 / +0.0065702 @ 2024738
 1000   182621    -0.00027851 / 0.00495349 / +0.018468 @ 2209823    -4.9155e-05 / 0.00163155 / +0.00628873 @ 2099245
 1500   182621    -0.00014827 / 0.00493414 / -0.018621 @ 2276512    +0.00047057 / 0.00169527 / +0.00658869 @ 2393647
 2000   182622    +0.00016644 / 0.00492467 / -0.0177467 @ 2473747    +3.9265e-05 / 0.00164425 / +0.00628841 @ 2624856
 2500   182986    -0.00029985 / 0.0048981 / -0.0191608 @ 2738547    +0.0002995 / 0.00168721 / +0.00667587 @ 2652246

Polynomial 30    Δψ    Δε
  all  1826578    -0.00019564 / 0.00335459 / +0.0164688 @ 1330641    +0.00024671 / 0.00115762 / -0.00483706 @ 1203367
-2000   182622    -0.00021024 / 0.00332393 / +0.0156974 @ 1004476    +0.00053081 / 0.00127308 / -0.00482368 @ 1006132
-1500   182621    -0.00017578 / 0.00333433 / +0.0164688 @ 1330641    +2.0935e-05 / 0.00113304 / -0.00483706 @ 1203367
-1000   182621    -0.00050825 / 0.00340635 / +0.0155256 @ 1392005    +0.0004306 / 0.00121937 / +0.00476449 @ 1398366
 -500   182621    -0.00015328 / 0.00337369 / +0.0152093 @ 1589240    +0.00016916 / 0.00114481 / +0.00444041 @ 1688083
    0   182622    -0.00023359 / 0.00336324 / +0.0150679 @ 1854041    +0.00014844 / 0.00112993 / +0.0044559 @ 1748816
  500   182621    -0.00011394 / 0.0033694 / +0.015153 @ 1989911    +0.00040705 / 0.00116003 / +0.00420135 @ 2021188
 1000   182621    -0.00027885 / 0.00337747 / -0.015078 @ 2090179    -4.9006e-05 / 0.00106765 / -0.00402455 @ 2188802
 1500   182621    -0.00014848 / 0.00335447 / -0.0158171 @ 2435059    +0.00047053 / 0.00116816 / +0.00421024 @ 2373892
 2000   182622    +0.00016609 / 0.00333937 / -0.0162256 @ 2625709    +3.909e-05 / 0.0010983 / -0.00435961 @ 2488182
 2500   182986    -0.00029984 / 0.00330257 / -0.0157115 @ 2761579    +0.00029943 / 0.0011686 / -0.00450719 @ 2759568

Polynomial 34    Δψ    Δε
  all  1826578    -0.00019563 / 0.00252416 / +0.0120657 @ 997919    +0.00024674 / 0.000928138 / -0.00396128 @ 1270933
-2000   182622    -0.0002102 / 0.00257881 / +0.0120657 @ 997919    +0.00053075 / 0.00100011 / +0.0038659 @ 1072201
-1500   182621    -0.00017583 / 0.00255884 / +0.0119081 @ 1330641    +2.0974e-05 / 0.000845452 / -0.00396128 @ 1270933
-1000   182621    -0.00050777 / 0.00261824 / +0.0113267 @ 1392005    +0.00043082 / 0.000983707 / +0.00378371 @ 1398366
 -500   182621    -0.00015333 / 0.00254514 / +0.0113196 @ 1589240    +0.00016925 / 0.000914218 / +0.00376441 @ 1688083
    0   182622    -0.00023435 / 0.002513 / +0.0104688 @ 1867211    +0.00014842 / 0.000914456 / +0.00364497 @ 1738282
  500   182621    -0.00011427 / 0.00250655 / +0.010412 @ 1928575    +0.00040685 / 0.000963062 / +0.00382332 @ 2027390
 1000   182621    -0.00027805 / 0.0025078 / -0.00997864 @ 2102309    -4.9122e-05 / 0.00085407 / +0.00367595 @ 2095339
 1500   182621    -0.00014817 / 0.00247947 / -0.0108062 @ 2435059    +0.00047054 / 0.000973074 / +0.00374386 @ 2347353
 2000   182622    +0.00016582 / 0.00247579 / -0.0113899 @ 2625709    +3.9271e-05 / 0.000875179 / -0.00362063 @ 2488182
 2500   182986    -0.00029996 / 0.00245342 / -0.0114027 @ 2700215    +0.00029954 / 0.000943337 / +0.00365092 @ 2649594

Polynomial 40    Δψ    Δε
  all  1826578    -0.0001957 / 0.00175488 / -0.00934912 @ 2435059    +0.00024674 / 0.000807248 / +0.00320529 @ 1072202
-2000   182622    -0.00021064 / 0.00173279 / +0.00909684 @ 1065841    +0.00053076 / 0.000888577 / +0.00320529 @ 1072202
-1500   182621    -0.00017468 / 0.0017372 / +0.00929115 @ 1330641    +2.0986e-05 / 0.000710016 / -0.00294782 @ 1277518
-1000   182621    -0.00050714 / 0.00179659 / +0.0084772 @ 1392005    +0.0004308 / 0.000870677 / +0.00305473 @ 1411510
 -500   182621    -0.00015451 / 0.00173509 / +0.00918231 @ 1589240    +0.00016923 / 0.000791341 / +0.00297139 @ 1705083
    0   182622    -0.00023538 / 0.00174918 / +0.00894869 @ 1854041    +0.00014844 / 0.000791484 / +0.00291553 @ 1731472
  500   182621    -0.00011334 / 0.00174676 / +0.00847672 @ 2044690    +0.00040685 / 0.000847483 / +0.00316305 @ 2018433
 1000   182621    -0.00027694 / 0.0017704 / -0.00926727 @ 2102309    -4.913e-05 / 0.000721139 / +0.0029022 @ 2086382
 1500   182621    -0.00014911 / 0.00174774 / -0.00934912 @ 2435059    +0.00047053 / 0.000858726 / +0.00317104 @ 2379148
 2000   182622    +0.00016468 / 0.00175356 / -0.00929127 @ 2625709    +3.9275e-05 / 0.000745969 / +0.00294031 @ 2631162
 2500   182986    -0.00029973 / 0.0017783 / -0.00929184 @ 2761579    +0.00029953 / 0.000824534 / +0.00295683 @ 2644332

Polynomial 50    Δψ    Δε
  all  1826578    -0.00019569 / 0.00119681 / +0.00621896 @ 1052670    +0.00024673 / 0.000576524 / +0.00232717 @ 1065842
-2000   182622    -0.00021062 / 0.001193 / +0.00621896 @ 1052670    +0.00053067 / 0.000685688 / +0.00232717 @ 1065842
-1500   182621    -0.00017471 / 0.00119248 / +0.00615777 @ 1330641    +2.0901e-05 / 0.000429874 / -0.00212244 @ 1277518
-1000   182621    -0.00050717 / 0.00127154 / -0.0057364 @ 1450103    +0.00043076 / 0.000662534 / +0.00231123 @ 1411762
 -500   182621    -0.00015455 / 0.0011762 / +0.00605071 @ 1589240    +0.00016929 / 0.000553714 / +0.00220332 @ 1688083
    0   182622    -0.00023555 / 0.00119145 / -0.00606013 @ 1827262    +0.00014847 / 0.000554338 / +0.00218669 @ 1738282
  500   182621    -0.0001134 / 0.00118284 / -0.00600028 @ 2079276    +0.00040689 / 0.000631827 / +0.00224182 @ 2027773
 1000   182621    -0.00027683 / 0.00121085 / -0.00613457 @ 2153811    -4.9146e-05 / 0.000448237 / +0.00210886 @ 2095339
 1500   182621    -0.00014886 / 0.00117096 / -0.00613578 @ 2435059    +0.00047054 / 0.000646531 / +0.00224636 @ 2299159
 2000   182622    +0.0001648 / 0.00117191 / -0.00605385 @ 2625709    +3.93e-05 / 0.000487108 / +0.00211708 @ 2619122
 2500   182986    -0.0002998 / 0.00120355 / -0.00619387 @ 2699860    +0.00029955 / 0.000600453 / +0.00228757 @ 2642400

Polynomial 77    Δψ    Δε
  all  1826578    -0.0001958 / 0.000608056 / -0.00329888 @ 2092446    +0.00024667 / 0.000477466 / +0.00169875 @ 1739940
-2000   182622    -0.00021227 / 0.000578721 / -0.00294856 @ 1034542    +0.00052982 / 0.000605503 / +0.00167996 @ 1101474
-1500   182621    -0.00017474 / 0.000585388 / +0.002689 @ 1269277    +2.1101e-05 / 0.000286704 / +0.00130299 @ 1332684
-1000   182621    -0.00050827 / 0.000747646 / -0.00322042 @ 1439761    +0.00043111 / 0.000576378 / +0.00167608 @ 1407190
 -500   182621    -0.00015361 / 0.000568005 / -0.00280812 @ 1555876    +0.00016881 / 0.000448061 / +0.00152781 @ 1704968
    0   182622    -0.00023801 / 0.00059734 / -0.00325147 @ 1821060    +0.00014921 / 0.000452265 / +0.00169875 @ 1739940
  500   182621    -0.00011045 / 0.000586725 / +0.00299646 @ 1938055    +0.00040696 / 0.000543579 / +0.001682 @ 2027773
 1000   182621    -0.0002791 / 0.000645506 / -0.00329888 @ 2092446    -4.9484e-05 / 0.000308545 / +0.00131813 @ 2089137
 1500   182621    -0.00014683 / 0.000565816 / -0.00304892 @ 2344460    +0.00047124 / 0.000559805 / +0.00151111 @ 2358866
 2000   182622    +0.0001645 / 0.00056289 / +0.00270693 @ 2535961    +3.8618e-05 / 0.000363877 / +0.00153 @ 2630251
 2500   182986    -0.00029904 / 0.000619158 / -0.00310112 @ 2690352    +0.00029926 / 0.000506817 / +0.0015579 @ 2642626
~~~

</details>

The constellation starts are indexed 0 Aries through 12 Pisces, with 8 Ophiuchus. Classification rows are indicators. Their means are fractions changed and the listed dates identify every difference.

<details>
<summary>Ayanamsa and all 13 constellation boundaries</summary>

~~~text
Lahiri error ″    today    shared    change
  all  1826578    +0.00036122 / 0.261112 / -0.95786 @ 995685    -0.0001958 / 0.000608056 / -0.00329888 @ 2092446    -0.00055702 / 0.261107 / +0.957631 @ 995685
-2000   182622    +0.0023827 / 0.569847 / -0.95786 @ 995685    -0.00021227 / 0.000578721 / -0.00294856 @ 1034542    -0.002595 / 0.569833 / +0.957631 @ 995685
-1500   182621    +0.003065 / 0.432977 / -0.747464 @ 1179204    -0.00017474 / 0.000585388 / +0.002689 @ 1269277    -0.0032398 / 0.432942 / +0.746196 @ 1179204
-1000   182621    +0.00089558 / 0.315396 / -0.556157 @ 1355988    -0.00050827 / 0.000747646 / -0.00322042 @ 1439761    -0.0014039 / 0.315428 / +0.556752 @ 1355988
 -500   182621    -0.00067149 / 0.215266 / -0.393754 @ 1539533    -0.00015361 / 0.000568005 / -0.00280812 @ 1555876    +0.00051788 / 0.215281 / +0.393125 @ 1539533
    0   182622    -0.0012515 / 0.132428 / -0.252055 @ 1723052    -0.00023801 / 0.00059734 / -0.00325147 @ 1821060    +0.0010135 / 0.132393 / +0.251765 @ 1723053
  500   182621    -0.00056948 / 0.0694901 / -0.144051 @ 1906588    -0.00011045 / 0.000586725 / +0.00299646 @ 1938055    +0.00045902 / 0.069483 / +0.143284 @ 1906586
 1000   182621    -0.000209 / 0.0270254 / -0.0652059 @ 2090132    -0.0002791 / 0.000645506 / -0.00329888 @ 2092446    -7.0104e-05 / 0.0270442 / -0.0641834 @ 2086751
 1500   182621    -5.8627e-05 / 0.00493842 / -0.0167763 @ 2273838    -0.00014683 / 0.000565816 / -0.00304892 @ 2344460    -8.8207e-05 / 0.00490619 / -0.0159607 @ 2270270
 2000   182622    +0.00015605 / 0.00504172 / -0.0172345 @ 2633839    +0.0001645 / 0.00056289 / +0.00270693 @ 2535961    +8.4549e-06 / 0.00498163 / +0.0165847 @ 2634160
 2500   182986    -0.00012615 / 0.0278501 / -0.0664689 @ 2810763    -0.00029904 / 0.000619158 / -0.00310112 @ 2690352    -0.00017288 / 0.0278764 / +0.065369 @ 2810928

Boundary 0 change ″    frame only    frame + nutation
  all  1826578    +0.3378 / 0.725813 / +2.86847 @ 990575    +0.33724 / 0.769357 / +3.76968 @ 995685
-2000   182622    +2.0235 / 2.07138 / +2.86847 @ 990575    +2.0209 / 2.14287 / +3.76968 @ 995685
-1500   182621    +0.889 / 0.917843 / +1.3329 @ 1173197    +0.88576 / 1.01095 / +2.04315 @ 1179204
-1000   182621    +0.3356 / 0.351005 / +0.54034 @ 1355818    +0.33419 / 0.471745 / +1.0966 @ 1355988
 -500   182621    +0.10321 / 0.110239 / +0.182781 @ 1538439    +0.10373 / 0.243012 / +0.5746 @ 1539533
    0   182622    +0.023588 / 0.0261444 / +0.0478348 @ 1721060    +0.024602 / 0.135401 / +0.298818 @ 1723053
  500   182621    +0.0033555 / 0.00399888 / +0.00839174 @ 1903682    +0.0038146 / 0.0696358 / +0.15141 @ 1906586
 1000   182621    +0.00019642 / 0.000275359 / +0.000710143 @ 2086303    +0.00012632 / 0.0270414 / +0.06433 @ 2090132
 1500   182621    +7.9022e-07 / 2.02956e-06 / +8.24302e-06 @ 2268924    -8.7417e-05 / 0.00490604 / -0.0159529 @ 2270270
 2000   182622    +1.3594e-06 / 2.47343e-06 / +9.11133e-06 @ 2634166    +9.8143e-06 / 0.00498166 / +0.0165938 @ 2634160
 2500   182986    +0.00017173 / 0.000237082 / +0.000600681 @ 2817152    -1.1507e-06 / 0.027874 / +0.0659119 @ 2810928

Boundary 1 change ″    frame only    frame + nutation
  all  1826578    +0.22207 / 0.486372 / +1.97335 @ 990575    +0.22151 / 0.55011 / +2.88965 @ 995685
-2000   182622    +1.3645 / 1.40063 / +1.97335 @ 990575    +1.3619 / 1.5067 / +2.88965 @ 995685
-1500   182621    +0.5733 / 0.593723 / +0.876023 @ 1173197    +0.57006 / 0.731305 / +1.59733 @ 1179204
-1000   182621    +0.20713 / 0.217405 / +0.339641 @ 1355818    +0.20573 / 0.38299 / +0.896068 @ 1355988
 -500   182621    +0.060956 / 0.0653768 / +0.109882 @ 1538439    +0.061473 / 0.225739 / +0.502193 @ 1539533
    0   182622    +0.013313 / 0.0148294 / +0.0274707 @ 1721060    +0.014326 / 0.133484 / +0.278773 @ 1723053
  500   182621    +0.0018024 / 0.00216195 / +0.00458829 @ 1903682    +0.0022614 / 0.0695373 / +0.147723 @ 1906586
 1000   182621    +9.8096e-05 / 0.00013955 / +0.00036485 @ 2086303    +2.7992e-05 / 0.0270424 / +0.0640057 @ 2090132
 1500   182621    +4.4881e-08 / 6.65188e-07 / +2.86693e-06 @ 2268924    -8.8162e-05 / 0.00490614 / -0.0159581 @ 2270270
 2000   182622    +4.2307e-07 / 8.11694e-07 / +3.22695e-06 @ 2634166    +8.878e-06 / 0.00498164 / +0.0165879 @ 2634160
 2500   182986    +6.9114e-05 / 9.53761e-05 / +0.000240071 @ 2817152    -0.00010377 / 0.0278752 / +0.0655864 @ 2810928

Boundary 2 change ″    frame only    frame + nutation
  all  1826578    -0.030083 / 0.067717 / -0.284876 @ 990575    -0.03064 / 0.27031 / -1.23719 @ 992290
-2000   182622    -0.19142 / 0.197332 / -0.284876 @ 990575    -0.19402 / 0.605022 / -1.23719 @ 992290
-1500   182621    -0.075312 / 0.0783717 / -0.118339 @ 1173197    -0.078551 / 0.440763 / -0.8464 @ 1175659
-1000   182621    -0.025473 / 0.0268846 / -0.0429239 @ 1355818    -0.026877 / 0.316582 / -0.594872 @ 1359369
 -500   182621    -0.0070223 / 0.00757737 / -0.0129853 @ 1538439    -0.0065045 / 0.215321 / -0.391539 @ 1543079
    0   182622    -0.0014485 / 0.00162123 / -0.00304402 @ 1721060    -0.00043504 / 0.132374 / -0.251565 @ 1726448
  500   182621    -0.00019501 / 0.000231711 / -0.000488586 @ 1903682    +0.00026401 / 0.0694812 / +0.142812 @ 1906586
 1000   182621    -1.4968e-05 / 1.89094e-05 / -4.47125e-05 @ 2086303    -8.5072e-05 / 0.0270444 / -0.0642278 @ 2086751
 1500   182621    -6.7384e-07 / 1.03035e-06 / -2.5962e-06 @ 2268925    -8.8881e-05 / 0.00490624 / -0.0159633 @ 2270270
 2000   182622    -1.3529e-07 / 3.92286e-07 / -1.04396e-06 @ 2634165    +8.3196e-06 / 0.00498163 / +0.0165836 @ 2634160
 2500   182986    -4.1917e-06 / 4.79488e-06 / -8.95825e-06 @ 2817152    -0.00017708 / 0.0278765 / +0.0653604 @ 2810928

Boundary 3 change ″    frame only    frame + nutation
  all  1826578    -0.079744 / 0.19563 / -0.89242 @ 990575    -0.080301 / 0.327725 / -1.83888 @ 992290
-2000   182622    -0.56132 / 0.58547 / -0.89242 @ 990575    -0.56391 / 0.821782 / -1.83888 @ 992290
-1500   182621    -0.18229 / 0.193329 / -0.313614 @ 1173197    -0.18553 / 0.476047 / -1.03839 @ 1175659
-1000   182621    -0.046244 / 0.0505318 / -0.0893075 @ 1355818    -0.047648 / 0.319417 / -0.639768 @ 1359369
 -500   182621    -0.0076521 / 0.00896675 / -0.0181368 @ 1538439    -0.0071343 / 0.21532 / -0.396281 @ 1543079
    0   182622    -0.00031377 / 0.000625269 / -0.00171259 @ 1721060    +0.00069969 / 0.132377 / -0.250216 @ 1726448
  500   182621    +0.00014669 / 0.000155719 / +0.000214973 @ 1914009    +0.00060571 / 0.0694843 / +0.143498 @ 1906586
 1000   182621    +1.6402e-05 / 2.30513e-05 / +5.63507e-05 @ 2086303    -5.3702e-05 / 0.0270439 / -0.0641274 @ 2086751
 1500   182621    -3.358e-07 / 4.81066e-07 / -7.86386e-07 @ 2304752    -8.8543e-05 / 0.0049062 / -0.0159611 @ 2270270
 2000   182622    +5.3859e-07 / 7.56883e-07 / +2.64429e-06 @ 2634166    +8.9935e-06 / 0.00498164 / +0.0165873 @ 2634160
 2500   182986    +6.1039e-05 / 8.64225e-05 / +0.00022649 @ 2817152    -0.00011185 / 0.0278753 / +0.065572 @ 2810928

Boundary 4 change ″    frame only    frame + nutation
  all  1826578    +0.0016207 / 0.0486554 / -0.286967 @ 990575    +0.0010637 / 0.266179 / -1.23661 @ 992290
-2000   182622    -0.10726 / 0.13659 / -0.286967 @ 990575    -0.10986 / 0.588632 / -1.23661 @ 992290
-1500   182621    +0.042728 / 0.0449651 / +0.0561714 @ 1344590    +0.039488 / 0.435154 / +0.758019 @ 1179204
-1000   182621    +0.047745 / 0.0481407 / +0.0560505 @ 1355818    +0.046341 / 0.318952 / +0.612799 @ 1355988
 -500   182621    +0.023918 / 0.0247798 / +0.0359016 @ 1538439    +0.024436 / 0.216928 / +0.428868 @ 1539533
    0   182622    +0.0074987 / 0.00809265 / +0.0136746 @ 1721060    +0.0085122 / 0.13277 / +0.265261 @ 1723053
  500   182621    +0.0013452 / 0.00156639 / +0.00313415 @ 1903682    +0.0018042 / 0.069515 / +0.14633 @ 1906586
 1000   182621    +9.3272e-05 / 0.000129089 / +0.000325376 @ 2086303    +2.3168e-05 / 0.0270426 / +0.0639704 @ 2090132
 1500   182621    +2.5687e-07 / 9.25464e-07 / +3.89587e-06 @ 2268924    -8.795e-05 / 0.00490612 / -0.0159571 @ 2270270
 2000   182622    +1.3073e-06 / 2.11074e-06 / +7.42333e-06 @ 2634166    +9.7622e-06 / 0.00498165 / +0.0165921 @ 2634160
 2500   182986    +0.00014447 / 0.000201703 / +0.000520275 @ 2817152    -2.8412e-05 / 0.0278742 / +0.0658371 @ 2810928

Boundary 5 change ″    frame only    frame + nutation
  all  1826578    +0.25418 / 0.523383 / +1.92917 @ 990575    +0.25362 / 0.58313 / +2.85548 @ 995685
-2000   182622    +1.4334 / 1.45812 / +1.92917 @ 990575    +1.4308 / 1.56066 / +2.85548 @ 995685
-1500   182621    +0.69823 / 0.716468 / +1.0039 @ 1173197    +0.69499 / 0.833555 / +1.72631 @ 1179204
-1000   182621    +0.28772 / 0.299059 / +0.447343 @ 1355818    +0.28631 / 0.434456 / +1.00372 @ 1355988
 -500   182621    +0.095553 / 0.101398 / +0.164272 @ 1538439    +0.09607 / 0.238995 / +0.556299 @ 1539533
    0   182622    +0.023403 / 0.0257603 / +0.0462746 @ 1721060    +0.024417 / 0.135311 / +0.297318 @ 1723053
  500   182621    +0.0035488 / 0.00419839 / +0.0086895 @ 1903682    +0.0040078 / 0.069649 / +0.151707 @ 1906586
 1000   182621    +0.00022129 / 0.000307739 / +0.000785682 @ 2086303    +0.00015119 / 0.0270413 / +0.0644019 @ 2090132
 1500   182621    +1.1089e-06 / 2.60386e-06 / +1.02799e-05 @ 2268924    -8.7098e-05 / 0.00490601 / -0.015951 @ 2270270
 2000   182622    +2.0831e-06 / 3.62409e-06 / +1.29457e-05 @ 2634166    +1.0538e-05 / 0.00498167 / +0.0165976 @ 2634160
 2500   182986    +0.00023971 / 0.000332116 / +0.000847555 @ 2817152    +6.6821e-05 / 0.0278736 / +0.0661336 @ 2810928

Boundary 6 change ″    frame only    frame + nutation
  all  1826578    +0.30964 / 0.67016 / +2.6759 @ 990575    +0.30909 / 0.717234 / +3.57955 @ 995685
-2000   182622    +1.873 / 1.91932 / +2.6759 @ 990575    +1.8704 / 1.99664 / +3.57955 @ 995685
-1500   182621    +0.80898 / 0.836184 / +1.22166 @ 1173197    +0.80574 / 0.937796 / +1.93424 @ 1179204
-1000   182621    +0.30048 / 0.314672 / +0.487039 @ 1355818    +0.29907 / 0.445402 / +1.04334 @ 1355988
 -500   182621    +0.090962 / 0.0972979 / +0.162107 @ 1538439    +0.09148 / 0.237294 / +0.554058 @ 1539533
    0   182622    +0.020466 / 0.0227217 / +0.0417493 @ 1721060    +0.021479 / 0.134725 / +0.292824 @ 1723053
  500   182621    +0.0028645 / 0.0034207 / +0.00720449 @ 1903682    +0.0033236 / 0.0695996 / +0.150258 @ 1906586
 1000   182621    +0.00016425 / 0.000231094 / +0.00059819 @ 2086303    +9.4149e-05 / 0.0270416 / +0.0642248 @ 2090132
 1500   182621    +5.3515e-07 / 1.54426e-06 / +6.42577e-06 @ 2268924    -8.7672e-05 / 0.00490608 / -0.0159547 @ 2270270
 2000   182622    +1.011e-06 / 1.8648e-06 / +6.9842e-06 @ 2634166    +9.466e-06 / 0.00498165 / +0.0165917 @ 2634160
 2500   182986    +0.00013454 / 0.000185627 / +0.000469306 @ 2817152    -3.834e-05 / 0.0278744 / +0.0657934 @ 2810928

Boundary 7 change ″    frame only    frame + nutation
  all  1826578    -3.908 / 8.60096 / -35.1085 @ 990575    -3.9085 / 8.60711 / -35.8184 @ 992098
-2000   182622    -24.164 / 24.821 / -35.1085 @ 990575    -24.167 / 24.8334 / -35.8184 @ 992098
-1500   182621    -10.042 / 10.4083 / -15.4187 @ 1173197    -10.045 / 10.4216 / -15.9652 @ 1175659
-1000   182621    -3.5846 / 3.76633 / -5.90864 @ 1355818    -3.586 / 3.77968 / -6.34292 @ 1359369
 -500   182621    -1.0405 / 1.11752 / -1.88649 @ 1538439    -1.04 / 1.13551 / -2.207 @ 1542887
    0   182622    -0.22379 / 0.249706 / -0.464507 @ 1721060    -0.22277 / 0.280525 / -0.692059 @ 1726448
  500   182621    -0.029887 / 0.0358815 / -0.0763414 @ 1903682    -0.029428 / 0.0778956 / -0.210573 @ 1909967
 1000   182621    -0.0016646 / 0.00233463 / -0.00605609 @ 2086303    -0.0017347 / 0.0271806 / -0.0701934 @ 2086751
 1500   182621    -1.0694e-05 / 2.15649e-05 / -8.00019e-05 @ 2268924    -9.8901e-05 / 0.00490769 / -0.0160371 @ 2270270
 2000   182622    -6.2837e-06 / 1.44138e-05 / -5.41061e-05 @ 2634166    +2.1713e-06 / 0.00498152 / +0.0165306 @ 2634160
 2500   182986    -0.00090558 / 0.00122552 / -0.00300914 @ 2817152    -0.0010785 / 0.0279203 / -0.0677233 @ 2814134

Boundary 8 change ″    frame only    frame + nutation
  all  1826578    +0.11836 / 0.262363 / +1.08057 @ 990575    +0.11781 / 0.368584 / +2.01479 @ 995685
-2000   182622    +0.7386 / 0.759451 / +1.08057 @ 990575    +0.736 / 0.944702 / +2.01479 @ 995685
-1500   182621    +0.30194 / 0.313343 / +0.466935 @ 1173197    +0.2987 / 0.531873 / +1.19945 @ 1179204
-1000   182621    +0.10593 / 0.111465 / +0.175895 @ 1355818    +0.10452 / 0.334493 / +0.732474 @ 1355988
 -500   182621    +0.030176 / 0.0324708 / +0.0551367 @ 1538439    +0.030693 / 0.218109 / +0.447842 @ 1539533
    0   182622    +0.0063474 / 0.00710264 / +0.0132965 @ 1721060    +0.0073609 / 0.132712 / +0.264832 @ 1723053
  500   182621    +0.00081818 / 0.000988893 / +0.00212371 @ 1903682    +0.0012772 / 0.0694996 / +0.145337 @ 1906586
 1000   182621    +3.9717e-05 / 5.83369e-05 / +0.000156169 @ 2086303    -3.0387e-05 / 0.0270433 / -0.0640285 @ 2086751
 1500   182621    -3.5704e-07 / 5.11085e-07 / -8.68104e-07 @ 2308335    -8.8564e-05 / 0.0049062 / -0.0159609 @ 2270270
 2000   182622    +1.9258e-08 / 1.73077e-07 / +4.65053e-07 @ 2634164    +8.4742e-06 / 0.00498164 / +0.0165852 @ 2634160
 2500   182986    +2.1283e-05 / 2.96937e-05 / +7.44993e-05 @ 2817152    -0.0001516 / 0.027876 / +0.0654366 @ 2810928

Boundary 9 change ″    frame only    frame + nutation
  all  1826578    -0.0090702 / 0.0200009 / -0.0825436 @ 990575    -0.0096272 / 0.262041 / -1.03644 @ 992290
-2000   182622    -0.056245 / 0.0578505 / -0.0825436 @ 990575    -0.05884 / 0.573363 / -1.03644 @ 992290
-1500   182621    -0.023064 / 0.0239132 / -0.0355224 @ 1173197    -0.026304 / 0.433842 / -0.764648 @ 1175659
-1000   182621    -0.008266 / 0.00867457 / -0.0135598 @ 1355818    -0.0096699 / 0.315552 / -0.566143 @ 1359369
 -500   182621    -0.0024668 / 0.00263816 / -0.00440206 @ 1538439    -0.0019489 / 0.215266 / +0.388755 @ 1539533
    0   182622    -0.00056999 / 0.000628338 / -0.00113959 @ 1721060    +0.00044347 / 0.132384 / +0.250643 @ 1723053
  500   182621    -9.2534e-05 / 0.000106629 / -0.000213565 @ 1903682    +0.00036649 / 0.0694821 / +0.143077 @ 1906586
 1000   182621    -1.0216e-05 / 1.21933e-05 / -2.64025e-05 @ 2086303    -8.032e-05 / 0.0270443 / -0.0642097 @ 2086751
 1500   182621    -6.5574e-07 / 9.94116e-07 / -2.42957e-06 @ 2268927    -8.8863e-05 / 0.00490624 / -0.0159631 @ 2270270
 2000   182622    -1.5719e-07 / 4.10799e-07 / -1.08328e-06 @ 2634166    +8.2977e-06 / 0.00498163 / +0.0165836 @ 2634160
 2500   182986    -5.0338e-06 / 6.03499e-06 / -1.30309e-05 @ 2817152    -0.00017792 / 0.0278765 / +0.0653569 @ 2810928

Boundary 10 change ″    frame only    frame + nutation
  all  1826578    -0.076484 / 0.189901 / -0.874486 @ 990575    -0.077041 / 0.324308 / -1.82097 @ 992290
-2000   182622    -0.54559 / 0.569982 / -0.874486 @ 990575    -0.54819 / 0.810746 / -1.82097 @ 992290
-1500   182621    -0.17247 / 0.183501 / -0.300717 @ 1173197    -0.17571 / 0.472059 / -1.02558 @ 1175659
-1000   182621    -0.041505 / 0.045733 / -0.0823577 @ 1355818    -0.042909 / 0.318686 / -0.632918 @ 1359369
 -500   182621    -0.0058915 / 0.00717775 / -0.0152314 @ 1538439    -0.0053736 / 0.215273 / -0.393449 @ 1543079
    0   182622    +0.00015628 / 0.000375777 / -0.000810851 @ 1721060    +0.0011697 / 0.132385 / +0.251001 @ 1723053
  500   182621    +0.00022326 / 0.00024381 / +0.000396216 @ 1903682    +0.00068228 / 0.0694854 / +0.143676 @ 1906586
 1000   182621    +2.1564e-05 / 3.01319e-05 / +7.41867e-05 @ 2086303    -4.854e-05 / 0.0270438 / -0.0641097 @ 2086751
 1500   182621    -2.9344e-07 / 4.30435e-07 / -7.17583e-07 @ 2311644    -8.85e-05 / 0.00490619 / -0.0159608 @ 2270270
 2000   182622    +5.9979e-07 / 8.60826e-07 / +3.01142e-06 @ 2634166    +9.0547e-06 / 0.00498164 / +0.0165877 @ 2634160
 2500   182986    +6.7472e-05 / 9.53329e-05 / +0.000249296 @ 2817152    -0.00010541 / 0.0278752 / +0.0655926 @ 2810928

Boundary 11 change ″    frame only    frame + nutation
  all  1826578    +0.064659 / 0.114627 / +0.275845 @ 1086723    +0.064102 / 0.284712 / +1.2001 @ 995685
-2000   182622    +0.26637 / 0.26653 / +0.275845 @ 1086723    +0.26377 / 0.62818 / +1.2001 @ 995685
-1500   182621    +0.20992 / 0.211884 / +0.256465 @ 1173197    +0.20668 / 0.480381 / +1.00021 @ 1179204
-1000   182621    +0.11195 / 0.114793 / +0.1587 @ 1355818    +0.11054 / 0.335497 / +0.715355 @ 1355988
 -500   182621    +0.043988 / 0.0461348 / +0.0712144 @ 1538439    +0.044506 / 0.220633 / +0.463932 @ 1539533
    0   182622    +0.012161 / 0.0132458 / +0.0230707 @ 1721060    +0.013175 / 0.133273 / +0.274505 @ 1723053
  500   182621    +0.0020211 / 0.00236929 / +0.00481221 @ 1903682    +0.0024801 / 0.0695453 / +0.147956 @ 1906586
 1000   182621    +0.0001344 / 0.000186162 / +0.00047135 @ 2086303    +6.4293e-05 / 0.027042 / +0.0641074 @ 2090132
 1500   182621    +5.5139e-07 / 1.48581e-06 / +6.05498e-06 @ 2268924    -8.7655e-05 / 0.00490608 / -0.015955 @ 2270270
 2000   182622    +1.6342e-06 / 2.71292e-06 / +9.57236e-06 @ 2634166    +1.0089e-05 / 0.00498166 / +0.0165943 @ 2634160
 2500   182986    +0.00018179 / 0.000253072 / +0.000650332 @ 2817152    +8.9079e-06 / 0.0278739 / +0.0659547 @ 2810928

Boundary 12 change ″    frame only    frame + nutation
  all  1826578    -1.5078 / 3.13139 / -11.7406 @ 990575    -1.5083 / 3.14426 / -12.6273 @ 992290
-2000   182622    -8.6119 / 8.77286 / -11.7406 @ 990575    -8.6145 / 8.79664 / -12.6273 @ 992290
-1500   182621    -4.1017 / 4.21367 / -5.94751 @ 1173197    -4.1049 / 4.24001 / -6.61729 @ 1175659
-1000   182621    -1.6643 / 1.73152 / -2.60229 @ 1355818    -1.6657 / 1.7603 / -3.10933 @ 1359369
 -500   182621    -0.54691 / 0.580799 / -0.943667 @ 1538439    -0.54639 / 0.617128 / -1.29589 @ 1543079
    0   182622    -0.13306 / 0.146532 / -0.263611 @ 1721060    -0.13205 / 0.19578 / -0.501237 @ 1726448
  500   182621    -0.020148 / 0.0238249 / -0.0492986 @ 1903682    -0.019689 / 0.0732429 / -0.185627 @ 1909967
 1000   182621    -0.0012821 / 0.00176884 / -0.00449077 @ 2086303    -0.0013522 / 0.0271285 / -0.0686416 @ 2086751
 1500   182621    -1.0296e-05 / 1.99912e-05 / -7.20197e-05 @ 2268924    -9.8502e-05 / 0.00490754 / -0.0160296 @ 2270270
 2000   182622    -1.2256e-05 / 2.21299e-05 / -7.75154e-05 @ 2634166    -3.801e-06 / 0.0049815 / +0.0165072 @ 2634160
 2500   182986    -0.0013437 / 0.00185512 / -0.00472054 @ 2817152    -0.0015166 / 0.0279646 / -0.0693397 @ 2814134

Sun classification changed    0/1
  all  1826578    +6.0222e-06 / 0.00245402 / +1 @ 992305
-2000   182622    +2.7379e-05 / 0.00523249 / +1 @ 992305
-1500   182621    +2.1903e-05 / 0.00468009 / +1 @ 1192640
-1000   182621    +5.4758e-06 / 0.00234005 / +1 @ 1458738
 -500   182621    +5.4758e-06 / 0.00234005 / +1 @ 1649550
    0   182622    +0 / 0 / +0 @ 1721060
  500   182621    +0 / 0 / +0 @ 1903682
 1000   182621    +0 / 0 / +0 @ 2086303
 1500   182621    +0 / 0 / +0 @ 2268924
 2000   182622    +0 / 0 / +0 @ 2451545
 2500   182986    +0 / 0 / +0 @ 2634167

Changed JD TT    992305 1006296 1019334 1098960 1125989 1192640 1272457 1281334 1348409 1458738 1649550

Moon classification changed    0/1
  all  1826578    +1.0402e-05 / 0.00322521 / +1 @ 991244
-2000   182622    +2.7379e-05 / 0.00523249 / +1 @ 991244
-1500   182621    +4.3807e-05 / 0.00661865 / +1 @ 1174121
-1000   182621    +1.0952e-05 / 0.00330933 / +1 @ 1380990
 -500   182621    +5.4758e-06 / 0.00234005 / +1 @ 1679177
    0   182622    +1.6427e-05 / 0.00405307 / +1 @ 1844011
  500   182621    +0 / 0 / +0 @ 1903682
 1000   182621    +0 / 0 / +0 @ 2086303
 1500   182621    +0 / 0 / +0 @ 2268924
 2000   182622    +0 / 0 / +0 @ 2451545
 2500   182986    +0 / 0 / +0 @ 2634167

Changed JD TT    991244 1017609 1052663 1063250 1077037 1174121 1178303 1211406 1225952 1239114 1248282 1257879 1343143 1380990 1492201 1679177 1844011 1885311 1888832
~~~

</details>

<details>
<summary>Planetary residuals by era and the Chiron check</summary>

~~~text
Mercury λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.038586 / 0.282509 / +1.57483 @ 999284    +0.038029 / 0.105338 / +0.697541 @ 990924    +0.00053383 / 0.262798 / +1.06855 @ 1012423    -2.3186e-05 / 0.0296671 / +0.317893 @ 2778042
-2000   182622    +0.24621 / 0.644948 / +1.57483 @ 999284    +0.24361 / 0.295086 / +0.697541 @ 990924    +0.0025574 / 0.570636 / +1.06855 @ 1012423    -3.753e-05 / 0.0283261 / -0.247047 @ 1027014
-1500   182621    +0.098038 / 0.451105 / +1.04093 @ 1175878    +0.094798 / 0.121857 / +0.371649 @ 1204528    +0.0032865 / 0.433873 / +0.840399 @ 1196081    +4.6755e-05 / 0.0283814 / -0.20199 @ 1200583
-1000   182621    +0.032706 / 0.319554 / +0.718014 @ 1386566    +0.031302 / 0.0506373 / +0.27693 @ 1389000    +0.0010759 / 0.316709 / -0.677875 @ 1355869    -0.00032799 / 0.0292057 / -0.25806 @ 1473723
 -500   182621    +0.0080378 / 0.217526 / -0.595222 @ 1566533    +0.0085557 / 0.0318439 / -0.244318 @ 1566533    -0.00054475 / 0.217265 / -0.595233 @ 1566533    -2.6873e-05 / 0.0294854 / -0.24433 @ 1566533
    0   182622    +0.0006174 / 0.13559 / +0.374293 @ 1740113    +0.0016309 / 0.0293121 / -0.249139 @ 1887176    -0.0011164 / 0.135587 / +0.371966 @ 1740113    -0.00010297 / 0.0291807 / -0.249763 @ 1887176
  500   182621    -0.00018187 / 0.0750419 / +0.289892 @ 1990995    +0.00027716 / 0.0284845 / -0.237324 @ 2013242    -0.00040792 / 0.0750411 / +0.29016 @ 1990995    +5.1104e-05 / 0.0284797 / -0.237236 @ 2013242
 1000   182621    +2.4029e-05 / 0.0387343 / -0.267053 @ 2090300    -4.6075e-05 / 0.027716 / -0.204503 @ 2090300    +7.6053e-06 / 0.0387342 / -0.267058 @ 2090300    -6.2499e-05 / 0.0277163 / -0.204508 @ 2090300
 1500   182621    +0.00014033 / 0.0280518 / -0.192594 @ 2348488    +5.2123e-05 / 0.0276103 / -0.192439 @ 2443848    +0.00013945 / 0.0280518 / -0.192595 @ 2348488    +5.1248e-05 / 0.0276103 / -0.192439 @ 2443848
 2000   182622    +0.00033214 / 0.0307489 / +0.22528 @ 2583367    +0.00034059 / 0.0303345 / +0.217671 @ 2583367    +0.00033182 / 0.0307489 / +0.225279 @ 2583367    +0.00034027 / 0.0303345 / +0.217671 @ 2583367
 2500   182986    +1.3094e-05 / 0.0461803 / +0.296966 @ 2778042    -0.00015979 / 0.0368356 / +0.317884 @ 2778042    +9.7782e-06 / 0.0461801 / +0.296975 @ 2778042    -0.00016311 / 0.0368356 / +0.317893 @ 2778042

Mercury β ″    today    FW
  all  1826578    -0.039891 / 1.49909 / +8.55238 @ 990666    +3.1825e-06 / 0.00811182 / +0.0994601 @ 2804796
-2000   182622    -0.249 / 4.30428 / +8.55238 @ 990666    +1.7935e-05 / 0.00594407 / -0.0511547 @ 1167685
-1500   182621    -0.10187 / 1.84924 / +3.83656 @ 1173289    -3.0445e-05 / 0.00685705 / -0.0533858 @ 1237446
-1000   182621    -0.035604 / 0.693428 / +1.52437 @ 1357734    +5.0078e-05 / 0.00801672 / +0.0592379 @ 1515088
 -500   182621    -0.0099905 / 0.21586 / +0.524351 @ 1540687    +0.00011615 / 0.00864688 / -0.0641761 @ 1614394
    0   182622    -0.0020034 / 0.0518874 / -0.169051 @ 1722048    +0.00010622 / 0.00851213 / -0.0588076 @ 1769660
  500   182621    -0.00035022 / 0.0110243 / -0.0701865 @ 1941180    -7.9463e-05 / 0.0077467 / -0.0600983 @ 1990991
 1000   182621    -7.2365e-05 / 0.00655609 / -0.0510963 @ 2123209    -5.8176e-05 / 0.0065255 / -0.0516546 @ 2123209
 1500   182621    -5.8984e-06 / 0.00606844 / -0.0447769 @ 2445009    -5.8241e-06 / 0.00606841 / -0.0447768 @ 2445009
 2000   182622    -0.00010428 / 0.00809672 / +0.0636046 @ 2627272    -0.00010423 / 0.00809672 / +0.0635809 @ 2627272
 2500   182986    +1.3227e-05 / 0.0126226 / +0.101042 @ 2804796    +1.9545e-05 / 0.0126099 / +0.0994601 @ 2804796

Venus λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.038609 / 0.285934 / +1.81582 @ 1006181    +0.038052 / 0.113974 / +0.991724 @ 991569    +0.00050971 / 0.263987 / -1.16306 @ 995688    -4.7307e-05 / 0.0389393 / -0.525638 @ 2734603
-2000   182622    +0.24655 / 0.653975 / +1.81582 @ 1006181    +0.24396 / 0.313887 / +0.991724 @ 991569    +0.0024752 / 0.571075 / -1.16306 @ 995688    -0.00011974 / 0.0375707 / +0.325842 @ 1038334
-1500   182621    +0.09794 / 0.453716 / +1.15957 @ 1189526    +0.0947 / 0.130519 / +0.508041 @ 1192444    +0.0031634 / 0.434479 / -0.885128 @ 1192470    -7.6404e-05 / 0.0367479 / +0.347871 @ 1221687
-1000   182621    +0.032706 / 0.32085 / -0.765415 @ 1362395    +0.031302 / 0.0577394 / -0.357316 @ 1371728    +0.0010731 / 0.317717 / +0.716218 @ 1427809    -0.00033074 / 0.0385248 / +0.311417 @ 1505479
 -500   182621    +0.0081317 / 0.218769 / -0.580158 @ 1654932    +0.0086496 / 0.0393906 / -0.332748 @ 1711572    -0.00046441 / 0.218559 / -0.57816 @ 1654932    +5.3464e-05 / 0.0378324 / -0.327411 @ 1711572
    0   182622    +0.00070655 / 0.138348 / -0.552911 @ 1817845    +0.00172 / 0.0401395 / -0.376595 @ 1817845    -0.001034 / 0.138394 / -0.551404 @ 1817845    -2.0571e-05 / 0.0402212 / -0.375088 @ 1817845
  500   182621    -5.7629e-05 / 0.0800537 / -0.436136 @ 1954482    +0.0004014 / 0.0396734 / -0.338272 @ 1951565    -0.00028347 / 0.0800669 / -0.435909 @ 1954482    +0.00017555 / 0.0396953 / -0.338031 @ 1951565
 1000   182621    -0.0001215 / 0.0458959 / +0.308423 @ 2127933    -0.0001916 / 0.0371203 / +0.293946 @ 2130850    -0.00013792 / 0.0458975 / +0.308472 @ 2127933    -0.00020803 / 0.0371225 / +0.293979 @ 2130850
 1500   182621    +9.678e-05 / 0.0379338 / -0.376486 @ 2437968    +8.5727e-06 / 0.03761 / -0.376464 @ 2437968    +9.5904e-05 / 0.0379338 / -0.376486 @ 2437968    +7.6967e-06 / 0.03761 / -0.376465 @ 2437968
 2000   182622    +0.00024635 / 0.0419914 / -0.482777 @ 2574607    +0.0002548 / 0.0416851 / -0.483104 @ 2574607    +0.00024603 / 0.0419914 / -0.482777 @ 2574607    +0.00025448 / 0.0416851 / -0.483104 @ 2574607
 2500   182986    -3.222e-05 / 0.0503893 / -0.534965 @ 2734603    -0.0002051 / 0.0419634 / -0.525639 @ 2734603    -3.5581e-05 / 0.0503905 / -0.534964 @ 2734603    -0.00020847 / 0.0419649 / -0.525638 @ 2734603

Venus β ″    today    FW
  all  1826578    +0.011589 / 1.49939 / +8.55122 @ 990665    +1.8565e-05 / 0.00750579 / -0.0891335 @ 1241527
-2000   182622    +0.076075 / 4.30493 / +8.55122 @ 990665    -6.4184e-05 / 0.00729137 / +0.0690751 @ 1035400
-1500   182621    +0.027692 / 1.85024 / -3.82994 @ 1173463    -2.3902e-05 / 0.0075552 / -0.0891335 @ 1241527
-1000   182621    +0.0093901 / 0.693262 / +1.52231 @ 1357746    +0.00013921 / 0.00769609 / -0.0779136 @ 1391603
 -500   182621    +0.0021843 / 0.215799 / +0.513792 @ 1541029    +6.0514e-05 / 0.00779397 / +0.078369 @ 1632175
    0   182622    +0.00049126 / 0.0518148 / +0.157024 @ 1724449    +3.3325e-05 / 0.00747261 / +0.0800026 @ 1851724
  500   182621    -3.5421e-05 / 0.0108685 / -0.0807876 @ 2057850    -7.9807e-05 / 0.00741713 / -0.0833293 @ 2057850
 1000   182621    -4.1065e-05 / 0.00750444 / -0.0754254 @ 2091128    -4.3207e-05 / 0.00747798 / -0.0772697 @ 2091128
 1500   182621    +1.9526e-05 / 0.00735805 / -0.0751227 @ 2421638    +1.9525e-05 / 0.00735796 / -0.0751226 @ 2421638
 2000   182622    +3.2404e-05 / 0.00729075 / +0.0846101 @ 2624244    +3.2433e-05 / 0.00729076 / +0.0846241 @ 2624244
 2500   182986    +0.00010889 / 0.00771383 / +0.0865247 @ 2647607    +0.00011156 / 0.00768592 / -0.0871356 @ 2791256

Mars λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.052459 / 0.290808 / +2.04635 @ 1006115    +0.051902 / 0.12578 / +1.29159 @ 994418    +0.00041699 / 0.262222 / -1.07183 @ 1063797    -0.00014003 / 0.0239372 / -0.349568 @ 1484970
-2000   182622    +0.3328 / 0.677148 / +2.04635 @ 1006115    +0.33021 / 0.359851 / +1.29159 @ 994418    +0.0023846 / 0.570303 / -1.07183 @ 1063797    -0.0002104 / 0.0217467 / +0.265156 @ 1063839
-1500   182621    +0.13361 / 0.458361 / +1.18223 @ 1196436    +0.13037 / 0.14568 / +0.692065 @ 1184714    +0.0032134 / 0.433548 / +0.787788 @ 1196436    -2.633e-05 / 0.0215486 / -0.269225 @ 1305568
-1000   182621    +0.045341 / 0.320404 / -0.745582 @ 1484971    +0.043937 / 0.055793 / +0.425372 @ 1392165    +0.0009423 / 0.316371 / -0.770151 @ 1484971    -0.00046155 / 0.0247331 / -0.349568 @ 1484970
 -500   182621    +0.011822 / 0.216994 / +0.526044 @ 1541928    +0.01234 / 0.0283204 / +0.320499 @ 1541926    -0.00054213 / 0.21667 / -0.510312 @ 1587170    -2.4256e-05 / 0.0242374 / +0.267754 @ 1662823
    0   182622    +0.0013829 / 0.134396 / -0.463675 @ 1783654    +0.0023964 / 0.0235357 / -0.291535 @ 1783656    -0.0011805 / 0.134412 / -0.469558 @ 1783654    -0.00016702 / 0.0233103 / -0.297621 @ 1783656
  500   182621    -0.00020695 / 0.0735526 / -0.389841 @ 1933416    +0.00025207 / 0.0242199 / +0.278359 @ 2072289    -0.00054821 / 0.073554 / -0.391184 @ 1933416    -8.9186e-05 / 0.0242111 / +0.278057 @ 2072289
 1000   182621    -0.00015619 / 0.0355138 / +0.26337 @ 2176013    -0.00022629 / 0.0231695 / -0.258604 @ 2175966    -0.00017938 / 0.0355137 / +0.263321 @ 2176013    -0.00024948 / 0.0231698 / -0.258642 @ 2175966
 1500   182621    -0.00016942 / 0.0234989 / -0.238189 @ 2355363    -0.00025762 / 0.0229782 / -0.233891 @ 2355363    -0.00017033 / 0.0234989 / -0.238189 @ 2355363    -0.00025854 / 0.0229782 / -0.233892 @ 2355363
 2000   182622    +0.00022524 / 0.0255567 / +0.324907 @ 2550372    +0.0002337 / 0.0250519 / +0.323055 @ 2550372    +0.00022488 / 0.0255567 / +0.324906 @ 2550372    +0.00023334 / 0.0250518 / +0.323055 @ 2550372
 2500   182986    +3.4941e-05 / 0.039333 / -0.319022 @ 2775789    -0.00013794 / 0.027768 / -0.292946 @ 2775789    +2.6048e-05 / 0.0393329 / -0.319044 @ 2775789    -0.00014684 / 0.0277681 / -0.292968 @ 2775789

Mars β ″    today    FW
  all  1826578    -0.0098276 / 1.4933 / -8.54554 @ 990817    +7.5613e-06 / 0.00353421 / +0.0483192 @ 2614327
-2000   182622    -0.022832 / 4.28663 / -8.54554 @ 990817    -1.6584e-05 / 0.00340803 / +0.0370586 @ 1138680
-1500   182621    -0.033793 / 1.8441 / +3.83365 @ 1173206    -3.905e-05 / 0.00344529 / -0.0325578 @ 1259609
-1000   182621    -0.025633 / 0.692102 / +1.51679 @ 1355881    +1.7684e-05 / 0.00347845 / +0.0366834 @ 1409316
 -500   182621    -0.012084 / 0.215178 / -0.50541 @ 1539024    +9.6837e-05 / 0.0036484 / +0.0406128 @ 1570772
    0   182622    -0.0031635 / 0.0513038 / +0.140125 @ 1738447    +0.00012236 / 0.00350617 / -0.0303366 @ 1887425
  500   182621    -0.00055964 / 0.00867095 / +0.0501082 @ 1951375    +2.7184e-05 / 0.00359502 / +0.0428115 @ 2037924
 1000   182621    -9.7555e-05 / 0.00354677 / +0.0397874 @ 2204866    -5.268e-05 / 0.00350496 / +0.0396685 @ 2204866
 1500   182621    +5.9293e-05 / 0.00350671 / +0.0409574 @ 2337450    +5.9638e-05 / 0.00350669 / +0.0409564 @ 2337450
 2000   182622    -7.3454e-05 / 0.00365677 / +0.0483355 @ 2614327    -7.2968e-05 / 0.00365675 / +0.0483192 @ 2614327
 2500   182986    -0.00011914 / 0.00363228 / +0.0344244 @ 2735202    -6.6662e-05 / 0.00358327 / +0.0340376 @ 2735202

Jupiter λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.042207 / 0.279881 / +1.44798 @ 1012727    +0.04165 / 0.0986407 / +0.562555 @ 993179    +0.00037723 / 0.261595 / -0.969724 @ 995493    -0.00017979 / 0.0162544 / -0.0973475 @ 2520854
-2000   182622    +0.27217 / 0.639695 / +1.44798 @ 1012727    +0.26958 / 0.284934 / +0.562555 @ 993179    +0.002382 / 0.569915 / -0.969724 @ 995493    -0.00021296 / 0.0126126 / -0.0626667 @ 1069332
-1500   182621    +0.10639 / 0.44815 / +0.897858 @ 1175495    +0.10315 / 0.111223 / +0.244995 @ 1177474    +0.0029808 / 0.433129 / -0.747284 @ 1186171    -0.00025896 / 0.0132992 / -0.0668316 @ 1350933
-1000   182621    +0.034997 / 0.317883 / +0.629245 @ 1359341    +0.033593 / 0.0392953 / +0.129232 @ 1363446    +0.00094641 / 0.315763 / -0.56999 @ 1363132    -0.00045745 / 0.0141035 / +0.070644 @ 1451088
 -500   182621    +0.0084651 / 0.215817 / +0.430966 @ 1550019    +0.008983 / 0.0182073 / +0.0810306 @ 1575923    -0.00062945 / 0.215701 / -0.42581 @ 1546284    -0.00011157 / 0.0150092 / -0.0722794 @ 1632551
    0   182622    +0.00061986 / 0.133338 / +0.284808 @ 1733169    +0.0016333 / 0.0155079 / +0.0776305 @ 1857538    -0.001174 / 0.133364 / -0.283591 @ 1757383    -0.00016057 / 0.015418 / +0.0762198 @ 1857538
  500   182621    -0.0003906 / 0.0714453 / -0.182092 @ 1940531    +6.843e-05 / 0.0165057 / -0.0766056 @ 1957644    -0.00061805 / 0.0714479 / -0.182268 @ 1940531    -0.00015902 / 0.0165019 / -0.0767609 @ 1957644
 1000   182621    -0.00015416 / 0.0318414 / +0.116649 @ 2100453    -0.00022426 / 0.0169315 / -0.08033 @ 2239249    -0.00017031 / 0.0318412 / +0.116618 @ 2100453    -0.00024042 / 0.0169319 / -0.0803334 @ 2239249
 1500   182621    +1.9124e-05 / 0.0188895 / -0.090413 @ 2364085    -6.9083e-05 / 0.0182318 / -0.0913549 @ 2364089    +1.8255e-05 / 0.0188895 / -0.0904135 @ 2364085    -6.9952e-05 / 0.0182318 / -0.0913555 @ 2364089
 2000   182622    +2.2745e-05 / 0.0195974 / -0.0960296 @ 2520854    +3.1199e-05 / 0.0189352 / -0.0973474 @ 2520854    +2.2447e-05 / 0.0195974 / -0.0960297 @ 2520854    +3.0902e-05 / 0.0189352 / -0.0973475 @ 2520854
 2500   182986    +1.6695e-05 / 0.0342219 / +0.134981 @ 2814392    -0.00015619 / 0.0198498 / +0.0952433 @ 2745850    +1.4968e-05 / 0.0342218 / +0.134965 @ 2814392    -0.00015792 / 0.0198496 / +0.0952433 @ 2745850

Jupiter β ″    today    FW
  all  1826578    -0.029821 / 1.49942 / +8.52296 @ 991446    +3.0703e-06 / 0.00150412 / -0.0171715 @ 1007705
-2000   182622    -0.16398 / 4.30411 / +8.52296 @ 991446    -3.7211e-05 / 0.00149848 / -0.0171715 @ 1007705
-1500   182621    -0.079435 / 1.85291 / +3.83206 @ 1173352    +1.1231e-05 / 0.00147941 / +0.0109567 @ 1289317
-1000   182621    -0.037857 / 0.692195 / -1.50494 @ 1357555    +3.1574e-06 / 0.00151699 / -0.0130213 @ 1356342
 -500   182621    -0.013506 / 0.215991 / -0.50348 @ 1539450    -1.6205e-05 / 0.00152688 / -0.00682913 @ 1601244
    0   182622    -0.0031686 / 0.0514169 / -0.133646 @ 1721361    -4.3692e-05 / 0.00152299 / +0.00719947 @ 1878468
  500   182621    -0.00033969 / 0.00805441 / +0.0259537 @ 1905375    +5.371e-05 / 0.00150765 / -0.00775152 @ 1915178
 1000   182621    +3.8574e-06 / 0.00165834 / -0.0070259 @ 2089345    +2.3095e-05 / 0.0015341 / -0.00633781 @ 2251213
 1500   182621    -9.4034e-05 / 0.00144173 / +0.00645201 @ 2437505    -9.3896e-05 / 0.00144165 / +0.00645208 @ 2437505
 2000   182622    +7.7673e-05 / 0.00147941 / +0.00652576 @ 2516866    +7.7778e-05 / 0.00147929 / +0.00652611 @ 2516866
 2500   182986    +2.5764e-05 / 0.0016273 / +0.00643031 @ 2801293    +5.2636e-05 / 0.0015311 / +0.00572619 @ 2801293

Saturn λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.038166 / 0.278397 / +1.52595 @ 992098    +0.037609 / 0.0937715 / +0.594655 @ 992113    +0.00039433 / 0.261226 / -0.956639 @ 1016136    -0.00016269 / 0.00830254 / -0.0680431 @ 1537665
-2000   182622    +0.24846 / 0.636239 / +1.52595 @ 992098    +0.24587 / 0.273503 / +0.594655 @ 992113    +0.0023411 / 0.569904 / -0.956639 @ 1016136    -0.00025389 / 0.00783215 / -0.0477332 @ 1023480
-1500   182621    +0.095877 / 0.44648 / +0.937635 @ 1196273    +0.092638 / 0.106104 / +0.248547 @ 1174728    +0.0032017 / 0.433078 / -0.747706 @ 1179204    -3.8038e-05 / 0.00825611 / -0.0485136 @ 1225724
-1000   182621    +0.030696 / 0.316951 / +0.598518 @ 1379983    +0.029292 / 0.0362212 / +0.122573 @ 1363239    +0.00099932 / 0.315463 / -0.581669 @ 1362914    -0.00040453 / 0.00904257 / -0.0680431 @ 1537665
 -500   182621    +0.0069743 / 0.215262 / +0.396509 @ 1556603    +0.0074922 / 0.0127458 / +0.0686147 @ 1581537    -0.0006902 / 0.215364 / -0.400324 @ 1546285    -0.00017233 / 0.00835828 / +0.0637845 @ 1581537
    0   182622    +0.00021407 / 0.132527 / +0.251447 @ 1726257    +0.0012275 / 0.00864487 / +0.0640343 @ 1849933    -0.0012342 / 0.132588 / -0.251885 @ 1723052    -0.00022076 / 0.00846362 / +0.0641835 @ 1849933
  500   182621    -0.0004236 / 0.0698243 / +0.173374 @ 1937016    +3.5427e-05 / 0.00767017 / +0.0527188 @ 1936987    -0.00059837 / 0.0698268 / +0.173021 @ 1937016    -0.00013934 / 0.00766724 / +0.0523812 @ 1936987
 1000   182621    -0.00013765 / 0.0280511 / -0.0783353 @ 2118010    -0.00020775 / 0.00801181 / +0.0404811 @ 2161892    -0.00015031 / 0.0280506 / -0.0783373 @ 2096156    -0.00022042 / 0.00801266 / +0.0404803 @ 2161892
 1500   182621    -1.2603e-05 / 0.00969184 / -0.0559716 @ 2321032    -0.00010081 / 0.00835686 / -0.0555815 @ 2451537    -1.3446e-05 / 0.00969181 / -0.0559729 @ 2321032    -0.00010165 / 0.00835686 / -0.0555815 @ 2451537
 2000   182622    +0.00029021 / 0.0100929 / +0.0575015 @ 2582501    +0.00029867 / 0.00876896 / -0.055013 @ 2451578    +0.00028995 / 0.0100929 / +0.057501 @ 2582501    +0.00029841 / 0.00876895 / -0.055013 @ 2451578
 2500   182986    -0.00020324 / 0.0289445 / +0.11298 @ 2807359    -0.00037613 / 0.00817557 / -0.0550863 @ 2719970    -0.00020108 / 0.0289442 / +0.113015 @ 2807359    -0.00037396 / 0.00817539 / -0.0550825 @ 2719970

Saturn β ″    today    FW
  all  1826578    -0.060887 / 1.49988 / -8.45468 @ 993405    +4.1436e-06 / 0.00146639 / -0.014093 @ 1351425
-2000   182622    -0.38524 / 4.30733 / -8.45468 @ 993405    +2.3456e-05 / 0.00142746 / -0.00619865 @ 1103776
-1500   182621    -0.15554 / 1.84923 / -3.78267 @ 1176038    +3.9694e-06 / 0.00150686 / -0.014093 @ 1351425
-1000   182621    -0.050924 / 0.692116 / -1.49482 @ 1358699    -1.6478e-05 / 0.00145576 / +0.00749884 @ 1537864
 -500   182621    -0.01403 / 0.215054 / -0.49863 @ 1541405    +6.6242e-05 / 0.00140254 / +0.0052802 @ 1716835
    0   182622    -0.0028355 / 0.0509462 / -0.131603 @ 1724273    +1.478e-05 / 0.00145232 / -0.00519368 @ 1753986
  500   182621    -0.00046644 / 0.00794502 / +0.0243269 @ 1912703    -9.3523e-05 / 0.00140893 / -0.0063587 @ 1974902
 1000   182621    -8.0753e-05 / 0.00157838 / -0.00609338 @ 2241666    -5.7464e-05 / 0.00152293 / -0.00604234 @ 2241666
 1500   182621    +9.2312e-05 / 0.00143997 / +0.00629874 @ 2408160    +9.2547e-05 / 0.00143982 / +0.00629885 @ 2408160
 2000   182622    +5.6072e-05 / 0.00150837 / +0.00744757 @ 2510458    +5.575e-05 / 0.00150835 / +0.00744744 @ 2510458
 2500   182986    -2.5103e-05 / 0.00161658 / -0.00683066 @ 2711664    -4.7741e-05 / 0.00153167 / -0.00671323 @ 2711664

Uranus λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.041414 / 0.27796 / +1.36308 @ 999066    +0.040857 / 0.0934436 / +0.45364 @ 996477    +0.00037248 / 0.261172 / -0.963813 @ 995685    -0.00018454 / 0.00498716 / -0.0230873 @ 1022114
-2000   182622    +0.26506 / 0.633884 / +1.36308 @ 999066    +0.26246 / 0.27257 / +0.45364 @ 996477    +0.0025028 / 0.569923 / -0.963813 @ 995685    -9.217e-05 / 0.00624755 / -0.0230873 @ 1022114
-1500   182621    +0.10527 / 0.446826 / +0.889377 @ 1196109    +0.10203 / 0.106981 / +0.187086 @ 1179447    +0.003007 / 0.432965 / -0.749943 @ 1179204    -0.00023277 / 0.00296653 / +0.0136744 @ 1191426
-1000   182621    +0.035091 / 0.317531 / +0.608625 @ 1359369    +0.033687 / 0.0364638 / +0.0763079 @ 1363484    +0.00088501 / 0.315494 / -0.559002 @ 1362749    -0.00051884 / 0.00616469 / -0.020101 @ 1456238
 -500   182621    +0.0086193 / 0.215468 / +0.393712 @ 1542887    +0.0091372 / 0.0104598 / +0.0247155 @ 1549122    -0.00068869 / 0.215349 / -0.396992 @ 1539508    -0.00017081 / 0.00325009 / -0.0142896 @ 1543330
    0   182622    +0.00062135 / 0.132493 / -0.257274 @ 1729828    +0.0016348 / 0.00622228 / +0.0219672 @ 1734287    -0.0012659 / 0.132514 / -0.261614 @ 1729828    -0.0002524 / 0.00592968 / +0.018751 @ 1794886
  500   182621    -0.00029823 / 0.06964 / -0.145916 @ 1906588    +0.0001608 / 0.00386081 / -0.0190262 @ 2072873    -0.00054462 / 0.0696413 / -0.146403 @ 1906588    -8.5595e-05 / 0.00384586 / -0.0190873 @ 2072873
 1000   182621    -0.00018384 / 0.0275146 / -0.0771898 @ 2096854    -0.00025394 / 0.00546103 / -0.017751 @ 2096928    -0.00020138 / 0.0275144 / -0.0772428 @ 2096854    -0.00027149 / 0.00546248 / -0.0178042 @ 2096928
 1500   182621    -6.1236e-05 / 0.00675878 / -0.0191018 @ 2445129    -0.00014944 / 0.00464013 / -0.0191141 @ 2445129    -6.2117e-05 / 0.00675874 / -0.0191019 @ 2445129    -0.00015032 / 0.00464012 / -0.0191141 @ 2445129
 2000   182622    +0.00017907 / 0.00697772 / -0.0187818 @ 2633808    +0.00018753 / 0.00483966 / +0.0183518 @ 2465763    +0.00017875 / 0.00697771 / -0.0187832 @ 2633808    +0.0001872 / 0.00483964 / +0.0183519 @ 2465763
 2500   182986    -8.0874e-05 / 0.0282916 / -0.0791725 @ 2810763    -0.00025376 / 0.00525053 / -0.0189881 @ 2767809    -8.5207e-05 / 0.0282915 / -0.0791688 @ 2810763    -0.00025809 / 0.00525071 / -0.0189913 @ 2767809

Uranus β ″    today    FW
  all  1826578    +0.013961 / 1.48308 / -8.18917 @ 1001110    -1.2746e-05 / 0.000776364 / -0.0123986 @ 1021744
-2000   182622    +0.062834 / 4.2586 / -8.18917 @ 1001110    -6.7859e-05 / 0.000819118 / -0.0123986 @ 1021744
-1500   182621    +0.043692 / 1.82862 / -3.62983 @ 1184504    -2.0827e-05 / 0.000802708 / -0.0108039 @ 1283471
-1000   182621    +0.021639 / 0.686634 / +1.44265 @ 1355818    -7.4298e-05 / 0.000788431 / +0.00737047 @ 1375146
 -500   182621    +0.0084336 / 0.21443 / +0.502179 @ 1538439    +4.1998e-05 / 0.000763919 / +0.0101869 @ 1681222
    0   182622    +0.0024106 / 0.0512804 / +0.132249 @ 1721467    -9.8015e-05 / 0.000783356 / +0.00458114 @ 1864571
  500   182621    +0.00055773 / 0.0080645 / +0.0238697 @ 1904278    +5.0555e-05 / 0.000733632 / +0.00544142 @ 2003551
 1000   182621    +0.00016635 / 0.00102639 / -0.00471348 @ 2187639    +0.00011784 / 0.00077503 / -0.00474593 @ 2187639
 1500   182621    -6.2312e-05 / 0.000771373 / +0.00284668 @ 2353996    -6.3032e-05 / 0.00077061 / +0.00284672 @ 2353996
 2000   182622    -8.2396e-07 / 0.000726521 / +0.00325181 @ 2508512    -4.4892e-07 / 0.000725956 / +0.00325142 @ 2508512
 2500   182986    -3.1631e-05 / 0.000957046 / +0.00410699 @ 2736578    -1.3371e-05 / 0.000795906 / +0.00388278 @ 2736578

Neptune λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.03468 / 0.275009 / +1.36815 @ 992290    +0.034123 / 0.0831758 / +0.466981 @ 990701    +0.00038661 / 0.261193 / -0.961913 @ 995685    -0.00017041 / 0.0036302 / +0.0144004 @ 1251355
-2000   182622    +0.22812 / 0.623582 / +1.36815 @ 992290    +0.22552 / 0.244436 / +0.466981 @ 990701    +0.0025748 / 0.569958 / -0.961913 @ 995685    -2.0124e-05 / 0.00361201 / -0.0124713 @ 1009917
-1500   182621    +0.086225 / 0.443664 / +0.895614 @ 1196109    +0.082985 / 0.0917388 / +0.186369 @ 1197201    +0.0029569 / 0.43312 / -0.743641 @ 1179204    -0.00028283 / 0.00365549 / +0.0144004 @ 1251355
-1000   182621    +0.026935 / 0.316764 / +0.588376 @ 1379819    +0.025531 / 0.0295564 / +0.0718584 @ 1377660    +0.00076976 / 0.315482 / -0.553694 @ 1362749    -0.0006341 / 0.00359679 / -0.0114898 @ 1446155
 -500   182621    +0.0059434 / 0.215445 / +0.397421 @ 1549827    +0.0064613 / 0.00871295 / +0.0255379 @ 1559186    -0.00068049 / 0.215362 / -0.40035 @ 1539533    -0.00016262 / 0.00369493 / +0.0117528 @ 1657190
    0   182622    +4.5008e-05 / 0.132492 / -0.252348 @ 1723244    +0.0010585 / 0.00390693 / +0.0130707 @ 1881232    -0.0011949 / 0.132488 / -0.252944 @ 1723244    -0.00018142 / 0.00361094 / +0.0123689 @ 1881232
  500   182621    -0.00033142 / 0.0695825 / -0.144679 @ 1906588    +0.00012761 / 0.00365798 / +0.0119252 @ 1972732    -0.00048317 / 0.069582 / -0.144843 @ 1906588    -2.4141e-05 / 0.00364355 / +0.0116602 @ 1972732
 1000   182621    -7.2625e-05 / 0.0271585 / -0.067549 @ 2090489    -0.00014273 / 0.00363575 / +0.01239 @ 2133416    -8.4566e-05 / 0.0271587 / -0.067585 @ 2090489    -0.00015467 / 0.00363724 / +0.012372 @ 2133416
 1500   182621    -3.1165e-05 / 0.00621044 / -0.0204087 @ 2279869    -0.00011937 / 0.0036356 / -0.0108207 @ 2344460    -3.2013e-05 / 0.00621041 / -0.0204112 @ 2279869    -0.00012022 / 0.00363561 / -0.0108215 @ 2344460
 2000   182622    +0.00025003 / 0.00615804 / +0.0235823 @ 2623839    +0.00025849 / 0.00361766 / -0.0110572 @ 2608618    +0.00024978 / 0.00615804 / +0.0235818 @ 2623839    +0.00025823 / 0.00361764 / -0.011058 @ 2608618
 2500   182986    -0.0002117 / 0.0280837 / -0.0685346 @ 2810931    -0.00038458 / 0.0035967 / -0.0111699 @ 2664807    -0.00020893 / 0.0280836 / -0.0685275 @ 2810931    -0.00038182 / 0.00359675 / -0.0111719 @ 2664807

Neptune β ″    today    FW
  all  1826578    -0.025843 / 1.52112 / -8.44987 @ 993471    +1.9334e-05 / 0.000967242 / -0.00934236 @ 1671025
-2000   182622    -0.20495 / 4.3777 / -8.44987 @ 993471    -8.5436e-05 / 0.000896745 / +0.00715985 @ 1039321
-1500   182621    -0.058427 / 1.86061 / -3.83351 @ 1173197    -9.6824e-07 / 0.00101208 / +0.00822919 @ 1189985
-1000   182621    -0.0051874 / 0.685752 / -1.47091 @ 1355983    -2.6467e-05 / 0.000993995 / +0.00458076 @ 1522565
 -500   182621    +0.0053261 / 0.209269 / +0.433161 @ 1561985    -9.5064e-05 / 0.000999684 / -0.00934236 @ 1671025
    0   182622    +0.0035806 / 0.0490074 / +0.11203 @ 1741985    +0.00021058 / 0.00101096 / -0.00436845 @ 1882702
  500   182621    +0.00094595 / 0.00768139 / +0.0208014 @ 1920346    +3.589e-05 / 0.000950423 / +0.00373466 @ 1911362
 1000   182621    +0.00016889 / 0.00114262 / -0.00414922 @ 2121201    +7.1256e-05 / 0.000959926 / -0.00361941 @ 2121201
 1500   182621    +0.00014482 / 0.000985063 / -0.00352781 @ 2394813    +0.00014332 / 0.000984403 / -0.0035276 @ 2394813
 2000   182622    -2.6433e-05 / 0.000886526 / +0.00386325 @ 2575746    -2.5884e-05 / 0.00088618 / +0.00385948 @ 2575746
 2500   182986    -5.6053e-05 / 0.00105376 / +0.0058573 @ 2752539    -3.3777e-05 / 0.000968797 / +0.0054433 @ 2752539

Pluto λ ″    today    old frame + shared    FW + linear    FW + shared
  all  1826578    +0.087583 / 0.416446 / +2.99198 @ 992453    +0.087026 / 0.321505 / +2.26003 @ 995369    +0.00033103 / 0.261111 / +0.957143 @ 999066    -0.00022599 / 0.00201561 / -0.012704 @ 1452359
-2000   182622    +0.59887 / 1.1043 / +2.99198 @ 992453    +0.59627 / 0.938736 / +2.26003 @ 995369    +0.0021773 / 0.569852 / +0.957143 @ 999066    -0.00041771 / 0.00213232 / +0.0110899 @ 1089089
-1500   182621    +0.20951 / 0.573706 / +1.671 @ 1175823    +0.20627 / 0.368686 / +0.95707 @ 1173966    +0.0031241 / 0.432938 / -0.751484 @ 1179204    -0.00011571 / 0.00202679 / -0.0107583 @ 1186065
-1000   182621    +0.057941 / 0.338669 / +0.809688 @ 1386759    +0.056538 / 0.12404 / +0.347526 @ 1355891    +0.00087549 / 0.315298 / -0.556746 @ 1355988    -0.00052836 / 0.0020542 / -0.012704 @ 1452359
 -500   182621    +0.010476 / 0.217517 / +0.450126 @ 1563188    +0.010994 / 0.0350983 / +0.0897082 @ 1566791    -0.00083509 / 0.215433 / -0.39 @ 1539533    -0.00031721 / 0.00210524 / -0.0116199 @ 1636804
    0   182622    +0.00011763 / 0.132589 / -0.262443 @ 1729828    +0.0011311 / 0.00806827 / +0.0239809 @ 1743250    -0.0011486 / 0.132405 / -0.253009 @ 1723052    -0.00013512 / 0.00190881 / -0.0106289 @ 1900953
  500   182621    -0.00051062 / 0.0695813 / -0.143044 @ 1906424    -5.1593e-05 / 0.00254604 / -0.0117184 @ 1905922    -0.0005334 / 0.0695495 / +0.141477 @ 1909967    -7.438e-05 / 0.00211534 / -0.0114489 @ 2085247
 1000   182621    -0.00035175 / 0.0269896 / +0.0688013 @ 2086397    -0.00042185 / 0.00179516 / -0.011787 @ 2087230    -0.00034962 / 0.0269908 / +0.0690985 @ 2086397    -0.00041972 / 0.00179324 / -0.0114989 @ 2087230
 1500   182621    -0.00010883 / 0.00528574 / +0.0217006 @ 2270461    -0.00019704 / 0.00208604 / +0.0099038 @ 2363828    -0.00010956 / 0.0052858 / +0.0217032 @ 2270461    -0.00019777 / 0.00208604 / +0.00990321 @ 2363828
 2000   182622    +0.00010115 / 0.00530757 / -0.0207351 @ 2633808    +0.00010961 / 0.00188251 / +0.0104019 @ 2535051    +0.00010135 / 0.00530757 / -0.0207311 @ 2633808    +0.0001098 / 0.00188247 / +0.010402 @ 2535051
 2500   182986    -3.7819e-05 / 0.0279375 / +0.0708562 @ 2814161    -0.0002107 / 0.00202903 / -0.0107327 @ 2722252    +9.0754e-06 / 0.0279391 / +0.0712046 @ 2814161    -0.00016381 / 0.0020227 / -0.0106649 @ 2722252

Pluto β ″    today    FW
  all  1826578    +0.1781 / 1.51474 / -8.11264 @ 1003336    +1.1014e-05 / 0.000860707 / +0.0062926 @ 1072532
-2000   182622    +1.0822 / 4.33521 / -8.11264 @ 1003336    -1.6598e-05 / 0.000873567 / +0.0062926 @ 1072532
-1500   182621    +0.45526 / 1.894 / -3.67049 @ 1182299    +5.4415e-05 / 0.000911781 / -0.0041984 @ 1179757
-1000   182621    +0.1718 / 0.717632 / -1.46795 @ 1361640    +0.00010215 / 0.000821921 / +0.00451158 @ 1365356
 -500   182621    +0.055593 / 0.223052 / -0.498385 @ 1541005    -3.0945e-05 / 0.000850761 / -0.00402433 @ 1539321
    0   182622    +0.014125 / 0.0522026 / -0.133396 @ 1721515    -2.3146e-07 / 0.000847057 / +0.0038702 @ 1816066
  500   182621    +0.0023582 / 0.00792287 / -0.023337 @ 1904930    -1.0111e-05 / 0.000893888 / -0.00430735 @ 1996221
 1000   182621    -1.3598e-05 / 0.000972231 / -0.00457371 @ 2268545    -0.00019297 / 0.000827299 / -0.0045552 @ 2268545
 1500   182621    +7.5015e-05 / 0.000818687 / +0.00547686 @ 2355584    +7.3299e-05 / 0.000819064 / +0.00547702 @ 2355584
 2000   182622    -5.5674e-06 / 0.000857458 / -0.00330924 @ 2629042    -3.6688e-06 / 0.000857461 / -0.0032933 @ 2629042
 2500   182986    +6.0488e-05 / 0.000933073 / -0.00550218 @ 2807016    +0.00013456 / 0.00089842 / -0.00406037 @ 2807016

Chiron λ ″    today    FW + shared    shared vs Q45
  all    65744    -2.4333e-05 / 0.00443948 / +0.0200428 @ 2631283.5    +7.4527e-06 / 0.00122625 / -0.00978456 @ 2324133.5    -0.00013707 / 0.0150532 / -2.12665 @ 2621128.5
 1600     7305    -0.00024055 / 0.00555047 / -0.0156544 @ 2307783.5    +4.3168e-05 / 0.0012632 / -0.00978456 @ 2324133.5    +4.3153e-05 / 0.00126319 / -0.00978315 @ 2324133.5
 1700     7305    -0.0002269 / 0.003078 / -0.00923422 @ 2342413.5    -0.00022706 / 0.00117873 / -0.00667511 @ 2377848.5    -0.00052717 / 0.0202203 / -1.63033 @ 2370933.5
 1800     7305    -8.3237e-05 / 0.00160591 / -0.00622644 @ 2414053.5    -0.00014051 / 0.00116242 / -0.00660834 @ 2414053.5    -0.00033184 / 0.0164065 / -1.39873 @ 2395958.5
 1900     7305    -0.00045792 / 0.00121295 / -0.00523399 @ 2430403.5    -0.00043976 / 0.00118373 / -0.00503676 @ 2430403.5    -0.00043978 / 0.0011837 / -0.0050338 @ 2430403.5
 2000     7305    -5.0821e-06 / 0.00116125 / -0.00527837 @ 2484078.5    -8.0149e-06 / 0.00113356 / +0.00498265 @ 2469008.5    -8.0275e-06 / 0.00113352 / +0.00498308 @ 2469008.5
 2100     7304    +0.00014646 / 0.00160097 / +0.00719964 @ 2522488.5    +0.00010334 / 0.00110872 / +0.00586083 @ 2517968.5    -6.4896e-05 / 0.0144152 / -1.22833 @ 2505533.5
 2200     7305    +7.0721e-05 / 0.00319283 / +0.010249 @ 2541913.5    +0.00028157 / 0.00128797 / +0.0068581 @ 2541913.5    +0.00018099 / 0.00866627 / -0.732478 @ 2533833.5
 2300     7305    +0.00081254 / 0.00580358 / -0.0134589 @ 2593368.5    +0.00041811 / 0.00136918 / +0.00697424 @ 2577208.5    +0.00016918 / 0.0212911 / -1.81597 @ 2576388.5
 2400     7305    -0.000235 / 0.00923357 / +0.0200428 @ 2631283.5    +3.624e-05 / 0.0013221 / -0.00708719 @ 2631243.5    -0.00025521 / 0.0249171 / -2.12665 @ 2621128.5

Chiron β ″    today    FW + shared
  all    65744    +2.4233e-06 / 0.000239724 / +0.00283141 @ 2533833.5    +1.5065e-06 / 0.000239664 / +0.00283118 @ 2533833.5
 1600     7305    +1.5543e-05 / 0.000242126 / +0.00142144 @ 2341608.5    +1.4638e-05 / 0.000242204 / +0.00142238 @ 2341608.5
 1700     7305    +4.102e-06 / 0.000238456 / -0.00172326 @ 2358008.5    +4.039e-06 / 0.000238455 / -0.00172317 @ 2358008.5
 1800     7305    +3.2464e-06 / 0.000242344 / -0.00164726 @ 2411728.5    +3.3147e-06 / 0.00024235 / -0.00164742 @ 2411728.5
 1900     7305    +8.3735e-06 / 0.000228028 / +0.00129342 @ 2451408.5    +8.4109e-06 / 0.000228028 / +0.00129342 @ 2451408.5
 2000     7305    -9.801e-06 / 0.000240855 / +0.00155088 @ 2468328.5    -9.8001e-06 / 0.000240853 / +0.00155093 @ 2468328.5
 2100     7304    +3.9818e-06 / 0.000241442 / +0.0012736 @ 2522478.5    +3.9464e-06 / 0.000241443 / +0.00127416 @ 2522478.5
 2200     7305    -6.0885e-06 / 0.000239648 / +0.00283141 @ 2533833.5    -6.2827e-06 / 0.00023966 / +0.00283118 @ 2533833.5
 2300     7305    +6.0912e-06 / 0.000246406 / -0.00195366 @ 2574638.5    +4.8652e-06 / 0.000246199 / -0.00195035 @ 2574638.5
 2400     7305    -3.6391e-06 / 0.000237788 / -0.0013818 @ 2628353.5    -9.5726e-06 / 0.000237362 / -0.00135764 @ 2628353.5
~~~

</details>

<details>
<summary>Clock model and inversion by era</summary>

~~~text
Clock in seconds    ΔT    TT inversion
  all  1826578    +12159 / 18253.6 / +46676.7 @ 990575    +1.8867e-09 / 2.35274e-06 / +1.00583e-05 @ 1402971
-2000   182622    +40831 / 40964.3 / +46676.7 @ 990575    +0 / 0 / +0 @ 990575
-1500   182621    +30207 / 30340.1 / +35252.5 @ 1173197    +0 / 0 / +0 @ 1173197
-1000   182621    +21183 / 21315.7 / +25428.4 @ 1355818    +9.6936e-09 / 5.05007e-06 / +1.00583e-05 @ 1402971
 -500   182621    +13574 / 13705.2 / +17204.3 @ 1538439    +8.8124e-09 / 4.70937e-06 / +1.00583e-05 @ 1538441
    0   182622    +8152.7 / 8271.92 / +10584 @ 1721060    +0 / 0 / +0 @ 1721060
  500   182621    +3463.2 / 3669.7 / +5710.5 @ 1903682    -1.6523e-10 / 2.44364e-06 / +5.02914e-06 @ 1927258
 1000   182621    +697.63 / 798.925 / +1574.41 @ 2086303    -4.1308e-11 / 8.63858e-07 / -2.51457e-06 @ 2189404
 1500   182621    +51.925 / 77.8313 / +198.361 @ 2268924    -2.5038e-10 / 3.26591e-07 / -1.25729e-06 @ 2320485
 2000   182622    +628.67 / 752.196 / +1459.51 @ 2634166    +8.2149e-10 / 3.27812e-07 / +1.25729e-06 @ 2517081
 2500   182986    +2817.4 / 2946.67 / +4442.94 @ 2817152    +0 / 8.66134e-07 / +2.51457e-06 @ 2650397
~~~

</details>
