# K4 · Solar limb contacts and eclipse peaks

## What this means

The calendar gains **seven partial solar eclipses**, including 1935-01-05. The eclipse of 2485-12-07 changes from partial to annular. With the merged Sun and Moon, the [solar search](../../src/astro/eclipses.cpp) now returns every one of the **11,897 reachable DE441 events** in −1999…3000 and no others. One kind differs. The start of the path in 985 is within a few metres of the total–hybrid boundary and depends on which Earth–Moon distance is used.

The lunar test failed on **1000-04-21**. The library peaks 0.379 s early against DE441 and the published canon peaks 13.790 s late. I kept the lunar calculation and changed the test to account for the measured difference between the references. Direct DE441 checks now guard both the timing and the grazing decisions.

## Counts before and after

“Before” is the merged library in this copy, matching [J](../23-probes/J/src/astro/eclipses.cpp). The [W3 report](W3-eclipses.md) used the pre-merge library. Its solar totals of 12 errors against DE441 and 8 with option F become **9 and 1** on the merged positions. Both editions miss seven solar events against each reference before changing the geometry. Only six of the seven misses are common to both references.

| Body and reference, −1999…3000 | Version | Reachable | Paired | Missed | Extra | Different kind |
|---|---|---:|---:|---:|---:|---:|
| Solar, NASA | Before | 11,897 | 11,890 | 7 | 0 | 6 |
| Solar, NASA | After | 11,897 | 11,896 | 1 | 1 | 5 |
| Solar, DE441 with canon conventions | Before | 11,897 | 11,890 | 7 | 0 | 2 |
| Solar, DE441 with canon conventions | After | 11,897 | 11,897 | 0 | 0 | 1 |
| Lunar, NASA | Both | 12,062 | 12,062 | 0 | 5 | 4 |
| Lunar, DE441 with canon conventions | Both | 12,067 | 12,067 | 0 | 0 | 1 |

The two [public functions](../../src/mdc_astro.h) were enumerated separately from the minimum supported time, resuming at peak + 60 s. I checked status, strict order, the answer from the last legal query, and rejection one second later. The catalogue starts after three returned events of each body. The last legal query reaches 3000-04-26 solar and 3000-05-10 lunar (lunation 12372). NASA lists 11,898 solar and 12,064 lunar events. The solar hybrid on 3000-10-19 and the lunar penumbrals on 3000-10-05 and 3000-11-04 are beyond the last answers. DE441 agrees on those three. Counts above exclude these dates and the early tail. The join uses body and lunation, with no residual cutoff. Kind ignores NASA suffixes. Dates are TT on NASA’s mixed Julian/Gregorian calendar, with astronomical year numbering.

## Why the contacts change

The stretched coordinates put the ellipsoid onto a sphere. They also stretch the axis offset beyond Earth’s limb, while the comparison still uses a circular cone. On 1935-01-05 that test puts the penumbra **4.885 km clear**. The ellipsoid gives **4.630 km of overlap at peak** and 4.632 km at best contact on the very same positions. NASA lists magnitude 0.0013. DE441 gives 4.491 km.

The implementation keeps the cones in physical space. Take the sunward unit axis `u`, the Moon’s projection `q` on the plane through the geocentre normal to `u`, and the unit pole `p`. A cone’s radius at axial height `z` is `b + c z`. For a unit direction `n` in the plane, the margin is

```
b + a sqrt(1 + c² − e² ((n + c u) · p)²) − n · q
```

The square root gives the extent of the oblate Earth in the required direction in units of equatorial radius. The smallest margin decides overlap. The solver starts along `q` and applies two corrections to the normal. It checks umbra, antumbra and penumbra separately. Near a negative or zero contact it samples ±36 s and tests the actual cone at the fitted maximum. The returned peak remains the instant of minimum distance to the axis. For central eclipses the quadratic line–ellipsoid intersection gives the sunward surface and the actual limb tangencies, which need not lie in the fundamental plane.

I used W3’s radii throughout the solar comparison. Earth has a = 6378.137 km and flattening 1/298.257223563, the Sun has radius 959.63″ in radians times 1 au, and the Moon/Earth ratios are 0.2724880 for exterior and 0.272281 for interior contacts. These are smooth-body predictions, without terrain or refraction.

### All solar differences

P means partial, A annular, T total, H hybrid and a dash no event. The following **signed margins in km** separate the old classifier from the effect of positions. B uses [NASA’s Besselian elements](https://eclipse.gsfc.nasa.gov/eclipse_besselian_from_mysqldump2.csv), F uses the merged positions and D uses DE441. All three use [W3’s independent geometry](../23-probes/W3/geometry.py) and maximize contact over time. The old column uses the actual stretched classifier at peak. Positive means contact for the indicated cone. For “start” the value is the signed umbral radius at the start of the central path.

| TT date | Before → after | NASA | D | Test | Old | B | F | D |
|---|---|---|---|---|---:|---:|---:|---:|
| −1838-04-04 | – → – | Pe | – | Penumbra | −22.951 | +0.142 | −11.917 | −11.862 |
| −1643-05-07 | A → A | P | A | Antumbra | +7.071 | −1.092 | +7.385 | +7.309 |
| −927-11-04 | T → T | P | T | Umbra | +0.785 | −3.169 | +0.916 | +0.595 |
| −915-02-28 | P → P | T− | P | Umbra | −2.471 | +1.495 | −2.311 | −2.212 |
| −839-07-26 | P → P | T+ | P | Umbra | −2.832 | +0.739 | −2.536 | −2.455 |
| −742-11-28 | – → P | – | P | Penumbra | −8.458 | — | +2.031 | +1.866 |
| 0985-07-20 | H → H | T | T | Start | −0.00091 | +0.00951 | −0.00078 | +0.00299 |
| 1175-10-16 | – → P | Pe | P | Penumbra | −3.182 | +7.575 | +7.860 | +7.892 |
| 1512-04-16 | – → P | Pb | P | Penumbra | −9.490 | +1.148 | +0.766 | +0.894 |
| 1639-01-04 | – → P | Pb | P | Penumbra | −6.858 | +3.542 | +3.198 | +3.325 |
| 1935-01-05 | – → P | Pe | P | Penumbra | −4.885 | +4.453 | +4.632 | +4.491 |
| 2485-12-07 | P → A | A+ | A | Antumbra | −0.014 | +0.768 | +0.536 | +0.456 |
| 2883-08-23 | – → P | Pb | P | Penumbra | −5.089 | +3.523 | +4.245 | +3.986 |
| 2893-12-29 | – → P | Pe | P | Penumbra | −0.249 | +10.970 | +10.259 | +10.479 |

- The seven recovered penumbral contacts span −742…2893. Against D their margin errors fall from 10.185 km RMS, worst −11.074 km on 1175-10-16, to 0.167 km RMS for F, worst +0.259 km on 2883-08-23. In 2485 the antumbra reaches Earth even though the axis misses. Its margin error changes from −0.470 km to +0.080 km.
- **NASA-only and DE441-only partials.** The printed 0.0000 in −1838 rounds away B’s slight overlap. On DE441 the penumbra clears Earth by nearly 12 km. In −742 the overlap persists on both independent and library positions. NASA lists no event and supplies no elements for that lunation.
- **Four ancient kinds.** Holding the geometry fixed while switching from B to D moves the antumbra onto Earth in −1643 and the umbra onto Earth in −927. It removes the umbral contacts in −915 and −839. The library agrees with D in all four cases.
- **0985-07-20 is the only solar disagreement with D.** W3 evaluates the path endpoints just inside the limb. For a separate direct check I bisected the first tangency on DE441 and used the double root of the line–ellipsoid quadratic. The umbral radius there is +2.958 m. Changing only the Moon’s range to `at.geometricMoon().distKm` in the reference, retaining both apparent directions, gives −1.286 m. The library uses that [geometric reception range](../../src/moon/lunar_series.h) and gives −0.906 m, then a positive radius at peak. That is a short annular start followed by totality. I retained the library’s range convention.

### Check against the independent geometry

All **13,115 solar candidates** in the reachable interval, including near misses, have the same classifications as F. To check the shortcuts I also computed all three refined margins for every noncentral candidate, even where an immediate decision would suffice.

| Diagnostic, −1999…3000, merged positions | N | RMS | Largest absolute difference, signed |
|---|---:|---:|---:|
| Penumbral margin minus F | 5,508 | 0.75 mm | −3.91 mm |
| Umbral margin minus F | 5,508 | 0.77 mm | +3.94 mm |
| Antumbral margin minus F | 5,508 | 0.77 mm | −4.49 mm |
| Smaller central endpoint radius minus F | 7,607 | 0.092 m | −0.154 m |
| Central radius at peak minus F’s maximum along the path | 7,607 | 17.05 m | −37.21 m |

The largest gain from refining any noncentral contact was 30.12 m, well inside the 21.38 km refinement band. The central solver samples at greatest eclipse and both path ends. The independent maximizations of central clearance and umbral radius changed no centrality or sign decisions in this domain. These comparisons measure numerical agreement on the same positions. They do not measure the accuracy of the real lunar limb.

## The lunar test and the clocks

[Catalogue entry 07217](https://eclipse.gsfc.nasa.gov/5MCLE/5MKLEcatalog.txt) on **1000-04-21**, lunation −12365, is penumbral (Nb). All 50 events in the test’s half-open window [1000, 1020) match in occurrence and kind. This event has the largest absolute library–NASA and NASA–DE441 differences in that window.

| Source | Peak TT | JD TT | Seconds relative to DE441 |
|---|---|---:|---:|
| DE441 + SOFA | 10:47:25.210 | 2086418.949597334 | 0 |
| Merged library, before and after | 10:47:24.831 | 2086418.949592953 | −0.37853 |
| NASA, printed to seconds | 10:47:39 | 2086418.949756945 | +13.79035 |
| Six-decimal JD in the test | 10:47:39.005 | 2086418.949757 | +13.79514 |

The unrounded comparison with the printed canon gives −14.16888 s. The fixture’s extra 0.00479 s accounts for the native failure of **14.173670858 s > 13 s**. I recovered JD TT with `2451545 + TerrestrialTimeDays((peak - 64) / 86400)`. NASA’s TD is compared directly to TT. Neither a second ΔT correction nor UTC enters this subtraction.

| Difference in seconds, 1000…1019 | N | RMS | Signed worst | TT date |
|---|---:|---:|---:|---|
| NASA − DE441 | 50 | 4.943 | +13.790 | 1000-04-21 |
| Pre-merge W3 − DE441 | 50 | 2.616 | +6.093 | 1003-02-19 |
| Merged − DE441 | 50 | 0.290 | +0.825 | 1008-10-17 |
| Pre-merge W3 − fixture | 50 | 4.869 | +11.901 | 1007-06-03 |
| Merged − fixture | 50 | 5.048 | −14.174 | 1000-04-21 |
| Merged − printed NASA | 50 | 5.044 | −14.169 | 1000-04-21 |

NASA’s [canon ephemerides](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html) use VSOP87 and ELP-2000/82. The old library was 3.309 s late on 1000-04-21 against DE441, cancelling some of the canon’s offset. The [test](../../tests/astro_eclipses_tests.cpp) now uses 13.8 s for the canon’s measured maximum rounded up to tenths, plus 1 s for the library and fixture rounding (0.825 + at most 0.0432 s). Only this timing band changes. The test requires zero missing, extra or wrong kinds in every fixture window, including 1500…1519 and 1900…2099.

The new public-API test checks the two lunar extremes against DE441 within 1 s. It also checks the seven restored partials and 2485 within 1 s (N = 8, −742…2893, RMS 0.266 s, worst +0.546 s on 1512-04-16) and excludes 0050-10-04, a 1.038 km DE441 near miss. With the merged solver before the geometry change, the direct checks for 1512 and 1935 returned later eclipses and the 2485 query returned kind 2 instead of 3. Both lunar checks passed. No golden regeneration was needed.

### Other lunar differences

The lunar solver and every returned lunar result are unchanged. The five events beyond the NASA list are penumbrals on −1915-06-28, −1633-05-02, −1293-01-24, −964-05-14 and −729-03-30. DE441 under the canon’s Danjon shadow and lunar radius gives positive penumbral margins of 0.802, 4.497, 2.293, 0.800 and 0.739 km respectively.

On −1953-12-23, −1489-07-28 and −838-02-03, NASA lists penumbral and DE441 crosses the umbral edge by 1.755, 3.308 and 1.154 km. On −519-05-15 NASA lists partial and DE441 clears the umbra by 1.139 km. The library agrees with DE441 on these four. On 1553-07-25 NASA and the library give partial. DE441’s umbral margin is −0.088 km with the canon’s lunar radius ratio 0.2724880, hence penumbral. Changing just that ratio to the library’s documented 0.2725076 gives +0.037 km and partial. This convention accounts for the one lunar kind difference against DE441.

## Greatest eclipse at TT

Seconds of returned peak minus the [DE441 apparent-place search](../23-probes/W3/reference.cpp), with different kinds retained. Worst is signed at the largest absolute error. Across the canon years the merged solar baseline had N = 11,890, RMS **0.30634 s** and worst **−1.51164 s** on 1595-10-03. After the fix the corresponding figures are **11,897, 0.30633 s, −1.51164 s**. Lunar figures for both builds are **12,067, 0.29475 s, −1.60619 s** on 2993-02-27. The public TT values of all previously returned events agree before and after at the probe’s printed precision.

| TT years | Solar N | RMS s | Worst s (date) | Lunar N | RMS s | Worst s (date) |
|---|---:|---:|---|---:|---:|---|
| −1999…−1501 | 1198 | 0.33 | +1.15 (−1702-01-02) | 1221 | 0.30 | +1.23 (−1550-10-09) |
| −1500…−1001 | 1200 | 0.30 | −1.21 (−1025-08-11) | 1211 | 0.30 | −1.25 (−1343-03-07) |
| −1000…−501 | 1193 | 0.32 | −1.21 (−980-08-23) | 1202 | 0.30 | −1.12 (−750-04-19) |
| −500…−1 | 1180 | 0.32 | +1.35 (−192-11-07) | 1191 | 0.31 | +1.26 (−401-07-29) |
| 0…499 | 1168 | 0.30 | −1.00 (0425-08-29) | 1190 | 0.29 | −1.03 (0489-04-01) |
| 500…999 | 1184 | 0.30 | +1.17 (0692-10-15) | 1205 | 0.29 | +1.24 (0645-11-09) |
| 1000…1499 | 1188 | 0.30 | −1.16 (1232-10-15) | 1217 | 0.28 | +1.14 (1166-11-09) |
| 1500…1999 | 1195 | 0.29 | −1.51 (1595-10-03) | 1216 | 0.28 | +1.02 (1656-01-11) |
| 2000…2499 | 1194 | 0.30 | +1.28 (2130-02-08) | 1208 | 0.28 | +0.99 (2157-08-20) |
| 2500…2999 | 1196 | 0.30 | −1.24 (2969-01-09) | 1205 | 0.30 | −1.61 (2993-02-27) |
| 3000 | 1 | 0.80 | −0.80 (3000-04-26) | 1 | 0.05 | +0.05 (3000-05-10) |
| 1900…2099 | 452 | 0.28 | +1.20 (1908-01-03) | 457 | 0.27 | −0.86 (2096-05-07) |

## Size and call time

I used [J’s combined budget method](J-combined.md#combined-budget), Apple clang 21 arm64 and Emscripten 6.0.3. Native sizes sum `__text` and both `__const` sections from `size -m` on C++17 shared builds with `-Os -ffunction-sections -fdata-sections -Wl,-dead_strip`. The solar-only build exports only `_mdcNextSolarEclipse` on native and adds malloc/free in WASM. WASM uses the [split gate](../../tests/check_wasm_split.sh) flags.

| Bytes | Merged | Fixed | Change |
|---|---:|---:|---:|
| Native core | 68,592 | 68,592 | 0 |
| Native solar-only | 49,676 | 50,288 | +612 |
| Native all modules | 2,212,988 | 2,213,600 | +612 |
| WASM core | 65,876 | 65,876 | 0 |
| WASM solar-only | 55,408 | 56,078 | +670 |
| WASM all modules | 2,213,158 | 2,213,857 | +699 |

The native increase is 580 B of code and 32 B of constants in the optional module. The core stays within 72,408 B native and 81,244 B WASM. The full native delta also fits the 1,500 B allocation.

For `mdcNextSolarEclipse` I kept the [J search](../23-probes/J/search.cpp) schedule, 2,000 warmups then best of five batches of 2,000 calls starting at engine second 820454464, 13-day stride, roughly 2026…2097. Three passes alternated build order. The table shows the median and the RMS and maximum of the three batch minima in ns/call. Native links all sources at `-O2`. Node 24.13.0 uses the full split binaries and reads the peak on each call.

| Platform | Merged median | Fixed median | Delta | RMS before → after | Max before → after |
|---|---:|---:|---:|---:|---:|
| Native | 75,882 | 75,931 | +0.06% | 75,768 → 75,994 | 76,177 → 76,418 |
| Node WASM | 299,385 | 298,480 | −0.30% | 299,087 → 298,313 | 301,226 → 301,459 |

Both differences are within run-to-run variation. The native median is 1.475× J’s 51,488 ns pre-candidate baseline, below 2×.

## Reproduction and gates

I checked the NASA hashes pinned in [compare.py](../23-probes/W3/compare.py) against the cached [solar](https://eclipse.gsfc.nasa.gov/5MCSE/5MCSEcatalog.txt) and [lunar](https://eclipse.gsfc.nasa.gov/5MCLE/5MKLEcatalog.txt) catalogues. The [DE441 slice](W3-eclipses.md#inputs-and-reproduction) matched SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. SOFA’s validation passed. I rebuilt W3’s reference with [R](../23-probes/R/refchain.cpp) and SOFA and repeated the independent search of 61,858 new and 61,858 full moons. Its output was byte-identical to the W3 cache, SHA-256 `c07d180cd94506f92182957be2aa2cedee38735ec2dd472a6c46104d24c78775`. Mode 0 uses apparent positions and light-time ranges for both bodies.

For a replay from this copy use the [W3 build recipe](../23-probes/W3/build.sh) with output redirected to private scratch. Keep the W3 inputs read-only. Build [public.cpp](../23-probes/W3/public.cpp) normally with `$MDC_SRCS` at `-O2` for each version to obtain `before.api` and `after.api`. To reconstruct “before” substitute `_analysis/23-probes/J/src/astro/eclipses.cpp` for the eclipse translation unit. Build the diagnostic executable with that file included through `-DINSPECT_SHADOW -I_analysis/23-probes/J/src`, omitting the standalone eclipse translation unit. Its public output matched the merged normal build byte for byte. Feed that executable and `before.api` to W3’s `compare.read()` by redirecting only its `W/'public'` and `W/'api'` paths. This preserves the old distance diagnostics and computes F on the same positions. Join the new public output as follows.

```python
# rows = compare.read() with the private paths above
by_key = {(e["body"], e["k"]): e for e in rows}
for line in after_api.read_text().splitlines():
    body, jd, kind, dt, sec = line.split()
    e = by_key[compare.key(body, float(jd))]
    assert "after" not in e
    e.update(after=kind, peak=float(jd))
for body in "SL":
    group = [e for e in rows if e["body"] == body and e["y"] >= -1999 and e["k"] <= 12372]
    for e in group:
        e.setdefault("after", "-")
        assert e["after"] == (e["f"] if body == "S" else e["m"])
    for version in ("m", "after"):
        for ref in ("n", "d"):
            pairs = [(e[version], e[ref]) for e in group]
            print(body, version, ref,
                  sum(a == "-" and b != "-" for a, b in pairs),
                  sum(a != "-" and b == "-" for a, b in pairs),
                  sum(a != b and "-" not in (a, b) for a, b in pairs))
    print(tables.stats(group, tables.residual("peak", "r")))
```

- `bash tests/run_tests.sh` and the workflow’s WASM suite under Node each produced **169 cases, 148 passed, 21 failed**. I compared the failing names. Both lists contain the 11 baseline characterization cases and the ten baseline K2 cases. No new failure. The three `astro_eclipses*` cases passed on both platforms with 1,744 assertions each. The characterization snapshot was untouched.
- `bash tests/check_exports.sh` passed, including C11 headers, all 28 core exports and independent module links. Native C++17 library and eclipse test compilation passed `-Wall -Wextra -Werror -pedantic-errors`.
- `EM_CACHE=$S/K/K4/em_cache bash tests/check_wasm_split.sh` passed with a private copy of the supplied cache. Both variants produced byte-identical core-only output with and without optional sources, also identical across variants.
- The [Android NDK job](../../.github/workflows/tests.yml) with 28.0.13004108 compiled and linked shared libraries for `aarch64-linux-android21` and `x86_64-linux-android21`. The arm64 test executable linked with `-llog`. This gate covers linking only. No Android execution was performed.

**Open questions.** None for the requested fix. The residual 985 solar and 1553 lunar classification differences depend on the documented range and radius conventions. I kept both conventions.
