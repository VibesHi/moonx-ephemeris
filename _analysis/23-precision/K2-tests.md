# K2 · Position definitions and planet event tests

## What this means

All ten assigned cases pass on native and WASM builds. No tolerance changed. The tests now distinguish the position frame from the standalone sidereal clock, and the exact-DE441 tables again measure the effect of packing the planetary data. The test-only Astronomy Engine checks the calculations it shares with the library. It supplies no accuracy evidence.

**The new event tables are substantially closer to JPL DE441 with SOFA across their full set of windows.** Station timing RMS fell from 81.68 to 6.08 seconds and ingress timing RMS from 94.56 to 0.21 seconds. The modern Horizons comparisons alone give a mixed result. Some errors increase slightly, including the frame-adjusted ingress RMS. All existing Horizons limits pass.

The starting point for **test failures** is the merged library with the original tests. For **model accuracy**, “before” means the pre-merge library in `$S/J/today/src` (all 57 files matched this copy’s `HEAD:src`) or the original checked-in event tables. “After” means the merged library or regenerated tables. No shipping file changed here. All numerical pairs below are RMS / largest absolute difference, weighted by individual samples. Times are TT unless stated otherwise.

## Reproducing the failures and fixes

Run `bash tests/run_tests.sh` before and after the patch, or pass any case name below as a filter. The original run reproduced 146/168 passing and 27,596 failed assertions. The ten cases account for 26,627 of them.

| Case | Failed assertions before → after | What the check measures |
| --- | ---: | --- |
| `astro_zodiac_constellation_public_functions_agree` | 25,974 → 0 | All 13 mean starts at each of 2,000 dates, moved by position Δψ. Keep 1e−12 rad modulo a turn and the public sign, offset and constellation checks. |
| `astro_true_ayanamsa_is_the_mean_plus_the_nutation_in_longitude` | 6 → 0 | Subtract position Δψ in arcseconds from true Lahiri and recover the IAE mean within 1e−9″. This cancels the rotation used for apparent longitudes. |
| `astro_points_api_contract` | 1 → 0 | Mean node equals the IERS Ω polynomial plus position Δψ, wrapped within 1e−15 rad. The rate and argument checks remain. |
| `astro_chart_api_contract` | 7 → 0 | Check both local angles and their difference within 1e−11 rad. Use the position Δε for exact Ascendant and Midheaven equality and position GAST for the one-ulp wrap to exactly zero. |
| `position_api_equatorial_consistent_with_manual_e2q` | 6 → 0 | Rotate the public apparent Moon by IAU 2006 mean obliquity plus position Δε at reception TT. The IAU 1980 mean inclination omitted that tilt. Keep 1e−12 rad on RA and declination and exact distance equality. |
| `planets_zodiac_ingress_matches_exact_de441` | 16 → 0 | Both angular error bounds for each of eight bodies. Preserve the windows, counts, signs, directions and rate weighting. |
| `planets_stations_match_exact_de441` | 5 → 0 | Keep the 60 s per-body maximum and station kinds. |
| `planets_retrograde_cycles_match_exact_de441` | 601 → 0 | Keep 60 s for all four instants and 0.5″ for both station longitudes, plus the order and crossing checks. |
| `oracle_port_reproduces_the_reference_engine` | 8 → 0 | Compare shared calculations at matched TT and matched nutation. |
| `oracle_position_funnels_match_the_reference_engine` | 3 → 0 | Check the time bridge, true-axis rotation and units at the engine’s TT. |

The first three cases used the linear-argument IAU 2000B offset returned by `mdcNutation`. Positions use the 77 terms with polynomial arguments and the IAU 2006 adjustment. The tests now request `PositionNutation` at TT. Replacing the obsolete public calls removes 2,007 status assertions. The chart adds 11 assertions, including exact public 2000B component checks. All 26,000 start comparisons remain.

For the chart, let EO be the equation of the origins evaluated with each pair (Δψ, Δε). Each local angle is ERA − EO + east longitude. Thus RAMC − LAST = EO(clock) − EO(position) modulo a turn. This includes the obliquity contribution. Subtracting the bare longitude nutations would miss the rotation into right ascension. At 2026.8 the difference exceeds the existing comparison tolerance, which the test requires so that collapsing the two models would fail.

### Independent frame checks

SOFA 2023-10-11, in arcseconds, at the test inputs. I used the library’s UT-to-TT bridge on both sides. For starts I supplied `iauPmat06(B1875) × transpose(iauEcm06(date))` to the same Roman boundary geometry and added `iauNut06a`. This checks the frame while holding the boundary convention fixed. For the Moon I rotated each build’s own ecliptic direction with SOFA, isolating the obliquity change.

| Quantity and reference | Era | N | Before | After |
| --- | --- | ---: | ---: | ---: |
| Starts, SOFA frame above | −2000…3000 | 26,000 | 2.61431 / 35.73658 | 0.0006013 / 0.0026791 |
| Lahiri, 85,885.53″ + `iauP06e` general precession + `iauNut06a` Δψ | −1999.5…2999 | 6 | 0.086937 / 0.183550 | 0.000438 / 0.000847 |
| Mean node, `iauFaom03` + `iauNut06a` Δψ | 2026.8 | 1 | 0.000209 / 0.000209 | 0.000250 / 0.000250 |
| RAMC, `iauPn06` with 06A and `iauGst06` | 2026.8, four longitudes | 4 | 0.000192 / 0.000192 | 0.000229 / 0.000229 |
| LAST, same procedure with `iauNut00b` | 2026.8, four longitudes | 4 | 9.18e−11 / 1.83e−10 | 9.18e−11 / 1.83e−10 |
| Moon RA, `iauObl06` + `iauNut06a` Δε | 1997, 2020, 2026 | 3 | 1.61500 / 2.41027 | 0.0000375 / 0.0000458 |
| Moon declination, same rotation | 1997, 2020, 2026 | 3 | 5.11056 / 7.05967 | 0.000132 / 0.000180 |

The one 2026.8 epoch happens to favor 2000B against 06A for the node and RAMC. With the specified position nutation supplied to SOFA instead, the merged RAMC error was 0 / 0″ and the RAMC − LAST error was 9.73e−11 / 1.83e−10″ on those four longitudes.

## Regenerating and validating the planet tables

I verified the shared 470,340,432-byte DE441 slice, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. Use the `golden` line and steps 3–4 in [tools/planets/README.md](../../tools/planets/README.md#regenerate) in Bash with the slice in `$d`. I used Python 3.12 with the cached NumPy in `$S/E/packages` and wrote to scratch first. The nested `bash -c` around the ingress invocation parsed newlines in `$W` as shell commands and stopped at `1903670.00: command not found`. The repaired invocation splits the same list in the calling Bash, as the station command does.

The raw ICRF table `de441_planets.h` reproduced byte-for-byte (2,700 rows). Only `de441_stations.h` and `de441_ingress.h` needed replacement. Their final SHA-256 hashes are `2d7c75ee2e76317403e0770040a77400cb9b4c19c975576ee0fe98d9d637cb83` and `9806c0904ea7211128f2b17b4b3623399c20cd554f90b46fe80a4b2d566ac325`, respectively. The 2905 Saturn station is 0.26970″ past Pisces in the exact backend. Its two crossings have rates +1.779 and −1.780″/day. The source note and test descriptions reflect this.

### Full golden windows against DE441 and SOFA

I compared the actual old and new header rows, using [R’s independent reference chain](../23-probes/R/refchain.cpp) on the same slice. This uses geocentric apparent directions with TDB−TT, light time, solar bending retained through the disk, aberration and SOFA 06A. The station and cycle tables cover eleven windows from −1999 through 2999, including 2000–2020. Ingress includes two additional 80-day windows for Pluto in 1823 and Saturn in 2905. Mercury through Pluto exclude Earth. Chiron has no DE441 series.

I paired rows in order by series and window and checked kinds, signs and directions. For each row I solved the nearby reference event with Newton iterations on wrapped longitude or its rate. A five-point centered derivative at h = 0.02 day gives the station rate. Its slope at ±0.05 day distinguishes turns. The shadow targets are the reference longitudes of the opposite stations. Ingress targets are 30° × (sign entered + retrograde flag), with the rate sign checked. All roots were within a day of their seeds. This checks timing of the listed events, without claiming an independent census.

| Header quantity | N | Before | After |
| --- | ---: | ---: | ---: |
| Station time, s | 2,184 | 81.680 / 756.575 | 6.078 / 54.883 |
| Ingress time, s | 4,549 | 94.558 / 2,461.028 | 0.205 / 6.327 |
| Reference longitude at listed ingress minus boundary, ″ | 4,549 | 0.372980 / 2.190811 | 0.004618 / 0.042632 |
| Cycle pre-shadow start, s | 1,055 | 24.468 / 238.840 | 0.228 / 1.208 |
| Cycle retrograde station, s | 1,055 | 77.865 / 688.999 | 6.370 / 47.990 |
| Cycle direct station, s | 1,055 | 85.889 / 756.575 | 5.668 / 54.883 |
| Cycle post-shadow end, s | 1,055 | 24.517 / 196.079 | 0.243 / 1.369 |
| Cycle retrograde longitude, ″ | 1,055 | 0.431477 / 2.913569 | 0.000617 / 0.002017 |
| Cycle direct longitude, ″ | 1,055 | 0.427359 / 2.956768 | 0.000590 / 0.002240 |

Halving h changed the 2,184 reference station times by 0.000136 / 0.000885 s over the same windows. This tests numerical sensitivity of the reference calculation.

### Modern JPL Horizons checks

The cached [station](../../tests/goldens/horizons_stations.h) and [ingress](../../tests/goldens/horizons_ingress.h) tables give the hourly quantity 31 fits and source hashes from `tests/gen_horizons_{stations,ingress}.py`. No fetch was necessary. Stations span 2019-01-01 to 2026-10-03, ingresses 1990-01-01 to 2050-01-01. The first two rows use only the intersections with the actual header windows. I also ran both exact generators across the full Horizons spans and repeated the two [public API regressions](../../tests/planets_tests.cpp) in each build. Counts and event labels matched in all comparisons.

The ingress regression uses (Horizons JD − computed JD) × Horizons rate minus the test’s frame correction, including its 0.047″ equinox offset and the post-prediction terms after JD 2461420.5. I kept that correction unchanged. Raw times include the frame difference.

| Sample and units | Era | N | Before | After |
| --- | --- | ---: | ---: | ---: |
| Header stations, s | 2019 to JD 2458850 | 16 | 4.32817 / 9.41226 | 4.32704 / 9.42252 |
| Header ingresses, adjusted ″ | JD 2451545–2458850 | 737 | 0.005422 / 0.041967 | 0.005433 / 0.044013 |
| Header ingresses, raw s | same | 737 | 5.46387 / 46.01613 | 5.46274 / 46.01520 |
| Exact backend stations, s | 2019–2026 | 137 | 6.71328 / 37.58930 | 6.71144 / 37.59766 |
| Exact backend ingresses, adjusted ″ | 1990–2050 | 2,239 | 0.005600 / 0.041967 | 0.005706 / 0.044013 |
| Exact backend ingresses, raw s | 1990–2050 | 2,239 | 5.72550 / 66.69081 | 5.72460 / 66.65484 |
| Packed API stations, s | 2019–2026 | 137 | 7.04683 / 36.38150 | 7.04697 / 36.39011 |
| Packed API ingresses, adjusted ″ | 1990–2050 | 2,239 | 0.023875 / 0.199905 | 0.023913 / 0.199923 |
| Packed API ingresses including Chiron, adjusted ″ | 1990–2050 | 2,276 | 0.023684 / 0.199905 | 0.023722 / 0.199923 |

The short modern sample does not establish a general improvement. In particular, solver rounding matters here. Replaying the pre-merge generator against the original 4,549 header ingresses over −1999…2999 gave 0.0762 / 0.9712 s difference within the 1 s solver precision. The original station and cycle header reproduced byte-for-byte. The full-window comparison above always uses the checked-in before values.

## What the oracle can check

[Astronomy Engine v2.1.19](../../tests/third_party/astronomy/README.md) is the vendored C implementation from which parts of the library were transcribed. I kept the comparisons where the algorithms are shared and tested conversion identities where the fits differ. I retained the 1e−6″ and 1 m limits and every native strict-build equality check. Widening those bands to the separation of two different solar models would hide unit and time errors.

* **Raw Moon.** The engine computes five nutation terms when its cache is empty. Supplying the library’s position Δψ and Δε in arcseconds to the cache isolates the zero-offset lunar series and the two implementations of the rotations. Longitude failed the numeric and strict comparisons. Latitude failed strict equality alone. Distance, both TT checks and the raw and corrected Earth checks remain intact.
* **Apparent Sun.** The old comparison shifted UT by one au of light travel, negated the corrected Earth and used the engine’s precession and nutation. Both angles failed the strict and numeric checks and distance failed its numeric check. The solar fit already includes retardation and aberration. The test now obtains reception TT independently from the engine and checks the fit’s transformation to true longitude, unchanged latitude and range. The shifted-UT check remains a separate ΔT check.
* **Funnel conversions.** The Moon longitude failed because adding the fitted-minus-plain difference on true axes canceled out the new nutation and left the engine’s five-term value. The test now takes the fitted-minus-plain increment on mean axes and adds it to the engine Moon rotated with supplied nutation. Solar longitude and distance failed against the shifted Earth. They now use the mean-axis solar fit at the engine’s TT, with Δψ added in degrees. This keeps the centuries-to-days bridge, wrap, angular units, lunar mean-distance ratio and solar au under test.

**Compatibility diagnostics only.** With the merged library fixed, these were the residuals of the failing comparisons against the original and revised expectations. A scratch copy of the test accumulated squared differences alongside the maximum.

| Comparison | Era | N | Original check | Revised check |
| --- | --- | ---: | ---: | ---: |
| Zero-offset Moon λ, ″ | domain + dense | 60,000 | 0.201354 / 1.104913 | 0 / 0 |
| Zero-offset Moon β, ″ | domain + dense | 60,000 | 1.02e−11 / 7.28e−11 | 0 / 0 |
| Apparent Sun λ, ″ | domain + dense | 60,000 | 1.18809 / 7.02975 | 0 / 0 |
| Apparent Sun β, ″ | domain + dense | 60,000 | 1.11142 / 9.36854 | 0 / 0 |
| Apparent Sun range, m | domain + dense | 60,000 | 2,889,547 / 16,275,267 | 0 / 0 |
| MoonPos λ, ″ | 1900–2100 | 20,000 | 0.075682 / 0.267671 | 9.10e−11 / 4.09e−10 |
| SunPos λ, ″ | 1900–2100 | 20,000 | 0.613482 / 2.560802 | 7.23e−11 / 2.05e−10 |
| SunPos range, m | 1900–2100 | 20,000 | 723,596 / 2,184,885 | 0 / 0 |

**Independent accuracy evidence.** I evaluated both fitted positions on R’s DE441 + SOFA chain at matched reception TT. “Domain + dense” uses the test’s 30,000 dates over −2000…3000 plus 30,000 over 1900…2100, treating the sweep inputs as UT for apparent places. The second sweep uses the 20,000 funnel inputs. Directions are apparent. The solar range is retarded, the lunar range geometric at reception.

| Quantity | Era | N | Before | After |
| --- | --- | ---: | ---: | ---: |
| Sun λ, ″ | domain + dense | 60,000 | 1.18804 / 7.04088 | 0.01057 / 0.04933 |
| Sun β, ″ | domain + dense | 60,000 | 1.11143 / 9.37507 | 0.00392 / 0.01703 |
| Sun range, km | domain + dense | 60,000 | 2,889.54 / 16,267.86 | 4.737 / 25.076 |
| Moon λ, ″ | domain + dense | 60,000 | 1.21274 / 7.56898 | 0.13952 / 0.91397 |
| Moon β, ″ | domain + dense | 60,000 | 0.39925 / 1.59001 | 0.06877 / 0.48365 |
| Moon range, km | domain + dense | 60,000 | 10.612 / 16.455 | 0.184 / 0.971 |
| MoonPos λ, ″ | 1900–2100 | 20,000 | 0.79186 / 4.37084 | 0.13389 / 0.72671 |
| MoonPos β, ″ | 1900–2100 | 20,000 | 0.37408 / 1.34861 | 0.06842 / 0.40861 |
| MoonPos range, km | 1900–2100 | 20,000 | 10.633 / 16.458 | 0.180 / 0.811 |
| SunPos λ, ″ | 1900–2100 | 20,000 | 0.61331 / 2.57659 | 0.01017 / 0.04648 |
| SunPos range, km | 1900–2100 | 20,000 | 723.698 / 2,189.080 | 4.600 / 22.514 |

## Gates and handoff

* Native `bash tests/run_tests.sh` gave **156/168** passing, 969 failures in 244,973 assertions. The ten named cases alone passed all 86,684 assertions.
* The Node WASM suite gave **156/168** passing, 969 failures in 244,961 assertions. The ten cases passed all 86,677 assertions. I compared the failing names on both platforms with the native baseline. Both leave exactly the eleven characterization cases and `astro_eclipses_match_the_nasa_canons`. Both full runs exit 42. The snapshots and eclipse test are untouched.
* `bash tests/check_exports.sh` passed. Only 51 `mdc*` exports, no Astronomy Engine symbols, all three C11 headers valid, 28 core exports and separate module links successful. The six affected test files passed C++17 `-Wall -Wextra -Werror -pedantic-errors` with the native strict macro.
* With a private cache, `EM_CACHE=$S/K/K2/em_cache bash tests/check_wasm_split.sh` passed byte identity. Core 65,876 B, full 2,213,158 B. Native by [J’s build method](../23-probes/J/build.sh) was 39,568 B text + 28,720 B and 304 B constants = 68,592 B. **Both core deltas are 0 B.** No shipping calls changed, so no per-call timing delta applies.
* NDK 28.0.13004108, workflow `android-ndk` flags, compiled every shipping source and linked `-shared` for `aarch64-linux-android21` and `x86_64-linux-android21`. The arm64 test PIE linked with `-llog`. This gate is link-only. `git diff --check` passed.

Reviewer scratch is `$S/K/K2`, where `$S` is the scratch directory holding the shared inputs. It contains the two sets of inputs and outputs, `check.cpp` (independent event roots), `frames.cpp` (SOFA frame and position comparisons), `api.cpp` and `measure.py` (Horizons and table summaries), and `gate.sh`. None is needed by the tests.

### Scope notes

No owner decision blocks these ten cases. The sidereal-return comment in `src/mdc_astro.h` still says “no light time” for the Moon, despite the apparent direction specified in `src/mdc.h`. The separate NAOJ right-ascension station case also still constructs its rotation with `Nutation2000BFull`. I left that unassigned case and the public headers alone. No library bug surfaced in the assigned failures. No Git writes or remote actions were made.
