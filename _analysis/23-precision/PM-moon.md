# PM · The Moon’s apparent position, −2000 to +3000

2026-12-17 · 44 compiled variants · JPL DE441 and IAU SOFA · All changes confined to probes

**Choose Q608 for the highest measured precision within a 2× limit on both core bytes and Moon call time.** It retains the corrected Improved Lunar Ephemeris (ILE), adds slow corrections and 608 fitted frequencies for apparent direction and geometric range, and applies 12 nutation terms once in longitude. It took **690 ns vs 358 ns** for `mdcMoonEcliptic` (1.93×). Native core code and constants grew from **36,204 to 56,456 B** (1.56×). These are Apple arm64 measurements. The speed depends on vector arithmetic.

- **Hourly, 43,830,001 epochs.** Longitude RMS fell from **1.522″ to 0.082″**, latitude from **0.423″ to 0.039″**, distance from **10.59 km to 84 m**. The largest Q608 errors found were **0.679″, 0.289″ and 508 m**. Every 500-year RMS was below 0.090″, 0.046″ and 90 m respectively.
- **If other work needs the budget**, A80 gives 0.419″, 0.149″ and 481 m at 348 ns and +7,092 B. Q384 gives 0.123″, 0.058″ and 145 m at 574 ns and +16,344 B. The fastest scalar option with a substantial gain in all three quantities is S5 at 277 ns and +2,344 B.
- **If “about 2×” allows a measured overrun**, Q672 reaches 0.075″, 0.035″ and 75 m at 735 ns (2.05×). It improves the joint position error by another 10% over Q608. Q608 leaves more timing margin. These results rank the implementations tested. They do not establish an optimum for every processor or possible lunar model.

## What this means

The biggest visible gain is in **when the Moon enters a sign**. Across 802,112 crossings the RMS error falls from 2.76 s to **0.15 s**. For phases, nearly all the remaining error comes from the Sun and the search itself. A more precise Moon alone brings phase RMS from 4.33 s to **4.01 s**. For moonrise, changing the position removes most of a tenth of a second at 45° N. The choice of Earth rotation, observer geometry and the actual horizon matters more. Predictions centuries away also depend on how well we know Earth's rotation.

Keep the range geometric. Keep the existing fitted arguments. **Do not add another light-time or +0.85″ correction to Q608.** Its training direction already contains light time and aberration. The G11 cancellation is real for recent dates and varies over the full range.

## One comparison and the Pareto front

All accuracy columns are RMS over the full domain. Each position row uses **1,826,251 daily epochs** disjoint from the new fit. The hourly check above is an additional density test. Each event column uses every reference crossing found in the scan below. [Per-era results](#per-era-results) include means, signed worst errors, dates and counts for every row.

- **Joint** measures 3D error in equivalent arcseconds. At each epoch take the length of `(δλ cos β, δβ, 206264.806 δr/r)`, with angles in arcseconds and reference β and r. This small-angle metric gives a transverse kilometre and a radial kilometre equal weight. The λ column itself uses plain wrapped longitude. The three individual RMS values also all favor Q608 among builds inside both limits.
- **Cost** is the larger of the two ratios to base, bytes and ns per call. **★** marks the lower Pareto front in cost and joint RMS. **●** marks additional non-dominated rows when bytes and ns are considered separately. Marks use unrounded costs and joint RMS rounded to 0.0000001″ to suppress rotation roundoff. Very small differences in time can change a mark. Raw is a diagnostic control.
- **Phase** times come from the public solver with the current Sun. **Moon** gives the Moon-only linear contribution to phase timing. **Sign** is the public zodiac ingress. **Rise** keeps the library's horizon model common to both sides. **WGS** compares that same public rise with a true-of-date WGS84 reference at the same site. Numbers in these five columns are seconds.

| Model | Front | Core B | ns | Cost × | λ″ | β″ | km | Joint″ | Phase s | Moon s | Sign s | Rise s | WGS s |
|:--|:--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|--:|
| direct | ★ | 36192 | 269.6 | 1.000 | 1.522 | 0.4227 | 10.590 | 5.888 | 4.325 | 2.973 | 2.760 | 0.1180 | 1.514 |
| **base** |  | 36204 | 357.8 | 1.000 | 1.522 | 0.4227 | 10.590 | 5.888 | 4.325 | 2.973 | 2.760 | 0.1180 | 1.514 |
| range | ★ | 36216 | 266.1 | 1.000 | 1.522 | 0.4227 | 1.575 | 1.791 | 4.325 | 2.973 | 2.760 | 0.1158 | 1.510 |
| bias | ● | 36216 | 264.6 | 1.000 | 1.939 | 0.4227 | 10.590 | 6.008 | 4.687 | 3.804 | 3.526 | 0.1497 | 1.551 |
| mean | ★ | 36224 | 267.0 | 1.001 | 1.462 | 0.4227 | 1.575 | 1.740 | 4.381 | 2.853 | 2.650 | 0.1117 | 1.492 |
| sec | ★ | 36500 | 269.2 | 1.008 | 1.236 | 0.4227 | 1.575 | 1.556 | 4.596 | 2.405 | 2.237 | 0.0960 | 1.482 |
| nut5 | ● | 36860 | 252.9 | 1.018 | 1.503 | 0.4227 | 10.590 | 5.883 | 4.362 | 2.936 | 2.726 | 0.1164 | 1.514 |
| raw | ● | 36072 | 364.4 | 1.018 | 1364.029 | 67.530 | 181.663 | 1366.452 | 2662.389 | 2662.866 | 2464.547 | 99.543 | 100.494 |
| long | ★ | 36988 | 278.5 | 1.022 | 0.8789 | 0.4227 | 1.575 | 1.292 | 4.316 | 1.698 | 1.587 | 0.0722 | 1.480 |
| tilt |  | 37108 | 282.5 | 1.025 | 1.522 | 0.2094 | 10.590 | 5.876 | 4.325 | 2.973 | 2.760 | 0.1143 | 1.519 |
| slow | ★ | 37880 | 291.7 | 1.046 | 0.8789 | 0.2094 | 1.575 | 1.239 | 4.316 | 1.698 | 1.587 | 0.0660 | 1.485 |
| S5 | ★ | 38548 | 277.3 | 1.065 | 0.8455 | 0.2094 | 1.575 | 1.215 | 4.353 | 1.632 | 1.526 | 0.0636 | 1.484 |
| P80 |  | 40960 | 342.4 | 1.131 | 1.338 | 0.3960 | 10.483 | 5.799 | 4.084 | 2.633 | 2.436 | 0.1050 | 1.517 |
| I32 |  | 41084 | 291.2 | 1.135 | 1.457 | 0.4152 | 10.563 | 5.856 | 4.235 | 2.849 | 2.641 | 0.1134 | 1.514 |
| F32 | ★ | 42044 | 344.8 | 1.161 | 0.6040 | 0.2016 | 0.7065 | 0.7424 | 4.190 | 1.210 | 1.089 | 0.0469 | 1.488 |
| S80 | ★ | 42628 | 365.9 | 1.177 | 0.4934 | 0.1485 | 0.4811 | 0.5760 | 4.069 | 0.9630 | 0.8913 | 0.0381 | 1.487 |
| **A80** | ★ | 43296 | 348.4 | 1.196 | 0.4187 | 0.1485 | 0.4811 | 0.5138 | 4.102 | 0.8147 | 0.7540 | 0.0329 | 1.487 |
| SI | ● | 43404 | 293.3 | 1.199 | 0.7206 | 0.1939 | 1.383 | 1.052 | 4.263 | 1.391 | 1.298 | 0.0545 | 1.484 |
| F128 | ★ | 45320 | 419.4 | 1.252 | 0.3026 | 0.1245 | 0.3575 | 0.3796 | 4.061 | 0.6042 | 0.5455 | 0.0242 | 1.487 |
| fitLT | ● | 36428 | 476.4 | 1.331 | 1.462 | 0.4155 | 1.575 | 1.739 | 4.369 | 2.854 | 2.650 | 0.1115 | 1.492 |
| M80 | ● | 48224 | 391.0 | 1.332 | 0.3455 | 0.1313 | 0.3916 | 0.4253 | 4.091 | 0.6783 | 0.6232 | 0.0273 | 1.487 |
| LT |  | 36396 | 477.9 | 1.336 | 1.489 | 0.4155 | 10.590 | 5.878 | 4.490 | 2.906 | 2.698 | 0.1124 | 1.485 |
| Rslow |  | 38740 | 479.2 | 1.339 | 0.8458 | 0.2093 | 1.575 | 1.215 | 4.340 | 1.632 | 1.526 | 0.0635 | 1.484 |
| G11 |  | 36428 | 479.5 | 1.340 | 1.570 | 0.4155 | 1.575 | 1.830 | 4.333 | 3.070 | 2.849 | 0.1190 | 1.516 |
| I96 |  | 51240 | 321.2 | 1.415 | 1.440 | 0.4057 | 10.560 | 5.850 | 4.224 | 2.818 | 2.612 | 0.1120 | 1.514 |
| F256 | ★ | 49028 | 518.5 | 1.449 | 0.1747 | 0.0773 | 0.2206 | 0.2249 | 4.032 | 0.3393 | 0.3145 | 0.0142 | 1.487 |
| nutB | ● | 36192 | 531.1 | 1.484 | 1.522 | 0.4227 | 10.590 | 5.887 | 4.313 | 2.970 | 2.759 | 0.1179 | 1.514 |
| M256 | ★ | 53796 | 544.5 | 1.522 | 0.1597 | 0.0697 | 0.2052 | 0.2063 | 4.026 | 0.3123 | 0.2874 | 0.0129 | 1.487 |
| Q384 | ★ | 52548 | 574.4 | 1.605 | 0.1226 | 0.0582 | 0.1446 | 0.1565 | 4.019 | 0.2380 | 0.2210 | 0.0101 | 1.487 |
| F384 | ● | 52224 | 613.2 | 1.714 | 0.1291 | 0.0583 | 0.1490 | 0.1628 | 4.015 | 0.2519 | 0.2330 | 0.0105 | 1.487 |
| Q480 | ★ | 54372 | 635.5 | 1.776 | 0.1014 | 0.0494 | 0.1150 | 0.1285 | 4.013 | 0.2009 | 0.1829 | 0.0084 | 1.487 |
| Q5 |  | 54764 | 636.9 | 1.780 | 0.1190 | 0.0425 | 0.0986 | 0.1369 | 4.022 | 0.2321 | 0.2159 | 0.0094 | 1.487 |
| Q544 | ★ | 55396 | 660.9 | 1.847 | 0.0931 | 0.0425 | 0.0986 | 0.1152 | 4.011 | 0.1847 | 0.1681 | 0.0076 | 1.487 |
| B128 | ● | 44876 | 668.8 | 1.869 | 0.3992 | 0.1245 | 0.3575 | 0.4599 | 4.025 | 0.7926 | 0.7227 | 0.0308 | 1.487 |
| R256 | ● | 50260 | 686.2 | 1.918 | 0.1724 | 0.0776 | 0.2205 | 0.2232 | 4.035 | 0.3384 | 0.3103 | 0.0140 | 1.487 |
| **Q608** | ★ | 56456 | 689.9 | 1.928 | 0.0822 | 0.0394 | 0.0845 | 0.1018 | 4.010 | 0.1615 | 0.1484 | 0.0068 | 1.487 |
| N30 |  | 55516 | 690.3 | 1.929 | 0.1000 | 0.0494 | 0.1150 | 0.1275 | 4.013 | 0.1984 | 0.1804 | 0.0083 | 1.487 |
| Q24 | ● | 56180 | 708.1 | 1.979 | 0.0918 | 0.0425 | 0.0986 | 0.1141 | 4.010 | 0.1826 | 0.1657 | 0.0075 | 1.487 |
| F544 |  | 56336 | 712.7 | 1.992 | 0.1025 | 0.0439 | 0.1064 | 0.1252 | 4.008 | 0.2027 | 0.1852 | 0.0082 | 1.487 |
| Q640 | ★ | 57044 | 723.6 | 2.022 | 0.0789 | 0.0363 | 0.0805 | 0.0969 | 4.008 | 0.1553 | 0.1425 | 0.0064 | 1.487 |
| portable |  | 51084 | 734.4 | 2.052 | 0.4187 | 0.1485 | 0.4811 | 0.5138 | 4.102 | 0.8147 | 0.7540 | 0.0329 | 1.487 |
| Q672 | ★ | 57396 | 735.0 | 2.054 | 0.0747 | 0.0351 | 0.0748 | 0.0918 | 4.006 | 0.1463 | 0.1350 | 0.0062 | 1.487 |
| F736 |  | 61488 | 858.4 | 2.399 | 0.0847 | 0.0345 | 0.0801 | 0.1010 | 4.000 | 0.1675 | 0.1533 | 0.0068 | 1.487 |
| B608 |  | 55156 | 945.7 | 2.643 | 0.2721 | 0.0394 | 0.0845 | 0.2782 | 3.974 | 0.5376 | 0.4968 | 0.0202 | 1.487 |

### How to read the models

The [generator](../23-probes/PM/build.py) modifies copies of the Moon translation unit. Every row except base and raw uses the direct ecliptic rotation. Unless specified, the current argument fit and current five linear-argument nutation terms remain in place. The Sun, time bridge, observer code and search routines are unchanged.

- **base** is the current library. **raw** zeros all five argument offsets, retaining the current frame chain. **direct** uses `λ = wrap(λmean + Δψ)` with β and range unchanged. The two obliquity rotations cancel the outer factors of the nutation matrix. This saves two changes of coordinates and a repeated tilt computation. Maximum daily difference from base was below 5 × 10⁻¹⁰ in the reported units. Public event times agreed within 31 µs.
- **range** adds 10.471809 km. **bias** adds +0.85″ to λ alone. **mean** adds the range constant and −0.424486″ to λ, both learned on the fit days. **LT** reevaluates the series at TT − r/c with its own argument offsets there and keeps the reception range. **G11** combines LT, +0.85″ and the range constant. **fitLT** replaces +0.85″ with +0.278361″, the fitted apparent correction plus the mean 0.702847″ retardation.
- **nutB** calls today's full 77-term IAU 2000B once for the Moon. **nut5** uses the first five longitude rows of that table with fourth-degree fundamental arguments. For these polynomial variants use the source order, the −0.135 mas bias and the IAU 2006 adjustment factor `1 + 0.4697e−6 − 2.7774e−6 T`. This is a hybrid approximation to 06A. It changes only the Moon in these experiments.
- **sec** fits a degree-10 secular polynomial in λ and a line in range. **long** uses degree 12, plus harmonics at 0.1 and 0.36903 cycles per century with degree-2 and degree-6 sine and cosine amplitudes, plus that range line. **tilt** fits only β at 1336.85522 and 1342.22783 cycles per century with degree-9 and degree-10 amplitudes. **slow** combines long and tilt. **S5** adds polynomial five-term nutation. **Rslow** uses explicit LT and refits the same slow functions to that result.
- **I32**, **I96** add the strongest 32 or 96 missing ILE-style harmonics using the existing scaled multiples of l, l′, F and D. **SI** combines I32 with S5. The compact published listing implemented here has no spare rows. These are new DE441 fits on its argument lattice, not recovered coefficients from a longer historical publication. Pure sign duplicates and the 104 AddSol and 10 AddN arguments were excluded. The strongest new λ term is about 0.194″ sin(2l − 2l′).
- **P80** applies the first 80 periodic residual corrections alone. **S80** adds slow, **A80** also uses polynomial five-term nutation. **portable** runs A80 with uncompressed double coefficients and scalar library trig. **F** plus a count uses slow, that many fitted frequencies and polynomial 12-term nutation. **M80** and **M256** add I32 before extracting 80 and 256 frequencies, with five and 12 polynomial terms respectively.
- **Q** plus a three-digit count uses the refined frequency selection and compact amplitudes below with 12 polynomial nutation terms. **Q5** and **Q24** use 544 frequencies with five and 24 polynomial terms. **N30** uses 480 with 30. **B128** and **B608** use the named frequency counts with the existing full linear-argument 2000B. **R256** refits the Q256 recipe after explicit LT.

## Error budget at fixed TT

Compute the following identity **per epoch** before taking any RMS. A is the raw ILE minus the geometric Moon on the SOFA mean ecliptic of date. B is the change from the library's 17 fitted parameters. L is the change from geometric to apparent reference direction on that same ecliptic. N is core Δψ minus SOFA Δψ. Then the current error is **A + B − L + N**. L has zero range component by definition. N affects only λ. The identity closed to better than 5 × 10⁻¹⁰ in the reported units. These terms are strongly correlated, especially A and B. Adding RMS values in quadrature would be misleading.

1. **Series and existing fit.** Full-range geometric RMS for (λ, β, km) is (1363.6, 67.50, 181.66) before the fit and (1.4685, 0.4155, 10.59) after it. In the first 500 years the change is (3090.7, 152.53, 429.45) to (2.239, 0.494, 10.53). Almost all remaining range bias can be removed with one constant. The range line in slow leaves 1.575 km RMS.
2. **The frame accounts for the large ancient β discrepancy.** Applying the [old generator's rotation](../../tests/gen_de441_moon.cpp) to the same geometric DE vectors gives 3.964″ β RMS at −2000…−1500. SOFA `iauEcm06` gives 0.494″. The two reference latitudes themselves differ by 4.319″ RMS there. The repository's precession-angle product and SOFA's Fukushima–Williams realization diverge that far from J2000. Fitting the 4″ difference into the Moon would bake the choice of rotation into β. The [published figures](../../docs/moon-position.md#7-the-de441-correction-since-320) also use λ cos β and fewer epochs.
3. **Light propagation.** Barycentric retardation plus observer aberration moves λ by −0.70285″ on average, with 0.0281″ standard deviation. β changes by 0.04485″ RMS. The explicit two-pass geocentric LT approximates this net shift to 0.00037″ RMS in λ and 0.000041″ in β. Geometric reception range and the retarded photon path differ by 27.20 km RMS. Mixing range conventions would overwhelm the improvement under study.
4. **Constant offset.** There is no separate −0.85″ literal in the model. Write fitted geometric δλ as `−0.85″ + (δλ + 0.85″)` to isolate the proposed constant without counting it twice. The term in parentheses has mean +0.572″ over 5,000 years. The actual geometric mean is −0.278″, varying from −1.320″ to +0.913″ across eras. It is −0.926″ over Julian years 2020–2030 inclusive. In that window the apparent λ RMS is 0.810″ now, 1.209″ with LT alone, 0.782″ with G11 and 1.012″ with fitLT. Over all eras G11 worsens the RMS. LT alone helps slightly overall. A full refit with LT costs a second evaluation for little gain.
5. **Nutation.** The current five linear terms differ from SOFA 06A in longitude by 0.272″ RMS overall and 0.575″ in the earliest era. Full 2000B gives 0.261″ and 0.570″. Five terms with polynomial arguments give 0.0763″ and 0.0771″. This explains why the [PN study](PN-nutation.md) and this study favor different variants. PN measures truncation relative to 2000B. Here the reference is 06A over five millennia. B608 takes 2.64× and leaves 0.272″ λ RMS. Do not stack a separate 77-term pass on Q608. If the project requires one shared 77-term linear model, B128 fits both limits at reduced ancient precision. A shared implementation would also need the Sun and other clients retested.

Across six consecutive Julian centuries starting at 1700 the current apparent λ RMS values are 0.768, 0.771, 0.782, 0.803, 0.899 and 0.834″. Q608 gives 0.078, 0.078, 0.079, 0.079, 0.085 and 0.079″. These are on the SOFA ecliptic. The [earlier Horizons comparisons](../../docs/accuracy.md#1-positions) used a different frame and schedule.

## Fitting and implementation

Use `T = (JDTT − 2451545)/36525` and `u = (T + 15)/25`. Fit at 1,826,250 half-integer TT days from J2000. Predict the residual of apparent λ, β **before nutation**, plus reception range, against today's fitted series. The new fits never train on the daily validation grid. The two grids cover the same orbits, so this measures interpolation over the supported domain. It provides no evidence for extrapolation or independence from DE441. Both the current argument fit and these refinements use DE441.

The Fourier spectrum of the initial λ residual has strong low-frequency power and adjacent 0.36 and 0.38 cycles/century bins around the series' 0.36903 term (about 271 years). β power clusters around mean longitude and F. Range shares many lines with λ, including the 1331.29 and 1335.81 cycles/century bands. After an initial secular fit the 0.10–0.12 band remained visible. This motivated the long and tilt functions. Polynomial coefficients are fitted in a Chebyshev basis and evaluated by Horner on u.

[fit.py](../23-probes/PM/fit.py) ranks residual peaks by the norm of the amplitudes weighted 1, 2 and 0.5 for λ, β and km. The weights prioritize latitude and put range roughly on an angular scale. It demodulates each candidate in 50 one-century blocks, refines its frequency in 0.0002 cycle/century steps, and fits quadratic sine and cosine amplitudes. Frequencies are empirical. The peaks do not identify a unique physical cause. F excludes close neighbors of earlier batches. [Q selection](../23-probes/PM/refine.py) revisits those neighborhoods after subtracting each batch, recovering power near 100, 1325.55 and 2473.71 cycles/century.

[pack.py](../23-probes/PM/pack.py) groups harmonics by affected coordinates. It retains double-precision phase reduction and stores amplitudes as binary16. Four independent terms use float vectors and polynomial sine and cosine on ±½ turn. Q replaces weakly varying amplitudes by their mean when the weighted norm of the nonconstant coefficients falls below 0.005. The **compiled** code, including this approximation, produces all reported results. Comparing A80 with the scalar double version on the validation days gave maxima of 0.00081″, 0.00013″ and 0.00150 km. The speedup depends on Clang vector extensions and half support. Scalar A80 already took 734 ns. No WASM, x86 or phone throughput is inferred from this run.

These are global harmonics, with no epoch-indexed Moon table. [Study 21](../21-nasa-sources.md) measured over 10 MB for a full-range 0.1″ DE Moon table. That option is outside this size limit. If implemented, retain the zero-offset transcription path for the oracle and gate the new corrections separately. Changing Moon-only nutation also breaks exact cancellation of the shared nutation term in elongation. The measured phase results include this consequence.

## Events and clocks

Reference event scans cover the entire public input range `[−40, +10]` Julian centuries of engine seconds. TT is computed from `UT = (engine seconds − 64)/86400` and the same library ΔT on both sides. Positions are compared at fixed TT. Event differences are in engine seconds with identical UT conversion, never rounded to minutes. Era labels and reference dates use TT. Positive timing error means late.

- **Phases.** Scan Moon minus Sun daily for each multiple of 90°, refine the signed gap, and call `mdcNextPhaseAfter` 12 hours before the reference root. All 247,371 kinds matched. The reference Sun uses the same barycentric light path and aberration method. Estimate the Moon contribution by −δλ divided by the DE elongation rate from ±10 s. The Sun contributes +δλSun divided by that same rate, **3.126 s RMS**. The remaining API residual after both terms is **2.507 s RMS** for Q608. This includes solver stopping error and linearization. One extra mean-rate update at the public root, using only library positions, reduces Q608 phase RMS to **3.158 s**. The current [solver](../../src/core.cpp) stops when the step is under 60 s. Improving the Moon further has low leverage on this event.
- **Sign changes.** Scan unwrapped apparent longitude daily for every 30° boundary. Call `mdcNextZodiacIngress` 12 hours before each crossing. All 802,112 boundaries matched. Q608 worst is **1.025 s**, down from **15.719 s**. The scan found intervals of 1.95–2.55 days. Event times here are resolved roots, rather than a blanket 2 s per arcsecond conversion.
- **Moonrise.** Use 45° N, 0° E at sea level, chosen for continuous non-grazing coverage. Scan every six hours and refine every rising upper-limb crossing. Adjacent rises were 1.010–1.062 days apart. Call `mdcMoonNextRise` two hours before each of the 1,764,407 roots, clamping starts to the public lower bound. The common model uses the core's GMST, mean obliquity, parallax `asin(6378/r) cos h`, 34′ refraction and semidiameter `asin(1737.4/r)`. Its result isolates the position and search. Q608 worst falls from 1.008 s to 0.0585 s. With true axes alone RMS is 1.224 s. With true axes and a WGS84 observer it is 1.487 s, worst 7.202 s. The horizon model dominates this comparison. These figures do not cover grazing or polar crossings, terrain or actual atmospheric variability.
- **Second rise reference.** [horizon.cpp](../23-probes/PM/horizon.cpp) uses SOFA `iauPn06`, `iauGst06`, true obliquity and optionally `iauGd2gc` with WGS84, subtracting the station vector and recomputing semidiameter at the topocentric distance. Keep the same 34′ refraction. It uses geocentric apparent rays and geometric distance, with no polar motion, diurnal aberration or separate topocentric light-path iteration. Holding nutation and TDB−TT at the first root through this short refinement gave under 0.00051″ altitude residual on direct reevaluation every 100th event.
- **ΔT is separate.** Over phase epochs the applied model spans about −6 to +46,679 s. This is the clock offset, not a measured prediction error. At fixed TT, increasing assumed ΔT by one second moves the assigned UT of a phase or ingress about one second earlier. For rise, sidereal rotation is tied to UT while the Moon moves at TT. The same one-for-one rule does not apply. This experiment supplies no historical or future UT accuracy guarantee.

The search tests pair each reference event to one result with a specified lead time. Other starts can change individual solver errors. For example, the single Q672 rise outlier at JD TT 2539097.339528 was 1.0014 s late starting two hours before rise. Starting one hour or 2½ hours before that same event gave +0.00254 s. The [lead-time check](../23-probes/PM/lead.cpp) attributes this spike to the search. No claim is made about completeness for arbitrary start windows.

The secant reference solver required residuals below 0.001″. For events and the hourly check, ten-point interpolation supplies SOFA nutation and TDB−TT from daily values. Direct SOFA evaluation at every 100th reference event differed in apparent lunar longitude by at most 0.0000026″.

## Reference, range and reproducibility

- [JPL DE441 binary](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), shared range fetched 2026-12-16 per local file timestamp, bytes 1019848688–1490189119, records 125225–182977, 470,340,432 B, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. [JPL's full ephemeris](https://ssd.jpl.nasa.gov/planets/eph_export.html) spans JD −3100015.5 to 8000016.5 (−13200…+17191). The slice covers JD 979984.5 to 2828048.5. We use **JD 990545.0 through 2816795.0 TT**, the requested −40 to +10 centuries from J2000. The API's engine-time bounds differ from these TT endpoints by the clock bridge. The series and API are limited to this domain.
- [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), [tarball](https://www.iausofa.org/s/sofa_c-20231011tar.gz) fetched 2026-12-17, 3,055,571 B, SHA-256 `d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2`. SOFA's `t_sofa_c` passed. The [IAU 2006/2000A convention](https://www.iausofa.org/current-software) here defines a consistent numerical frame. Agreement far from J2000 measures agreement with those functions and DE441. It does not bound the historical physical uncertainty of the Moon or Earth orientation.
- [Reference code](../23-probes/PM/ref.hpp) evaluates the DE Moon, Earth–Moon barycentre and Sun in ICRF at TDB from SOFA geocentric `iauDtdb` (maximum shift 1.841 ms rounded up). Earth is EMB − Moon/82.3005682214972154. Iterate lunar emission time three times from reception range, form the barycentric emission position minus Earth's reception position, apply `iauAb` with Earth's barycentric velocity, then `iauEcm06` and `iauNut06a` Δψ. The Sun uses two iterations. The comparison omits gravitational ray bending and Shapiro delay. It targets this geocentric apparent convention, with no claim of reproducing a specific Horizons observer column. An independent evaluation using [the repository reader](../../tools/planets/de441.py) at one interior point in each of 462,024 lunar subintervals agreed within 1.2 × 10⁻⁷ km for positions and 1.9 × 10⁻⁹ km/day for velocities.
- **Cost.** Source snapshot `21337aac4d523573d39427ce4d64e463f5de81be`, Apple Clang 21.0.0, native arm64. Compile `MDC_CORE_SRCS` at `-std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared`. Count `__text` and all `__const` sections from `size -m`, excluding harness and SOFA. Base has 26,484 + 9,416 + 304 B, Q608 has 33,160 + 22,992 + 304 B. Use this same-build denominator in place of historical section counts. At `-O2` use the [public bench loop](../../tests/bench/bench.cpp), 2,000 warmups then best of seven × 20,000 varying calls, finite sink, median across seven shuffled rounds. The three B128/B608/N30 integration checks ran in a second batch. The seven minima span 353–361 ns for base and 681–694 ns for Q608. No cost of unrelated proposed changes is included.
- **Validation.** `EclipticGeoMoon(tt)` is the TT entry point. Every tenth day after the lower endpoint was also checked through `mdcMoonEcliptic` after inversion of the clock bridge. Across all builds the largest numerical discrepancy was below 0.000023 in arcseconds or km. The benchmark and event comparisons call the public API. The hourly grid includes the half-day training instants as well as many new instants. The daily comparison and event epochs are the primary independent-grid checks. Worst values are observed maxima, not continuous bounds.

To reproduce, use the [PM scripts](../23-probes/PM/run.sh) from the repository root with Bash, Apple Clang and Python 3.12.12 with NumPy 2.4.2. The script checks cached inputs, creates a new scratch directory, copies sources, compiles, fits, measures and assembles the report in that directory. The narrative records this run. Timing columns and front membership can vary on rerun.

```bash
D="$TMPDIR/precision"  # scratch directory holding the cached inputs
W="$D/p23/PM/replay" DE="$D/de441/de441_rec125225_182977.bin" \
SOFA="$D/p23/PM/sofa.tar.gz" PY="$HOME/.pyenv/versions/3.12.12/bin/python3" \
bash _analysis/23-probes/PM/run.sh
```

## Per-era results

Each line gives the **start Julian year, N**, then one field per quantity in the order shown. A field is **signed mean / RMS / signed largest absolute error @ JD TT**. Event dates are reference epochs. For example, `−2000` means [−2000, −1500) in Julian years from J2000. Only the last era includes the upper endpoint. The recent section uses 100-year bins, followed by a separate [2020, 2031) window. Angular quantities are in arcseconds, ranges in km and timings in seconds. All four principal phase kinds are combined and all rises are for the one site.

### Hourly verification

```text
base   λ  β  range
  all 43830001  +0.42392/1.5222/+9.7854@1040079.208333  -5.6858e-06/0.42266/-1.8068@1047266.5  -10.472/10.59/-17.477@1146163.208333
-2000  4383000  +1.2857/2.569/+9.7854@1040079.208333  +3.0394e-05/0.50214/-1.8068@1047266.5  -10.401/10.525/-17.477@1146163.208333
-1500  4383000  +0.064013/1.8441/+7.3446@1236764.375  -0.00014979/0.40361/-1.4178@1340121.375  -10.419/10.542/-17.367@1210805.583333
-1000  4383000  +0.54124/1.5771/+6.5879@1432763.291667  +0.00038191/0.48498/-1.6073@1384980.416667  -10.434/10.555/-17.234@1427412.333333
 -500  4383000  +1.6129/1.9719/+7.6666@1644021.041667  -0.00012962/0.51037/-1.5022@1575629.625  -10.45/10.567/-17.067@1665817.5
    0  4383000  +1.2275/1.6075/+6.6351@1744264.416667  -0.0001479/0.48411/-1.4715@1729260.041667  -10.465/10.582/-17.32@1808740.541667
  500  4383000  +0.1643/0.9075/+5.7118@1921992.875  +0.00011209/0.43062/-1.4847@1969744.583333  -10.48/10.597/-16.842@2025347.333333
 1000  4383000  -0.61701/1.0155/-5.1689@2189021.75  -1.2574e-05/0.3691/+1.4287@2101724.875  -10.495/10.61/-16.844@2229167.666667
 1500  4383000  -0.09354/0.79146/+4.7716@2445747.083333  -0.00021543/0.37306/-1.3955@2319355.416667  -10.509/10.622/-16.929@2406646.25
 2000  4383000  -0.32245/0.8565/-5.0132@2570348.833333  -3.7167e-05/0.33941/+1.402@2522151.958333  -10.526/10.641/-16.771@2549333.416667
 2500  4383001  +0.37653/0.99797/+5.3088@2813903.75  +0.00011123/0.25551/+1.2432@2649182.833333  -10.539/10.654/-16.475@2682973.375
Q608   λ  β  range
  all 43830001  -0.0011647/0.082216/-0.67857@1500709.666667  -1.9302e-05/0.03942/-0.2888@1155202.333333  -3.5807e-05/0.084456/+0.50802@2499090.458333
-2000  4383000  -0.0051432/0.089764/-0.58547@1080282.416667  -3.968e-05/0.045443/-0.2888@1155202.333333  +0.0016895/0.089433/+0.46907@995194.625
-1500  4383000  -0.0035893/0.083616/-0.63904@1293994.833333  -5.8533e-06/0.04121/+0.27709@1336844.333333  +0.00028476/0.085592/-0.48791@1293967.708333
-1000  4383000  -0.0078161/0.083406/-0.67857@1500709.666667  -4.9663e-05/0.039877/+0.26976@1471474.416667  -0.00056164/0.08574/-0.48221@1478031.833333
 -500  4383000  -0.0023909/0.081799/+0.61866@1657191.791667  -5.24e-05/0.038554/-0.2562@1685187.541667  -0.001062/0.084123/-0.45426@1587206.666667
    0  4383000  +0.0033083/0.078351/+0.53445@1778045.375  -3.8177e-05/0.037262/+0.26446@1860598.541667  -0.0010671/0.083341/+0.44542@1830693.166667
  500  4383000  -0.0012514/0.081302/-0.55908@2077840.458333  +4.6183e-05/0.037752/+0.2701@1917224.041667  -0.00058947/0.082932/+0.46435@2044406.208333
 1000  4383000  -0.0004276/0.079794/+0.53236@2112642.041667  -3.3404e-05/0.037851/+0.24178@2198694.791667  +7.9842e-05/0.082581/+0.40004@2149891.25
 1500  4383000  -0.0030258/0.077813/+0.46454@2402960.083333  +9.7835e-06/0.038122/+0.23992@2281025.958333  +0.00031707/0.081615/+0.46089@2425321.041667
 2000  4383000  +0.0036359/0.080464/-0.47049@2499065.166667  +3.3649e-05/0.038198/+0.2118@2458533.333333  +0.00033942/0.082571/+0.50802@2499090.458333
 2500  4383001  +0.0050531/0.085161/-0.65901@2706442.875  -6.3457e-05/0.039256/+0.25259@2701481.916667  +0.00021157/0.086338/+0.49933@2798097.375
```

### Components and modern cross-check

<details>
<summary>Error components and reference conventions</summary>

```text
raw minus geometric SOFA     λ  β  range
  all  1826251  +891.59/1363.6/+4434@991528  +0.0032689/67.5/-333.71@994201  -10.472/181.66/-814.86@990861
-2000   182625  +3044.5/3090.7/+4434@991528  +0.062267/152.53/-333.71@994201  -10.416/429.45/-814.86@990861
-1500   182625  +2216.9/2250.2/+3260@1174160  -0.036977/111.82/-248.37@1176006  -10.406/296.26/-579.49@1174925
-1000   182625  +1541.3/1565.2/+2302.6@1356158  +0.0054774/77.943/-175.32@1357811  -10.427/194.17/-399.98@1356124
 -500   182625  +1004.6/1021.8/+1542.4@1539010  +0.0046668/50.572/-116.63@1539616  -10.452/118.82/-258.27@1541236
    0   182625  +593.35/606.11/+948.74@1721642  -0.0063458/29.358/-72.457@1721421  -10.468/65.979/-154.92@1724281
  500   182625  +297.51/307.32/+512.32@1903860  +0.0039662/14.084/+37.596@1904273  -10.478/32.199/-84.992@1904019
 1000   182625  +107.84/115.64/+222.21@2086685  -0.0006458/4.6187/-15.442@2087098  -10.495/14.777/-42.802@2094284
 1500   182625  +15.727/21.116/+56.378@2269508  -0.00022582/0.60163/-3.6969@2271162  -10.509/10.745/-20.74@2271763
 2000   182625  +10.069/14.726/+43.112@2632926  -0.00017021/2.1503/-6.9014@2630254  -10.526/10.718/-19.413@2623253
 2500   182626  +84.084/90.388/+171.3@2815943  +0.0006763/8.6778/-21.539@2814318  -10.54/12.54/-32.236@2808333

fit increment     λ  β  range
  all  1826251  -891.87/1363.5/-4436.1@991528  -0.0032745/67.49/-333.58@995249  -0.00023497/181.35/+805.93@990861
-2000   182625  -3043.9/3090/-4436.1@991528  -0.062234/152.46/-333.58@995249  +0.015591/429.3/+805.93@990861
-1500   182625  -2217.6/2250.9/-3263.9@1174160  +0.036824/111.84/+248.78@1176006  -0.013001/296.1/+570.77@1174925
-1000   182625  -1541.5/1565.4/-2301.6@1356158  -0.0050905/77.968/+175.87@1357811  -0.0075318/193.91/+387.77@1356124
 -500   182625  -1003.7/1020.9/-1541@1539010  -0.0047948/50.563/+116.39@1539616  +0.00188/118.32/-247.17@1539044
    0   182625  -592.82/605.5/-946.8@1722055  +0.0061914/29.354/+71.246@1721421  +0.0025129/65.113/+144.77@1721388
  500   182625  -298.05/307.76/-514.82@1904687  -0.0038478/14.097/-37.25@1904246  -0.0016972/30.367/+73.944@1905067
 1000   182625  -109.16/116.9/-221.8@2086685  +0.00062903/4.5696/+14.749@2087098  -0.00040051/10.384/+29.905@2086651
 1500   182625  -16.524/21.776/-55.371@2269509  +6.9138e-06/0.45381/-2.5845@2269951  +9.2715e-05/1.6525/-6.7203@2269956
 2000   182625  -11.096/15.446/-42.326@2634138  +0.00014019/1.9945/-6.3589@2633724  +8.4062e-05/1.3726/+5.5714@2634133
 2500   182626  -84.413/90.519/-169.62@2816770  -0.00057001/8.689/+21.06@2816386  +0.00012006/6.6085/+19.633@2816765

fitted minus geometric SOFA     λ  β  range
  all  1826251  -0.27836/1.4685/+8.4149@1029800  -5.6515e-06/0.41545/-1.7193@1047267  -10.472/10.59/-17.409@1146163
-2000   182625  +0.58359/2.2387/+8.4149@1029800  +3.3824e-05/0.49416/-1.7193@1047267  -10.401/10.525/-17.409@1146163
-1500   182625  -0.63866/1.9111/-7.1388@1177852  -0.00015375/0.40284/-1.4211@1297658  -10.419/10.542/-17.114@1316618
-1000   182625  -0.15944/1.4574/-5.7898@1374479  +0.00038687/0.48502/-1.6374@1384980  -10.434/10.555/-17.024@1427412
 -500   182625  +0.91327/1.4404/+6.7659@1644021  -0.00012797/0.50783/-1.5458@1575630  -10.45/10.567/-16.701@1665818
    0   182625  +0.52773/1.1575/+5.9494@1744264  -0.00015442/0.48255/-1.5092@1895594  -10.465/10.582/-17.001@1808741
  500   182625  -0.53702/1.0367/-5.387@1972414  +0.00011833/0.43077/-1.5209@1969745  -10.48/10.597/-16.676@2025347
 1000   182625  -1.3197/1.5481/-5.9954@2189022  -1.6775e-05/0.35922/+1.3632@2101725  -10.495/10.61/-16.667@2229168
 1500   182625  -0.7973/1.1187/-4.9274@2392842  -0.00021891/0.34722/+1.3013@2305545  -10.509/10.622/-16.83@2406646
 2000   182625  -1.0273/1.2989/-5.7976@2570349  -3.0019e-05/0.30967/+1.3467@2522152  -10.526/10.641/-16.575@2562504
 2500   182626  -0.32883/0.97596/-5.0293@2671392  +0.00010629/0.24987/+1.1853@2662354  -10.539/10.654/-16.425@2804626

apparent minus geometric     λ  β
  all  1826251  -0.70285/0.70341/-0.76312@2545413  +2.0278e-07/0.044847/-0.070197@2804426
-2000   182625  -0.70285/0.70341/-0.7624@1038674  +5.9189e-06/0.044847/+0.070174@1158509
-1500   182625  -0.70285/0.70341/-0.76278@1278344  -4.6437e-06/0.044847/+0.070141@1178265
-1000   182625  -0.70285/0.70341/-0.76287@1404351  +2.7806e-06/0.044848/+0.070143@1517601
 -500   182625  -0.70285/0.70341/-0.76228@1568659  +4.0959e-06/0.044847/-0.070181@1588829
    0   182625  -0.70285/0.70341/-0.76268@1834671  -6.0749e-06/0.044847/+0.070133@1798023
  500   182625  -0.70285/0.70341/-0.76277@2057036  +5.0608e-06/0.044848/+0.070073@2080513
 1000   182625  -0.70285/0.70341/-0.76252@2183043  -3.943e-06/0.044848/-0.070175@2241514
 1500   182625  -0.70285/0.70341/-0.76265@2435884  -2.7843e-06/0.044847/-0.070152@2320375
 2000   182625  -0.70285/0.70341/-0.76312@2545413  +6.2524e-06/0.044847/+0.070065@2470464
 2500   182626  -0.70285/0.70341/-0.76262@2671420  -4.6349e-06/0.044848/-0.070197@2804426

five linear minus 06A     λ
  all  1826251  -0.00056546/0.27205/+1.1193@992099
-2000   182625  -0.00068764/0.57494/+1.1193@992099
-1500   182625  -0.0001836/0.43976/+0.93886@1175808
-1000   182625  -0.0021749/0.32469/+0.74574@1373043
 -500   182625  -0.0032338/0.22853/+0.59755@1542888
    0   182625  -0.0030709/0.15289/+0.47091@1733182
  500   182625  -0.0015204/0.10309/+0.36178@1930417
 1000   182625  -0.00019849/0.08063/+0.30074@2106463
 1500   182625  +0.00090636/0.075982/-0.26993@2285993
 2000   182625  +0.0019943/0.075858/+0.26822@2452355
 2500   182626  +0.0025144/0.080458/+0.28731@2799708

fitted minus old reference     λ  β  range
  all  1826251  -0.30994/1.4675/+8.6391@1029800  -0.00010186/1.4605/-8.4176@990589  -10.472/10.59/-17.409@1146163
-2000   182625  +0.34477/2.1959/+8.6391@1029800  -0.0011703/3.9635/-8.4176@990589  -10.401/10.525/-17.409@1146163
-1500   182625  -0.72746/1.9593/-7.3802@1177852  +0.00031299/1.878/-4.385@1174573  -10.419/10.542/-17.114@1316618
-1000   182625  -0.18444/1.4654/-5.8309@1374479  +8.3386e-05/0.93775/-2.7075@1371809  -10.434/10.555/-17.024@1427412
 -500   182625  +0.91145/1.4401/+6.7477@1644021  -2.896e-05/0.60741/-1.7896@1575629  -10.45/10.567/-16.701@1665818
    0   182625  +0.53273/1.1595/+5.9554@1744264  -0.00018264/0.49821/-1.5241@1895594  -10.465/10.582/-17.001@1808741
  500   182625  -0.53052/1.0333/-5.38@1972414  +0.0001271/0.43484/-1.5296@1969745  -10.48/10.597/-16.676@2025347
 1000   182625  -1.3129/1.5424/-5.9887@2189022  -2.4073e-05/0.3616/-1.364@2099029  -10.495/10.61/-16.667@2229168
 1500   182625  -0.79052/1.1139/-4.9206@2392842  -0.00021198/0.34872/+1.2959@2305545  -10.509/10.622/-16.83@2406646
 2000   182625  -1.0205/1.2935/-5.7902@2570349  -3.5973e-05/0.31003/+1.3409@2484875  -10.526/10.641/-16.575@2562504
 2500   182626  -0.32202/0.97365/-5.0242@2671392  +0.00011186/0.24784/+1.2007@2662354  -10.539/10.654/-16.425@2804626

old reference minus SOFA     λ  β
  all  1826251  +0.031582/0.12767/+1.1351@992644  +9.6204e-05/1.5063/-8.5743@990547
-2000   182625  +0.23883/0.37014/+1.1351@992644  +0.0012041/4.3193/-8.5743@990547
-1500   182625  +0.088797/0.15074/+0.4933@1176000  -0.00046673/1.8638/+3.8549@1173178
-1000   182625  +0.025/0.052591/+0.18513@1359546  +0.00030348/0.70795/-1.5379@1355864
 -500   182625  +0.0018224/0.015133/+0.056332@1543079  -9.9011e-05/0.23029/-0.5281@1538482
    0   182625  -0.004999/0.0065609/-0.017062@1723332  +2.8217e-05/0.065656/+0.15428@1721086
  500   182625  -0.0065063/0.0066665/-0.010305@1906674  -8.77e-06/0.022729/-0.045559@1903690
 1000   182625  -0.0067369/0.0068141/-0.0089126@2090208  +7.2983e-06/0.016065/-0.024169@2086307
 1500   182625  -0.0067737/0.0068467/-0.0088293@2436483  -6.9231e-06/0.015654/-0.022167@2268926
 2000   182625  -0.0067945/0.0068672/-0.0088588@2626791  +5.9546e-06/0.015649/-0.022152@2634162
 2500   182626  -0.0068121/0.0068877/-0.0090168@2810311  -5.5706e-06/0.016006/-0.023897@2816697

fitted geometric with +0.85″ restored    λ
  all  1826251  +0.57164/1.5511/+9.2649@1029800
-2000   182625  +1.4336/2.5935/+9.2649@1029800
-1500   182625  +0.21134/1.8135/+6.9956@1342163
-1000   182625  +0.69056/1.6048/+6.5615@1432763
 -500   182625  +1.7633/2.0856/+7.6159@1644021
    0   182625  +1.3777/1.7203/+6.7994@1744264
  500   182625  +0.31298/0.9404/+5.8225@1921993
 1000   182625  -0.46966/0.9358/-5.1454@2189022
 1500   182625  +0.052702/0.7865/+4.8666@2445747
 2000   182625  -0.17729/0.81439/-4.9476@2570349
 2500   182626  +0.52117/1.0564/+5.3372@2813904

retiming minus reference light effect    λ  β
  all  1826251  +1.7111e-05/0.00037149/+0.0008881@2125397  -8.2999e-09/4.0989e-05/-0.00012914@2146536
-2000   182625  +1.7128e-05/0.00036984/+0.00073408@1161459  -9.446e-09/4.0995e-05/-0.00011389@1141699
-1500   182625  +1.6973e-05/0.00037002/+0.00073279@1174216  -1.9758e-08/4.0779e-05/+0.00011209@1335272
-1000   182625  +1.7038e-05/0.00036665/+0.00072192@1361587  +1.0307e-08/4.0628e-05/+0.00011303@1374784
 -500   182625  +1.7022e-05/0.00036561/+0.00066689@1639972  -1.1228e-08/4.0653e-05/+0.0001068@1551908
    0   182625  +1.6986e-05/0.00036547/+0.00066388@1824036  -1.5747e-09/4.0635e-05/+0.0001059@1768899
  500   182625  +1.7189e-05/0.00037107/+0.00085884@2083463  -7.731e-09/4.0776e-05/-0.00012664@2060410
 1000   182625  +1.6835e-05/0.00037679/+0.0008881@2125397  -2.0572e-08/4.1242e-05/-0.00012914@2146536
 1500   182625  +1.742e-05/0.00037585/+0.00085988@2277686  +2.9076e-08/4.151e-05/+0.00012399@2300980
 2000   182625  +1.7183e-05/0.00037612/+0.0008724@2615899  -9.9394e-09/4.1567e-05/-0.00012857@2628356
 2500   182626  +1.7341e-05/0.00037722/+0.0008827@2755402  -4.2133e-08/4.1088e-05/+0.00012867@2756948

nutation controls    06A  polynomial five minus 06A  full B minus 06A
  all  1826251  +0.0078583/12.024/-19.099@2785321  -0.0011281/0.076297/+0.27014@1990320  +0.00037135/0.26113/-0.95786@995685
-2000   182625  +0.075507/11.729/+18.342@1123190  -0.0033798/0.077134/-0.25291@1103324  +0.0024626/0.5698/-0.95786@995685
-1500   182625  +0.02297/11.828/+18.398@1313485  -0.0034053/0.076969/+0.26275@1331050  +0.0030507/0.43298/-0.74746@1179204
-1000   182625  -0.044452/11.875/+18.503@1456295  -0.0035163/0.076789/-0.26496@1503995  +0.00084836/0.31544/-0.55616@1355988
 -500   182625  -0.079594/11.902/+18.563@1612615  -0.0026724/0.07656/-0.26722@1565359  -0.00069807/0.21527/-0.39375@1539533
    0   182625  -0.058123/11.989/+18.644@1809850  -0.0020423/0.076335/+0.26754@1731721  -0.0012534/0.13242/-0.25206@1723052
  500   182625  +0.003445/12.079/+18.721@2000144  -0.0010592/0.076133/+0.27014@1990320  -0.00056391/0.069495/-0.14405@1906588
 1000   182625  +0.064537/12.108/+18.829@2244851  -0.00026783/0.075967/-0.2684@2224629  -0.00020683/0.027027/-0.065206@2090132
 1500   182625  +0.082842/12.148/-18.892@2343380  +0.00081844/0.075823/+0.26931@2390991  -5.8534e-05/0.0049384/-0.016776@2273838
 2000   182625  +0.042104/12.248/-18.993@2608536  +0.0020034/0.075698/+0.26822@2452355  +0.00015577/0.0050421/-0.017234@2633839
 2500   182626  -0.030651/12.318/-19.099@2785321  +0.0022402/0.075541/+0.26571@2649590  -2.3126e-05/0.027779/-0.066469@2810763

TDB−TT seconds  retarded minus geometric km
  all  1826251  -1.677e-06/0.0012125/-0.0018403@994437  +0.0029074/27.202/+40.872@1557017
-2000   182625  -6.4131e-06/0.0012691/-0.0018403@994437  +0.00012733/27.202/+40.871@1156346
-1500   182625  -4.377e-06/0.0012576/-0.0018239@1189486  +0.0050016/27.202/-40.864@1248378
-1000   182625  -1.5369e-06/0.0012456/-0.0018041@1362252  +0.002572/27.202/+40.857@1431010
 -500   182625  -1.7209e-06/0.0012333/-0.0017856@1544517  +0.0034604/27.202/+40.872@1557017
    0   182625  -2.4854e-06/0.0012204/-0.001768@1748332  +0.00022969/27.202/+40.853@1757559
  500   182625  -3.6464e-07/0.0012071/-0.0017502@1908682  +0.0056583/27.202/+40.845@1974166
 1000   182625  +1.2264e-06/0.0011933/-0.0017293@2094964  +0.001999/27.202/+40.854@2100173
 1500   182625  -5.7139e-07/0.0011789/-0.0017099@2276864  +0.0032075/27.202/+40.84@2294130
 2000   182625  -1.2699e-06/0.0011642/-0.0016902@2458762  +0.00062001/27.202/-40.817@2463975
 2500   182626  +7.4265e-07/0.0011489/-0.0016678@2641027  +0.006198/27.202/+40.802@2772614

phase    ΔT seconds  Sun-only seconds
  all   247371  +12161/18256/+46679@990546.29004  +0.18824/3.1263/-16.942@1213465.589454
-2000    24737  +40833/40966/+46679@990546.29004  +2.2624/4.6912/+16.317@998733.979513
-1500    24737  +30209/30342/+35254@1173170.953854  -4.2988/5.0703/-16.942@1213465.589454
-1000    24737  +21184/21317/+25429@1355796.191449  +0.46004/3.223/-12.776@1374768.708974
 -500    24738  +13574/13706/+17205@1538420.390421  +3.8329/4.4223/+12.432@1666686.559694
    0    24737  +8153/8272.2/+10584@1721052.290419  -0.49661/2.5327/+9.5409@1740837.994883
  500    24737  +3463.3/3669.9/+5710.7@1903676.004416  -1.3884/2.2196/-9.0161@1968326.585637
 1000    24737  +697.66/798.96/+1574.4@2086300.906655  +0.59749/1.6548/-6.2244@2129770.428839
 1500    24737  +51.926/77.833/+198.35@2268926.145909  +0.19365/1.2156/+4.7806@2325927.041013
 2000    24737  +628.69/752.23/+1459.5@2634167.139772  -0.20862/1.2727/-5.3527@2539248.052674
 2500    24737  +2814.2/2943/+4435.5@2816792.386935  +0.92814/1.7042/+6.1821@2677717.874112
```

</details>

<details>
<summary>Centuries 1700–2300 and a separate 2020–2031 window</summary>

```text
geometric   λ  β  range
 1700    36525  -0.62084/0.97996/-4.1408@2365676  -0.0017125/0.35264/-1.1771@2353507  -10.519/10.636/-16.626@2358684
 1800    36525  -0.72914/1.0605/-4.9274@2392842  +0.00031252/0.34654/-1.2867@2393891  -10.512/10.623/-16.83@2406646
 1900    36525  -0.78154/1.1032/-4.7887@2428472  -0.00033732/0.34697/+1.252@2448001  -10.507/10.62/-16.383@2423327
 2000    36525  -0.88071/1.1779/-4.3412@2473963  -0.00082968/0.33966/+1.3194@2484875  -10.53/10.645/-16.342@2487767
 2100    36525  -1.1133/1.3745/-5.0692@2498269  +0.00049147/0.3195/+1.3467@2522152  -10.52/10.637/-16.205@2505494
 2200    36525  -1.0207/1.2799/-4.7633@2538799  -0.00054394/0.3202/-1.0804@2536347  -10.519/10.631/-16.521@2549333
 2020     4018  -0.926/1.2083/-4.2405@2460792  +0.008504/0.30235/-1.0551@2461811  -10.522/10.614/-14.841@2462012

base   λ  β  range
 1700    36525  +0.082707/0.76774/+3.9788@2355176  -0.0017272/0.37926/-1.236@2353507  -10.519/10.636/-16.626@2358684
 1800    36525  -0.025241/0.77113/-4.1066@2392842  +0.00029989/0.37531/-1.3482@2393891  -10.512/10.623/-16.83@2406646
 1900    36525  -0.077794/0.78189/+4.7634@2445747  -0.00030247/0.37653/+1.3135@2448001  -10.507/10.62/-16.383@2423327
 2000    36525  -0.17636/0.80259/+4.4099@2458918  -0.00084097/0.37174/+1.3821@2484875  -10.53/10.645/-16.342@2487767
 2100    36525  -0.40862/0.89853/-4.303@2498269  +0.00046009/0.34972/+1.4014@2522152  -10.52/10.637/-16.205@2505494
 2200    36525  -0.31595/0.83354/-3.9495@2538799  -0.0005152/0.35182/-1.1424@2536347  -10.519/10.631/-16.521@2549333
 2020     4018  -0.22138/0.80971/+4.4099@2458918  +0.0087177/0.33359/-1.1245@2461811  -10.522/10.614/-14.841@2462012

LT   λ  β  range
 1700    36525  -0.62013/0.98199/-4.1201@2365676  -0.0017125/0.35265/-1.1771@2353507  -10.519/10.636/-16.626@2358684
 1800    36525  -0.72806/1.0605/-4.8567@2392842  +0.00031256/0.34655/-1.2867@2393891  -10.512/10.623/-16.83@2406646
 1900    36525  -0.78063/1.1028/-4.7718@2428472  -0.0003373/0.34698/+1.252@2448001  -10.507/10.62/-16.383@2423327
 2000    36525  -0.87918/1.18/-4.3058@2467572  -0.0008297/0.33967/+1.3194@2484875  -10.53/10.645/-16.342@2487767
 2100    36525  -1.1115/1.3732/-5.0579@2498269  +0.00049149/0.31952/+1.3467@2522152  -10.52/10.637/-16.205@2505494
 2200    36525  -1.0188/1.2805/-4.7084@2538799  -0.00054395/0.32021/-1.0804@2536347  -10.519/10.631/-16.521@2549333
 2020     4018  -0.92425/1.2086/-4.1789@2460792  +0.0085042/0.30236/-1.0551@2461811  -10.522/10.614/-14.841@2462012

fitLT   λ  β  range
 1700    36525  -0.34179/0.83461/-3.8418@2365676  -0.0017125/0.35265/-1.1771@2353507  -0.04677/1.5789/+6.6726@2370189
 1800    36525  -0.44972/0.89267/-4.5784@2392842  +0.00031256/0.34655/-1.2867@2393891  -0.04037/1.5331/+7.0263@2409317
 1900    36525  -0.50229/0.92686/-4.4934@2428472  -0.0003373/0.34698/+1.252@2448001  -0.03475/1.5497/+7.616@2439388
 2000    36525  -0.60084/0.99015/-4.0274@2467572  -0.0008297/0.33967/+1.3194@2484875  -0.057904/1.5668/+7.4295@2473960
 2100    36525  -0.83311/1.1595/-4.7795@2498269  +0.00049149/0.31952/+1.3467@2522152  -0.047752/1.5751/+7.0345@2508983
 2200    36525  -0.74044/1.0724/-4.43@2538799  -0.00054395/0.32021/-1.0804@2536347  -0.047232/1.5384/+6.7379@2548111
 2020     4018  -0.64591/1.0118/+3.9289@2458918  +0.0085042/0.30236/-1.0551@2461811  -0.050377/1.3948/+7.0344@2460789

G11   λ  β  range
 1700    36525  +0.22985/0.79535/+4.0714@2355176  -0.0017125/0.35265/-1.1771@2353507  -0.04677/1.5789/+6.6726@2370189
 1800    36525  +0.12192/0.78069/-4.0068@2392842  +0.00031256/0.34655/-1.2867@2393891  -0.04037/1.5331/+7.0263@2409317
 1900    36525  +0.069349/0.78204/+4.8539@2445747  -0.0003373/0.34698/+1.252@2448001  -0.03475/1.5497/+7.616@2439388
 2000    36525  -0.029203/0.78755/+4.5005@2458918  -0.0008297/0.33967/+1.3194@2484875  -0.057904/1.5668/+7.4295@2473960
 2100    36525  -0.26147/0.84779/-4.2079@2498269  +0.00049149/0.31952/+1.3467@2522152  -0.047752/1.5751/+7.0345@2508983
 2200    36525  -0.1688/0.79394/-3.8584@2538799  -0.00054395/0.32021/-1.0804@2536347  -0.047232/1.5384/+6.7379@2548111
 2020     4018  -0.074273/0.78228/+4.5005@2458918  +0.0085042/0.30236/-1.0551@2461811  -0.050377/1.3948/+7.0344@2460789

Q608   λ  β  range
 1700    36525  -0.0063985/0.078211/+0.39579@2377798  +0.00052855/0.038005/+0.22396@2355206  -0.0052683/0.081904/+0.40754@2367264
 1800    36525  +0.013501/0.077486/+0.46357@2402960  -0.00068747/0.038684/-0.19747@2406648  +0.00068617/0.081377/+0.3664@2379669
 1900    36525  -0.011692/0.078557/-0.42356@2429652  +0.00029512/0.038442/+0.1922@2441007  +0.00387/0.081151/+0.46075@2425321
 2000    36525  +0.02096/0.079402/-0.4156@2487357  -0.00047333/0.038825/+0.20484@2458533  -0.006053/0.08046/-0.40598@2481596
 2100    36525  -0.0097984/0.084669/-0.46946@2499065  -0.00015339/0.038658/-0.19977@2494545  +0.0049166/0.085614/+0.49704@2499856
 2200    36525  +0.0085425/0.078708/+0.41885@2539240  +0.00056853/0.038182/+0.186@2542551  +0.00048219/0.081314/+0.38108@2540264
 2020     4018  +0.02215/0.076741/+0.41244@2458918  -0.0007116/0.038409/-0.15952@2461265  -0.0081848/0.078797/+0.28267@2461374
```

</details>

### All variants on the common daily grid and event scans

<details>
<summary>base</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.5222/+9.7541@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -10.472/10.59/-17.409@1146163  +5.8254/5.8876/+11.471@1039691
-2000   182625  +1.2858/2.569/+9.7541@1040079  +2.7905e-05/0.50214/-1.7836@1047267  -10.401/10.525/-17.409@1146163  +6.1368/6.2172/+11.471@1039691
-1500   182625  +0.063999/1.8441/+7.1923@1236764  -0.0001491/0.40361/-1.3884@1340121  -10.419/10.542/-17.114@1316618  +5.8908/5.9549/+10.275@1336813
-1000   182625  +0.54123/1.5771/+6.4898@1432763  +0.00038409/0.48497/-1.5778@1384980  -10.434/10.555/-17.024@1427412  +5.8295/5.8905/+10.868@1427413
 -500   182625  +1.6129/1.9719/+7.6646@1644021  -0.00013207/0.51037/-1.4786@1575630  -10.45/10.567/-16.701@1665818  +5.9574/6.0155/+10.326@1644020
    0   182625  +1.2275/1.6075/+6.5706@1744264  -0.00014834/0.48411/-1.4714@1729260  -10.465/10.582/-17.001@1808741  +5.8533/5.9111/+10.182@1808741
  500   182625  +0.1643/0.9075/+5.7031@1921993  +0.00011327/0.43062/-1.452@1969745  -10.48/10.597/-16.676@2025347  +5.7057/5.7637/+9.9387@2025348
 1000   182625  -0.61701/1.0155/-5.1523@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -10.495/10.61/-16.667@2229168  +5.7267/5.7837/+9.8582@2118373
 1500   182625  -0.093543/0.79146/+4.7634@2445747  -0.00021612/0.37306/-1.3633@2319355  -10.509/10.622/-16.83@2406646  +5.6991/5.7553/+9.7605@2406647
 2000   182625  -0.32245/0.8565/-4.989@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -10.526/10.641/-16.575@2562504  +5.7147/5.7708/+9.8165@2538800
 2500   182626  +0.37653/0.99797/+5.2661@2813904  +0.00011093/0.25551/+1.2403@2662354  -10.539/10.654/-16.425@2804626  +5.74/5.796/+9.8719@2813903

phase       API  Moon-only
  all   247371  -0.2107/4.3252/-25.629@1334268.215969  -0.83458/2.9734/-16.209@1047297.203764
-2000    24737  +0.37758/5.6292/+23.441@995839.816088  -2.532/5.0142/-16.209@1047297.203764
-1500    24737  -3.8309/6.0786/-25.629@1334268.215969  -0.125/3.5829/-11.663@1236735.874488
-1000    24737  -0.050563/4.561/-18.53@1357619.120217  -1.0655/3.0735/-10.277@1537164.839116
 -500    24738  +1.111/4.2054/+18.125@1577917.416269  -3.1764/3.8635/-12.378@1644021.551042
    0    24737  -2.5061/4.2625/-19.229@1899726.972724  -2.417/3.153/-10.115@1744263.011964
  500    24737  -1.3659/3.8025/-17.886@1922347.547246  -0.32273/1.77/-9.6516@1921992.876767
 1000    24737  +2.1548/3.874/+16.889@2142689.787847  +1.2155/1.9835/+7.7832@2189023.278082
 1500    24737  +0.71718/3.1688/+14.327@2334402.242389  +0.18411/1.5519/-7.6122@2445747.529144
 2000    24737  +0.74924/3.1559/-16.929@2458918.242289  +0.63448/1.6755/-7.1998@2458918.242289
 2500    24737  +0.53652/3.5083/-18.088@2814289.292083  -0.74106/1.958/-7.7307@2813934.629212

sign        API
  all   802112  -0.77216/2.7604/-15.719@1040079.567409
-2000    80211  -2.3419/4.6641/-15.719@1040079.567409
-1500    80211  -0.11666/3.3389/+10.939@1179383.512766
-1000    80211  -0.98583/2.8627/-10.975@1432763.148673
 -500    80212  -2.9378/3.5814/-11.978@1644020.961403
    0    80211  -2.2358/2.9208/-10.257@1744263.758719
  500    80211  -0.29929/1.6391/-9.0118@1921992.827
 1000    80211  +1.1238/1.8324/+7.9421@2149891.813662
 1500    80212  +0.17036/1.4299/-7.1061@2303868.917071
 2000    80211  +0.58731/1.5433/+7.5254@2570348.089276
 2500    80211  -0.68583/1.8089/-8.3343@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.036795/0.11798/+1.0075@1040079.310769  +0.2718/1.2377/+6.5382@994598.312929  +0.91028/1.5142/+7.1684@994598.312929
-2000   176440  +0.089848/0.19537/+1.0075@1040079.310769  +2.5531/2.9234/+6.5382@994598.312929  +3.1933/3.4975/+7.1684@994598.312929
-1500   176441  +0.01249/0.1382/+0.72263@1236764.510699  +0.22956/0.91954/+2.669@1178309.202647  +0.86945/1.2463/+3.2907@1178309.202647
-1000   176441  +0.04772/0.12338/+0.65138@1537165.933626  -0.22214/0.87078/-2.104@1397767.530714  +0.41738/0.94225/+2.3397@1423029.045138
 -500   176441  +0.12205/0.15446/+0.72821@1644021.334901  -0.037949/0.84302/-1.7971@1601587.41333  +0.60111/1.0378/+2.4371@1720572.568511
    0   176441  +0.094204/0.12834/+0.63138@1740956.837614  +0.12062/0.85281/+1.8374@1740983.733015  +0.75918/1.1381/+2.6543@1740983.733015
  500   176440  +0.019773/0.076456/+0.50941@1921993.305276  +0.1416/0.86217/+1.8436@1999391.157615  +0.77973/1.1562/+2.6772@1938026.145819
 1000   176441  -0.035307/0.076401/-0.43956@2181582.88622  +0.08172/0.85826/+1.7838@2210176.987068  +0.71954/1.1189/+2.5986@2264191.08347
 1500   176441  +0.00017048/0.06463/+0.45033@2303869.843791  +0.050315/0.85895/+1.7312@2400470.936773  +0.68787/1.1016/+2.5595@2338888.567859
 2000   176441  -0.015693/0.06621/+0.39342@2623254.1434  -0.062668/0.86373/-1.8068@2575288.028485  +0.5746/1.0374/+2.467@2522790.075604
 2500   176440  +0.032694/0.078271/+0.49543@2813904.202678  -0.1362/0.87539/-1.8448@2643209.054702  +0.50069/1.0018/+2.3531@2706362.465012

phase       API minus two linear terms  one extra correction
  all   247371  +0.43563/2.5068/-9.1656@1128446.906266  -0.5639/3.6856/-20.027@1334268.215969
-2000    24737  +0.64711/2.7686/-9.1656@1128446.906266  -0.13703/4.9718/+18.121@995810.202596
-1500    24737  +0.59288/2.7139/-9.0551@1196396.723471  -4.3029/5.9454/-20.027@1334268.215969
-1000    24737  +0.55494/2.6013/+9.0397@1453756.11995  -0.50133/3.9583/-14.488@1432736.762335
 -500    24738  +0.45451/2.5013/+8.9762@1550941.238916  +0.74687/3.3663/+13.392@1592770.828595
    0    24737  +0.40758/2.4607/+9.0877@1738312.747103  -2.8339/3.853/-13.431@1875548.759703
  500    24737  +0.34527/2.419/+9.0321@1960678.005452  -1.6451/3.1359/-12.403@1980035.373236
 1000    24737  +0.34181/2.398/-8.8735@2099855.717312  +1.8695/2.9277/+10.916@2142689.787847
 1500    24737  +0.33942/2.3871/+9.0528@2420646.397803  +0.43394/2.0878/-9.9312@2355177.098401
 2000    24737  +0.32338/2.3814/+9.0541@2626533.673612  +0.48269/2.1332/+8.8781@2625322.54965
 2500    24737  +0.34944/2.3999/+8.8392@2767970.569699  +0.2482/2.5713/-10.715@2775604.137066
```

</details>

<details>
<summary>raw</summary>

```text
position    λ  β  range  joint
  all  1826251  +892.3/1364/+4435.4@991528  +0.0032687/67.53/-333.78@994201  -10.472/181.66/-814.86@990861  +894.26/1366.5/+4418.6@991528
-2000   182625  +3045.2/3091.4/+4435.4@991528  +0.062261/152.57/-333.78@994201  -10.416/429.45/-814.86@990861  +3051.4/3097.5/+4418.6@991528
-1500   182625  +2217.6/2250.8/+3260.7@1174160  -0.036973/111.86/-248.44@1176006  -10.406/296.26/-579.49@1174925  +2221.5/2254.7/+3255.6@1174160
-1000   182625  +1542/1565.9/+2302.8@1356158  +0.0054746/77.987/-175.39@1357811  -10.427/194.17/-399.98@1356124  +1544.3/1568.1/+2300.5@1356792
 -500   182625  +1005.3/1022.5/+1542.9@1539010  +0.0046627/50.616/-116.7@1539616  -10.452/118.82/-258.27@1541236  +1006.5/1023.7/+1537.2@1539010
    0   182625  +594.05/606.79/+949.44@1721642  -0.0063397/29.402/-72.527@1721421  -10.468/65.979/-154.92@1724281  +594.56/607.32/+948.58@1721642
  500   182625  +298.21/308/+513.24@1903860  +0.0039611/14.127/+37.665@1904273  -10.478/32.199/-84.992@1904019  +298.39/308.19/+513.57@1904053
 1000   182625  +108.54/116.3/+222.94@2086685  -0.00064186/4.6591/-15.511@2087098  -10.495/14.777/-42.802@2094284  +108.7/116.43/+222.35@2086685
 1500   182625  +16.431/21.647/+57.167@2269508  -0.00022303/0.6289/-3.7668@2271162  -10.509/10.745/-20.74@2271763  +18.368/22.366/+57.36@2269479
 2000   182625  +10.773/15.219/+43.872@2632926  -0.00017647/2.1878/-6.9712@2630254  -10.526/10.718/-19.413@2623253  +13.595/16.383/+44.279@2632926
 2500   182626  +84.79/91.046/+172.05@2815943  +0.00068094/8.7206/-21.609@2814318  -10.54/12.54/-32.236@2808333  +85.321/91.527/+172.01@2816357

phase       API  Moon-only
  all   247371  -1756/2662.4/-7762.1@990812.170772  -1756.7/2662.9/-7769.2@990812.170772
-2000    24737  -5992.2/6028.7/-7762.1@990812.170772  -5995.1/6031.7/-7769.2@990812.170772
-1500    24737  -4369.6/4398.3/-5695.5@1173857.565376  -4365.9/4394.6/-5688.7@1173857.565376
-1000    24737  -3034.8/3058.5/-4000.5@1356489.41037  -3035.8/3059.2/-3997.2@1356489.41037
 -500    24738  -1974.8/1994.8/-2658.8@1539505.497418  -1979.2/1999.1/-2656.8@1539505.497418
    0    24737  -1169.6/1187/-1630.9@1721310.332693  -1169.5/1187.2/-1632.6@1721310.332693
  500    24737  -588.13/604.28/-883.94@1904385.041894  -587.09/603.09/-880.03@1904355.70325
 1000    24737  -212.74/227.07/-378.95@2086300.906655  -213.69/227.93/-377.3@2086353.062028
 1500    24737  -31.811/41.971/-99.904@2270032.995659  -32.346/42.475/-97.738@2269479.432936
 2000    24737  -21.096/29.621/-79.411@2632070.873357  -21.21/29.834/-73.631@2632985.522698
 2500    24737  -165.64/177.65/-300.24@2816733.088653  -166.93/178.71/-298.52@2816068.402342

sign        API
  all   802112  -1625.3/2464.5/-7219.7@990812.056277
-2000    80211  -5546.6/5582.7/-7219.7@990812.056277
-1500    80211  -4039.3/4067.2/-5278.5@1173857.484368
-1000    80211  -2808.7/2831.2/-3709.5@1356488.579977
 -500    80212  -1831.1/1850/-2468.9@1538486.781961
    0    80211  -1082/1098.6/-1519.4@1721311.415034
  500    80211  -543.18/558.06/-816.56@1903942.535836
 1000    80211  -197.7/210.9/-350.55@2086300.311122
 1500    80212  -29.927/39.297/-91.653@2269478.250531
 2000    80211  -19.623/27.603/-69.041@2632925.660634
 2500    80211  -154.44/165.34/-274.13@2816674.653227

rise        shared  true axes  WGS84
  all  1764407  +61.579/99.543/+445.4@992327.398944  +61.814/100.09/+449.94@992327.398944  +62.453/100.49/+450.67@992327.398944
-2000   176440  +210.14/225.68/+445.4@992327.398944  +212.6/228.08/+449.94@992327.398944  +213.25/228.68/+450.67@992327.398944
-1500   176441  +153.02/164.22/+326.64@1175593.121288  +153.24/164.46/+327.5@1175593.121288  +153.88/165.06/+328.26@1175593.121288
-1000   176441  +106.42/114.24/+228.84@1359685.987174  +106.15/113.99/+229.22@1359685.987174  +106.79/114.6/+229.96@1359685.987174
 -500   176441  +69.376/74.532/+148.49@1543750.920107  +69.216/74.38/+149.26@1543750.920107  +69.855/74.984/+149.99@1543750.920107
    0   176441  +41.002/44.232/+92.678@1725747.941928  +41.029/44.26/+91.563@1725747.941928  +41.667/44.862/+92.271@1725747.941928
  500   176440  +20.583/22.433/+50.521@1910032.347986  +20.705/22.563/+50.114@1910032.347986  +21.343/23.158/+50.86@1910032.347986
 1000   176441  +7.4972/8.476/+22.113@2086713.168188  +7.6143/8.6309/+22.77@2086904.651905  +8.2521/9.2061/+23.54@2086876.698211
 1500   176441  +1.1406/1.5803/+5.4171@2270969.66824  +1.1907/1.8412/+6.5837@2270969.66824  +1.8283/2.3108/+7.3525@2270968.608336
 2000   176441  +0.75003/1.1247/+4.2895@2630857.740895  +0.70305/1.3849/+4.9741@2632351.231151  +1.3403/1.7994/+5.6729@2632351.231151
 2500   176440  +5.8569/6.658/+17.182@2813904.202678  +5.6881/6.5593/+17.186@2813904.202678  +6.3249/7.1259/+17.964@2813904.202678
```

</details>

<details>
<summary>direct</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.5222/+9.7541@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -10.472/10.59/-17.409@1146163  +5.8254/5.8876/+11.471@1039691
-2000   182625  +1.2858/2.569/+9.7541@1040079  +2.7905e-05/0.50214/-1.7836@1047267  -10.401/10.525/-17.409@1146163  +6.1368/6.2172/+11.471@1039691
-1500   182625  +0.063999/1.8441/+7.1923@1236764  -0.0001491/0.40361/-1.3884@1340121  -10.419/10.542/-17.114@1316618  +5.8908/5.9549/+10.275@1336813
-1000   182625  +0.54123/1.5771/+6.4898@1432763  +0.00038409/0.48497/-1.5778@1384980  -10.434/10.555/-17.024@1427412  +5.8295/5.8905/+10.868@1427413
 -500   182625  +1.6129/1.9719/+7.6646@1644021  -0.00013207/0.51037/-1.4786@1575630  -10.45/10.567/-16.701@1665818  +5.9574/6.0155/+10.326@1644020
    0   182625  +1.2275/1.6075/+6.5706@1744264  -0.00014834/0.48411/-1.4714@1729260  -10.465/10.582/-17.001@1808741  +5.8533/5.9111/+10.182@1808741
  500   182625  +0.1643/0.9075/+5.7031@1921993  +0.00011327/0.43062/-1.452@1969745  -10.48/10.597/-16.676@2025347  +5.7057/5.7637/+9.9387@2025348
 1000   182625  -0.61701/1.0155/-5.1523@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -10.495/10.61/-16.667@2229168  +5.7267/5.7837/+9.8582@2118373
 1500   182625  -0.093543/0.79146/+4.7634@2445747  -0.00021612/0.37306/-1.3633@2319355  -10.509/10.622/-16.83@2406646  +5.6991/5.7553/+9.7605@2406647
 2000   182625  -0.32245/0.8565/-4.989@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -10.526/10.641/-16.575@2562504  +5.7147/5.7708/+9.8165@2538800
 2500   182626  +0.37653/0.99797/+5.2661@2813904  +0.00011093/0.25551/+1.2403@2662354  -10.539/10.654/-16.425@2804626  +5.74/5.796/+9.8719@2813903

phase       API  Moon-only
  all   247371  -0.2107/4.3252/-25.629@1334268.215969  -0.83458/2.9734/-16.209@1047297.203764
-2000    24737  +0.37758/5.6292/+23.441@995839.816088  -2.532/5.0142/-16.209@1047297.203764
-1500    24737  -3.8309/6.0786/-25.629@1334268.215969  -0.125/3.5829/-11.663@1236735.874488
-1000    24737  -0.050563/4.561/-18.53@1357619.120217  -1.0655/3.0735/-10.277@1537164.839116
 -500    24738  +1.111/4.2054/+18.125@1577917.416269  -3.1764/3.8635/-12.378@1644021.551042
    0    24737  -2.5061/4.2625/-19.229@1899726.972724  -2.417/3.153/-10.115@1744263.011964
  500    24737  -1.3659/3.8025/-17.886@1922347.547246  -0.32273/1.77/-9.6516@1921992.876767
 1000    24737  +2.1548/3.874/+16.889@2142689.787847  +1.2155/1.9835/+7.7832@2189023.278082
 1500    24737  +0.71718/3.1688/+14.327@2334402.242389  +0.18411/1.5519/-7.6122@2445747.529144
 2000    24737  +0.74924/3.1559/-16.929@2458918.242289  +0.63448/1.6755/-7.1998@2458918.242289
 2500    24737  +0.53652/3.5083/-18.088@2814289.292083  -0.74106/1.958/-7.7307@2813934.629212

sign        API
  all   802112  -0.77216/2.7604/-15.719@1040079.567409
-2000    80211  -2.3419/4.6641/-15.719@1040079.567409
-1500    80211  -0.11666/3.3389/+10.939@1179383.512766
-1000    80211  -0.98583/2.8627/-10.975@1432763.148673
 -500    80212  -2.9378/3.5814/-11.978@1644020.961403
    0    80211  -2.2358/2.9208/-10.257@1744263.758719
  500    80211  -0.29929/1.6391/-9.0118@1921992.827
 1000    80211  +1.1238/1.8324/+7.9421@2149891.813662
 1500    80212  +0.17036/1.4299/-7.1061@2303868.917071
 2000    80211  +0.58731/1.5433/+7.5254@2570348.089276
 2500    80211  -0.68583/1.8089/-8.3343@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.036795/0.11798/+1.0075@1040079.310769  +0.2718/1.2377/+6.5382@994598.312929  +0.91028/1.5142/+7.1684@994598.312929
-2000   176440  +0.089848/0.19537/+1.0075@1040079.310769  +2.5531/2.9234/+6.5382@994598.312929  +3.1933/3.4975/+7.1684@994598.312929
-1500   176441  +0.01249/0.1382/+0.72263@1236764.510699  +0.22956/0.91954/+2.669@1178309.202647  +0.86945/1.2463/+3.2907@1178309.202647
-1000   176441  +0.04772/0.12338/+0.65138@1537165.933626  -0.22214/0.87078/-2.104@1397767.530714  +0.41738/0.94225/+2.3397@1423029.045138
 -500   176441  +0.12205/0.15446/+0.72821@1644021.334901  -0.037949/0.84302/-1.7971@1601587.41333  +0.60111/1.0378/+2.4371@1720572.568511
    0   176441  +0.094204/0.12834/+0.63138@1740956.837614  +0.12062/0.85281/+1.8374@1740983.733015  +0.75918/1.1381/+2.6543@1740983.733015
  500   176440  +0.019773/0.076456/+0.50941@1921993.305276  +0.1416/0.86217/+1.8436@1999391.157615  +0.77973/1.1562/+2.6772@1938026.145819
 1000   176441  -0.035307/0.076401/-0.43956@2181582.88622  +0.08172/0.85826/+1.7838@2210176.987068  +0.71954/1.1189/+2.5986@2264191.08347
 1500   176441  +0.00017048/0.06463/+0.45033@2303869.843791  +0.050315/0.85895/+1.7312@2400470.936773  +0.68787/1.1016/+2.5595@2338888.567859
 2000   176441  -0.015693/0.06621/+0.39342@2623254.1434  -0.062668/0.86373/-1.8068@2575288.028485  +0.5746/1.0374/+2.467@2522790.075604
 2500   176440  +0.032694/0.078271/+0.49543@2813904.202678  -0.1362/0.87539/-1.8448@2643209.054702  +0.50069/1.0018/+2.3531@2706362.465012
```

</details>

<details>
<summary>range</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.5222/+9.7541@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -6.8625e-08/1.5752/+8.4946@1243547  +1.5432/1.791/+10.082@1040079
-2000   182625  +1.2858/2.569/+9.7541@1040079  +2.7905e-05/0.50214/-1.7836@1047267  +0.070917/1.6134/+7.9188@1035170  +2.39/2.7538/+10.082@1040079
-1500   182625  +0.063999/1.8441/+7.1923@1236764  -0.0001491/0.40361/-1.3884@1340121  +0.052885/1.604/+8.4946@1243547  +1.8645/2.0733/+7.29@1236764
-1000   182625  +0.54123/1.5771/+6.4898@1432763  +0.00038409/0.48497/-1.5778@1384980  +0.037381/1.5909/+8.4144@1421026  +1.6635/1.857/+6.6812@1434194
 -500   182625  +1.6129/1.9719/+7.6646@1644021  -0.00013207/0.51037/-1.4786@1575630  +0.022109/1.5713/+7.8359@1624846  +2.011/2.2026/+7.6456@1644021
    0   182625  +1.2275/1.6075/+6.5706@1744264  -0.00014834/0.48411/-1.4714@1729260  +0.0066703/1.5675/+7.7187@1849712  +1.6949/1.8768/+6.5714@1744264
  500   182625  +0.1643/0.9075/+5.7031@1921993  +0.00011327/0.43062/-1.452@1969745  -0.0081906/1.569/+7.7316@2053532  +1.1874/1.3119/+5.7368@1921993
 1000   182625  -0.61701/1.0155/-5.1523@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -0.023096/1.5597/+8.1804@2231011  +1.2332/1.3675/+5.1569@2189022
 1500   182625  -0.093543/0.79146/+4.7634@2445747  -0.00021612/0.37306/-1.3633@2319355  -0.036797/1.5495/+7.616@2439388  +1.0873/1.2086/+4.8514@2445747
 2000   182625  -0.32245/0.8565/-4.989@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -0.054207/1.5633/+7.7559@2586796  +1.1198/1.2474/+5.0281@2570349
 2500   182626  +0.37653/0.99797/+5.2661@2813904  +0.00011093/0.25551/+1.2403@2662354  -0.067673/1.5618/+8.2074@2643208  +1.18/1.329/+5.4618@2813903

phase       API  Moon-only
  all   247371  -0.2107/4.3252/-25.629@1334268.215969  -0.83458/2.9734/-16.209@1047297.203764
-2000    24737  +0.37758/5.6292/+23.441@995839.816088  -2.532/5.0142/-16.209@1047297.203764
-1500    24737  -3.8309/6.0786/-25.629@1334268.215969  -0.125/3.5829/-11.663@1236735.874488
-1000    24737  -0.050563/4.561/-18.53@1357619.120217  -1.0655/3.0735/-10.277@1537164.839116
 -500    24738  +1.111/4.2054/+18.125@1577917.416269  -3.1764/3.8635/-12.378@1644021.551042
    0    24737  -2.5061/4.2625/-19.229@1899726.972724  -2.417/3.153/-10.115@1744263.011964
  500    24737  -1.3659/3.8025/-17.886@1922347.547246  -0.32273/1.77/-9.6516@1921992.876767
 1000    24737  +2.1548/3.874/+16.889@2142689.787847  +1.2155/1.9835/+7.7832@2189023.278082
 1500    24737  +0.71718/3.1688/+14.327@2334402.242389  +0.18411/1.5519/-7.6122@2445747.529144
 2000    24737  +0.74924/3.1559/-16.929@2458918.242289  +0.63448/1.6755/-7.1998@2458918.242289
 2500    24737  +0.53652/3.5083/-18.088@2814289.292083  -0.74106/1.958/-7.7307@2813934.629212

sign        API
  all   802112  -0.77216/2.7604/-15.719@1040079.567409
-2000    80211  -2.3419/4.6641/-15.719@1040079.567409
-1500    80211  -0.11666/3.3389/+10.939@1179383.512766
-1000    80211  -0.98583/2.8627/-10.975@1432763.148673
 -500    80212  -2.9378/3.5814/-11.978@1644020.961403
    0    80211  -2.2358/2.9208/-10.257@1744263.758719
  500    80211  -0.29929/1.6391/-9.0118@1921992.827
 1000    80211  +1.1238/1.8324/+7.9421@2149891.813662
 1500    80212  +0.17036/1.4299/-7.1061@2303868.917071
 2000    80211  +0.58731/1.5433/+7.5254@2570348.089276
 2500    80211  -0.68583/1.8089/-8.3343@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.029456/0.11584/+0.99928@1040079.310769  +0.26446/1.2361/+6.5313@994598.312929  +0.90294/1.5098/+7.1614@994598.312929
-2000   176440  +0.08249/0.19197/+0.99928@1040079.310769  +2.5458/2.917/+6.5313@994598.312929  +3.1859/3.4908/+7.1614@994598.312929
-1500   176441  +0.0051347/0.13766/+0.71227@1236764.510699  +0.22221/0.91771/+2.6621@1178309.202647  +0.86209/1.2412/+3.2838@1178309.202647
-1000   176441  +0.040369/0.12067/+0.64243@1537165.933626  -0.22949/0.87268/-2.1124@1397767.530714  +0.41002/0.93895/+2.3314@1423029.045138
 -500   176441  +0.11471/0.14864/+0.71866@1644021.334901  -0.045295/0.84337/-1.8058@1601587.41333  +0.59376/1.0335/+2.4282@1720572.568511
    0   176441  +0.086864/0.12298/+0.62174@1740956.837614  +0.11328/0.85179/+1.8275@1740983.733015  +0.75184/1.1332/+2.6444@1740983.733015
  500   176440  +0.012437/0.074829/+0.50124@1921993.305276  +0.13426/0.861/+1.8337@1999391.157615  +0.7724/1.1512/+2.6671@1938026.145819
 1000   176441  -0.042639/0.080137/-0.44958@2181582.88622  +0.074388/0.85761/+1.7753@2210176.987068  +0.71221/1.1142/+2.5884@2264191.08347
 1500   176441  -0.0071584/0.065005/+0.44258@2303869.843791  +0.042986/0.85855/+1.7223@2400470.936773  +0.68054/1.097/+2.5495@2338888.567859
 2000   176441  -0.023018/0.068387/+0.38387@2623254.1434  -0.069993/0.8643/-1.8157@2575288.028485  +0.56727/1.0334/+2.4571@2522790.075604
 2500   176440  +0.025373/0.075448/+0.48595@2813904.202678  -0.14352/0.87656/-1.8537@2643209.054702  +0.49337/0.9981/+2.344@2706362.465012
```

</details>

<details>
<summary>bias</summary>

```text
position    λ  β  range  joint
  all  1826251  +1.2739/1.9391/+10.604@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -10.472/10.59/-17.409@1146163  +5.9422/6.0084/+12.111@1039692
-2000   182625  +2.1358/3.0835/+10.604@1040079  +2.7905e-05/0.50214/-1.7836@1047267  -10.401/10.525/-17.409@1146163  +6.3513/6.446/+12.111@1039692
-1500   182625  +0.914/2.0572/+8.0423@1236764  -0.0001491/0.40361/-1.3884@1340121  -10.419/10.542/-17.114@1316618  +5.9583/6.024/+10.852@1236764
-1000   182625  +1.3912/2.0322/+7.3398@1432763  +0.00038409/0.48497/-1.5778@1384980  -10.434/10.555/-17.024@1427412  +5.9643/6.0278/+11.309@1427413
 -500   182625  +2.4629/2.7116/+8.5146@1644021  -0.00013207/0.51037/-1.4786@1575630  -10.45/10.567/-16.701@1665818  +6.2373/6.2958/+10.867@1644020
    0   182625  +2.0775/2.3224/+7.4206@1744264  -0.00014834/0.48411/-1.4714@1729260  -10.465/10.582/-17.001@1808741  +6.0856/6.1432/+10.641@1730928
  500   182625  +1.0143/1.3511/+6.5531@1921993  +0.00011327/0.43062/-1.452@1969745  -10.48/10.597/-16.676@2025347  +5.7925/5.8497/+10.259@2025348
 1000   182625  +0.23299/0.8395/+5.1692@2112642  -1.2832e-05/0.3691/+1.4256@2101725  -10.495/10.61/-16.667@2229168  +5.6986/5.7555/+9.7679@2229168
 1500   182625  +0.75646/1.0908/+5.6134@2445747  -0.00021612/0.37306/-1.3633@2319355  -10.509/10.622/-16.83@2406646  +5.7482/5.8038/+10.063@2406647
 2000   182625  +0.52755/0.95286/+5.2599@2458918  -3.6271e-05/0.33941/+1.4014@2522152  -10.526/10.641/-16.575@2562504  +5.7299/5.7859/+9.7994@2623254
 2500   182626  +1.2265/1.5358/+6.1161@2813904  +0.00011093/0.25551/+1.2403@2662354  -10.539/10.654/-16.425@2804626  +5.8563/5.9119/+10.309@2813903

phase       API  Moon-only
  all   247371  -1.8842/4.687/-27.489@1334268.215969  -2.5082/3.8045/-17.644@1047297.203764
-2000    24737  -1.2956/5.7255/-21.578@1139292.641845  -4.2057/6.0403/-17.644@1047297.203764
-1500    24737  -5.5037/7.2299/-27.489@1334268.215969  -1.7987/4.007/-13.085@1236735.874488
-1000    24737  -1.7245/4.8444/-19.965@1357619.120217  -2.7392/3.9836/-11.711@1537164.839116
 -500    24738  -0.56238/4.0531/+16.693@1577917.416269  -4.8501/5.3309/-13.799@1644021.551042
    0    24737  -4.1799/5.4003/-20.666@1899726.972724  -4.0907/4.5711/-11.805@1725983.698332
  500    24737  -3.0395/4.6507/-19.325@1922347.547246  -1.9964/2.6455/-11.088@1921992.876767
 1000    24737  +0.48172/3.2315/+15.013@2142689.787847  -0.45817/1.6487/-8.3616@2112642.359301
 1500    24737  -0.95626/3.2024/-14.628@2407446.433803  -1.4895/2.1455/-9.0342@2445747.529144
 2000    24737  -0.92469/3.1831/-18.353@2458918.242289  -1.0392/1.885/-8.6257@2458918.242289
 2500    24737  -1.1371/3.621/-19.486@2814289.292083  -2.4147/3.0235/-9.1977@2813934.629212

sign        API
  all   802112  -2.3204/3.5265/-17.094@1040079.567409
-2000    80211  -3.8901/5.6082/-17.094@1040079.567409
-1500    80211  -1.6649/3.7292/-12.104@1236735.955316
-1000    80211  -2.5341/3.6995/-12.396@1432763.148673
 -500    80212  -4.486/4.9357/-13.307@1644020.961403
    0    80211  -3.7841/4.2304/-11.603@1744263.758719
  500    80211  -1.8475/2.4489/-10.354@1921992.827
 1000    80211  -0.42438/1.522/-7.57@2255097.735976
 1500    80212  -1.3779/1.9802/-8.4607@2303868.917071
 2000    80211  -0.96092/1.736/-7.3143@2458946.387103
 2500    80211  -2.2341/2.7947/-9.6701@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.095449/0.14972/+1.0889@1040079.310769  +0.33045/1.2522/+6.6003@994598.312929  +0.96893/1.5507/+7.2304@994598.312929
-2000   176440  +0.1485/0.23396/+1.0889@1040079.310769  +2.6118/2.9754/+6.6003@994598.312929  +3.2519/3.5518/+7.2304@994598.312929
-1500   176441  +0.071152/0.15637/+0.80106@1236764.510699  +0.28822/0.9362/+2.7288@1178309.202647  +0.92811/1.2885/+3.3505@1178309.202647
-1000   176441  +0.10637/0.15732/+0.72998@1537165.933626  -0.16349/0.85791/-2.0525@1397767.530714  +0.47602/0.97022/+2.3975@1423029.045138
 -500   176441  +0.18071/0.20738/+0.81172@1644021.334901  +0.02071/0.84321/-1.7395@1601587.41333  +0.65977/1.0738/+2.4979@1720572.568511
    0   176441  +0.15285/0.17924/+0.70716@1740956.837614  +0.17926/0.86374/+1.9093@1740983.733015  +0.81783/1.1788/+2.7262@1740983.733015
  500   176440  +0.078427/0.10929/+0.5907@1921993.305276  +0.20025/0.87396/+1.9149@1999391.157615  +0.83839/1.197/+2.7414@1938026.145819
 1000   176441  +0.023333/0.070048/+0.48505@2112642.21941  +0.14036/0.86573/+1.8501@2210176.987068  +0.77818/1.1578/+2.6634@2264191.08347
 1500   176441  +0.058833/0.089239/+0.52922@2303869.843791  +0.10898/0.86456/+1.8031@2338889.619747  +0.74653/1.1396/+2.6248@2338888.567859
 2000   176441  +0.042957/0.078243/+0.47636@2623254.1434  -0.0040179/0.86153/-1.7428@2575288.028485  +0.63325/1.0714/+2.5329@2522790.075604
 2500   176440  +0.091359/0.11891/+0.57831@2813904.202678  -0.077535/0.86859/-1.7814@2779080.109306  +0.55936/1.033/+2.4121@2706362.465012
```

</details>

<details>
<summary>LT</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.27891/1.4885/+9.0056@1040079  -5.6598e-06/0.41546/-1.7193@1047267  -10.472/10.59/-17.409@1146163  +5.8175/5.8785/+10.962@1039691
-2000   182625  +0.58292/2.2991/+9.0056@1040079  +3.3815e-05/0.49417/-1.7193@1047267  -10.401/10.525/-17.409@1146163  +6.0368/6.1104/+10.962@1039691
-1500   182625  -0.63883/1.9502/-7.3337@1177852  -0.00015377/0.40285/-1.4211@1297658  -10.419/10.542/-17.114@1316618  +5.9204/5.9884/+10.345@1184025
-1000   182625  -0.1616/1.4906/-5.9345@1484261  +0.00038688/0.48503/-1.6374@1384980  -10.434/10.555/-17.024@1427412  +5.8064/5.8681/+10.518@1427413
 -500   182625  +0.91006/1.4533/+6.9034@1644021  -0.00012798/0.50784/-1.5458@1575630  -10.45/10.567/-16.701@1665818  +5.8083/5.8664/+9.9675@1705384
    0   182625  +0.52467/1.1626/+5.8172@1744264  -0.00015442/0.48256/-1.5092@1895594  -10.465/10.582/-17.001@1808741  +5.7483/5.8062/+10.001@1808741
  500   182625  -0.53853/1.0407/-5.271@1972414  +0.00011833/0.43078/-1.5209@1969745  -10.48/10.597/-16.676@2025347  +5.7279/5.7861/+9.7066@2025348
 1000   182625  -1.3198/1.5489/-5.9049@2189022  -1.6795e-05/0.35923/+1.3632@2101725  -10.495/10.61/-16.667@2229168  +5.8434/5.8997/+10.152@2118373
 1500   182625  -0.79637/1.1189/-4.8567@2392842  -0.00021888/0.34723/+1.3013@2305545  -10.509/10.622/-16.83@2406646  +5.7518/5.8076/+9.7991@2334980
 2000   182625  -1.0253/1.2991/-5.7354@2570349  -3.0029e-05/0.30968/+1.3467@2522152  -10.526/10.641/-16.575@2562504  +5.7955/5.8509/+10.137@2538800
 2500   182626  -0.3263/0.97981/-4.9668@2671392  +0.00010625/0.24988/+1.1853@2662354  -10.539/10.654/-16.425@2804626  +5.7367/5.7927/+9.5308@2813903

phase       API  Moon-only
  all   247371  +1.1728/4.49/+24.915@995839.816088  +0.54916/2.9057/-14.932@1047297.203764
-2000    24737  +1.7609/5.9036/+24.915@995839.816088  -1.1482/4.4761/-14.932@1047297.203764
-1500    24737  -2.4471/5.3298/-24.165@1334268.215969  +1.2587/3.7974/+12.61@1178582.473527
-1000    24737  +1.3328/4.768/+18.337@1492072.092156  +0.31818/2.8986/+10.859@1382402.384691
 -500    24738  +2.4949/4.7792/+19.398@1577917.416269  -1.7927/2.8353/-11.104@1644021.551042
    0    24737  -1.1228/3.6395/-17.951@1899726.972724  -1.0333/2.2701/-8.8392@1744263.011964
  500    24737  +0.017361/3.5643/-16.604@1922347.547246  +1.061/2.0433/-8.3719@1921992.876767
 1000    24737  +3.5385/4.7924/+18.362@2142689.787847  +2.5992/3.0337/+9.058@2189023.278082
 1500    24737  +2.1006/3.7463/+15.61@2334402.242389  +1.5678/2.2003/+8.1172@2428471.748569
 2000    24737  +2.1328/3.7426/+16.55@2538798.257457  +2.0182/2.5417/+8.0917@2523988.714819
 2500    24737  +1.9197/3.9755/+16.874@2648866.224358  +0.64268/1.9233/+6.9209@2751935.279318

sign        API
  all   802112  +0.508/2.6979/-14.513@1040079.567409
-2000    80211  -1.0617/4.1695/-14.513@1040079.567409
-1500    80211  +1.1635/3.5351/+12.281@1179383.512766
-1000    80211  +0.29433/2.7021/+10.422@1382403.050171
 -500    80212  -1.6576/2.6336/-10.787@1644020.961403
    0    80211  -0.95567/2.1061/-9.063@1744263.758719
  500    80211  +0.98088/1.8904/+7.9827@2060315.162206
 1000    80211  +2.404/2.8046/+9.1654@2149891.813662
 1500    80212  +1.4505/2.0312/+7.7897@2392841.931643
 2000    80211  +1.8675/2.3476/+8.7413@2570348.089276
 2500    80211  +0.59433/1.7767/+7.8184@2671391.970608

rise        shared  true axes  WGS84
  all  1764407  -0.011702/0.11235/+0.93315@1040079.310769  +0.2233/1.2279/+6.4938@994598.312929  +0.86178/1.4853/+7.124@994598.312929
-2000   176440  +0.041352/0.17375/+0.93315@1040079.310769  +2.5046/2.8807/+6.4938@994598.312929  +3.1448/3.4528/+7.124@994598.312929
-1500   176441  -0.036008/0.14297/+0.6521@1236764.510699  +0.18106/0.9087/+2.6254@1178309.202647  +0.82095/1.2127/+3.2471@1178309.202647
-1000   176441  -0.00077408/0.11457/+0.57732@1537165.933626  -0.27063/0.88456/-2.1463@1397767.530714  +0.36888/0.92155/+2.2935@1423029.045138
 -500   176441  +0.073551/0.11731/+0.65437@1644021.334901  -0.08645/0.84627/-1.845@1601587.41333  +0.55261/1.0098/+2.3825@1720572.568511
    0   176441  +0.04571/0.096288/+0.55907@1740956.837614  +0.072123/0.84707/+1.7683@1740983.733015  +0.71069/1.1058/+2.5851@1740983.733015
  500   176440  -0.028728/0.080932/-0.49755@2077840.817534  +0.093099/0.85568/+1.781@1938026.145819  +0.73123/1.1239/+2.6158@1938026.145819
 1000   176441  -0.083801/0.11117/-0.5129@2181582.88622  +0.033226/0.85541/-1.7289@2255733.872782  +0.67104/1.0884/+2.5373@2264191.08347
 1500   176441  -0.048331/0.081781/-0.3944@2291524.865846  +0.0018129/0.85757/-1.691@2439418.029156  +0.63937/1.0717/+2.499@2338888.567859
 2000   176441  -0.064188/0.092828/-0.41719@2552823.169237  -0.11116/0.86882/-1.8651@2575288.028485  +0.5261/1.0112/+2.4037@2522790.075604
 2500   176440  -0.015806/0.07233/+0.41969@2813904.202678  -0.1847/0.88423/-1.9066@2643209.054702  +0.45219/0.9781/+2.2991@2706362.465012
```

</details>

<details>
<summary>G11</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.57107/1.5697/+9.8555@1040079  -5.6599e-06/0.41546/-1.7193@1047267  -6.8625e-08/1.5752/+8.4946@1243547  +1.5698/1.8298/+10.172@1040079
-2000   182625  +1.4329/2.6456/+9.8555@1040079  +3.3813e-05/0.49417/-1.7193@1047267  +0.070917/1.6134/+7.9188@1035170  +2.4464/2.8237/+10.172@1040079
-1500   182625  +0.21115/1.8547/+7.2827@1236764  -0.00015377/0.40285/-1.4211@1297658  +0.052885/1.604/+8.4946@1243547  +1.8721/2.0826/+7.3789@1236764
-1000   182625  +0.68838/1.6339/+6.6043@1432763  +0.00038688/0.48503/-1.6374@1384980  +0.037381/1.5909/+8.4144@1421026  +1.7015/1.9054/+6.7746@1434194
 -500   182625  +1.76/2.0933/+7.7534@1644021  -0.00012798/0.50784/-1.5458@1575630  +0.022109/1.5713/+7.8359@1624846  +2.1191/2.3108/+7.7333@1644021
    0   182625  +1.3747/1.7222/+6.6672@1744264  -0.00015442/0.48256/-1.5092@1895594  +0.0066703/1.5675/+7.7187@1849712  +1.7917/1.9751/+6.6667@1744264
  500   182625  +0.31145/0.94341/+5.7961@1921993  +0.00011833/0.43078/-1.5209@1969745  -0.0081906/1.569/+7.7316@2053532  +1.2093/1.3369/+5.8249@1921993
 1000   182625  -0.46986/0.93703/-5.0549@2189022  -1.6795e-05/0.35923/+1.3632@2101725  -0.023096/1.5597/+8.1804@2231011  +1.1755/1.3078/+5.0613@2189022
 1500   182625  +0.053607/0.78784/+4.8539@2445747  -0.00021888/0.34723/+1.3013@2305545  -0.036797/1.5495/+7.616@2439388  +1.076/1.1985/+4.9349@2445747
 2000   182625  -0.1753/0.8169/-4.8855@2570349  -3.0029e-05/0.30968/+1.3467@2522152  -0.054207/1.5633/+7.7559@2586796  +1.0845/1.2127/+4.9253@2570349
 2500   182626  +0.52368/1.062/+5.3563@2813904  +0.00010625/0.24988/+1.1853@2662354  -0.067673/1.5618/+8.2074@2643208  +1.2215/1.3765/+5.546@2813903

phase       API  Moon-only
  all   247371  -0.50056/4.3326/-26.025@1334268.215969  -1.1245/3.0701/-16.367@1047297.203764
-2000    24737  +0.087714/5.5953/+23.047@995839.816088  -2.8219/5.1698/-16.367@1047297.203764
-1500    24737  -4.1208/6.2516/-26.025@1334268.215969  -0.4149/3.604/-11.811@1236735.874488
-1000    24737  -0.34044/4.554/-18.689@1357619.120217  -1.3554/3.1897/-10.437@1537164.839116
 -500    24738  +0.82118/4.1146/+17.966@1577917.416269  -3.4663/4.1086/-12.526@1644021.551042
    0    24737  -2.7959/4.4262/-19.387@1899726.972724  -2.7069/3.3847/-10.338@1725983.698332
  500    24737  -1.6557/3.9008/-18.044@1922347.547246  -0.61263/1.8414/-9.8082@1921992.876767
 1000    24737  +1.865/3.7084/+16.487@2142689.787847  +0.92561/1.8268/+7.6232@2189023.278082
 1500    24737  +0.42734/3.0984/+14.157@2334402.242389  -0.10578/1.5447/-7.7602@2445747.529144
 2000    24737  +0.45941/3.0882/-17.079@2458918.242289  +0.34458/1.5988/-7.3503@2458918.242289
 2500    24737  +0.24651/3.4587/-18.244@2814289.292083  -1.031/2.0872/-7.9061@2813934.629212

sign        API
  all   802112  -1.0402/2.8493/-15.888@1040079.567409
-2000    80211  -2.6099/4.8069/-15.888@1040079.567409
-1500    80211  -0.38469/3.3585/-10.914@1236735.955316
-1000    80211  -1.2539/2.9692/-11.17@1432763.148673
 -500    80212  -3.2058/3.807/-12.116@1644020.961403
    0    80211  -2.5039/3.1343/-10.409@1744263.758719
  500    80211  -0.56732/1.7051/-9.158@1921992.827
 1000    80211  +0.85581/1.6876/+7.7463@2149891.813662
 1500    80212  -0.09766/1.4233/-7.2626@2303868.917071
 2000    80211  +0.31928/1.4719/+7.3401@2570348.089276
 2500    80211  -0.95386/1.9283/-8.477@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.03961/0.11896/+1.0063@1040079.310769  +0.27461/1.2383/+6.5489@994598.312929  +0.9131/1.5159/+7.1791@994598.312929
-2000   176440  +0.092642/0.19737/+1.0063@1040079.310769  +2.5559/2.9259/+6.5489@994598.312929  +3.1961/3.5001/+7.1791@994598.312929
-1500   176441  +0.015296/0.13841/+0.72017@1236764.510699  +0.23237/0.92023/+2.6784@1178309.202647  +0.87225/1.2483/+3.3001@1178309.202647
-1000   176441  +0.050522/0.12455/+0.64696@1537165.933626  -0.21934/0.87007/-2.1033@1397767.530714  +0.42018/0.94344/+2.3429@1423029.045138
 -500   176441  +0.12486/0.15706/+0.72833@1644021.334901  -0.035138/0.84297/-1.7959@1601587.41333  +0.60392/1.0394/+2.4345@1720572.568511
    0   176441  +0.09701/0.13081/+0.62522@1740956.837614  +0.12342/0.85327/+1.8303@1740983.733015  +0.76199/1.14/+2.6471@1740983.733015
  500   176440  +0.02259/0.077042/+0.51127@1921993.305276  +0.14442/0.86264/+1.836@1999391.157615  +0.78255/1.1581/+2.6699@1938026.145819
 1000   176441  -0.032493/0.074513/-0.44498@2181582.88622  +0.084533/0.8585/+1.7823@2210176.987068  +0.72235/1.1207/+2.5919@2264191.08347
 1500   176441  +0.0030009/0.063743/+0.44949@2303869.843791  +0.053145/0.85904/+1.7278@2400470.936773  +0.6907/1.1033/+2.5543@2338888.567859
 2000   176441  -0.012865/0.064751/+0.39257@2623254.1434  -0.05984/0.86348/-1.81@2575288.028485  +0.57743/1.0389/+2.4596@2522790.075604
 2500   176440  +0.035536/0.079743/+0.49306@2813904.202678  -0.13336/0.87498/-1.8479@2643209.054702  +0.50353/1.0032/+2.349@2706362.465012
```

</details>

<details>
<summary>fitLT</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00056793/1.4622/+9.2839@1040079  -5.6599e-06/0.41546/-1.7193@1047267  -6.8625e-08/1.5752/+8.4946@1243547  +1.5193/1.7388/+9.6207@1040079
-2000   182625  +0.86127/2.3849/+9.2839@1040079  +3.3813e-05/0.49417/-1.7193@1047267  +0.070917/1.6134/+7.9188@1035170  +2.259/2.5821/+9.6207@1040079
-1500   182625  -0.36049/1.8776/-7.0553@1177852  -0.00015377/0.40285/-1.4211@1297658  +0.052885/1.604/+8.4946@1243547  +1.88/2.1029/+7.1143@1177852
-1000   182625  +0.11674/1.4864/+6.0326@1432763  +0.00038688/0.48503/-1.6374@1384980  +0.037381/1.5909/+8.4144@1421026  +1.6077/1.781/+6.2299@1434194
 -500   182625  +1.1884/1.642/+7.1817@1644021  -0.00012798/0.50784/-1.5458@1575630  +0.022109/1.5713/+7.8359@1624846  +1.7337/1.9134/+7.1643@1644021
    0   182625  +0.80301/1.3119/+6.0955@1744264  -0.00015442/0.48256/-1.5092@1895594  +0.0066703/1.5675/+7.7187@1849712  +1.466/1.6313/+6.0953@1744264
  500   182625  -0.26018/0.92775/+5.2244@1921993  +0.00011833/0.43078/-1.5209@1969745  -0.0081906/1.569/+7.7316@2053532  +1.2015/1.3259/+5.2602@1921993
 1000   182625  -1.0415/1.3198/-5.6266@2189022  -1.6795e-05/0.35923/+1.3632@2101725  -0.023096/1.5597/+8.1804@2231011  +1.4609/1.6034/+5.6323@2189022
 1500   182625  -0.51803/0.94137/-4.5784@2392842  -0.00021888/0.34723/+1.3013@2305545  -0.036797/1.5495/+7.616@2439388  +1.1738/1.3042/+4.8292@2428471
 2000   182625  -0.74694/1.0929/-5.4571@2570349  -3.0029e-05/0.30968/+1.3467@2522152  -0.054207/1.5633/+7.7559@2586796  +1.273/1.4127/+5.4919@2570349
 2500   182626  -0.047961/0.92512/+4.7846@2813904  +0.00010625/0.24988/+1.1853@2662354  -0.067673/1.5618/+8.2074@2643208  +1.1369/1.2743/+5.0524@2813903

phase       API  Moon-only
  all   247371  +0.62476/4.3685/-24.774@1334268.215969  +0.0010951/2.8536/-15.402@1047297.203764
-2000    24737  +1.2131/5.7508/+24.303@995839.816088  -1.6963/4.6481/-15.402@1047297.203764
-1500    24737  -2.9951/5.593/-24.774@1334268.215969  +0.71067/3.6511/+11.993@1178582.473527
-1000    24737  +0.7849/4.632/-17.724@1357619.120217  -0.22988/2.8915/+10.246@1382402.384691
 -500    24738  +1.9466/4.5034/+18.929@1577917.416269  -2.3408/3.2114/-11.569@1644021.551042
    0    24737  -1.6711/3.8347/-18.421@1899726.972724  -1.5814/2.5683/-9.3099@1744263.011964
  500    24737  -0.53062/3.5928/-17.076@1922347.547246  +0.51294/1.8157/-8.8422@1921992.876767
 1000    24737  +2.9909/4.3964/+17.748@2142689.787847  +2.0512/2.5809/+8.5882@2189023.278082
 1500    24737  +1.5526/3.4585/+15.134@2334402.242389  +1.0198/1.8482/+7.6509@2428471.748569
 2000    24737  +1.5845/3.4529/-16.121@2458918.242289  +1.4701/2.1355/+7.4811@2538222.434493
 2500    24737  +1.3717/3.7315/-17.304@2814289.292083  +0.094618/1.8146/-6.9195@2813934.629212

sign        API
  all   802112  +0.001016/2.65/-14.963@1040079.567409
-2000    80211  -1.5687/4.3275/-14.963@1040079.567409
-1500    80211  +0.65652/3.4011/+11.724@1179383.512766
-1000    80211  -0.21265/2.6956/-10.214@1432763.148673
 -500    80212  -2.1646/2.9798/-11.222@1644020.961403
    0    80211  -1.4627/2.381/-9.5037@1744263.758719
  500    80211  +0.47389/1.6805/-8.2557@1921992.827
 1000    80211  +1.897/2.3856/+8.7007@2149891.813662
 1500    80212  +0.94354/1.7049/+7.3445@2392841.931643
 2000    80211  +1.3605/1.9709/+8.2825@2570348.089276
 2500    80211  +0.087346/1.6761/-7.5787@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.00016482/0.1115/+0.95155@1040079.310769  +0.23517/1.2301/+6.5072@994598.312929  +0.87365/1.4922/+7.1373@994598.312929
-2000   176440  +0.053199/0.17838/+0.95155@1040079.310769  +2.5165/2.8912/+6.5072@994598.312929  +3.1566/3.4638/+7.1373@994598.312929
-1500   176441  -0.024155/0.13987/+0.66742@1236764.510699  +0.19292/0.91106/+2.6381@1178309.202647  +0.8328/1.2208/+3.2599@1178309.202647
-1000   176441  +0.01108/0.11448/+0.59409@1537165.933626  -0.25878/0.88091/-2.1379@1397767.530714  +0.38073/0.92633/+2.3041@1423029.045138
 -500   176441  +0.085413/0.12565/+0.67216@1644021.334901  -0.074588/0.84521/-1.8348@1601587.41333  +0.56447/1.0165/+2.3936@1720572.568511
    0   176441  +0.057572/0.10284/+0.57425@1740956.837614  +0.083985/0.84821/+1.7819@1740983.733015  +0.72255/1.1136/+2.5988@1740983.733015
  500   176440  -0.016856/0.076333/-0.48059@2077840.817534  +0.10497/0.85696/+1.7919@1938026.145819  +0.7431/1.1316/+2.6267@1938026.145819
 1000   176441  -0.07193/0.10083/-0.49741@2181582.88622  +0.045096/0.85577/+1.7377@2210176.987068  +0.68291/1.0957/+2.5484@2264191.08347
 1500   176441  -0.03645/0.074197/+0.39644@2303869.843791  +0.013694/0.85758/+1.6887@2400470.936773  +0.65125/1.0788/+2.5104@2338888.567859
 2000   176441  -0.052308/0.083724/-0.39912@2552823.169237  -0.099283/0.86725/-1.853@2575288.028485  +0.53798/1.0174/+2.4153@2522790.075604
 2500   176440  -0.0039165/0.07038/+0.43734@2813904.202678  -0.17281/0.88179/-1.8934@2643209.054702  +0.46408/0.98368/+2.3094@2706362.465012
```

</details>

<details>
<summary>mean</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00056555/1.462/+9.3296@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -6.8625e-08/1.5752/+8.4946@1243547  +1.5218/1.7404/+9.6731@1040079
-2000   182625  +0.86127/2.3851/+9.3296@1040079  +2.7905e-05/0.50214/-1.7836@1047267  +0.070917/1.6134/+7.9188@1035170  +2.2599/2.5837/+9.6731@1040079
-1500   182625  -0.36049/1.8779/-6.9974@1177852  -0.0001491/0.40361/-1.3884@1340121  +0.052885/1.604/+8.4946@1243547  +1.8811/2.1034/+7.0524@1177852
-1000   182625  +0.11675/1.4859/+6.0654@1432763  +0.00038409/0.48497/-1.5778@1384980  +0.037381/1.5909/+8.4144@1421026  +1.6074/1.7805/+6.2772@1434194
 -500   182625  +1.1884/1.643/+7.2401@1644021  -0.00013207/0.51037/-1.4786@1575630  +0.022109/1.5713/+7.8359@1624846  +1.7341/1.9149/+7.2231@1644021
    0   182625  +0.80302/1.3123/+6.1461@1744264  -0.00014834/0.48411/-1.4714@1729260  +0.0066703/1.5675/+7.7187@1849712  +1.4659/1.6321/+6.1472@1744264
  500   182625  -0.26018/0.92965/+5.2786@1921993  +0.00011327/0.43062/-1.452@1969745  -0.0081906/1.569/+7.7316@2053532  +1.2031/1.3272/+5.3177@1921993
 1000   182625  -1.0415/1.3173/-5.5768@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -0.023096/1.5597/+8.1804@2231011  +1.4634/1.6035/+5.581@2189022
 1500   182625  -0.51803/0.94129/-4.5311@2392842  -0.00021612/0.37306/-1.3633@2319355  -0.036797/1.5495/+7.616@2439388  +1.1834/1.3112/+4.7757@2428471
 2000   182625  -0.74693/1.0897/-5.4134@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -0.054207/1.5633/+7.7559@2586796  +1.2814/1.4171/+5.4488@2570349
 2500   182626  -0.04796/0.92546/+4.8416@2813904  +0.00011093/0.25551/+1.2403@2662354  -0.067673/1.5618/+8.2074@2643208  +1.1387/1.2757/+5.0957@2813903

phase       API  Moon-only
  all   247371  +0.62495/4.3807/-24.7@1334268.215969  +0.0012437/2.8533/-15.492@1047297.203764
-2000    24737  +1.2133/5.7663/+24.374@995839.816088  -1.6961/4.6466/-15.492@1047297.203764
-1500    24737  -2.995/5.6043/-24.7@1334268.215969  +0.71082/3.6527/+12.074@1178582.473527
-1000    24737  +0.78507/4.6462/-17.814@1357619.120217  -0.22973/2.89/+10.323@1382402.384691
 -500    24738  +1.9467/4.5195/+18.84@1577917.416269  -2.3406/3.2097/-11.667@1644021.551042
    0    24737  -1.6709/3.8462/-18.512@1899726.972724  -1.5812/2.566/-9.3971@1744263.011964
  500    24737  -0.53006/3.6047/-17.167@1922347.547246  +0.51309/1.8209/-8.9343@1921992.876767
 1000    24737  +2.9911/4.4049/+17.826@2142689.787847  +2.0513/2.5797/+8.4997@2189023.278082
 1500    24737  +1.5527/3.4709/+15.053@2334402.242389  +1.0199/1.8507/+7.5556@2428471.748569
 2000    24737  +1.5847/3.4616/-16.217@2458918.242289  +1.4703/2.1326/+7.5553@2523988.714819
 2500    24737  +1.3718/3.7439/-17.39@2814289.292083  +0.094771/1.8156/-6.9982@2813934.629212

sign        API
  all   802112  +0.0010117/2.6497/-15.032@1040079.567409
-2000    80211  -1.5687/4.3262/-15.032@1040079.567409
-1500    80211  +0.65652/3.4025/+11.788@1179383.512766
-1000    80211  -0.21266/2.6942/-10.265@1432763.148673
 -500    80212  -2.1646/2.9787/-11.314@1644020.961403
    0    80211  -1.4627/2.3792/-9.5847@1744263.758719
  500    80211  +0.47389/1.6851/-8.3418@1921992.827
 1000    80211  +1.897/2.3841/+8.6508@2149891.813662
 1500    80212  +0.94354/1.707/+7.2697@2392841.931643
 2000    80211  +1.3605/1.9679/+8.2252@2570348.089276
 2500    80211  +0.087345/1.6769/-7.6673@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.00016455/0.11168/+0.95869@1040079.310769  +0.23517/1.2301/+6.5003@994598.312929  +0.87365/1.4923/+7.1304@994598.312929
-2000   176440  +0.0532/0.17856/+0.95869@1040079.310769  +2.5165/2.8912/+6.5003@994598.312929  +3.1566/3.4638/+7.1304@994598.312929
-1500   176441  -0.024161/0.13993/+0.6731@1236764.510699  +0.19291/0.91108/+2.6322@1178309.202647  +0.8328/1.2209/+3.254@1178309.202647
-1000   176441  +0.01108/0.11448/+0.60318@1537165.933626  -0.25878/0.8809/-2.1381@1397767.530714  +0.38073/0.92639/+2.3026@1423029.045138
 -500   176441  +0.085412/0.12582/+0.67697@1644021.334901  -0.074589/0.84523/-1.8346@1601587.41333  +0.56447/1.0165/+2.3978@1720572.568511
    0   176441  +0.057578/0.10296/+0.5839@1740956.837614  +0.083991/0.84822/+1.7916@1740983.733015  +0.72256/1.1137/+2.6085@1740983.733015
  500   176440  -0.016854/0.076475/-0.47416@2077840.817534  +0.10497/0.85697/+1.8003@1938026.145819  +0.74311/1.1317/+2.6351@1938026.145819
 1000   176441  -0.071924/0.10089/-0.48852@2181582.88622  +0.045103/0.85577/+1.7422@2210176.987068  +0.68292/1.0957/+2.5561@2264191.08347
 1500   176441  -0.036454/0.075005/+0.40319@2303869.843791  +0.01369/0.85765/+1.6933@2400470.936773  +0.65125/1.079/+2.5169@2338888.567859
 2000   176441  -0.052308/0.084244/-0.39762@2552823.169237  -0.099283/0.86729/-1.8477@2575288.028485  +0.53798/1.0175/+2.4241@2522790.075604
 2500   176440  -0.0039239/0.070552/+0.44456@2813904.202678  -0.17282/0.8818/-1.8875@2643209.054702  +0.46407/0.98375/+2.3146@2706362.465012
```

</details>

<details>
<summary>nut5</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42336/1.5033/+9.1857@1029800  -5.8543e-06/0.42266/-1.7836@1047267  -10.472/10.59/-17.409@1146163  +5.821/5.8827/+11.559@1029799
-2000   182625  +1.2831/2.515/+9.1857@1029800  +2.7905e-05/0.50214/-1.7836@1047267  -10.401/10.525/-17.409@1146163  +6.1165/6.1952/+11.559@1029799
-1500   182625  +0.060778/1.8043/+6.8333@1342163  -0.0001491/0.40361/-1.3884@1340121  -10.419/10.542/-17.114@1316618  +5.8793/5.9427/+10.377@1336813
-1000   182625  +0.53989/1.5464/+6.3532@1432763  +0.00038409/0.48497/-1.5778@1384980  -10.434/10.555/-17.024@1427412  +5.8215/5.8824/+10.656@1427413
 -500   182625  +1.6134/1.9622/+7.4648@1644021  -0.00013207/0.51037/-1.4786@1575630  -10.45/10.567/-16.701@1665818  +5.9544/6.0124/+10.242@1553420
    0   182625  +1.2285/1.604/+6.7408@1744264  -0.00014834/0.48411/-1.4714@1729260  -10.465/10.582/-17.001@1808741  +5.8524/5.9102/+10.237@1730928
  500   182625  +0.16476/0.90471/+5.6927@1921993  +0.00011327/0.43062/-1.452@1969745  -10.48/10.597/-16.676@2025347  +5.7052/5.7633/+9.9118@2025348
 1000   182625  -0.61708/1.015/-5.1825@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -10.495/10.61/-16.667@2229168  +5.7266/5.7836/+9.8477@2118373
 1500   182625  -0.09363/0.79145/+4.7634@2445747  -0.00021612/0.37306/-1.3633@2319355  -10.509/10.622/-16.83@2406646  +5.6991/5.7553/+9.7602@2406647
 2000   182625  -0.32244/0.85651/-4.9937@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -10.526/10.641/-16.575@2562504  +5.7147/5.7708/+9.815@2538800
 2500   182626  +0.37625/0.9973/+5.2069@2813904  +0.00011093/0.25551/+1.2403@2662354  -10.539/10.654/-16.425@2804626  +5.7399/5.7959/+9.8433@2813903

phase       API  Moon-only
  all   247371  -0.20959/4.3619/-26.063@1334268.215969  -0.83347/2.9365/-15.491@1029800.2092
-2000    24737  +0.38321/5.7627/+21.436@995839.816088  -2.5267/4.9085/-15.491@1029800.2092
-1500    24737  -3.8246/6.1498/-26.063@1334268.215969  -0.11866/3.5044/-10.656@1236735.874488
-1000    24737  -0.047969/4.6123/-18.56@1357619.120217  -1.0629/3.0134/-9.9128@1537164.839116
 -500    24738  +1.1099/4.2325/+18.472@1577917.416269  -3.1775/3.845/-12.045@1644021.551042
    0    24737  -2.5083/4.2717/-19.466@1899726.972724  -2.4191/3.1464/-10.401@1744263.011964
  500    24737  -1.3668/3.8054/-17.802@1922347.547246  -0.32364/1.7648/-9.6338@1921992.876767
 1000    24737  +2.1549/3.874/+16.907@2142689.787847  +1.2156/1.9826/+7.8342@2189023.278082
 1500    24737  +0.71735/3.169/+14.318@2334402.242389  +0.18429/1.5518/-7.6121@2445747.529144
 2000    24737  +0.74922/3.1559/-16.929@2458918.242289  +0.63446/1.6755/-7.1998@2458918.242289
 2500    24737  +0.53706/3.5081/-17.987@2814289.292083  -0.74052/1.9566/-7.6642@2804839.453803

sign        API
  all   802112  -0.77114/2.7258/-14.688@1043002.760144
-2000    80211  -2.337/4.5655/-14.688@1043002.760144
-1500    80211  -0.1108/3.2658/-11.388@1342162.626161
-1000    80211  -0.98338/2.8064/-10.746@1432763.148673
 -500    80212  -2.9388/3.5638/-11.665@1644020.961403
    0    80211  -2.2377/2.9145/-10.526@1744263.758719
  500    80211  -0.30013/1.6341/-8.9952@1921992.827
 1000    80211  +1.124/1.8316/+7.9308@2149891.813662
 1500    80212  +0.17052/1.4299/-7.0916@2303868.917071
 2000    80211  +0.58729/1.5433/+7.5332@2570348.089276
 2500    80211  -0.68533/1.8077/-8.2413@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.036576/0.11636/+0.93179@1040079.310769  +0.27158/1.2375/+6.5729@994598.312929  +0.91006/1.5137/+7.2031@994598.312929
-2000   176440  +0.089083/0.19052/+0.93179@1040079.310769  +2.5524/2.9225/+6.5729@994598.312929  +3.1925/3.4963/+7.2031@994598.312929
-1500   176441  +0.011833/0.13519/+0.67574@1346871.02387  +0.2289/0.91948/+2.7012@1178309.202647  +0.86879/1.2454/+3.323@1178309.202647
-1000   176441  +0.047306/0.12097/+0.6317@1537165.933626  -0.22255/0.87087/-2.0868@1397767.530714  +0.41696/0.94148/+2.3601@1423029.045138
 -500   176441  +0.12188/0.15337/+0.70863@1644021.334901  -0.038124/0.84305/-1.7823@1601587.41333  +0.60094/1.0373/+2.4248@1720572.568511
    0   176441  +0.094145/0.12786/+0.61762@1740956.837614  +0.12056/0.85287/+1.8244@1740983.733015  +0.75912/1.1379/+2.6413@1740983.733015
  500   176440  +0.019736/0.076214/+0.50844@1921993.305276  +0.14156/0.86217/+1.8387@1999391.157615  +0.7797/1.1561/+2.6705@1938026.145819
 1000   176441  -0.035337/0.076392/-0.44242@2181582.88622  +0.08169/0.85827/+1.7825@2210176.987068  +0.71951/1.1189/+2.5976@2264191.08347
 1500   176441  +0.00016075/0.064628/+0.44949@2303869.843791  +0.050305/0.85895/+1.7311@2400470.936773  +0.68786/1.1016/+2.5591@2338888.567859
 2000   176441  -0.015696/0.066212/+0.39228@2623254.1434  -0.062671/0.86373/-1.8072@2575288.028485  +0.57459/1.0374/+2.4669@2522790.075604
 2500   176440  +0.03265/0.078175/+0.48968@2813904.202678  -0.13624/0.87539/-1.8457@2643209.054702  +0.50065/1.0017/+2.3516@2706362.465012
```

</details>

<details>
<summary>nutB</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42486/1.5216/+9.7347@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -10.472/10.59/-17.409@1146163  +5.8253/5.8874/+11.335@1039691
-2000   182625  +1.2889/2.569/+9.7347@1040079  +2.7905e-05/0.50214/-1.7836@1047267  -10.401/10.525/-17.409@1146163  +6.137/6.2172/+11.335@1039691
-1500   182625  +0.067234/1.8425/+7.2219@1236764  -0.0001491/0.40361/-1.3884@1340121  -10.419/10.542/-17.114@1316618  +5.8905/5.9544/+10.264@1236764
-1000   182625  +0.54426/1.577/+6.576@1432763  +0.00038409/0.48497/-1.5778@1384980  -10.434/10.555/-17.024@1427412  +5.8295/5.8905/+10.86@1427413
 -500   182625  +1.6154/1.973/+7.7229@1644021  -0.00013207/0.51037/-1.4786@1575630  -10.45/10.567/-16.701@1665818  +5.9578/6.0159/+10.321@1644020
    0   182625  +1.2293/1.6084/+6.5267@1744264  -0.00014834/0.48411/-1.4714@1729260  -10.465/10.582/-17.001@1808741  +5.8535/5.9114/+10.184@1808741
  500   182625  +0.16526/0.90683/+5.7385@1921993  +0.00011327/0.43062/-1.452@1969745  -10.48/10.597/-16.676@2025347  +5.7055/5.7636/+9.9401@2025348
 1000   182625  -0.61702/1.015/-5.2128@2189022  -1.2832e-05/0.3691/+1.4256@2101725  -10.495/10.61/-16.667@2229168  +5.7266/5.7836/+9.8542@2118373
 1500   182625  -0.094507/0.79027/+4.7765@2445747  -0.00021612/0.37306/-1.3633@2319355  -10.509/10.622/-16.83@2406646  +5.6989/5.7551/+9.7608@2406647
 2000   182625  -0.32429/0.85435/-5.0457@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -10.526/10.641/-16.575@2562504  +5.7144/5.7705/+9.8301@2538800
 2500   182626  +0.37399/0.99295/+5.3064@2813904  +0.00011093/0.25551/+1.2403@2662354  -10.539/10.654/-16.425@2804626  +5.7391/5.7951/+9.8591@2813903

phase       API  Moon-only
  all   247371  -0.2126/4.3128/-25.698@1334268.215969  -0.83643/2.9704/-16.108@1047297.203764
-2000    24737  +0.37135/5.6085/+23.365@995839.816088  -2.5382/5.0141/-16.108@1047297.203764
-1500    24737  -3.8373/6.0706/-25.698@1334268.215969  -0.13139/3.5782/-11.688@1236735.874488
-1000    24737  -0.056528/4.5531/-18.501@1357619.120217  -1.0715/3.0719/-10.269@1537164.839116
 -500    24738  +1.106/4.1938/+18.019@1577917.416269  -3.1814/3.8643/-12.523@1644021.551042
    0    24737  -2.5099/4.2568/-19.125@1899726.972724  -2.4206/3.1527/-9.9741@1744263.011964
  500    24737  -1.3678/3.7933/-17.917@1922347.547246  -0.32461/1.7646/-9.7081@1921992.876767
 1000    24737  +2.1548/3.8639/+16.77@2142689.787847  +1.2155/1.9789/+7.9262@2189023.278082
 1500    24737  +0.71908/3.1546/+14.404@2334402.242389  +0.18601/1.5449/-7.666@2445747.529144
 2000    24737  +0.75263/3.136/-16.873@2458918.242289  +0.63811/1.667/-7.144@2458918.242289
 2500    24737  +0.54153/3.4863/-18.096@2814289.292083  -0.73604/1.9451/-7.858@2813521.103739

sign        API
  all   802112  -0.77387/2.7594/-15.688@1040079.567409
-2000    80211  -2.3476/4.6645/-15.688@1040079.567409
-1500    80211  -0.12255/3.3358/-10.809@1236735.955316
-1000    80211  -0.99134/2.8627/-11.12@1432763.148673
 -500    80212  -2.9424/3.5836/-12.065@1644020.961403
    0    80211  -2.2391/2.9225/-10.173@1744263.758719
  500    80211  -0.30103/1.6376/-9.0633@1921992.827
 1000    80211  +1.1239/1.8312/+8.0122@2149891.813662
 1500    80212  +0.17212/1.4275/-7.1903@2303868.917071
 2000    80211  +0.59066/1.5392/+7.6147@2570348.089276
 2500    80211  -0.68121/1.7997/-8.3837@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.036861/0.11794/+1.0058@1040079.310769  +0.27186/1.2378/+6.5496@994598.312929  +0.91035/1.5144/+7.1797@994598.312929
-2000   176440  +0.090072/0.19537/+1.0058@1040079.310769  +2.5533/2.9237/+6.5496@994598.312929  +3.1935/3.4978/+7.1797@994598.312929
-1500   176441  +0.012713/0.1381/+0.72874@1236764.510699  +0.22978/0.9197/+2.6733@1178309.202647  +0.86967/1.2466/+3.295@1178309.202647
-1000   176441  +0.047933/0.12339/+0.65477@1537165.933626  -0.22193/0.87086/-2.1053@1397767.530714  +0.41759/0.94246/+2.341@1423029.045138
 -500   176441  +0.12222/0.15453/+0.73575@1644021.334901  -0.037777/0.84311/-1.7993@1601587.41333  +0.60128/1.0379/+2.4515@1720572.568511
    0   176441  +0.094333/0.12839/+0.63178@1740956.837614  +0.12075/0.85295/+1.8311@1740983.733015  +0.75931/1.1383/+2.648@1740983.733015
  500   176440  +0.019837/0.07642/+0.5131@1921993.305276  +0.14166/0.86235/+1.8469@1999391.157615  +0.7798/1.1564/+2.6761@1938026.145819
 1000   176441  -0.035306/0.076356/-0.44445@2181582.88622  +0.08172/0.85837/+1.7723@2210176.987068  +0.71954/1.119/+2.5996@2264191.08347
 1500   176441  +0.00010456/0.064529/+0.45376@2303869.843791  +0.050249/0.85905/+1.7344@2311893.459975  +0.68781/1.1016/+2.5489@2338888.567859
 2000   176441  -0.015819/0.066052/+0.39505@2623254.1434  -0.062794/0.86386/-1.7948@2575288.028485  +0.57447/1.0375/+2.4672@2522790.075604
 2500   176440  +0.032519/0.077894/+0.50045@2813904.202678  -0.13637/0.87552/-1.8315@2643209.054702  +0.50052/1.0018/+2.3623@2706362.465012
```

</details>

<details>
<summary>sec</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00056607/1.2364/+7.8368@1040079  -5.8543e-06/0.42266/-1.7836@1047267  -6.8606e-08/1.5746/+8.4395@1243547  +1.3558/1.5563/+8.2346@1040079
-2000   182625  +0.079016/2.1164/+7.8368@1040079  +2.7905e-05/0.50214/-1.7836@1047267  +0.0023271/1.6119/+7.8464@1035170  +2.0843/2.3386/+8.2346@1040079
-1500   182625  +0.14718/1.8289/+7.4218@1236764  -0.0001491/0.40361/-1.3884@1340121  -0.0004626/1.6032/+8.4395@1243547  +1.8507/2.0595/+7.5203@1236764
-1000   182625  -0.2883/1.4379/-6.2417@1484261  +0.00038409/0.48497/-1.5778@1384980  -0.00072441/1.5904/+8.3741@1421026  +1.569/1.7406/+6.2821@1484261
 -500   182625  +0.063101/1.1234/-6.1248@1591116  -0.00013207/0.51037/-1.4786@1575630  -0.0007539/1.5712/+7.8126@1624846  +1.3551/1.4949/+6.1401@1591116
    0   182625  -0.05142/0.94502/-5.2424@1768594  -0.00014834/0.48411/-1.4714@1729260  -0.00095081/1.5675/+7.7142@1849712  +1.2313/1.3557/+5.2821@1834670
  500   182625  +0.053145/0.83016/+5.0686@1921993  +0.00011327/0.43062/-1.452@1969745  -0.00056953/1.5689/+7.7441@2053532  +1.1406/1.2599/+5.1106@1921993
 1000   182625  -0.032277/0.80089/+4.8758@2112642  -1.2832e-05/0.3691/+1.4256@2101725  -0.00023221/1.5595/+8.2077@2231011  +1.0962/1.2175/+4.8778@2112642
 1500   182625  +0.064672/0.78205/+4.8225@2303869  -0.00021612/0.37306/-1.3633@2319355  +0.0013081/1.5491/+7.6607@2439388  +1.0819/1.2026/+5.0108@2303870
 2000   182625  -0.066712/0.80376/-4.6221@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -0.00085921/1.5624/+7.8129@2586796  +1.0869/1.212/+4.939@2623254
 2500   182626  +0.025943/0.80707/+4.6445@2636425  +0.00011093/0.25551/+1.2403@2662354  +0.00091676/1.5603/+8.2692@2643208  +1.0625/1.1929/+4.9339@2636425

phase       API  Moon-only
  all   247371  +0.62492/4.5963/+27.435@995839.816088  +0.0012481/2.4054/-13.104@1047297.203764
-2000    24737  +2.7536/6.7573/+27.435@995839.816088  -0.15584/4.1144/-13.104@1047297.203764
-1500    24737  -3.9947/6.1809/-25.364@1334268.215969  -0.28878/3.5529/-12.047@1236735.874488
-1000    24737  +1.5824/5.0192/+19.298@1492072.092156  +0.56779/2.7914/+10.802@1484260.689737
 -500    24738  +4.1628/5.8645/+20.787@1592010.410096  -0.12488/2.1783/-9.6803@1644021.551042
    0    24737  +0.010673/3.6361/-17.883@1899726.972724  +0.10115/1.8365/-7.7515@1834671.019269
  500    24737  -1.1469/3.526/-16.816@1922347.547246  -0.1039/1.6175/-8.5794@1921992.876767
 1000    24737  +1.0037/3.3509/+15.505@2142689.787847  +0.064148/1.5667/-7.8693@2112642.359301
 1500    24737  +0.4057/3.0758/+13.973@2334402.242389  -0.1274/1.5334/-7.618@2445747.529144
 2000    24737  +0.24559/3.0434/-16.958@2458918.242289  +0.13092/1.5757/-7.229@2458918.242289
 2500    24737  +1.2263/3.4934/-16.331@2814289.292083  -0.050736/1.5791/-6.826@2662354.373667

sign        API
  all   802112  +0.0010097/2.2374/-12.616@1040079.567409
-2000    80211  -0.14392/3.8371/-12.616@1040079.567409
-1500    80211  -0.26816/3.3114/-11.135@1236735.955316
-1000    80211  +0.52513/2.6035/+9.947@1382403.050171
 -500    80212  -0.11494/2.0296/+9.51@1591115.182308
    0    80211  +0.093638/1.7066/+8.4374@1768593.914416
  500    80211  -0.09683/1.4979/-8.0103@1921992.827
 1000    80211  +0.058778/1.4461/-7.0298@2255097.735976
 1500    80212  -0.11781/1.4125/-7.6236@2303868.917071
 2000    80211  +0.1215/1.4502/+6.9979@2498268.606414
 2500    80211  -0.047271/1.4582/-7.3991@2636425.12173

rise        shared  true axes  WGS84
  all  1764407  +0.00016356/0.096018/+0.81593@1040079.310769  +0.23517/1.2171/+6.4046@994599.340916  +0.87365/1.4816/+7.0306@994598.312929
-2000   176440  -0.00073796/0.1585/+0.81593@1040079.310769  +2.4625/2.827/+6.4046@994599.340916  +3.1027/3.4002/+7.0306@994598.312929
-1500   176441  +0.01091/0.13662/+0.73351@1236764.510699  +0.22798/0.92041/+2.6627@1178309.202647  +0.86787/1.2462/+3.2844@1178309.202647
-1000   176441  -0.016846/0.11133/-0.55653@1480729.956797  -0.28671/0.88899/-2.1448@1397767.530714  +0.35281/0.91458/+2.2839@1423029.045138
 -500   176441  +0.0077687/0.091171/+0.56027@1644021.334901  -0.15223/0.85502/-1.9099@1601587.41333  +0.48683/0.97458/+2.313@1720572.568511
    0   176441  -0.0013606/0.079194/+0.50174@1834670.232978  +0.025052/0.84437/+1.6944@1740983.733015  +0.66362/1.076/+2.5113@1740983.733015
  500   176440  +0.0047619/0.069878/+0.47571@2038490.174786  +0.12659/0.8592/+1.8289@1999391.157615  +0.76472/1.1456/+2.6426@1999391.157615
 1000   176441  -0.0023131/0.06569/+0.4476@2112642.21941  +0.11471/0.86188/+1.8235@2210176.987068  +0.75253/1.1405/+2.6245@2264191.08347
 1500   176441  +0.003738/0.064339/+0.47269@2303869.843791  +0.053882/0.8594/+1.7366@2332358.437058  +0.69144/1.104/+2.5642@2338888.567859
 2000   176441  -0.0054111/0.064785/+0.42765@2623254.1434  -0.052386/0.86286/-1.787@2575288.028485  +0.58488/1.0431/+2.4719@2522790.075604
 2500   176440  +0.0011259/0.06239/+0.46239@2636425.188442  -0.16777/0.88125/-1.9244@2779079.063999  +0.46912/0.98655/+2.3392@2706362.465012
```

</details>

<details>
<summary>long</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00056563/0.87892/-5.8349@1170688  -5.8543e-06/0.42266/-1.7836@1047267  -6.8606e-08/1.5746/+8.4395@1243547  +1.1626/1.2919/+5.9173@1047297
-2000   182625  -0.0089599/1.1177/-5.8349@1170688  +2.7905e-05/0.50214/-1.7836@1047267  +0.0023271/1.6119/+7.8464@1035170  +1.3538/1.5007/+5.9173@1047297
-1500   182625  +0.0029078/1.0078/+5.1194@1236764  -0.0001491/0.40361/-1.3884@1340121  -0.0004626/1.6032/+8.4395@1243547  +1.249/1.3862/+5.423@1324637
-1000   182625  +0.0047002/0.92963/+4.954@1502144  +0.00038409/0.48497/-1.5778@1384980  -0.00072441/1.5904/+8.3741@1421026  +1.2278/1.3532/+5.184@1421024
 -500   182625  -0.0022418/0.8849/+5.2385@1657192  -0.00013207/0.51037/-1.4786@1575630  -0.0007539/1.5712/+7.8126@1624846  +1.208/1.3258/+5.3899@1657192
    0   182625  -0.0029663/0.83256/+4.947@1834670  -0.00014834/0.48411/-1.4714@1729260  -0.00095081/1.5675/+7.7142@1849712  +1.1638/1.2802/+4.9977@1834670
  500   182625  -0.0017731/0.81296/+4.937@1921993  +0.00011327/0.43062/-1.452@1969745  -0.00056953/1.5689/+7.7441@2053532  +1.1301/1.2486/+4.981@1921993
 1000   182625  +0.0023016/0.79345/+4.9029@2112642  -1.2832e-05/0.3691/+1.4256@2101725  -0.00023221/1.5595/+8.2077@2231011  +1.0923/1.2126/+4.9047@2112642
 1500   182625  +0.0017045/0.77476/+4.8222@2445747  -0.00021612/0.37306/-1.3633@2319355  +0.0013081/1.5491/+7.6607@2439388  +1.0776/1.1979/+4.9348@2303870
 2000   182625  -0.00045614/0.78932/-4.6522@2570349  -3.6271e-05/0.33941/+1.4014@2522152  -0.00085921/1.5624/+7.8129@2586796  +1.0786/1.2025/+4.8339@2623254
 2500   182626  -0.00087321/0.77848/+4.462@2636425  +0.00011093/0.25551/+1.2403@2662354  +0.00091676/1.5603/+8.2692@2643208  +1.0448/1.1738/+4.7638@2636425

phase       API  Moon-only
  all   247371  +0.62498/4.3161/+23.475@1059958.134707  +0.0012427/1.6975/-9.6201@1047297.203764
-2000    24737  +2.9266/6.0068/+23.475@1059958.134707  +0.017373/2.1192/-9.6201@1047297.203764
-1500    24737  -3.7098/5.4216/-20.845@1334268.215969  -0.0047594/1.9219/-8.1942@1236735.874488
-1000    24737  +1.0056/4.3959/-17.278@1357619.120217  -0.0091617/1.7784/+7.898@1484260.689737
 -500    24738  +4.2908/5.7073/+18.903@1624553.2767  +0.0038456/1.706/-8.4148@1657192.245637
    0    24737  -0.084236/3.8238/-18.477@1899726.972724  +0.0057068/1.6148/-7.5633@1847841.730329
  500    24737  -1.0388/3.5125/-16.584@1922347.547246  +0.0042417/1.5847/-8.357@1921992.876767
 1000    24737  +0.93561/3.3191/+15.546@2142689.787847  -0.003931/1.5532/-7.9148@2112642.359301
 1500    24737  +0.52966/3.1035/+14.303@2334402.242389  -0.0034198/1.5195/-7.7106@2445747.529144
 2000    24737  +0.11515/3.0493/-17.083@2458918.242289  +0.00046602/1.5495/-7.3546@2458918.242289
 2500    24737  +1.2791/3.465/-15.628@2814289.292083  +0.0020662/1.5221/-6.6376@2759347.204251

sign        API
  all   802112  +0.0010126/1.5872/+9.3462@1170688.39804
-2000    80211  +0.016339/2.019/+9.3462@1170688.39804
-1500    80211  -0.0053544/1.8218/-7.7932@1324665.453554
-1000    80211  -0.0085737/1.6778/-7.9507@1502144.169817
 -500    80212  +0.0040842/1.5966/+8.1182@1551986.301833
    0    80211  +0.0053707/1.5027/+7.9057@1768593.914416
  500    80211  +0.0032016/1.4676/-7.8025@1921992.827
 1000    80211  -0.0042036/1.4335/-6.8695@2255097.735976
 1500    80212  -0.0031235/1.3997/-7.4961@2303868.917071
 2000    80211  +0.00081787/1.4256/+6.9702@2570348.089276
 2500    80211  +0.0015684/1.4053/-7.1124@2636425.12173

rise        shared  true axes  WGS84
  all  1764407  +0.0001643/0.072244/+0.59973@1047296.757958  +0.23517/1.2155/+6.5466@994598.312929  +0.87365/1.4802/+7.1768@994598.312929
-2000   176440  -0.0068093/0.089708/+0.59973@1047296.757958  +2.4565/2.8211/+6.5466@994598.312929  +3.0966/3.3941/+7.1768@994598.312929
-1500   176441  +0.0009629/0.079396/+0.5314@1346871.02387  +0.21803/0.92686/+2.8068@1178309.202647  +0.85792/1.2458/+3.4285@1178309.202647
-1000   176441  +0.0033732/0.077616/+0.46869@1421023.033965  -0.26649/0.87959/-2.0706@1397767.530714  +0.37303/0.91973/+2.2155@1423029.045138
 -500   176441  +0.0032538/0.076182/+0.48918@1657191.314568  -0.15675/0.85425/-1.8835@1601587.41333  +0.48231/0.97091/+2.2746@1674687.904487
    0   176441  +0.0019914/0.072142/+0.47475@1834670.232978  +0.028404/0.84465/+1.6934@1863520.167203  +0.66697/1.0782/+2.5121@1863520.167203
  500   176440  +0.0009728/0.068864/+0.44932@2038490.174786  +0.1228/0.85864/+1.8323@1999391.157615  +0.76093/1.143/+2.6459@1999391.157615
 1000   176441  +7.393e-05/0.065201/+0.45024@2112642.21941  +0.1171/0.86226/+1.831@2210176.987068  +0.75492/1.1421/+2.6171@2264191.08347
 1500   176441  -0.00060821/0.063858/+0.46526@2303869.843791  +0.049536/0.85901/+1.728@2311893.459975  +0.68709/1.1012/+2.5484@2338888.567859
 2000   176441  -0.00083833/0.063846/+0.41551@2623254.1434  -0.047813/0.86267/-1.7894@2575288.028485  +0.58945/1.0457/+2.4883@2522790.075604
 2500   176440  -0.0007293/0.060501/+0.44475@2636425.188442  -0.16962/0.88115/-1.9058@2779080.109306  +0.46727/0.98525/+2.3321@2706362.465012
```

</details>

<details>
<summary>tilt</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.5222/+9.7541@1040079  -5.463e-06/0.20935/+1.2368@1146549  -10.472/10.59/-17.409@1146163  +5.8136/5.8761/+11.467@1039691
-2000   182625  +1.2858/2.569/+9.7541@1040079  +4.1778e-05/0.24025/+1.2368@1146549  -10.401/10.525/-17.409@1146163  +6.1209/6.2016/+11.467@1039691
-1500   182625  +0.063999/1.8441/+7.1923@1236764  -0.00017105/0.23119/+1.1298@1336844  -10.419/10.542/-17.114@1316618  +5.8812/5.9457/+10.289@1336813
-1000   182625  +0.54123/1.5771/+6.4898@1432763  +0.00039821/0.21662/-1.028@1371809  -10.434/10.555/-17.024@1427412  +5.8128/5.8745/+10.854@1427413
 -500   182625  +1.6129/1.9719/+7.6646@1644021  -0.00011595/0.20691/+1.1565@1540664  -10.45/10.567/-16.701@1665818  +5.9387/5.9974/+10.326@1644020
    0   182625  +1.2275/1.6075/+6.5706@1744264  -0.00016433/0.20408/+1.1841@1744484  -10.465/10.582/-17.001@1808741  +5.8364/5.8948/+10.19@1730928
  500   182625  +0.1643/0.9075/+5.7031@1921993  +0.00010879/0.20138/+0.96669@2008045  -10.48/10.597/-16.676@2025347  +5.6926/5.7512/+9.9275@2025348
 1000   182625  -0.61701/1.0155/-5.1523@2189022  -4.3646e-06/0.19734/+1.0982@2254713  -10.495/10.61/-16.667@2229168  +5.7179/5.7753/+9.8463@2118373
 1500   182625  -0.093543/0.79146/+4.7634@2445747  -0.00022367/0.19664/-1.0022@2351044  -10.509/10.622/-16.83@2406646  +5.6901/5.7466/+9.7467@2355175
 2000   182625  -0.32245/0.8565/-4.989@2570349  -3.7737e-05/0.19682/+1.0294@2522152  -10.526/10.641/-16.575@2562504  +5.7078/5.7642/+9.8172@2538800
 2500   182626  +0.37653/0.99797/+5.2661@2813904  +0.0001137/0.19705/+1.0472@2675140  -10.539/10.654/-16.425@2804626  +5.7376/5.7937/+9.8734@2813903

phase       API  Moon-only
  all   247371  -0.2107/4.3252/-25.629@1334268.215969  -0.83458/2.9734/-16.209@1047297.203764
-2000    24737  +0.37758/5.6292/+23.441@995839.816088  -2.532/5.0142/-16.209@1047297.203764
-1500    24737  -3.8309/6.0786/-25.629@1334268.215969  -0.125/3.5829/-11.663@1236735.874488
-1000    24737  -0.050563/4.561/-18.53@1357619.120217  -1.0655/3.0735/-10.277@1537164.839116
 -500    24738  +1.111/4.2054/+18.125@1577917.416269  -3.1764/3.8635/-12.378@1644021.551042
    0    24737  -2.5061/4.2625/-19.229@1899726.972724  -2.417/3.153/-10.115@1744263.011964
  500    24737  -1.3659/3.8025/-17.886@1922347.547246  -0.32273/1.77/-9.6516@1921992.876767
 1000    24737  +2.1548/3.874/+16.889@2142689.787847  +1.2155/1.9835/+7.7832@2189023.278082
 1500    24737  +0.71718/3.1688/+14.327@2334402.242389  +0.18411/1.5519/-7.6122@2445747.529144
 2000    24737  +0.74924/3.1559/-16.929@2458918.242289  +0.63448/1.6755/-7.1998@2458918.242289
 2500    24737  +0.53652/3.5083/-18.088@2814289.292083  -0.74106/1.958/-7.7307@2813934.629212

sign        API
  all   802112  -0.77216/2.7604/-15.719@1040079.567409
-2000    80211  -2.3419/4.6641/-15.719@1040079.567409
-1500    80211  -0.11666/3.3389/+10.939@1179383.512766
-1000    80211  -0.98583/2.8627/-10.975@1432763.148673
 -500    80212  -2.9378/3.5814/-11.978@1644020.961403
    0    80211  -2.2358/2.9208/-10.257@1744263.758719
  500    80211  -0.29929/1.6391/-9.0118@1921992.827
 1000    80211  +1.1238/1.8324/+7.9421@2149891.813662
 1500    80212  +0.17036/1.4299/-7.1061@2303868.917071
 2000    80211  +0.58731/1.5433/+7.5254@2570348.089276
 2500    80211  -0.68583/1.8089/-8.3343@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.03651/0.11426/+0.97202@1040079.310769  +0.27151/1.2431/+6.5807@994599.340916  +0.91/1.5185/+7.2037@994598.312929
-2000   176440  +0.09646/0.19208/+0.97202@1040079.310769  +2.5597/2.9329/+6.5807@994599.340916  +3.1999/3.5066/+7.2037@994598.312929
-1500   176441  +0.012071/0.13578/+0.70085@1236764.510699  +0.22914/0.92959/+2.7168@1178309.202647  +0.86903/1.2535/+3.3385@1178309.202647
-1000   176441  +0.044557/0.11834/+0.62491@1434194.067822  -0.2253/0.87954/-2.1653@1397767.530714  +0.41421/0.94826/+2.3949@1423029.045138
 -500   176441  +0.11874/0.15001/+0.71613@1644021.334901  -0.041265/0.84885/-1.8596@1601587.41333  +0.59779/1.0405/+2.4296@1674687.904487
    0   176441  +0.091804/0.12336/+0.59898@1740985.850733  +0.11822/0.85594/+1.7886@1740983.733015  +0.75678/1.1391/+2.6055@1740983.733015
  500   176440  +0.018529/0.069781/+0.51145@1921993.305276  +0.14036/0.86452/+1.8042@1999391.157615  +0.77849/1.1572/+2.6327@1938026.145819
 1000   176441  -0.035526/0.072029/-0.42587@2181582.88622  +0.0815/0.86106/+1.7415@2210176.987068  +0.71932/1.1209/+2.5661@2264191.08347
 1500   176441  +0.00057499/0.059609/+0.44313@2303869.843791  +0.050719/0.86239/+1.6982@2311893.459975  +0.68828/1.1044/+2.5287@2338888.567859
 2000   176441  -0.015151/0.062663/+0.40126@2623254.1434  -0.062126/0.86786/-1.8373@2575288.028485  +0.57514/1.0411/+2.4382@2522790.075604
 2500   176440  +0.033049/0.077264/+0.5195@2813904.202678  -0.13584/0.88017/-1.8709@2643209.054702  +0.50105/1.0062/+2.3662@2706362.465012
```

</details>

<details>
<summary>slow</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00056563/0.87892/-5.8349@1170688  -5.463e-06/0.20935/+1.2368@1146549  -6.8606e-08/1.5746/+8.4395@1243547  +1.094/1.2386/+5.9428@1170688
-2000   182625  -0.0089599/1.1177/-5.8349@1170688  +4.1778e-05/0.24025/+1.2368@1146549  +0.0023271/1.6119/+7.8464@1035170  +1.2698/1.4344/+5.9428@1170688
-1500   182625  +0.0029078/1.0078/+5.1194@1236764  -0.00017105/0.23119/+1.1298@1336844  -0.0004626/1.6032/+8.4395@1243547  +1.1949/1.3462/+5.4358@1324637
-1000   182625  +0.0047002/0.92963/+4.954@1502144  +0.00039821/0.21662/-1.028@1371809  -0.00072441/1.5904/+8.3741@1421026  +1.1347/1.2817/+5.1718@1421024
 -500   182625  -0.0022418/0.8849/+5.2385@1657192  -0.00011595/0.20691/+1.1565@1540664  -0.0007539/1.5712/+7.8126@1624846  +1.0993/1.241/+5.386@1657192
    0   182625  -0.0029663/0.83256/+4.947@1834670  -0.00016433/0.20408/+1.1841@1744484  -0.00095081/1.5675/+7.7142@1849712  +1.0638/1.2025/+5.0004@1834670
  500   182625  -0.0017731/0.81296/+4.937@1921993  +0.00010879/0.20138/+0.96669@2008045  -0.00056953/1.5689/+7.7441@2053532  +1.0522/1.1892/+4.9799@1921993
 1000   182625  +0.0023016/0.79345/+4.9029@2112642  -4.3646e-06/0.19734/+1.0982@2254713  -0.00023221/1.5595/+8.2077@2231011  +1.0377/1.1718/+4.9103@2112642
 1500   182625  +0.0017045/0.77476/+4.8222@2445747  -0.00022367/0.19664/-1.0022@2351044  +0.0013081/1.5491/+7.6607@2439388  +1.0221/1.1552/+4.9144@2303870
 2000   182625  -0.00045614/0.78932/-4.6522@2570349  -3.7737e-05/0.19682/+1.0294@2522152  -0.00085921/1.5624/+7.8129@2586796  +1.0356/1.1703/+4.8357@2623254
 2500   182626  -0.00087321/0.77848/+4.462@2636425  +0.0001137/0.19705/+1.0472@2675140  +0.00091676/1.5603/+8.2692@2643208  +1.0294/1.1625/+4.7668@2636425

phase       API  Moon-only
  all   247371  +0.62498/4.3161/+23.475@1059958.134707  +0.0012427/1.6975/-9.6201@1047297.203764
-2000    24737  +2.9266/6.0068/+23.475@1059958.134707  +0.017373/2.1192/-9.6201@1047297.203764
-1500    24737  -3.7098/5.4216/-20.845@1334268.215969  -0.0047594/1.9219/-8.1942@1236735.874488
-1000    24737  +1.0056/4.3959/-17.278@1357619.120217  -0.0091617/1.7784/+7.898@1484260.689737
 -500    24738  +4.2908/5.7073/+18.903@1624553.2767  +0.0038456/1.706/-8.4148@1657192.245637
    0    24737  -0.084236/3.8238/-18.477@1899726.972724  +0.0057068/1.6148/-7.5633@1847841.730329
  500    24737  -1.0388/3.5125/-16.584@1922347.547246  +0.0042417/1.5847/-8.357@1921992.876767
 1000    24737  +0.93561/3.3191/+15.546@2142689.787847  -0.003931/1.5532/-7.9148@2112642.359301
 1500    24737  +0.52966/3.1035/+14.303@2334402.242389  -0.0034198/1.5195/-7.7106@2445747.529144
 2000    24737  +0.11515/3.0493/-17.083@2458918.242289  +0.00046602/1.5495/-7.3546@2458918.242289
 2500    24737  +1.2791/3.465/-15.628@2814289.292083  +0.0020662/1.5221/-6.6376@2759347.204251

sign        API
  all   802112  +0.0010126/1.5872/+9.3462@1170688.39804
-2000    80211  +0.016339/2.019/+9.3462@1170688.39804
-1500    80211  -0.0053544/1.8218/-7.7932@1324665.453554
-1000    80211  -0.0085737/1.6778/-7.9507@1502144.169817
 -500    80212  +0.0040842/1.5966/+8.1182@1551986.301833
    0    80211  +0.0053707/1.5027/+7.9057@1768593.914416
  500    80211  +0.0032016/1.4676/-7.8025@1921992.827
 1000    80211  -0.0042036/1.4335/-6.8695@2255097.735976
 1500    80212  -0.0031235/1.3997/-7.4961@2303868.917071
 2000    80211  +0.00081787/1.4256/+6.9702@2570348.089276
 2500    80211  +0.0015684/1.4053/-7.1124@2636425.12173

rise        shared  true axes  WGS84
  all  1764407  -0.00012089/0.065981/+0.57327@1047296.757958  +0.23488/1.221/+6.5875@994599.340916  +0.87337/1.4846/+7.2121@994598.312929
-2000   176440  -0.00019787/0.083041/+0.57327@1047296.757958  +2.4631/2.831/+6.5875@994599.340916  +3.1032/3.4034/+7.2121@994598.312929
-1500   176441  +0.00054325/0.074988/+0.50343@1346871.02387  +0.21761/0.93682/+2.8546@1178309.202647  +0.8575/1.253/+3.4763@1178309.202647
-1000   176441  +0.00020971/0.069306/+0.47174@1502144.055426  -0.26965/0.88825/-2.132@1397767.530714  +0.36986/0.92589/+2.2707@1423029.045138
 -500   176441  -6.2766e-05/0.066072/+0.48679@1657191.314568  -0.16006/0.85995/-1.946@1601587.41333  +0.479/0.9738/+2.3382@1674687.904487
    0   176441  -0.00040928/0.062488/+0.44971@1847841.271257  +0.026004/0.84778/+1.7401@1878507.827335  +0.66457/1.0792/+2.4612@1863520.167203
  500   176440  -0.00027145/0.061431/+0.43513@2038490.174786  +0.12156/0.861/+1.7928@1999391.157615  +0.75969/1.1441/+2.6065@1999391.157615
 1000   176441  -0.00014562/0.060089/+0.44704@2112642.21941  +0.11688/0.86505/+1.7886@2210176.987068  +0.7547/1.144/+2.5845@2264191.08347
 1500   176441  -0.00020371/0.058721/+0.45806@2303869.843791  +0.04994/0.86245/+1.7027@2311893.459975  +0.6875/1.104/+2.5176@2338888.567859
 2000   176441  -0.0002968/0.060062/+0.42335@2623254.1434  -0.047272/0.86679/-1.8199@2575288.028485  +0.58999/1.0494/+2.4595@2522790.075604
 2500   176440  -0.00037435/0.059179/+0.44925@2636425.188442  -0.16927/0.8859/-1.924@2779080.109306  +0.46762/0.98972/+2.3452@2706362.465012
```

</details>

<details>
<summary>S5</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011283/0.84552/-5.8961@1170688  -5.463e-06/0.20935/+1.2368@1146549  -6.8606e-08/1.5746/+8.4395@1243547  +1.0743/1.2152/+6.0029@1170688
-2000   182625  -0.011652/0.98968/-5.8961@1170688  +4.1778e-05/0.24025/+1.2368@1146549  +0.0023271/1.6119/+7.8464@1035170  +1.1831/1.3375/+6.0029@1170688
-1500   182625  -0.00031383/0.92895/+4.7825@1342163  -0.00017105/0.23119/+1.1298@1336844  -0.0004626/1.6032/+8.4395@1243547  +1.1418/1.2885/+5.0615@1324637
-1000   182625  +0.0033588/0.88063/+4.5716@1502144  +0.00039821/0.21662/-1.028@1371809  -0.00072441/1.5904/+8.3741@1421026  +1.1027/1.2468/+4.9016@1421025
 -500   182625  -0.0016804/0.8616/-5.4495@1591116  -0.00011595/0.20691/+1.1565@1540664  -0.0007539/1.5712/+7.8126@1624846  +1.0838/1.2246/+5.4709@1591116
    0   182625  -0.0019377/0.82208/-4.9916@1768594  -0.00016433/0.20408/+1.1841@1744484  -0.00095081/1.5675/+7.7142@1849712  +1.0577/1.1953/+5.0196@1768594
  500   182625  -0.0013119/0.80975/+4.9266@1921993  +0.00010879/0.20138/+0.96669@2008045  -0.00056953/1.5689/+7.7441@2053532  +1.0501/1.187/+4.9697@1921993
 1000   182625  +0.0022323/0.79278/+4.8845@2112642  -4.3646e-06/0.19734/+1.0982@2254713  -0.00023221/1.5595/+8.2077@2231011  +1.0372/1.1713/+4.892@2112642
 1500   182625  +0.0016166/0.7747/+4.8222@2445747  -0.00022367/0.19664/-1.0022@2351044  +0.0013081/1.5491/+7.6607@2439388  +1.0221/1.1552/+4.9058@2303870
 2000   182625  -0.0004471/0.78933/-4.6569@2570349  -3.7737e-05/0.19682/+1.0294@2522152  -0.00085921/1.5624/+7.8129@2586796  +1.0356/1.1703/+4.8258@2623254
 2500   182626  -0.0011474/0.77814/+4.4526@2636425  +0.0001137/0.19705/+1.0472@2675140  +0.00091676/1.5603/+8.2692@2643208  +1.0292/1.1623/+4.7581@2636425

phase       API  Moon-only
  all   247371  +0.62604/4.3528/+25.104@1059958.134707  +0.0023505/1.6315/-8.4468@1047297.203764
-2000    24737  +2.9319/6.1344/+25.104@1059958.134707  +0.022684/1.8603/-8.4468@1047297.203764
-1500    24737  -3.7038/5.4989/-21.28@1334268.215969  +0.0015857/1.7632/-7.6528@1224776.098241
-1000    24737  +1.0079/4.4521/-17.308@1357619.120217  -0.0065258/1.6806/+7.4284@1484260.689737
 -500    24738  +4.2895/5.7264/+19.581@1624553.2767  +0.0027362/1.6607/-8.2404@1657192.245637
    0    24737  -0.086261/3.831/-18.714@1899726.972724  +0.0036824/1.5945/-7.3983@1847841.730329
  500    24737  -1.0397/3.5155/-16.5@1922347.547246  +0.0033317/1.5786/-8.3392@1921992.876767
 1000    24737  +0.93604/3.3185/+15.564@2142689.787847  -0.0037962/1.5519/-7.884@2112642.359301
 1500    24737  +0.52983/3.1036/+14.293@2334402.242389  -0.0032468/1.5194/-7.7106@2445747.529144
 2000    24737  +0.11513/3.0493/-17.083@2458918.242289  +0.00044808/1.5495/-7.3546@2458918.242289
 2500    24737  +1.2797/3.4653/-15.527@2814289.292083  +0.0026061/1.5212/-6.5705@2759347.204251

sign        API
  all   802112  +0.0020376/1.5259/+9.4597@1170658.969779
-2000    80211  +0.021236/1.7842/+9.4597@1170658.969779
-1500    80211  +0.00051401/1.6767/-8.0323@1342162.626161
-1000    80211  -0.0061235/1.5873/-7.3297@1502144.169817
 -500    80212  +0.0030629/1.554/+8.427@1591115.182308
    0    80211  +0.0034971/1.4836/+8.0338@1768593.914416
  500    80211  +0.0023611/1.4617/-7.7859@1921992.827
 1000    80211  -0.0040777/1.4323/-6.8672@2255097.735976
 1500    80212  -0.0029634/1.3996/-7.4817@2303868.917071
 2000    80211  +0.00080142/1.4257/+6.978@2570348.089276
 2500    80211  +0.0020683/1.4047/-7.0977@2636425.12173

rise        shared  true axes  WGS84
  all  1764407  -0.00034042/0.06355/+0.50706@1047296.757958  +0.23466/1.2208/+6.6181@994599.340916  +0.87315/1.4842/+7.2469@994598.312929
-2000   176440  -0.00096378/0.073521/+0.50706@1047296.757958  +2.4623/2.8301/+6.6181@994599.340916  +3.1025/3.4023/+7.2469@994598.312929
-1500   176441  -0.00011404/0.069193/+0.47734@1346871.02387  +0.21696/0.93676/+2.8869@1178309.202647  +0.85684/1.252/+3.5086@1178309.202647
-1000   176441  -0.00020411/0.065749/+0.43623@1502144.055426  -0.27006/0.88841/-2.1148@1397767.530714  +0.36945/0.92517/+2.291@1423029.045138
 -500   176441  -0.00023805/0.064413/+0.47638@1657191.314568  -0.16024/0.86005/-1.9311@1601587.41333  +0.47882/0.9734/+2.3516@1674687.904487
    0   176441  -0.000469/0.061788/+0.4399@1847841.271257  +0.025944/0.84786/+1.7458@1878507.827335  +0.66451/1.0791/+2.4545@1863520.167203
  500   176440  -0.00030815/0.061194/+0.42913@2038490.174786  +0.12152/0.861/+1.7879@1999391.157615  +0.75965/1.1439/+2.6016@1999391.157615
 1000   176441  -0.00017523/0.060042/+0.44524@2112642.21941  +0.11685/0.86505/+1.7873@2210176.987068  +0.75467/1.144/+2.5835@2264191.08347
 1500   176441  -0.00021344/0.058719/+0.45721@2303869.843791  +0.049931/0.86246/+1.7022@2311893.459975  +0.68749/1.104/+2.5173@2338888.567859
 2000   176441  -0.0002999/0.060064/+0.42221@2623254.1434  -0.047275/0.86679/-1.8202@2575288.028485  +0.58999/1.0494/+2.4593@2522790.075604
 2500   176440  -0.00041851/0.059146/+0.44834@2636425.188442  -0.16931/0.8859/-1.9259@2779080.109306  +0.46758/0.98965/+2.3437@2706362.465012
```

</details>

<details>
<summary>I32</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.4565/+9.1316@1047298  -5.8287e-06/0.41523/-1.7553@1047266  -10.472/10.563/-15.94@2466395  +5.8077/5.856/+10.862@1047297
-2000   182625  +1.2857/2.5257/+9.1316@1047298  +3.2879e-05/0.49591/-1.7553@1047266  -10.401/10.495/-15.479@1066705  +6.1181/6.184/+10.862@1047297
-1500   182625  +0.064035/1.7849/+6.4148@1242302  -0.00015246/0.39583/-1.3374@1340122  -10.419/10.512/-15.577@1332508  +5.8717/5.9209/+9.5332@1242301
-1000   182625  +0.54119/1.5095/+5.9786@1432980  +0.00038499/0.47854/-1.4491@1530771  -10.434/10.527/-15.589@1487161  +5.8106/5.8572/+9.1063@1427413
 -500   182625  +1.6129/1.9198/+6.6604@1645204  -0.00013028/0.50423/+1.3548@1633948  -10.45/10.539/-15.575@1606098  +5.9395/5.9835/+8.9708@1644020
    0   182625  +1.2275/1.5453/+6.2746@1739744  -0.00015232/0.47763/-1.3542@1795956  -10.465/10.555/-15.705@1868460  +5.8356/5.8795/+9.3746@1743849
  500   182625  +0.16436/0.79524/+4.4048@1943565  +0.00011821/0.42334/-1.331@1969744  -10.48/10.57/-15.562@2026525  +5.6878/5.7321/+8.564@2025318
 1000   182625  -0.61707/0.91896/-4.3835@2149893  -1.7087e-05/0.36055/+1.2949@2101725  -10.495/10.584/-15.633@2142050  +5.7093/5.753/+8.6319@2149898
 1500   182625  -0.093497/0.6665/+3.6605@2337679  -0.00021409/0.36459/-1.3172@2413618  -10.509/10.597/-15.704@2358657  +5.682/5.725/+8.3731@2406646
 2000   182625  -0.32249/0.74531/-4.1062@2570320  -3.524e-05/0.33009/+1.2661@2484846  -10.526/10.617/-15.94@2466395  +5.6981/5.7414/+8.5202@2570326
 2500   182626  +0.37657/0.90632/+4.7379@2813079  +0.00010711/0.24302/+1.103@2662354  -10.539/10.631/-15.789@2804599  +5.7238/5.7673/+8.6322@2813903

phase       API  Moon-only
  all   247371  -0.21096/4.2348/+24.689@995839.816088  -0.83459/2.8489/-15.507@1047297.203764
-2000    24737  +0.37739/5.5424/+24.689@995839.816088  -2.532/4.9398/-15.507@1047297.203764
-1500    24737  -3.8314/6.002/-24.293@1334268.215969  -0.12536/3.4767/-10.599@1242302.359143
-1000    24737  -0.051272/4.4624/-18.091@1357619.120217  -1.0657/2.9503/-9.948@1536308.928172
 -500    24738  +1.1115/4.1035/+18.127@1577917.416269  -3.176/3.7648/-10.966@1645203.020712
    0    24737  -2.5069/4.1726/-17.903@1899726.972724  -2.4169/3.0346/-10.406@1739745.040422
  500    24737  -1.366/3.7046/-17.49@1911436.004153  -0.32298/1.552/-7.4431@1943565.220597
 1000    24737  +2.1545/3.7819/+14.977@2142689.787847  +1.2152/1.7946/+6.8837@2190263.238452
 1500    24737  +0.71741/3.0634/+13.414@2296485.033924  +0.18443/1.306/-5.8668@2363992.212225
 2000    24737  +0.74943/3.0557/-15.303@2458918.242289  +0.6348/1.4524/+6.6776@2510227.12333
 2500    24737  +0.53573/3.4182/-16.736@2814289.292083  -0.74125/1.7732/-7.6468@2813078.145594

sign        API
  all   802112  -0.77217/2.6412/-14.562@1047297.328208
-2000    80211  -2.3419/4.5854/-14.562@1047297.328208
-1500    80211  -0.11673/3.2311/+9.9076@1179413.32138
-1000    80211  -0.98577/2.7402/-9.5123@1536308.092585
 -500    80212  -2.9378/3.4869/-10.176@1645204.825151
    0    80211  -2.2358/2.8082/-9.936@1739744.461908
  500    80211  -0.29938/1.4343/-6.847@1943565.644475
 1000    80211  +1.1239/1.6562/+6.7091@2149891.813662
 1500    80212  +0.17028/1.2021/-5.6772@2337679.446
 2000    80211  +0.58739/1.34/+6.6747@2570320.671647
 2500    80211  -0.68591/1.6423/-7.5443@2813079.273742

rise        shared  true axes  WGS84
  all  1764407  +0.036801/0.11337/+0.95979@1047297.817744  +0.2718/1.2372/+6.5268@994598.312929  +0.91029/1.5139/+7.1569@994598.312929
-2000   176440  +0.089854/0.19245/+0.95979@1047297.817744  +2.5531/2.9232/+6.5268@994598.312929  +3.1933/3.4974/+7.1569@994598.312929
-1500   176441  +0.012495/0.13405/+0.61012@1236764.510699  +0.22957/0.91894/+2.6571@1178309.202647  +0.86945/1.2459/+3.2788@1178309.202647
-1000   176441  +0.047726/0.11886/+0.60023@1537165.933626  -0.22213/0.87015/-2.0689@1397767.530714  +0.41738/0.94165/+2.3444@1423029.045138
 -500   176441  +0.12206/0.15098/+0.65826@1645203.464801  -0.037943/0.84239/-1.7689@1581479.512343  +0.60112/1.0372/+2.3931@1720737.140164
    0   176441  +0.09421/0.12406/+0.5775@1740956.837614  +0.12062/0.85217/+1.7728@1740983.733015  +0.75919/1.1376/+2.5897@1740983.733015
  500   176440  +0.019779/0.069093/+0.37756@1921993.305276  +0.14161/0.86154/+1.8096@2012942.004136  +0.77974/1.1557/+2.6161@1938026.145819
 1000   176441  -0.035304/0.069155/-0.38556@2181582.88622  +0.081723/0.85763/+1.7946@2210176.987068  +0.71954/1.1184/+2.5509@2210176.987068
 1500   176441  +0.00017766/0.05608/+0.37582@2338890.678445  +0.050322/0.85833/+1.7302@2352604.018293  +0.68788/1.1011/+2.5358@2338888.567859
 2000   176441  -0.01569/0.058073/-0.35538@2510227.773634  -0.062665/0.86313/-1.7884@2575288.028485  +0.5746/1.0369/+2.4257@2455059.492302
 2500   176440  +0.0327/0.071655/+0.40715@2724325.910944  -0.13619/0.87481/-1.7995@2636652.016075  +0.5007/1.0013/+2.2995@2726609.052257
```

</details>

<details>
<summary>I96</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42392/1.4401/+8.7398@1047298  -5.8895e-06/0.40571/-1.7298@1047267  -10.472/10.56/-15.649@2466367  +5.803/5.8499/+10.447@1038481
-2000   182625  +1.2858/2.5154/+8.7398@1047298  +2.3089e-05/0.49074/-1.7298@1047267  -10.401/10.492/-15.308@1058886  +6.1138/6.1779/+10.447@1038481
-1500   182625  +0.064015/1.7708/+5.899@1242302  -0.00013687/0.38764/+1.3074@1283003  -10.419/10.509/-15.208@1343310  +5.8671/5.9146/+9.0742@1323452
-1000   182625  +0.54119/1.4928/+6.0285@1536338  +0.00037034/0.47068/-1.4226@1391402  -10.434/10.523/-15.572@1487133  +5.8058/5.8507/+8.7251@1427413
 -500   182625  +1.6129/1.9071/+6.1529@1645204  -0.00012521/0.49602/-1.3279@1568882  -10.45/10.536/-15.078@1606098  +5.935/5.9773/+8.8133@1616739
    0   182625  +1.2275/1.5296/+5.7639@1739744  -0.00014866/0.46839/-1.3083@1772702  -10.465/10.552/-15.272@1868461  +5.8309/5.8733/+9.0596@1743878
  500   182625  +0.16435/0.76499/+4.0736@1943565  +0.00010974/0.41246/-1.1679@1989308  -10.48/10.567/-15.157@2077248  +5.6829/5.7257/+8.4413@1921991
 1000   182625  -0.61707/0.8933/-3.9758@2149893  -5.9786e-06/0.34764/+1.062@2245025  -10.495/10.582/-15.123@2149899  +5.7045/5.7467/+8.6839@2149898
 1500   182625  -0.09348/0.63146/-3.4@2278958  -0.00022165/0.35244/+1.1911@2448845  -10.509/10.594/-15.284@2407853  +5.6772/5.7189/+8.28@2271793
 2000   182625  -0.3225/0.71486/-3.6497@2510228  -3.2643e-05/0.31773/+1.056@2484875  -10.526/10.614/-15.649@2466367  +5.6935/5.7355/+8.5576@2570325
 2500   182626  +0.37657/0.88172/+4.1364@2813079  +0.00010895/0.2276/+0.90345@2636011  -10.539/10.628/-15.608@2682974  +5.7194/5.7615/+8.5431@2795547

phase       API  Moon-only
  all   247371  -0.21095/4.2241/+24.901@995839.816088  -0.83459/2.818/-14.516@1047297.203764
-2000    24737  +0.378/5.5319/+24.901@995839.816088  -2.5319/4.9199/-14.516@1047297.203764
-1500    24737  -3.8316/5.9981/-24.314@1334268.215969  -0.12554/3.4482/-9.9301@1345659.419682
-1000    24737  -0.051594/4.4557/-17.968@1432759.519734  -1.0656/2.9175/-10.169@1536338.262737
 -500    24738  +1.1117/4.0936/+18.217@1577917.416269  -3.1762/3.74/-10.098@1645203.020712
    0    24737  -2.5067/4.163/-18.133@1899726.972724  -2.4167/3.0042/-9.5671@1739745.040422
  500    24737  -1.3661/3.6916/-16.827@1911436.004153  -0.3231/1.4948/-6.8835@1943565.220597
 1000    24737  +2.1546/3.7661/+14.931@2133609.079854  +1.2153/1.7477/+6.4497@2190735.534278
 1500    24737  +0.71728/3.0455/+13.168@2298648.196964  +0.18429/1.243/+5.7839@2278958.750749
 2000    24737  +0.74933/3.0377/-14.787@2458918.242289  +0.63496/1.3986/+5.9767@2510227.12333
 2500    24737  +0.53561/3.4053/-16.885@2814289.292083  -0.74135/1.7322/-6.9145@2813078.145594

sign        API
  all   802112  -0.77217/2.6116/-13.669@1047297.328208
-2000    80211  -2.3419/4.567/-13.669@1047297.328208
-1500    80211  -0.1167/3.2058/+9.301@1179413.32138
-1000    80211  -0.98576/2.7103/-9.5794@1536308.092585
 -500    80212  -2.9379/3.4641/-9.5347@1645204.825151
    0    80211  -2.2358/2.7801/-9.0869@1739744.461908
  500    80211  -0.29937/1.3796/-6.3478@1943565.644475
 1000    80211  +1.1239/1.6098/+6.107@2190736.698366
 1500    80212  +0.17024/1.1387/+5.4342@2278958.657335
 2000    80211  +0.5874/1.2847/+5.8064@2570320.671647
 2500    80211  -0.6859/1.5981/-6.5394@2813108.754799

rise        shared  true axes  WGS84
  all  1764407  +0.036796/0.11197/+0.91742@1047297.817744  +0.2718/1.2369/+6.5029@994598.312929  +0.91028/1.5136/+7.1368@994243.287317
-2000   176440  +0.089839/0.19162/+0.91742@1047297.817744  +2.5531/2.9232/+6.5029@994598.312929  +3.1933/3.4973/+7.1368@994243.287317
-1500   176441  +0.012474/0.1328/+0.56381@1236765.569775  +0.22954/0.9187/+2.6405@1178337.145783  +0.86943/1.2457/+3.2613@1178336.116498
-1000   176441  +0.047711/0.11739/+0.5443@1537164.875304  -0.22215/0.86975/-2.0507@1397768.565522  +0.41737/0.94126/+2.3299@1423029.045138
 -500   176441  +0.12205/0.14983/+0.60493@1645203.464801  -0.037954/0.84184/-1.7995@1581478.47831  +0.60111/1.0368/+2.4@1720737.140164
    0   176441  +0.094201/0.12268/+0.51566@1740956.837614  +0.12061/0.85153/+1.7518@1740983.733015  +0.75918/1.1371/+2.5687@1740983.733015
  500   176440  +0.019776/0.066686/+0.36398@1921993.305276  +0.1416/0.86086/+1.7942@1931304.537963  +0.77974/1.1552/+2.6083@1931304.537963
 1000   176441  -0.035303/0.066861/-0.3309@2190704.730854  +0.081724/0.85695/+1.7445@2210176.987068  +0.71954/1.1179/+2.5067@2209794.011006
 1500   176441  +0.0001858/0.053387/+0.33943@2338890.678445  +0.05033/0.85768/+1.7072@2338888.567859  +0.68789/1.1006/+2.5406@2338888.567859
 2000   176441  -0.015683/0.055709/-0.31809@2510227.773634  -0.062658/0.86259/-1.732@2575288.028485  +0.57461/1.0365/+2.4208@2455059.492302
 2500   176440  +0.032709/0.069759/+0.38968@2795551.840905  -0.13618/0.87438/-1.7701@2779463.076638  +0.50071/1.0009/+2.2967@2794366.55353
```

</details>

<details>
<summary>SI</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.001125/0.72059/-5.0951@1170660  -5.4374e-06/0.19391/+1.2201@1146549  -6.0644e-07/1.3828/+6.0095@2651438  +0.9343/1.052/+5.1416@1170660
-2000   182625  -0.011659/0.87095/-5.0951@1170660  +4.6752e-05/0.22693/+1.2201@1146549  +0.0023018/1.4053/+5.641@1019308  +1.0422/1.1734/+5.1416@1170660
-1500   182625  -0.00027862/0.80488/+4.3561@1242302  -0.00017441/0.21733/+1.0505@1336844  -0.00043907/1.3987/+5.9114@1187106  +0.9979/1.121/+4.4063@1242302
-1000   182625  +0.0033192/0.75301/-3.9712@1484288  +0.00039912/0.20179/+1.0001@1523138  -0.00074926/1.3894/+5.8315@1421026  +0.9583/1.0781/+4.0792@1484288
 -500   182625  -0.0016524/0.7343/-4.1302@1592770  -0.00011416/0.19123/+1.0577@1540664  -0.00073558/1.371/+5.4906@1624875  +0.93944/1.0562/+4.2153@1592770
    0   182625  -0.0019693/0.69266/+4.1824@1778872  -0.00016831/0.18818/+1.0838@1744485  -0.00096736/1.3724/+5.6287@1849683  +0.91425/1.0278/+4.17@1778872
  500   182625  -0.0012567/0.6816/+3.9426@1982693  +0.00011373/0.18531/+0.91124@2064419  -0.00054675/1.3784/+5.6824@1993830  +0.91008/1.0223/+3.9301@1982693
 1000   182625  +0.002177/0.66466/+3.7502@2234322  -8.6201e-06/0.18084/-0.93826@2216383  -0.00026452/1.3731/+5.8388@2222781  +0.89656/1.0084/+3.7477@2149893
 1500   182625  +0.0016624/0.64652/+3.659@2303898  -0.00022164/0.18006/-0.9408@2363194  +0.0013299/1.3653/+5.3507@2375129  +0.88414/0.99353/+3.8084@2337680
 2000   182625  -0.00048939/0.66703/+3.9198@2580599  -3.6706e-05/0.18028/+0.94191@2484846  -0.00087483/1.3857/-5.4208@2466395  +0.90265/1.0153/+3.9431@2580599
 2500   182626  -0.0011034/0.65642/+3.8115@2724326  +0.00010987/0.18055/+0.92861@2675140  +0.00093952/1.3884/+6.0095@2651438  +0.8975/1.0098/+3.9096@2724326

phase       API  Moon-only
  all   247371  +0.62591/4.2627/+25.09@1059958.134707  +0.0023376/1.3907/-7.7446@1047297.203764
-2000    24737  +2.9317/6.0539/+25.09@1059958.134707  +0.022609/1.6457/-7.7446@1047297.203764
-1500    24737  -3.7042/5.4133/-19.944@1334268.215969  +0.0012238/1.5326/-7.1617@1242302.359143
-1000    24737  +1.0079/4.3504/-16.868@1357619.120217  -0.0067172/1.4397/-6.5208@1384758.010206
 -500    24738  +4.2898/5.652/+19.263@1592010.410096  +0.0031688/1.4161/+6.7108@1592770.828595
    0    24737  -0.086368/3.7304/-17.387@1899726.972724  +0.0038668/1.345/-6.6217@1778872.980733
  500    24737  -1.0402/3.4086/-16.346@1911436.004153  +0.0030872/1.3295/-6.7196@1982663.83298
 1000    24737  +0.93534/3.2109/+13.668@2133609.079854  -0.0041267/1.3018/-5.9989@2160172.027375
 1500    24737  +0.53044/2.9958/+12.944@2296485.033924  -0.0029258/1.2669/-5.9827@2303897.008898
 2000    24737  +0.11525/2.9459/-15.458@2458918.242289  +0.00077447/1.305/-6.5554@2580599.036463
 2500    24737  +1.2794/3.3743/+14.648@2648866.224358  +0.0024153/1.2746/-5.8243@2758077.885821

sign        API
  all   802112  +0.0020308/1.2977/+7.9744@1170658.969779
-2000    80211  +0.021243/1.5671/+7.9744@1170658.969779
-1500    80211  +0.00044799/1.4501/-6.7095@1323454.17427
-1000    80211  -0.0060548/1.3539/+6.1903@1484287.632754
 -500    80212  +0.0030079/1.3215/+6.524@1592770.134765
    0    80211  +0.0035548/1.2474/-6.1757@1778871.367739
  500    80211  +0.0022674/1.2278/-6.2523@1982692.54415
 1000    80211  -0.0039803/1.1985/-5.9007@2160171.280014
 1500    80212  -0.0030505/1.1658/-5.7273@2303898.34676
 2000    80211  +0.00088095/1.2025/-6.2971@2580598.117403
 2500    80211  +0.0019919/1.1823/-6.024@2724325.179817

rise        shared  true axes  WGS84
  all  1764407  -0.00033504/0.054524/+0.47258@1047297.817744  +0.23467/1.2204/+6.6053@994598.312929  +0.87315/1.4838/+7.2354@994598.312929
-2000   176440  -0.00095776/0.06538/+0.47258@1047297.817744  +2.4623/2.8299/+6.6053@994598.312929  +3.1025/3.4021/+7.2354@994598.312929
-1500   176441  -0.00010953/0.060481/+0.40428@1224776.66766  +0.21696/0.93617/+2.875@1178309.202647  +0.85685/1.2515/+3.4967@1178309.202647
-1000   176441  -0.00019806/0.056819/-0.40529@1480729.956797  -0.27006/0.88779/-2.0797@1397767.530714  +0.36946/0.92457/+2.2957@1423029.045138
 -500   176441  -0.00023191/0.055533/+0.3922@1645203.464801  -0.16023/0.85943/-1.882@1554103.45511  +0.47883/0.97284/+2.2879@1674687.904487
    0   176441  -0.0004629/0.052332/+0.34782@1745093.045327  +0.02595/0.84722/+1.713@1878507.827335  +0.66452/1.0785/+2.4284@1883437.609973
  500   176440  -0.00030173/0.051708/+0.33655@2039318.35807  +0.12153/0.86037/+1.7462@2012942.004136  +0.75966/1.1435/+2.5435@1992641.593593
 1000   176441  -0.00017184/0.050512/+0.31524@2126390.87137  +0.11685/0.86442/+1.7981@2210176.987068  +0.75467/1.1435/+2.5544@2210176.987068
 1500   176441  -0.00020626/0.049155/+0.35054@2303897.79692  +0.049938/0.86184/+1.682@2352604.018293  +0.6875/1.1035/+2.4936@2338888.567859
 2000   176441  -0.00029738/0.050959/-0.33464@2510227.773634  -0.047272/0.8662/-1.8018@2575288.028485  +0.58999/1.0489/+2.3838@2522790.075604
 2500   176440  -0.00041306/0.050066/+0.36392@2724325.910944  -0.16931/0.88532/-1.8876@2779462.030888  +0.46758/0.98913/+2.2788@2726609.052257
```

</details>

<details>
<summary>P80</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.42385/1.3378/+7.1153@1047297  -1.1648e-05/0.39595/+1.5298@1016024  -10.472/10.483/-13.473@1536330  +5.7835/5.7991/+9.3664@1047296
-2000   182625  +1.2895/2.4222/+7.1153@1047297  +7.6343e-05/0.46763/+1.5298@1016024  -10.401/10.414/-13.006@1115903  +6.076/6.1101/+9.3664@1047296
-1500   182625  +0.063393/1.6795/+5.282@1236764  +4.3888e-05/0.36606/-1.1955@1340122  -10.419/10.431/-12.874@1345680  +5.8432/5.8579/+8.3165@1282287
-1000   182625  +0.53167/1.3745/+4.7301@1536307  +0.00016685/0.46042/-1.3919@1530771  -10.434/10.446/-13.473@1536330  +5.7799/5.7935/+8.0915@1535923
 -500   182625  +1.6101/1.824/+4.9039@1632061  -0.00015695/0.49084/+1.3742@1715858  -10.45/10.461/-12.796@1675508  +5.912/5.9261/+8.1731@1635589
    0   182625  +1.2295/1.4508/+4.6957@1739744  +9.4658e-05/0.46243/-1.2774@1789370  -10.465/10.476/-12.847@1900104  +5.8148/5.8278/+8.0709@1739744
  500   182625  +0.16457/0.57913/+2.9042@1911464  -4.9391e-05/0.40764/-1.173@1912070  -10.48/10.491/-13.116@1938228  +5.6675/5.6777/+7.4559@2048991
 1000   182625  -0.61573/0.74703/-3.001@2187370  -0.00013602/0.34234/+1.1391@2244181  -10.495/10.505/-12.898@2205492  +5.6904/5.7006/+7.3459@2152348
 1500   182625  -0.095721/0.41921/-2.3331@2276095  +3.6573e-05/0.34779/-1.1979@2332526  -10.509/10.519/-12.974@2338085  +5.6647/5.6746/+7.1939@2365677
 2000   182625  -0.3218/0.51489/-2.6413@2498268  -0.00010342/0.31186/-1.083@2510005  -10.526/10.536/-13.106@2536134  +5.6796/5.6896/+7.2848@2498269
 2500   182626  +0.38308/0.74455/+3.5316@2813904  -8.9017e-05/0.21632/+0.9239@2701482  -10.539/10.55/-13.029@2739955  +5.7073/5.7179/+7.6664@2796407

phase       API  Moon-only
  all   247371  -0.21095/4.0842/+23.791@995839.816088  -0.83466/2.6334/-13.468@1033151.881181
-2000    24737  +0.37095/5.3863/+23.791@995839.816088  -2.5386/4.7761/-13.468@1033151.881181
-1500    24737  -3.8301/5.9164/-21.396@1334268.215969  -0.12421/3.305/+8.9163@1186599.843616
-1000    24737  -0.032674/4.3486/-17.098@1432759.519734  -1.0473/2.703/-7.842@1536308.928172
 -500    24738  +1.1169/3.917/+16.418@1577917.416269  -3.1707/3.5988/-8.1225@1645203.020712
    0    24737  -2.5111/4.025/-16.477@1899726.972724  -2.4212/2.8552/-7.7913@1739745.040422
  500    24737  -1.3673/3.5039/-16.692@1922347.547246  -0.32393/1.133/+4.8224@2077840.326071
 1000    24737  +2.1511/3.633/+14.283@2193349.438548  +1.2116/1.4613/+5.0957@2187369.266414
 1500    24737  +0.72064/2.8268/-12.719@2407446.433803  +0.18793/0.81135/+3.7209@2272816.032212
 2000    24737  +0.74757/2.8867/-13.522@2458918.242289  +0.63292/1.0022/+4.3568@2504468.654478
 2500    24737  +0.52445/3.2461/-15.675@2814289.292083  -0.75295/1.4565/-5.6694@2816385.524802

sign        API
  all   802112  -0.77203/2.4359/-12.522@1033178.888201
-2000    80211  -2.3487/4.4174/-12.522@1033178.888201
-1500    80211  -0.11554/3.0565/+8.3233@1186600.746371
-1000    80211  -0.96842/2.5/-7.7205@1536306.058446
 -500    80212  -2.9327/3.3272/-7.8754@1632486.352201
    0    80211  -2.2394/2.6393/-7.4414@1739744.461908
  500    80211  -0.29976/1.0476/-4.5833@1922570.964105
 1000    80211  +1.1215/1.3536/+4.8452@2187369.630313
 1500    80212  +0.17433/0.75553/-3.5873@2372450.962467
 2000    80211  +0.58613/0.9309/+4.053@2498268.606414
 2500    80211  -0.69775/1.3512/-5.5387@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  +0.036806/0.10495/+0.73622@1039941.613702  +0.27181/1.2411/+6.5114@994598.312929  +0.91029/1.517/+7.1416@994598.312929
-2000   176440  +0.090061/0.1849/+0.73622@1039941.613702  +2.5533/2.9234/+6.5114@994598.312929  +3.1935/3.4976/+7.1416@994598.312929
-1500   176441  +0.012446/0.12622/+0.54056@1236764.510699  +0.22952/0.92201/+2.5734@1178145.662357  +0.8694/1.2481/+3.2298@1177954.178379
-1000   176441  +0.047176/0.10968/+0.4594@1537165.933626  -0.22269/0.87553/-2.0343@1397768.565522  +0.41683/0.94632/+2.2784@1422864.474565
 -500   176441  +0.12192/0.14448/+0.4839@1645203.464801  -0.038082/0.84868/-1.7557@1581314.93716  +0.60098/1.0422/+2.4059@1720572.568511
    0   176441  +0.094297/0.11742/+0.44479@1834670.232978  +0.12071/0.85916/+1.7367@1815707.054104  +0.75928/1.143/+2.5414@1740846.056583
  500   176440  +0.019801/0.055929/-0.27725@2077840.817534  +0.14163/0.86878/+1.8081@1951578.041469  +0.77976/1.161/+2.5924@1938026.145819
 1000   176441  -0.035184/0.05649/-0.27451@2187369.766478  +0.081843/0.86487/+1.7417@2142228.022927  +0.71966/1.1242/+2.5146@2264600.952745
 1500   176441  +6.8051e-06/0.040509/+0.23868@2372451.275262  +0.050151/0.86511/+1.6986@2352794.475382  +0.68771/1.1062/+2.4831@2339106.955014
 2000   176441  -0.015638/0.041848/-0.22903@2607796.801091  -0.062613/0.86932/-1.7071@2575288.028485  +0.57465/1.0423/+2.3911@2454868.008889
 2500   176440  +0.033174/0.060208/+0.34223@2814731.324948  -0.13572/0.87975/-1.7619@2772523.071395  +0.50117/1.0059/+2.271@2665626.989099
```

</details>

<details>
<summary>S80</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00063782/0.49337/+3.516@1012302  -1.1257e-05/0.14852/+0.90373@1683120  +2.3068e-05/0.48115/-3.0321@1536330  +0.49591/0.57604/+3.5207@1012302
-2000   182625  -0.0052453/0.7379/+3.516@1012302  +9.0215e-05/0.16062/+0.86324@1016024  +0.0023563/0.52111/+2.9569@1170657  +0.70399/0.80448/+3.5207@1012302
-1500   182625  +0.0023019/0.62472/-3.227@1308627  +2.1939e-05/0.15451/-0.85417@1203396  -0.00027148/0.50037/+2.7395@1214311  +0.60767/0.69672/+3.2358@1236764
-1000   182625  -0.0048646/0.53889/-2.8809@1512448  +0.00018097/0.15297/+0.85179@1471503  -0.00062607/0.4952/-3.0321@1536330  +0.5405/0.61965/+2.8979@1512448
 -500   182625  -0.0050587/0.4816/+2.7595@1657192  -0.00014083/0.15142/+0.90373@1683120  -0.00079855/0.48772/+2.8401@1591084  +0.49736/0.56841/+2.7741@1696513
    0   182625  -0.00097416/0.43569/+2.7887@1834670  +7.8668e-05/0.1472/+0.85623@1817780  -0.00095368/0.47912/+2.4749@1883474  +0.46044/0.52668/+2.8018@1834670
  500   182625  -0.0015109/0.4079/-2.365@1945248  -5.3873e-05/0.14577/-0.78046@2067342  -0.00075421/0.47025/-2.6415@1938228  +0.4391/0.50116/+2.4258@2048990
 1000   182625  +0.0035857/0.39877/-2.4571@2261492  -0.00012755/0.14212/-0.78885@2221758  -0.00030824/0.46739/+2.475@2189019  +0.43214/0.49196/+2.474@2261492
 1500   182625  -0.00047437/0.38803/-2.2962@2365676  +2.9023e-05/0.14307/+0.85605@2273230  +0.0012957/0.46345/+2.5633@2303901  +0.42356/0.48257/+2.4161@2365676
 2000   182625  +0.00018617/0.39162/+2.3665@2458918  -0.00010489/0.14285/+0.71991@2484846  -0.00070015/0.46082/-2.5809@2536134  +0.4255/0.4847/+2.3652@2458918
 2500   182626  +0.005676/0.39733/+2.658@2724326  -8.625e-05/0.14348/+0.84978@2701482  +0.00099105/0.46231/+2.587@2730914  +0.42886/0.49004/+2.6939@2724326

phase       API  Moon-only
  all   247371  +0.62465/4.0688/+23.521@995839.816088  +0.0011596/0.96305/+5.6825@1056968.410688
-2000    24737  +2.9195/5.7743/+23.521@995839.816088  +0.010749/1.4479/+5.6825@1056968.410688
-1500    24737  -3.709/5.213/-18.33@1201675.950139  -0.003973/1.2251/+5.4029@1308627.699909
-1000    24737  +1.0236/4.1854/+15.259@1492072.092156  +0.0090525/1.0523/+4.8357@1512447.881995
 -500    24738  +4.2968/5.4941/+17.236@1666545.639769  +0.0095873/0.94049/-4.3799@1657192.245637
    0    24737  -0.089231/3.5447/-15.795@1892698.690404  +0.0015196/0.85295/-4.3105@1878509.286451
  500    24737  -1.0407/3.1816/-15.605@1911436.004153  +0.0030478/0.79463/+3.9867@2077840.326071
 1000    24737  +0.93157/3.0317/-13.235@2216317.043133  -0.0078693/0.77517/+3.8894@2261491.075933
 1500    24737  +0.53312/2.7542/-12.86@2407446.433803  +0.00039761/0.75014/-3.447@2303897.008898
 2000    24737  +0.11367/2.7652/-13.677@2458918.242289  -0.0010859/0.7575/-3.943@2458918.242289
 2500    24737  +1.267/3.1967/-13.214@2814289.292083  -0.0098293/0.76748/-3.7678@2758077.885821

sign        API
  all   802112  +0.0011452/0.89134/+5.4954@1009089.801824
-2000    80211  +0.0095595/1.3383/+5.4954@1009089.801824
-1500    80211  -0.004229/1.1316/+5.0008@1308627.927896
-1000    80211  +0.0088424/0.97366/+4.5147@1512447.13283
 -500    80212  +0.0091931/0.86842/-4.1587@1657192.18631
    0    80211  +0.0017622/0.78565/-4.1694@1835880.224902
  500    80211  +0.0027273/0.7342/+3.7308@1945248.060309
 1000    80211  -0.006545/0.719/+3.567@2187369.630313
 1500    80212  +0.00084751/0.6991/-3.5162@2372450.962467
 2000    80211  -0.00035564/0.70518/-3.6349@2580598.117403
 2500    80211  -0.01035/0.71545/-4.0283@2724325.179817

rise        shared  true axes  WGS84
  all  1764407  -0.00011034/0.038075/+0.33653@1012301.791133  +0.23489/1.2245/+6.5551@994598.312929  +0.87338/1.4875/+7.1853@994598.312929
-2000   176440  +1.5027e-05/0.055856/+0.33653@1012301.791133  +2.4633/2.8311/+6.5551@994598.312929  +3.1034/3.4035/+7.1853@994598.312929
-1500   176441  +0.00049859/0.047501/+0.31718@1236764.510699  +0.21757/0.93914/+2.7548@1177954.178379  +0.85746/1.2546/+3.4148@1177954.178379
-1000   176441  -0.0003351/0.04148/-0.26079@1512446.94374  -0.2702/0.89297/-2.0541@1397767.530714  +0.36932/0.93009/+2.2236@1361500.532749
 -500   176441  -0.00019539/0.037622/+0.27102@1657191.314568  -0.1602/0.86552/-1.8677@1547518.468974  +0.47886/0.97853/+2.21@1674687.904487
    0   176441  -0.00031629/0.033905/+0.26791@1834670.232978  +0.026097/0.85413/+1.6687@1878507.827335  +0.66466/1.0843/+2.4379@1870105.151262
  500   176440  -0.00024337/0.032288/-0.23585@1945248.885228  +0.12158/0.86761/+1.7326@2067365.964123  +0.75972/1.1489/+2.5203@2067365.964123
 1000   176441  -2.2459e-05/0.031262/-0.22983@2261714.347565  +0.117/0.87161/+1.7375@2142228.022927  +0.75482/1.1492/+2.5241@2196296.978006
 1500   176441  -0.00036739/0.030454/-0.23381@2365675.863525  +0.049777/0.8686/+1.6772@2284682.99665  +0.68733/1.1086/+2.4408@2332166.953987
 2000   176441  -0.00024238/0.030765/+0.2208@2458946.190437  -0.047217/0.87235/-1.7201@2575288.028485  +0.59005/1.0541/+2.3693@2522816.980659
 2500   176440  +0.00010535/0.03068/+0.25684@2724325.910944  -0.16879/0.89017/-1.838@2772523.071395  +0.4681/0.99384/+2.2664@2665626.989099
```

</details>

<details>
<summary>A80</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0012005/0.4187/-3.0055@1092021  -1.1257e-05/0.14852/+0.90373@1683120  +2.3068e-05/0.48115/-3.0321@1536330  +0.44935/0.5138/+3.0541@1092022
-2000   182625  -0.0079375/0.47422/-3.0055@1092021  +9.0215e-05/0.16062/+0.86324@1016024  +0.0023563/0.52111/+2.9569@1170657  +0.50128/0.57349/+3.0541@1092022
-1500   182625  -0.0009198/0.45173/-2.829@1282286  +2.1939e-05/0.15451/-0.85417@1203396  -0.00027148/0.50037/+2.7395@1214311  +0.47916/0.54769/+2.9027@1282286
-1000   182625  -0.006206/0.43309/+2.6065@1415454  +0.00018097/0.15297/+0.85179@1471503  -0.00062607/0.4952/-3.0321@1536330  +0.46369/0.5306/+2.6006@1415454
 -500   182625  -0.0044973/0.42848/+2.6546@1657192  -0.00014083/0.15142/+0.90373@1683120  -0.00079855/0.48772/+2.8401@1591084  +0.45955/0.52435/+2.6656@1657192
    0   182625  +5.4419e-05/0.41539/+2.6784@1878509  +7.8668e-05/0.1472/+0.85623@1817780  -0.00095368/0.47912/+2.4749@1883474  +0.44659/0.51008/+2.697@1878509
  500   182625  -0.0010496/0.40163/-2.4165@1945248  -5.3873e-05/0.14577/-0.78046@2067342  -0.00075421/0.47025/-2.6415@1938228  +0.43462/0.49609/+2.4369@1945249
 1000   182625  +0.0035164/0.39801/-2.4521@2261492  -0.00012755/0.14212/-0.78885@2221758  -0.00030824/0.46739/+2.475@2189019  +0.43163/0.49135/+2.4691@2261492
 1500   182625  -0.00056229/0.38801/-2.2995@2365676  +2.9023e-05/0.14307/+0.85605@2273230  +0.0012957/0.46345/+2.5633@2303901  +0.42355/0.48256/+2.4193@2365676
 2000   182625  +0.00019522/0.39169/+2.3665@2458918  -0.00010489/0.14285/+0.71991@2484846  -0.00070015/0.46082/-2.5809@2536134  +0.42552/0.48476/+2.3652@2458918
 2500   182626  +0.0054018/0.39596/+2.6511@2724326  -8.625e-05/0.14348/+0.84978@2701482  +0.00099105/0.46231/+2.587@2730914  +0.42791/0.48893/+2.6872@2724326

phase       API  Moon-only
  all   247371  +0.62578/4.1024/+23.172@1019205.848047  +0.0022674/0.81467/+5.009@1092020.893471
-2000    24737  +2.9249/5.8893/+23.172@1019205.848047  +0.01606/0.92595/+5.009@1092020.893471
-1500    24737  -3.7027/5.2801/-18.107@1259606.928338  +0.0023721/0.88246/+4.83@1282286.258374
-1000    24737  +1.0262/4.2377/+15.275@1502429.401192  +0.011688/0.84255/+4.1716@1512447.881995
 -500    24738  +4.2957/5.5109/+17.519@1666545.639769  +0.0084779/0.83528/-4.2055@1657192.245637
    0    24737  -0.091257/3.5522/-16.029@1892698.690404  -0.0005048/0.81303/-4.4719@1878509.286451
  500    24737  -1.0416/3.185/-15.539@1911436.004153  +0.0021378/0.78242/+4.0313@1945247.974158
 1000    24737  +0.93171/3.0319/-13.185@2216317.043133  -0.0077344/0.77364/+3.8812@2261491.075933
 1500    24737  +0.53329/2.7544/-12.86@2407446.433803  +0.00057059/0.75011/-3.4314@2303897.008898
 2000    24737  +0.11365/2.7652/-13.677@2458918.242289  -0.0011038/0.75763/-3.943@2458918.242289
 2500    24737  +1.2677/3.1966/-13.113@2814289.292083  -0.0092894/0.76469/-3.7704@2758077.885821

sign        API
  all   802112  +0.0021702/0.75397/+4.4206@1282285.455822
-2000    80211  +0.014456/0.85404/+4.4017@1092020.341035
-1500    80211  +0.0016394/0.81384/+4.4206@1282285.455822
-1000    80211  +0.011293/0.77907/-4.1606@1415453.437719
 -500    80212  +0.0081718/0.77073/-3.9953@1657192.18631
    0    80211  -0.0001114/0.74853/-3.9868@1878508.565564
  500    80211  +0.0018867/0.72276/+3.8115@1945248.060309
 1000    80211  -0.006419/0.71758/+3.5824@2187369.630313
 1500    80212  +0.0010077/0.69907/-3.5118@2372450.962467
 2000    80211  -0.00037209/0.70529/-3.6434@2580598.117403
 2500    80211  -0.0098503/0.71293/-4.0179@2724325.179817

rise        shared  true axes  WGS84
  all  1764407  -0.00032987/0.032948/-0.27197@1092021.231673  +0.23467/1.2243/+6.5899@994598.312929  +0.87316/1.487/+7.22@994598.312929
-2000   176440  -0.00075079/0.037513/-0.27197@1092021.231673  +2.4625/2.8301/+6.5899@994598.312929  +3.1027/3.4023/+7.22@994598.312929
-1500   176441  -0.00015873/0.035528/+0.26108@1236764.510699  +0.21691/0.939/+2.7793@1178145.662357  +0.8568/1.2536/+3.4329@1177954.178379
-1000   176441  -0.00074896/0.034204/+0.23915@1415453.466115  -0.27061/0.89309/-2.0369@1397767.530714  +0.36891/0.92934/+2.2367@1361500.532749
 -500   176441  -0.00037072/0.034039/+0.26059@1657191.314568  -0.16037/0.8656/-1.8575@1547518.468974  +0.47869/0.97811/+2.2234@1674687.904487
    0   176441  -0.00037601/0.032581/+0.25433@1834670.232978  +0.026037/0.85421/+1.6744@1878507.827335  +0.6646/1.0842/+2.4291@1870105.151262
  500   176440  -0.00028007/0.031826/-0.24098@1945248.885228  +0.12155/0.86761/+1.7296@2067365.964123  +0.75968/1.1488/+2.5173@2067365.964123
 1000   176441  -5.2061e-05/0.031201/-0.22972@2261714.347565  +0.11697/0.87161/+1.7356@2142228.022927  +0.75479/1.1491/+2.5222@2196296.978006
 1500   176441  -0.00037711/0.030455/-0.23411@2365675.863525  +0.049767/0.86861/+1.6764@2284682.99665  +0.68732/1.1086/+2.4404@2332166.953987
 2000   176441  -0.00024548/0.030771/+0.2208@2458946.190437  -0.04722/0.87234/-1.7205@2575288.028485  +0.59004/1.0541/+2.3692@2522816.980659
 2500   176440  +6.1196e-05/0.030579/+0.25625@2724325.910944  -0.16883/0.89017/-1.8404@2772523.071395  +0.46806/0.99377/+2.2654@2665626.989099
```

</details>

<details>
<summary>M80</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.001195/0.34549/-2.7327@1092021  -1.1253e-05/0.13125/+0.81683@1709462  +2.1155e-05/0.3916/+2.3303@1170657  +0.37393/0.42532/+2.7468@1092021
-2000   182625  -0.0062158/0.40058/-2.7327@1092021  +9.4168e-05/0.14367/+0.7676@1077389  +0.0024511/0.41992/+2.3303@1170657  +0.42387/0.48155/+2.7468@1092021
-1500   182625  -0.0027998/0.37848/-2.2631@1293995  +1.8746e-05/0.13705/+0.73612@1281209  -9.4031e-05/0.40832/-2.1962@1276471  +0.40398/0.4584/+2.3518@1293995
-1000   182625  -0.0062358/0.36456/+2.1518@1415454  +0.00018224/0.13616/-0.73888@1530771  -0.0009709/0.40507/-2.236@1536331  +0.39153/0.44595/+2.1595@1415454
 -500   182625  -0.0022774/0.35214/+2.2722@1657192  -0.00013964/0.13354/+0.81683@1709462  -0.00066389/0.40005/+2.3097@1591084  +0.38199/0.43375/+2.29@1657192
    0   182625  -0.001755/0.34103/+2.5599@1834670  +7.5518e-05/0.12957/+0.75984@1886940  -0.00082941/0.39277/-2.1091@1878123  +0.37113/0.42149/+2.5706@1834670
  500   182625  +0.00015908/0.32926/-2.022@2077841  -5.2804e-05/0.12754/-0.74666@1943787  -0.00084583/0.3831/-1.9681@1956758  +0.36017/0.40873/+2.0604@2077841
 1000   182625  +0.0022636/0.32087/+1.9585@2255098  -0.0001282/0.12469/+0.72949@2095751  -0.00036817/0.38156/-2.0593@2158141  +0.35442/0.40071/+1.9926@2255098
 1500   182625  +0.00042613/0.31674/-1.9069@2365676  +2.7377e-05/0.12548/+0.76531@2273230  +0.0013062/0.37613/+2.0805@2303901  +0.35014/0.3962/+1.9616@2365676
 2000   182625  -0.00077206/0.3162/-2.0861@2498268  -0.00010519/0.1259/-0.69103@2554864  -0.00050795/0.37191/+1.9459@2570318  +0.34843/0.39476/+2.0983@2498268
 2500   182626  +0.005257/0.32414/+2.0826@2813904  -8.4728e-05/0.12759/+0.80594@2701482  +0.00073442/0.3741/-2.0502@2758485  +0.35364/0.4023/+2.0918@2813904

phase       API  Moon-only
  all   247371  +0.6259/4.0915/+22.715@1019205.848047  +0.0023042/0.67834/+4.5653@1092020.893471
-2000    24737  +2.9218/5.8838/+22.715@1019205.848047  +0.013022/0.79081/+4.5653@1092020.893471
-1500    24737  -3.6991/5.2766/-18.023@1259606.928338  +0.0059857/0.7451/+3.7349@1282286.258374
-1000    24737  +1.0265/4.2411/+14.834@1502429.401192  +0.011996/0.71353/+3.5074@1512447.881995
 -500    24738  +4.291/5.5036/+17.674@1666545.639769  +0.0040552/0.69102/-3.6441@1657192.245637
    0    24737  -0.087489/3.5424/-15.729@1892698.690404  +0.0032388/0.67082/-3.982@1834671.019269
  500    24737  -1.0434/3.1712/-14.893@1962937.177927  -0.0003628/0.64672/+3.4766@2077840.326071
 1000    24737  +0.93441/3.0096/+12.378@2163892.686965  -0.0051138/0.62969/-3.2642@2255098.044348
 1500    24737  +0.53167/2.7291/-11.808@2407446.433803  -0.0014722/0.619/+2.9021@2365675.017555
 2000    24737  +0.11559/2.7358/-12.81@2458918.242289  +0.00092409/0.61888/+3.2015@2498267.378637
 2500    24737  +1.2678/3.1729/-13.249@2814289.292083  -0.0092313/0.63511/-3.2963@2796378.948761

sign        API
  all   802112  +0.0021597/0.62323/+4.0555@1092020.341035
-2000    80211  +0.011314/0.72428/+4.0555@1092020.341035
-1500    80211  +0.0050635/0.68347/+3.5332@1293995.068534
-1000    80211  +0.011347/0.6568/-3.2371@1415453.437719
 -500    80212  +0.0041313/0.63436/-3.4502@1657192.18631
    0    80211  +0.0031787/0.61523/-3.8282@1834670.902406
  500    80211  -0.00031067/0.5935/-3.006@1908821.595694
 1000    80211  -0.0041376/0.57928/-3.0546@2255097.735976
 1500    80212  -0.0007924/0.5713/+2.649@2390999.455991
 2000    80211  +0.0013889/0.56998/+3.1192@2498268.606414
 2500    80211  -0.0095856/0.584/-3.2659@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -0.00032458/0.027268/-0.24106@1092021.231673  +0.23468/1.2241/+6.5912@994598.312929  +0.87316/1.4869/+7.2214@994598.312929
-2000   176440  -0.00063087/0.031596/-0.24106@1092021.231673  +2.4626/2.8302/+6.5912@994598.312929  +3.1028/3.4024/+7.2214@994598.312929
-1500   176441  -0.00029479/0.029636/+0.21272@1201741.587786  +0.21678/0.93862/+2.7709@1178309.202647  +0.85666/1.2533/+3.4093@1177954.178379
-1000   176441  -0.00074297/0.028881/+0.1933@1415454.522463  -0.2706/0.89294/-2.0322@1397768.565522  +0.36891/0.9292/+2.2325@1361500.532749
 -500   176441  -0.00019447/0.02792/+0.21152@1657191.314568  -0.1602/0.86549/-1.8635@1547518.468974  +0.47886/0.97813/+2.2012@1674687.904487
    0   176441  -0.00049603/0.026895/+0.24062@1834670.232978  +0.025917/0.85395/+1.6359@1878507.827335  +0.66448/1.0839/+2.4223@1870132.055373
  500   176440  -0.00021517/0.02606/-0.18917@2077840.817534  +0.12161/0.86731/+1.7057@2012942.004136  +0.75974/1.1486/+2.4951@2053677.46156
 1000   176441  -0.00014326/0.02538/-0.16922@2181582.88622  +0.11688/0.87142/+1.7242@2223699.931221  +0.7547/1.1489/+2.5051@2196296.978006
 1500   176441  -0.00029891/0.025112/-0.19544@2365675.863525  +0.049845/0.86849/+1.6453@2284681.957926  +0.6874/1.1086/+2.4394@2325581.968772
 2000   176441  -0.00029316/0.024999/-0.18568@2516178.19265  -0.047268/0.8721/-1.6973@2575288.028485  +0.59/1.0539/+2.3492@2461644.478703
 2500   176440  +6.3798e-05/0.025359/+0.2136@2813904.202678  -0.16883/0.89005/-1.839@2772523.071395  +0.46806/0.99366/+2.2502@2651746.985062
```

</details>

<details>
<summary>F32</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0010248/0.60404/+3.9509@1224776  -5.6586e-06/0.20159/+1.1807@1146549  +2.4908e-05/0.7065/+4.3582@1170657  +0.64895/0.74239/+3.9743@1224776
-2000   182625  -0.010862/0.66329/+3.7998@1047297  +3.8494e-05/0.23292/+1.1807@1146549  +0.0023757/0.74999/+4.3582@1170657  +0.71/0.81133/+3.8541@1047297
-1500   182625  +0.00041939/0.64162/+3.9509@1224776  -0.00016726/0.22374/+1.0807@1236350  -0.00029971/0.7381/+4.3091@1303249  +0.69121/0.78778/+3.9743@1224776
-1000   182625  +0.0030334/0.61672/-3.6608@1403140  +0.00039501/0.20887/+1.0361@1452957  -0.00061813/0.72274/-4.1218@1536330  +0.6637/0.75922/+3.6654@1403140
 -500   182625  -0.0028366/0.61834/+3.7742@1657192  -0.00011423/0.19905/+1.0813@1540664  -0.00078974/0.71605/+3.9743@1591084  +0.6609/0.756/+3.813@1657192
    0   182625  -0.002697/0.59196/+3.6379@1847841  -0.00016411/0.19623/+1.1042@1744484  -0.0009691/0.70115/-3.8415@1726980  +0.6382/0.72964/+3.6822@1847841
  500   182625  -0.0011663/0.59323/+3.4522@1921993  +0.00010671/0.19345/+0.91931@2008045  -0.00074756/0.69633/+3.7761@1972412  +0.63739/0.72852/+3.5962@1921993
 1000   182625  +0.0029411/0.58705/+3.4858@2112642  -1.0508e-06/0.18925/+1.0378@2254713  -0.00031913/0.69447/+3.8527@2231011  +0.6312/0.72188/+3.5322@2112642
 1500   182625  +0.0025258/0.5709/+3.4186@2445747  -0.00022726/0.18875/+0.93564@2432191  +0.0013169/0.68223/-3.928@2338057  +0.61823/0.70528/+3.4997@2445747
 2000   182625  -3.012e-05/0.58153/-3.4317@2570349  -3.4897e-05/0.18895/+0.97039@2522152  -0.00071546/0.68213/+4.0322@2499090  +0.62426/0.7139/+3.4613@2570349
 2500   182626  -0.0015756/0.5686/+3.5898@2724326  +0.000112/0.18908/+0.99745@2675140  +0.0010153/0.67793/+4.1029@2724329  +0.61444/0.70236/+3.6259@2724326

phase       API  Moon-only
  all   247371  +0.62557/4.1897/+23.827@1007880.877266  +0.0019041/1.2098/-6.683@1224776.098241
-2000    24737  +2.9308/5.987/+23.827@1007880.877266  +0.021785/1.323/-6.4875@1047297.203764
-1500    24737  -3.7056/5.3658/-18.698@1259606.928338  -0.00025536/1.2857/-6.683@1224776.098241
-1000    24737  +1.0078/4.3135/-16.192@1357368.417101  -0.0064356/1.2352/+6.3042@1403140.181766
 -500    24738  +4.2925/5.5995/+18.381@1631743.898645  +0.0050879/1.2413/+6.103@1581829.948039
    0    24737  -0.085594/3.6377/-17.425@1899726.972724  +0.0050208/1.1906/-5.6061@1847841.730329
  500    24737  -1.0407/3.2987/-15.783@1922347.547246  +0.0022444/1.1913/-5.8909@1921992.876767
 1000    24737  +0.93278/3.1037/+13.686@2104624.76041  -0.0065588/1.177/-5.5353@2112642.359301
 1500    24737  +0.52763/2.88/-14.044@2407446.433803  -0.0055919/1.1424/-5.6556@2445747.529144
 2000    24737  +0.11444/2.8262/-15.102@2458918.242289  -0.00054122/1.1614/-5.3703@2458918.242289
 2500    24737  +1.2815/3.3025/+14.805@2648866.224358  +0.0042865/1.1365/+5.2064@2685513.45059

sign        API
  all   802112  +0.0018503/1.0894/-6.2637@1224776.049161
-2000    80211  +0.019802/1.196/-6.0758@1047297.328208
-1500    80211  -0.00081679/1.1588/-6.2637@1224776.049161
-1000    80211  -0.0055318/1.1115/+5.8424@1403140.091664
 -500    80212  +0.0051529/1.1146/+5.9042@1581830.13459
    0    80211  +0.0048948/1.0678/+5.2685@1855667.46291
  500    80211  +0.0020976/1.0697/-5.5163@1921992.827
 1000    80211  -0.0053662/1.0591/+4.797@2237793.886459
 1500    80212  -0.0046193/1.03/-5.2434@2355176.61787
 2000    80211  +3.8607e-05/1.0484/+5.1075@2570348.089276
 2500    80211  +0.0028507/1.0253/-5.2862@2775603.465356

rise        shared  true axes  WGS84
  all  1764407  -0.00032868/0.046931/+0.38733@1047297.817744  +0.23467/1.2249/+6.6099@994598.312929  +0.87316/1.4876/+7.24@994598.312929
-2000   176440  -0.00096109/0.051977/+0.38733@1047297.817744  +2.4623/2.8308/+6.6099@994598.312929  +3.1025/3.4028/+7.24@994598.312929
-1500   176441  -7.211e-05/0.050222/+0.3727@1224775.610993  +0.217/0.94051/+2.8475@1178309.202647  +0.85689/1.2548/+3.4735@1177954.178379
-1000   176441  -0.00013864/0.048075/-0.33542@1480729.956797  -0.27/0.89368/-2.0557@1397767.530714  +0.36952/0.93027/+2.2361@1423029.045138
 -500   176441  -0.00028626/0.047986/+0.36543@1645203.464801  -0.16029/0.86641/-1.9256@1547518.468974  +0.47877/0.97897/+2.2795@1674687.904487
    0   176441  -0.00054886/0.04594/+0.33236@1847841.271257  +0.025864/0.85501/+1.6999@1878507.827335  +0.66443/1.0846/+2.4749@1870105.151262
  500   176440  -0.00030982/0.046179/+0.33965@2026531.337599  +0.12152/0.86841/+1.7594@2074115.528077  +0.75965/1.1495/+2.5658@1999391.157615
 1000   176441  -9.9508e-05/0.04537/+0.31026@2112642.21941  +0.11693/0.87232/+1.7607@2210176.987068  +0.75474/1.1495/+2.5426@2141872.998537
 1500   176441  -0.00015168/0.044113/+0.33459@2446958.337213  +0.049992/0.86937/+1.6653@2400470.936773  +0.68755/1.1095/+2.4608@2271157.9888
 2000   176441  -0.00026857/0.044987/+0.30072@2598124.255113  -0.047243/0.87298/-1.7823@2575288.028485  +0.59002/1.0546/+2.4439@2522790.075604
 2500   176440  -0.00045031/0.043777/+0.34421@2724325.910944  -0.16934/0.89094/-1.8617@2779080.109306  +0.46755/0.99425/+2.2865@2665626.989099
```

</details>

<details>
<summary>F128</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011046/0.30264/+2.3099@1834670  -1.1289e-05/0.12451/+0.80172@1683120  -3.5556e-05/0.35749/+2.1185@1170657  +0.33532/0.37959/+2.3257@1834670
-2000   182625  -0.0047964/0.32343/-2.0069@1092021  +5.4093e-05/0.1322/+0.77769@1016025  +0.0015418/0.37532/+2.1185@1170657  +0.35762/0.40348/+2.0104@1092021
-1500   182625  -0.0060391/0.31207/+2.0735@1236736  -5.6226e-05/0.12754/+0.71456@1319318  +0.00020342/0.36801/-1.9475@1254260  +0.3456/0.39099/+2.1212@1236736
-1000   182625  -0.0065833/0.31008/-1.7951@1489769  +9.0928e-05/0.12933/-0.73266@1530771  -0.0005972/0.36781/-1.9592@1536331  +0.34392/0.38999/+1.8438@1489770
 -500   182625  -0.0010406/0.30924/+2.1603@1657192  -0.00021198/0.12832/+0.80172@1683120  -0.00098832/0.36712/+2.0448@1595439  +0.34395/0.38879/+2.1696@1657192
    0   182625  +0.0003179/0.30828/+2.3099@1834670  +4.7598e-05/0.12536/+0.75642@1886940  -0.00099512/0.36147/-2.0054@1878123  +0.34008/0.38541/+2.3257@1834670
  500   182625  +0.00060161/0.29597/+1.896@1908822  -2.4734e-05/0.12394/-0.70798@1943787  -0.0006158/0.35172/+1.881@2057474  +0.32943/0.37249/+1.9279@1981866
 1000   182625  -0.00055865/0.29374/+1.9611@2112642  -5.2342e-05/0.12115/+0.74679@2199934  +8.9451e-06/0.35107/+1.8304@2189019  +0.32762/0.3696/+1.9806@2112642
 1500   182625  -0.00082744/0.29/-1.9785@2365676  +0.00012441/0.12041/+0.75766@2281055  +0.00030531/0.34565/+2.0149@2303901  +0.32299/0.36492/+2.0274@2365676
 2000   182625  +0.00078284/0.28713/-1.9525@2498268  -2.6982e-05/0.11849/-0.66003@2554864  +0.00047325/0.34133/+1.7208@2495812  +0.319/0.36085/+1.9597@2498268
 2500   182626  +0.0070969/0.29444/+2.0577@2813904  -5.765e-05/0.11746/+0.79193@2701482  +0.00030818/0.34354/+1.925@2724328  +0.32296/0.36701/+2.0728@2813904

phase       API  Moon-only
  all   247371  +0.62569/4.0613/+22.515@998733.979513  +0.0021167/0.60416/-3.7094@1834671.019269
-2000    24737  +2.9191/5.8179/+22.515@998733.979513  +0.010188/0.65016/+3.3351@1092020.893471
-1500    24737  -3.6927/5.2272/-17.738@1259606.928338  +0.012326/0.62425/-3.5273@1236735.874488
-1000    24737  +1.0272/4.2157/+15.071@1502429.401192  +0.01267/0.61713/+2.9433@1512447.881995
 -500    24738  +4.2885/5.485/+17.289@1666545.639769  +0.0016075/0.61654/-3.4944@1657192.245637
    0    24737  -0.091648/3.5258/-15.585@1892698.690404  -0.00085406/0.61489/-3.7094@1834671.019269
  500    24737  -1.0445/3.1513/-14.824@1922347.547246  -0.0012351/0.59091/-3.2236@1908822.172245
 1000    24737  +0.93994/2.9963/+12.459@2104624.76041  +0.00042239/0.58631/-3.2307@2112642.359301
 1500    24737  +0.53413/2.7113/+11.811@2334402.242389  +0.00098963/0.5762/-3.0602@2303897.008898
 2000    24737  +0.11252/2.711/-12.673@2458918.242289  -0.0021393/0.57191/+2.9662@2498267.378637
 2500    24737  +1.2642/3.1423/-13.251@2814289.292083  -0.012809/0.5887/-3.0262@2796378.948761

sign        API
  all   802112  +0.0019955/0.54549/-3.5538@1834670.902406
-2000    80211  +0.0087244/0.58464/+2.8651@1092020.341035
-1500    80211  +0.010971/0.56277/-3.2611@1236735.955316
-1000    80211  +0.01198/0.55826/+2.807@1397766.796175
 -500    80212  +0.0018776/0.55685/-3.3013@1657192.18631
    0    80211  -0.00059676/0.55548/-3.5538@1834670.902406
  500    80211  -0.0011164/0.5331/+2.9356@1945248.060309
 1000    80211  +0.0010034/0.53006/-2.8005@2112642.776861
 1500    80212  +0.0014896/0.52264/-2.8018@2303896.371979
 2000    80211  -0.0014418/0.51724/+2.9272@2498268.606414
 2500    80211  -0.012936/0.52999/-3.2159@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -0.00031775/0.024185/+0.21705@1834670.232978  +0.23468/1.2242/+6.6049@994598.312929  +0.87317/1.4869/+7.235@994598.312929
-2000   176440  -0.00051443/0.025867/-0.18025@1092021.231673  +2.4628/2.8303/+6.6049@994598.312929  +3.1029/3.4025/+7.235@994598.312929
-1500   176441  -0.00051715/0.024958/+0.19951@1236764.510699  +0.21655/0.93866/+2.7655@1178309.202647  +0.85644/1.2532/+3.4138@1177954.178379
-1000   176441  -0.00076816/0.024858/-0.17609@1489769.010943  -0.27063/0.89311/-2.0154@1397768.565522  +0.36889/0.92935/+2.2279@1361500.532749
 -500   176441  -0.00010489/0.024869/+0.19623@1657191.314568  -0.16011/0.8654/-1.8569@1547518.468974  +0.47895/0.97811/+2.2024@1674687.904487
    0   176441  -0.00034434/0.02451/+0.21705@1834670.232978  +0.026069/0.85383/+1.6383@1878507.827335  +0.66463/1.0839/+2.4042@1870132.055373
  500   176440  -0.00019097/0.023683/-0.1838@1945248.885228  +0.12164/0.86733/+1.7068@2040343.958285  +0.75977/1.1487/+2.4945@2006001.996472
 1000   176441  -0.00034627/0.02353/+0.17341@2112642.21941  +0.11668/0.87147/+1.7248@2223699.931221  +0.7545/1.1488/+2.497@2196296.978006
 1500   176441  -0.00038898/0.02325/-0.20254@2365675.863525  +0.049755/0.86864/+1.6438@2285036.999136  +0.68731/1.1086/+2.4237@2271157.9888
 2000   176441  -0.00018971/0.022884/-0.17703@2516178.19265  -0.047165/0.87217/-1.6763@2575288.028485  +0.5901/1.054/+2.3464@2454868.008889
 2500   176440  +0.00018741/0.023269/+0.21291@2813904.202678  -0.16871/0.89007/-1.8353@2813424.090284  +0.46818/0.99375/+2.2476@2651746.985062
```

</details>

<details>
<summary>F256</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011227/0.17468/-1.2554@1293995  -1.8733e-05/0.077295/+0.61767@1336844  -3.6378e-05/0.22059/+1.263@1883473  +0.19906/0.22489/+1.3033@1293995
-2000   182625  -0.0034151/0.18559/-1.0899@1056995  -0.00011449/0.085097/+0.52523@1016024  +0.0015246/0.22946/+1.1649@1092844  +0.21203/0.23859/+1.1126@1056995
-1500   182625  -0.005575/0.17438/-1.2554@1293995  +7.3714e-05/0.079614/+0.61767@1336844  +0.00021833/0.22208/+1.208@1346903  +0.20043/0.22586/+1.3033@1293995
-1000   182625  -0.0067803/0.17102/-1.0847@1500710  -5.5242e-05/0.07978/+0.49973@1379827  -0.00060101/0.22259/+1.1565@1387264  +0.19727/0.22356/+1.1095@1500710
 -500   182625  -0.0022768/0.18188/-1.2083@1581830  -0.00011198/0.077716/+0.56856@1683120  -0.00097463/0.22595/+1.1587@1595439  +0.20591/0.2322/+1.2136@1581830
    0   182625  +0.0020737/0.18027/+1.2071@1878509  +3.7694e-05/0.07494/+0.51569@1860599  -0.0010062/0.22614/+1.263@1883473  +0.20366/0.22999/+1.2268@1878509
  500   182625  -0.00080311/0.17046/+1.0099@1981481  -9.1925e-06/0.075142/+0.55584@1934750  -0.00061885/0.21609/+1.0355@2040947  +0.19445/0.21958/+1.0168@1981481
 1000   182625  -0.00023388/0.17331/-1.0683@2164111  -4.0053e-05/0.074883/+0.50632@2138570  -6.3036e-07/0.21829/-1.0922@2158141  +0.19743/0.22232/+1.1005@2164111
 1500   182625  -0.0019163/0.17179/+1.0195@2303897  +7.1529e-05/0.076185/+0.5581@2281026  +0.00032195/0.21413/+1.2213@2303901  +0.19529/0.22042/+1.0383@2303897
 2000   182625  +0.0022673/0.16363/-1.0307@2499093  -5.2487e-05/0.074972/+0.44919@2484846  +0.00046538/0.21388/+1.0794@2583105  +0.18952/0.21363/+1.059@2499093
 2500   182626  +0.0054323/0.17344/+1.1884@2816386  +1.3177e-05/0.073937/+0.54795@2701482  +0.00030734/0.21662/+1.186@2724328  +0.19463/0.22173/+1.1888@2816386

phase       API  Moon-only
  all   247371  +0.62553/4.032/+22.558@998733.979513  +0.0020222/0.33932/-2.0143@1878509.286451
-2000    24737  +2.9153/5.7813/+22.558@998733.979513  +0.006508/0.36424/+1.77@1080282.400675
-1500    24737  -3.6947/5.1982/-17.666@1259606.928338  +0.010671/0.34223/+2.0031@1293995.297256
-1000    24737  +1.0274/4.1825/-14.82@1374783.997761  +0.012779/0.33335/+1.8271@1500709.369186
 -500    24738  +4.2911/5.4654/+17.733@1672526.037481  +0.0041521/0.35515/+2.0112@1714422.294898
    0    24737  -0.094668/3.4967/-15.566@1892698.690404  -0.0039501/0.34915/-2.0143@1878509.286451
  500    24737  -1.0413/3.1217/-14.523@1922347.547246  +0.0019878/0.33045/+1.6862@2077840.326071
 1000    24737  +0.93933/2.9715/+12.416@2104624.76041  +0.00011687/0.33484/+1.4347@2187369.266414
 1500    24737  +0.53646/2.6821/+11.361@2279209.640926  +0.0033223/0.33105/-1.7195@2303897.008898
 2000    24737  +0.10945/2.6733/-11.778@2540038.783315  -0.0052123/0.31631/+1.4579@2498267.378637
 2500    24737  +1.2668/3.1018/+12.492@2689426.496988  -0.010153/0.33386/-1.965@2816385.524802

sign        API
  all   802112  +0.0020283/0.31452/+1.95@1293995.068534
-2000    80211  +0.0062061/0.33452/+1.6535@1056994.555833
-1500    80211  +0.010136/0.3145/+1.95@1293995.068534
-1000    80211  +0.012332/0.30721/+1.6941@1498256.019195
 -500    80212  +0.0041314/0.32782/+1.907@1654929.504448
    0    80211  -0.0037965/0.32457/-1.8348@1837124.913339
  500    80211  +0.0014457/0.30677/-1.5777@1981481.223179
 1000    80211  +0.00040884/0.31238/-1.6963@2234517.284169
 1500    80212  +0.0034715/0.30924/+1.555@2371466.5431
 2000    80211  -0.004145/0.29456/+1.6139@2499093.1982
 2500    80211  -0.0099059/0.31162/-1.86@2816357.854279

rise        shared  true axes  WGS84
  all  1764407  -0.00032556/0.014187/+0.11819@2813904.202678  +0.23468/1.224/+6.576@994626.257423  +0.87316/1.4868/+7.2@994625.228076
-2000   176440  -0.00040111/0.015253/-0.097366@1072649.232971  +2.4629/2.8303/+6.576@994626.257423  +3.103/3.4026/+7.2@994625.228076
-1500   176441  -0.00049612/0.014337/-0.098343@1282315.056882  +0.21657/0.93836/+2.7289@1177954.178379  +0.85646/1.253/+3.389@1177954.178379
-1000   176441  -0.00075302/0.014087/-0.10037@1496000.050255  -0.27061/0.89268/-1.9841@1411483.982161  +0.3689/0.92894/+2.2204@1361692.00834
 -500   176441  -0.00023981/0.014665/-0.10098@1654929.799614  -0.16024/0.86518/-1.8577@1540769.950377  +0.47882/0.97783/+2.1656@1720381.080993
    0   176441  -0.00022888/0.01435/+0.097923@1834670.232978  +0.026184/0.85363/+1.5972@1878507.827335  +0.66475/1.0838/+2.3864@1876880.572553
  500   176440  -0.00029735/0.013747/-0.096802@1915988.04176  +0.12153/0.8672/+1.6874@2039962.015602  +0.75966/1.1485/+2.4852@2006001.996472
 1000   176441  -0.00036375/0.014137/+0.093382@2257552.302221  +0.11666/0.87118/+1.6887@2101325.98521  +0.75448/1.1486/+2.4856@2128348.016181
 1500   176441  -0.00044915/0.013956/+0.10106@2303897.79692  +0.049695/0.86829/+1.6415@2291620.95447  +0.68725/1.1083/+2.4249@2277742.976281
 2000   176441  -9.9317e-05/0.013369/-0.099749@2516178.19265  -0.047074/0.87195/-1.6456@2575288.028485  +0.59019/1.0539/+2.3482@2461452.994714
 2500   176440  +7.2883e-05/0.013879/+0.11819@2813904.202678  -0.16882/0.88998/-1.8083@2813424.090284  +0.46807/0.99359/+2.2478@2651938.466595
```

</details>

<details>
<summary>M256</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011074/0.15975/+1.157@2813904  -1.9127e-05/0.069664/+0.5537@1319318  -3.5533e-05/0.2052/+1.1512@1092844  +0.18251/0.20628/+1.17@2813904
-2000   182625  -0.0029021/0.17194/-0.98474@1092021  -0.00012185/0.077899/+0.48077@1016024  +0.0015404/0.21306/+1.1512@1092844  +0.19628/0.22081/+1.0109@1092021
-1500   182625  -0.0056632/0.15899/-1.112@1293995  +7.4797e-05/0.072861/+0.5537@1319318  +0.00020951/0.20552/+1.0922@1234067  +0.18358/0.20688/+1.1637@1293995
-1000   182625  -0.0073488/0.15504/-0.96618@1397766  -4.9716e-05/0.071511/-0.4813@1530771  -0.00059638/0.20638/+1.0607@1387264  +0.17974/0.20372/+0.96375@1397766
 -500   182625  -0.0023645/0.16717/-1.0822@1581830  -0.00011933/0.069619/+0.50084@1683120  -0.00097893/0.21059/+1.0895@1715859  +0.1894/0.21365/+1.1176@1593539
    0   182625  +0.0029903/0.16534/+1.1297@1878509  +4.3386e-05/0.067101/+0.45703@1860599  -0.0010037/0.21096/+1.1348@1883473  +0.18731/0.21141/+1.1496@1878509
  500   182625  -0.0012381/0.15349/-1.0581@2077841  -1.0251e-05/0.066711/+0.48099@1934750  -0.00062028/0.20062/+1.0131@1981043  +0.1764/0.19912/+1.0808@2077841
 1000   182625  -0.00076901/0.15825/-0.89385@2132013  -4.5333e-05/0.06646/+0.43644@2138570  +3.2449e-06/0.20323/-1.039@2256966  +0.18038/0.20345/+0.91435@2132013
 1500   182625  -0.001514/0.15647/-0.88411@2390995  +7.925e-05/0.068483/+0.5023@2281026  +0.0003182/0.19927/+1.1074@2303901  +0.17839/0.20161/+0.91651@2390995
 2000   182625  +0.0028895/0.1487/-0.98742@2499093  -5.9783e-05/0.068021/+0.41019@2484846  +0.00046797/0.19923/+1.022@2583105  +0.17351/0.1955/+1.0188@2499093
 2500   182626  +0.0048458/0.16072/+1.157@2813904  +1.7561e-05/0.06713/+0.52382@2718979  +0.00030468/0.20256/+1.0839@2724328  +0.18015/0.2055/+1.17@2813904

phase       API  Moon-only
  all   247371  +0.62543/4.0263/+22.557@998733.979513  +0.0019926/0.31235/-1.8866@1878509.286451
-2000    24737  +2.9143/5.7767/+22.557@998733.979513  +0.005526/0.33919/+1.6495@1092020.893471
-1500    24737  -3.6946/5.1945/-17.639@1259606.928338  +0.010833/0.314/+1.7746@1293995.297256
-1000    24737  +1.0281/4.1758/-14.998@1374783.997761  +0.013887/0.30455/+1.5719@1397765.871266
 -500    24738  +4.2912/5.4618/+17.513@1672526.037481  +0.0043038/0.32792/+1.8384@1593539.046913
    0    24737  -0.096569/3.492/-15.583@1892698.690404  -0.0057583/0.32242/-1.8866@1878509.286451
  500    24737  -1.0406/3.1086/-14.372@1922347.547246  +0.0028507/0.29973/+1.8131@2077840.326071
 1000    24737  +0.94041/2.9664/+12.404@2104624.76041  +0.0011973/0.30781/+1.3358@2152538.409139
 1500    24737  +0.53566/2.6744/+11.471@2279209.640926  +0.0025282/0.3038/-1.4875@2303897.008898
 2000    24737  +0.10824/2.6618/-11.542@2540038.783315  -0.0064268/0.28966/+1.4706@2498267.378637
 2500    24737  +1.268/3.0968/+12.395@2689426.496988  -0.0090151/0.31135/-1.7453@2816385.524802

sign        API
  all   802112  +0.0020006/0.28744/-1.8176@2813903.850565
-2000    80211  +0.0052738/0.30984/+1.5634@1039726.280378
-1500    80211  +0.010296/0.28635/+1.7266@1293995.068534
-1000    80211  +0.013367/0.27842/+1.5193@1397766.796175
 -500    80212  +0.0042897/0.30098/+1.7026@1581830.13459
    0    80211  -0.0054659/0.2977/-1.6818@1878508.565564
  500    80211  +0.0022397/0.27597/+1.523@2077839.803197
 1000    80211  +0.0013832/0.28486/-1.4572@2234517.284169
 1500    80212  +0.0027386/0.2814/+1.3768@2335833.04944
 2000    80211  -0.0052785/0.26756/+1.5663@2499093.1982
 2500    80211  -0.0088375/0.2888/-1.8176@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -0.00032393/0.012931/+0.12481@2813904.202678  +0.23468/1.224/+6.5727@994626.257423  +0.87316/1.4868/+7.2062@994625.228076
-2000   176440  -0.00038047/0.014074/-0.087601@1072649.232971  +2.4629/2.8304/+6.5727@994626.257423  +3.103/3.4026/+7.2062@994625.228076
-1500   176441  -0.00051079/0.01303/+0.099106@1241475.159916  +0.21656/0.93824/+2.7225@1178337.145783  +0.85645/1.2529/+3.38@1177954.178379
-1000   176441  -0.00073529/0.012764/-0.091324@1489769.010943  -0.2706/0.89269/-1.9779@1418232.501565  +0.36892/0.92895/+2.2218@1361692.00834
 -500   176441  -0.0003488/0.013392/-0.086914@1651241.965127  -0.16035/0.86512/-1.8441@1540578.474877  +0.47871/0.97771/+2.1626@1720737.140164
    0   176441  -5.0494e-05/0.013082/+0.093834@1834670.232978  +0.026363/0.85359/+1.5933@1878507.827335  +0.66493/1.0839/+2.383@1870132.055373
  500   176440  -0.0004136/0.01234/-0.10033@2077840.817534  +0.12141/0.86713/+1.6838@1992477.020154  +0.75955/1.1484/+2.4865@1992477.020154
 1000   176441  -0.00037096/0.012839/+0.088131@2141463.135522  +0.11666/0.87115/+1.6864@2094386.991294  +0.75447/1.1486/+2.4994@2128348.016181
 1500   176441  -0.00039937/0.012728/-0.090627@2371876.832862  +0.049745/0.86824/+1.6431@2291620.95447  +0.6873/1.1083/+2.4238@2271157.9888
 2000   176441  -0.00010544/0.012159/-0.082294@2516178.19265  -0.04708/0.87194/-1.6399@2629713.0303  +0.59018/1.0539/+2.3612@2461452.994714
 2500   176440  +7.5929e-05/0.012803/+0.12481@2813904.202678  -0.16882/0.88992/-1.8106@2813424.090284  +0.46807/0.99353/+2.2355@2651746.985062
```

</details>

<details>
<summary>F384</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0010836/0.12908/+0.93449@2813904  -2.0817e-05/0.058285/+0.50001@1319318  -3.7203e-05/0.14904/+0.8584@1099429  +0.14437/0.16276/+0.93794@2813904
-2000   182625  -0.0031324/0.14133/-0.92987@1080254  -0.00010154/0.065028/-0.38062@994201  +0.0015429/0.15759/+0.8584@1099429  +0.15745/0.17716/+0.92835@1080254
-1500   182625  -0.0049813/0.12474/-0.86363@1282315  +7.0559e-05/0.061096/+0.50001@1319318  +0.00018769/0.14746/+0.82577@1346902  +0.14237/0.16001/+0.89868@1293995
-1000   182625  -0.0073026/0.12473/-0.84417@1500710  -6.1858e-05/0.059458/+0.43248@1471503  -0.00058434/0.1493/-0.77675@1488944  +0.14144/0.15992/+0.85317@1500710
 -500   182625  -0.0026076/0.13088/-0.89174@1588416  -9.4974e-05/0.058002/+0.42776@1683120  -0.00094661/0.14979/+0.82448@1715859  +0.14624/0.16432/+0.90419@1588416
    0   182625  +0.0032948/0.13784/+0.79181@1789784  +1.6345e-05/0.056378/+0.39989@1886940  -0.00098915/0.15664/+0.84631@1883473  +0.15179/0.17108/+0.7949@1789784
  500   182625  -0.0010388/0.12172/-0.86102@2077841  +7.6025e-06/0.056815/+0.44161@1917224  -0.00068289/0.14381/+0.74226@1981043  +0.13797/0.15499/+0.86167@2077841
 1000   182625  -0.0010666/0.13073/-0.73546@2152790  -4.5584e-05/0.056687/+0.38552@2103547  -2.5653e-06/0.1482/+0.74233@2162678  +0.14486/0.16326/+0.76683@2152790
 1500   182625  -0.0018072/0.126/+0.75735@2303897  +5.4861e-05/0.056279/+0.44027@2281026  +0.00036296/0.14378/+0.82887@2303901  +0.14041/0.15817/+0.78976@2303897
 2000   182625  +0.0027197/0.12318/-0.80438@2499093  -1.1604e-05/0.055734/+0.37644@2484846  +0.00046233/0.14493/+0.77803@2499090  +0.13914/0.15604/+0.82774@2499093
 2500   182626  +0.0050858/0.12821/+0.93449@2813904  -4.1978e-05/0.056716/+0.44685@2718979  +0.00027766/0.14819/+0.77437@2805449  +0.14204/0.1613/+0.93794@2813904

phase       API  Moon-only
  all   247371  +0.62549/4.0149/+23.035@998733.979513  +0.001977/0.25191/+1.5304@1080282.400675
-2000    24737  +2.915/5.7626/+23.035@998733.979513  +0.0061041/0.27307/+1.5304@1080282.400675
-1500    24737  -3.6957/5.1795/-17.227@1259606.928338  +0.0096486/0.24531/+1.4979@1282315.711086
-1000    24737  +1.0283/4.1664/+14.9@1493695.832647  +0.0137/0.2456/+1.3976@1500709.369186
 -500    24738  +4.2917/5.4582/+17.344@1672526.037481  +0.0047205/0.25612/+1.4796@1588415.314719
    0    24737  -0.097005/3.4789/-15.35@1892698.690404  -0.0062254/0.26823/-1.2545@1789784.584129
  500    24737  -1.0407/3.0936/-14.037@1922347.547246  +0.0025706/0.23859/+1.4296@2077840.326071
 1000    24737  +0.94095/2.9484/+12.451@2193349.438548  +0.0017319/0.25255/+1.2123@2152789.130166
 1500    24737  +0.53607/2.6679/+11.303@2279209.640926  +0.0029376/0.24613/-1.2763@2303897.008898
 2000    24737  +0.1086/2.6519/-11.756@2540038.783315  -0.0060623/0.24054/+1.3469@2499065.031008
 2500    24737  +1.2676/3.0812/+12.155@2689426.496988  -0.0093565/0.25063/-1.3891@2814289.292083

sign        API
  all   802112  +0.0019574/0.23298/-1.4624@2813903.850565
-2000    80211  +0.0056969/0.25567/+1.4518@1080253.79777
-1500    80211  +0.0090523/0.22503/+1.4093@1282314.90478
-1000    80211  +0.013283/0.22452/+1.3185@1500710.009937
 -500    80212  +0.0047324/0.23623/+1.3098@1593539.78297
    0    80211  -0.0060196/0.2489/-1.2331@1789783.923486
  500    80211  +0.001876/0.21988/+1.2042@2048990.35957
 1000    80211  +0.0019256/0.23588/+1.1723@2152789.568958
 1500    80212  +0.0032728/0.22733/-1.1596@2303896.371979
 2000    80211  -0.0049701/0.22262/+1.296@2499093.1982
 2500    80211  -0.0092752/0.23109/-1.4624@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -6.5583e-05/0.010517/+0.09893@2813904.202678  +0.23494/1.224/+6.5765@994626.257423  +0.87342/1.4868/+7.2098@994625.228076
-2000   176440  -0.00026331/0.011605/-0.075836@1079840.845487  +2.463/2.8303/+6.5765@994626.257423  +3.1032/3.4026/+7.2098@994625.228076
-1500   176441  -0.00028495/0.010358/+0.077484@1346898.976763  +0.21679/0.93801/+2.7256@1177954.178379  +0.85667/1.2528/+3.3857@1177954.178379
-1000   176441  -0.00052453/0.010295/-0.076111@1414877.971828  -0.27039/0.89248/-1.9739@1411483.982161  +0.36913/0.92891/+2.2298@1361692.00834
 -500   176441  -0.00012774/0.010626/-0.082108@1651241.965127  -0.16013/0.865/-1.8502@1540578.474877  +0.47893/0.97776/+2.1669@1674331.858869
    0   176441  +0.0002484/0.010928/+0.075531@1802348.747536  +0.026661/0.85363/+1.5861@1877072.056391  +0.66523/1.0841/+2.3938@1870132.055373
  500   176440  -0.0001116/0.0099245/-0.081379@2077840.817534  +0.12172/0.86718/+1.6861@2006001.996472  +0.75985/1.1486/+2.4915@2006001.996472
 1000   176441  -8.3876e-05/0.010659/-0.070763@2181581.825886  +0.11694/0.87117/+1.6819@2101325.98521  +0.75476/1.1487/+2.4794@2128348.016181
 1500   176441  -0.00010765/0.010276/+0.077868@2303896.738672  +0.050036/0.86823/+1.6411@2271157.9888  +0.68759/1.1085/+2.4371@2271157.9888
 2000   176441  +0.00019766/0.010078/-0.062827@2516178.19265  -0.046777/0.87188/-1.631@2629713.0303  +0.59049/1.054/+2.3536@2461452.994714
 2500   176440  +0.00040177/0.010317/+0.09893@2813904.202678  -0.16849/0.88984/-1.7974@2806485.100063  +0.4684/0.99366/+2.2312@2651746.985062
```

</details>

<details>
<summary>F544</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011656/0.10245/-0.75278@1293995  -2.0809e-05/0.043871/+0.32666@1319318  -4.0457e-05/0.10641/+0.59228@2499090  +0.11075/0.12517/+0.7718@1293995
-2000   182625  -0.003865/0.10711/-0.68802@1080282  -9.7907e-05/0.05115/+0.26518@997916  +0.001535/0.10713/+0.52808@1025660  +0.11765/0.13179/+0.69111@1080282
-1500   182625  -0.0042968/0.095781/-0.75278@1293995  +6.4526e-05/0.046178/+0.32666@1319318  +0.00019111/0.10294/-0.5434@1293997  +0.10664/0.11976/+0.7718@1293995
-1000   182625  -0.0077654/0.096416/-0.73247@1500710  -7.0399e-05/0.044948/+0.28506@1363186  -0.00058861/0.1064/-0.50356@1403172  +0.1071/0.12072/+0.74471@1500710
 -500   182625  -0.0022882/0.10487/-0.69584@1581830  -8.9682e-05/0.043405/-0.27194@1685187  -0.00095117/0.10902/-0.53017@1581832  +0.1136/0.12769/+0.70254@1581830
    0   182625  +0.0033515/0.11201/+0.63096@1789784  +2.1343e-05/0.041361/+0.26319@1860599  -0.00099617/0.11787/+0.55617@1883473  +0.11981/0.13505/+0.6385@1789784
  500   182625  -0.0013077/0.093675/-0.61405@2077841  +8.2616e-06/0.041978/+0.30463@1917224  -0.00068895/0.10185/-0.48534@1980842  +0.10297/0.11624/+0.62148@2077841
 1000   182625  -0.00053873/0.10782/-0.60641@2261714  -4.2505e-05/0.042268/+0.23667@2094732  -3.634e-06/0.10903/-0.49034@2228350  +0.11456/0.12969/+0.60545@2261714
 1500   182625  -0.0026829/0.10435/-0.57162@2390999  +5.1556e-05/0.041994/+0.27099@2281026  +0.00035987/0.10605/+0.58246@2425321  +0.11155/0.12594/+0.57894@2325914
 2000   182625  +0.0034149/0.098152/-0.65618@2499093  -1.1215e-05/0.041549/-0.23479@2504439  +0.00045895/0.10145/+0.59228@2499090  +0.10572/0.11962/+0.67542@2499093
 2500   182626  +0.0043219/0.10273/-0.73225@2706443  -4.2065e-05/0.042941/+0.2958@2701482  +0.00027908/0.10124/+0.55627@2798097  +0.1079/0.12382/+0.74165@2814289

phase       API  Moon-only
  all   247371  +0.62568/4.0078/+22.862@998733.979513  +0.002174/0.20269/+1.2375@1500709.369186
-2000    24737  +2.9166/5.7625/+22.862@998733.979513  +0.0077012/0.21022/+1.1905@1080282.400675
-1500    24737  -3.6969/5.1682/-16.992@1259606.928338  +0.0085031/0.18856/+1.2302@1293995.297256
-1000    24737  +1.0292/4.1584/+14.748@1492072.092156  +0.014627/0.1935/+1.2375@1500709.369186
 -500    24738  +4.291/5.4549/+17.517@1672526.037481  +0.0041143/0.20871/+1.1577@1581829.948039
    0    24737  -0.097014/3.4661/-15.541@1892698.690404  -0.0062259/0.22205/-1.0211@1789784.584129
  500    24737  -1.0401/3.0865/-13.974@1951132.408904  +0.0031452/0.18724/+1.0582@2077840.326071
 1000    24737  +0.94005/2.9382/+12.269@2193349.438548  +0.0008181/0.21107/+0.90506@2152789.130166
 1500    24737  +0.53768/2.6579/+11.368@2279209.640926  +0.0045318/0.20953/+0.93497@2400802.213418
 2000    24737  +0.10759/2.6457/-11.954@2540038.783315  -0.0070709/0.19193/+1.0568@2499065.031008
 2500    24737  +1.2686/3.0694/+11.953@2689426.496988  -0.0084032/0.20103/+1.2217@2706443.110108

sign        API
  all   802112  +0.0021068/0.18519/+1.1749@1293995.068534
-2000    80211  +0.0070277/0.19455/+0.98224@1080253.79777
-1500    80211  +0.0078083/0.17329/+1.1749@1293995.068534
-1000    80211  +0.014126/0.17401/+1.1438@1500710.009937
 -500    80212  +0.0041511/0.18948/+1.0891@1581830.13459
    0    80211  -0.0061229/0.20231/-0.97976@1789783.923486
  500    80211  +0.0023657/0.1693/+0.88849@2077839.803197
 1000    80211  +0.00096338/0.19455/+0.98288@2164495.208186
 1500    80212  +0.0048688/0.18873/+0.92239@2390999.455991
 2000    80211  -0.0062369/0.1774/+1.0424@2499093.1982
 2500    80211  -0.0078839/0.18537/+1.1288@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.0444e-05/0.0082421/+0.075104@2814289.284135  +0.23493/1.224/+6.5781@994598.312929  +0.87342/1.4868/+7.2083@994598.312929
-2000   176440  -0.00030753/0.0088735/-0.057327@1092021.231673  +2.463/2.8303/+6.5781@994598.312929  +3.1031/3.4025/+7.2083@994598.312929
-1500   176441  -0.00023701/0.007923/-0.05455@1282315.056882  +0.21683/0.93806/+2.7339@1178145.662357  +0.85672/1.2528/+3.388@1177954.178379
-1000   176441  -0.00056346/0.0078412/-0.057663@1489798.020967  -0.27042/0.89253/-1.9723@1411483.982161  +0.36909/0.92892/+2.2333@1361692.00834
 -500   176441  -0.0001128/0.0083409/-0.061096@1651241.965127  -0.16011/0.86506/-1.8549@1540578.474877  +0.47895/0.97784/+2.1553@1674331.858869
    0   176441  +0.00026111/0.0086879/+0.058426@1789755.328681  +0.026674/0.85366/+1.5868@1877072.056391  +0.66524/1.0841/+2.3885@1870132.055373
  500   176440  -0.00012264/0.0075551/-0.060978@2077840.817534  +0.1217/0.86722/+1.6788@2067365.964123  +0.75984/1.1486/+2.4821@2006001.996472
 1000   176441  -3.5432e-05/0.0086281/-0.055952@2261714.347565  +0.11699/0.87118/+1.6778@2101325.98521  +0.75481/1.1488/+2.4948@2128348.016181
 1500   176441  -0.00016705/0.00838/-0.059177@2325913.239726  +0.049977/0.86824/+1.6448@2271157.9888  +0.68753/1.1085/+2.4407@2271157.9888
 2000   176441  +0.00023706/0.0079351/-0.056159@2517002.131186  -0.046738/0.87188/-1.631@2616190.076921  +0.59053/1.0541/+2.357@2454868.008889
 2500   176440  +0.00034331/0.0081584/+0.075104@2814289.284135  -0.16855/0.88982/-1.8003@2806485.100063  +0.46834/0.99359/+2.2313@2658686.980271
```

</details>

<details>
<summary>F736</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011681/0.084714/-0.56963@1293995  -2.2132e-05/0.034469/-0.22032@1096123  -3.9221e-05/0.080071/+0.47821@2816389  +0.089209/0.101/+0.59205@1293995
-2000   182625  -0.0038415/0.087377/-0.54796@1092021  -7.0162e-05/0.040193/-0.22032@1096123  +0.0015418/0.07807/-0.35407@1077834  +0.092968/0.10483/+0.54918@1092021
-1500   182625  -0.0042628/0.076434/-0.56963@1293995  +3.8768e-05/0.036202/+0.21455@1319318  +0.00019381/0.075/-0.37854@1293997  +0.08335/0.093605/+0.59205@1293995
-1000   182625  -0.0078016/0.075206/-0.52032@1397766  -0.00012443/0.03584/+0.21137@1536309  -0.00058557/0.0778/-0.39817@1500711  +0.082874/0.093172/+0.52076@1500710
 -500   182625  -0.0022495/0.088007/-0.50402@1581830  -5.0466e-05/0.034484/-0.20287@1685187  -0.00096511/0.083575/-0.35297@1591286  +0.093097/0.10463/+0.50978@1581830
    0   182625  +0.0032745/0.096379/+0.52919@1789784  +2.5396e-07/0.032533/+0.2012@1860599  -0.00098612/0.094693/-0.38326@1893136  +0.10156/0.11365/+0.53703@1789784
  500   182625  -0.0012236/0.075192/+0.44549@1980050  +5.9166e-05/0.032273/+0.20701@1917224  -0.00068589/0.075012/+0.3846@1908412  +0.08051/0.091151/+0.44718@1980050
 1000   182625  -0.00058052/0.092079/-0.46812@2152539  -4.9436e-05/0.033202/+0.18917@2094732  +3.9328e-07/0.084294/-0.36516@2175992  +0.095219/0.10778/+0.47529@2164111
 1500   182625  -0.002704/0.088909/-0.43187@2306596  -1.469e-05/0.033554/+0.20616@2298552  +0.0003452/0.081379/+0.3694@2325938  +0.092644/0.10446/+0.4486@2306596
 2000   182625  +0.003505/0.080697/-0.49106@2499094  +3.8612e-05/0.032289/+0.20246@2476030  +0.00046299/0.075346/+0.3961@2499090  +0.084231/0.095806/+0.49653@2499094
 2500   182626  +0.0042035/0.083951/+0.55742@2816386  -4.8935e-05/0.033327/+0.20488@2701482  +0.0002863/0.073195/+0.47821@2816389  +0.085628/0.098436/+0.5655@2816386

phase       API  Moon-only
  all   247371  +0.62572/4.0001/+22.473@998733.979513  +0.0022016/0.16747/-0.93809@2816385.524802
-2000    24737  +2.9166/5.7565/+22.473@998733.979513  +0.0077367/0.16911/+0.92371@1092020.893471
-1500    24737  -3.6969/5.1622/-17.011@1259606.928338  +0.0085014/0.14907/+0.92026@1293995.297256
-1000    24737  +1.0293/4.1529/+14.676@1493695.832647  +0.014726/0.15186/+0.8611@1500709.369186
 -500    24738  +4.291/5.4501/+17.317@1672526.037481  +0.0040834/0.17451/+0.83792@1581829.948039
    0    24737  -0.096782/3.4573/-15.48@1892698.690404  -0.0060562/0.19129/-0.84318@1789784.584129
  500    24737  -1.0403/3.0771/-13.838@1951132.408904  +0.0029919/0.15113/-0.74999@1980050.009084
 1000    24737  +0.94014/2.9276/+12.199@2127023.769701  +0.00089926/0.18032/+0.73572@2152538.409139
 1500    24737  +0.53772/2.645/+11.262@2279209.640926  +0.0045751/0.17992/-0.70382@2391285.403515
 2000    24737  +0.1074/2.6327/-11.705@2540038.783315  -0.0072589/0.15766/+0.81692@2499094.455043
 2500    24737  +1.2688/3.0578/+11.968@2689426.496988  -0.0081828/0.16414/-0.93809@2816385.524802

sign        API
  all   802112  +0.0021112/0.15331/+0.88641@1293995.068534
-2000    80211  +0.0069839/0.15829/+0.84821@1092020.341035
-1500    80211  +0.0077469/0.13838/+0.88641@1293995.068534
-1000    80211  +0.014193/0.13595/+0.78307@1500710.009937
 -500    80212  +0.0040808/0.15901/+0.79024@1581830.13459
    0    80211  -0.0059828/0.17436/-0.82506@1789783.923486
  500    80211  +0.0022131/0.13634/+0.64452@2048990.35957
 1000    80211  +0.0010388/0.16643/+0.75225@2152539.282335
 1500    80212  +0.0049072/0.16127/+0.66738@2429680.680154
 2000    80211  -0.0064008/0.14631/+0.76523@2499065.722122
 2500    80211  -0.0076689/0.15159/-0.87088@2816385.324489

rise        shared  true axes  WGS84
  all  1764407  -7.0534e-05/0.0067929/+0.81624@2459945.019475  +0.23493/1.224/+6.5874@994598.312929  +0.87342/1.4868/+7.2175@994598.312929
-2000   176440  -0.00030111/0.007186/-0.048157@1092021.231673  +2.463/2.8303/+6.5874@994598.312929  +3.1031/3.4025/+7.2175@994598.312929
-1500   176441  -0.00023532/0.0063187/-0.040726@1195763.229059  +0.21684/0.93823/+2.7396@1178337.145783  +0.85672/1.253/+3.381@1177954.178379
-1000   176441  -0.00056915/0.0061395/-0.044067@1496000.050255  -0.27043/0.89235/-1.9727@1418232.501565  +0.36909/0.92875/+2.2294@1361692.00834
 -500   176441  -0.00011509/0.0069311/-0.052475@1651241.965127  -0.16012/0.86514/-1.864@1540578.474877  +0.47894/0.97791/+2.1542@1674331.858869
    0   176441  +0.00025812/0.0073683/+0.046982@1789784.3347  +0.026671/0.85358/+1.5843@1890568.077936  +0.66524/1.084/+2.3898@1870132.055373
  500   176440  -0.00012127/0.0059638/-0.042862@2077840.817534  +0.12171/0.86727/+1.6856@2067365.964123  +0.75984/1.1487/+2.4842@2060425.971232
 1000   176441  -3.7687e-05/0.0072993/-0.042957@2152539.344286  +0.11699/0.87115/+1.6768@2101325.98521  +0.75481/1.1488/+2.4845@2128348.016181
 1500   176441  -0.00015973/0.0071139/-0.0448@2306596.08218  +0.049984/0.86815/+1.6481@2271157.9888  +0.68754/1.1084/+2.4441@2271157.9888
 2000   176441  +0.00023963/0.0067905/+0.81624@2459945.019475  -0.046735/0.87194/-1.6323@2616190.076921  +0.59053/1.0541/+2.3475@2461452.994714
 2500   176440  +0.00033628/0.0066546/+0.05481@2814289.284135  -0.16856/0.88978/-1.7966@2806485.100063  +0.46833/0.99355/+2.2297@2658686.980271
```

</details>

<details>
<summary>Q384</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0010875/0.12261/-0.9018@1080254  -2.0772e-05/0.058177/+0.48871@1319318  -3.7667e-05/0.1446/+0.89631@1346903  +0.13863/0.15646/+0.91824@1593540
-2000   182625  -0.003278/0.13282/-0.9018@1080254  -0.0001028/0.06502/-0.38724@994201  +0.0015296/0.15194/+0.84985@1092844  +0.14995/0.16902/+0.90524@1080254
-1500   182625  -0.0049661/0.12751/-0.84721@1293995  +6.9426e-05/0.06096/+0.48871@1319318  +0.00020093/0.14894/+0.89631@1346903  +0.14436/0.16252/+0.88532@1293995
-1000   182625  -0.0073809/0.12326/-0.85604@1500710  -6.2843e-05/0.05931/+0.41808@1471503  -0.00059414/0.14674/+0.78625@1503408  +0.13926/0.15802/+0.86434@1500710
 -500   182625  -0.0026072/0.1261/-0.88491@1593540  -9.4599e-05/0.057812/+0.44209@1683120  -0.00093983/0.14794/-0.77336@1587208  +0.14161/0.15999/+0.91824@1593540
    0   182625  +0.0033322/0.11902/-0.78586@1812656  +1.6906e-05/0.05623/+0.40687@1860599  -0.00099505/0.14239/+0.80237@1848451  +0.13489/0.15233/+0.784@1812656
  500   182625  -0.0010864/0.11967/-0.87853@2077841  +7.8028e-06/0.056725/+0.41562@1917224  -0.00067939/0.14141/+0.73696@1981043  +0.13571/0.15272/+0.87986@2077841
 1000   182625  -0.0010064/0.11917/-0.69018@2132013  -4.5985e-05/0.056483/+0.39749@2103547  -6.3353e-06/0.14191/+0.80274@2162678  +0.1351/0.15238/+0.72817@2132013
 1500   182625  -0.0018342/0.11642/+0.72523@2303897  +5.6577e-05/0.056155/+0.45958@2281026  +0.00036917/0.13898/+0.84973@2303901  +0.13282/0.14934/+0.76065@2303897
 2000   182625  +0.0028145/0.11734/-0.67513@2499065  -9.6515e-06/0.055726/+0.38475@2484846  +0.00045949/0.14037/+0.6913@2583105  +0.1337/0.15028/+0.69@2499065
 2500   182626  +0.0051371/0.12377/+0.8109@2813904  -4.2554e-05/0.056684/+0.45115@2701482  +0.00027886/0.1448/+0.76244@2808727  +0.13893/0.1569/+0.82846@2814289

phase       API  Moon-only
  all   247371  +0.62554/4.0193/+22.898@998733.979513  +0.0020581/0.23801/+1.5303@1080282.400675
-2000    24737  +2.9155/5.7772/+22.898@998733.979513  +0.0066706/0.25905/+1.5303@1080282.400675
-1500    24737  -3.6953/5.1911/-17.388@1259606.928338  +0.010064/0.25109/+1.3889@1282315.711086
-1000    24737  +1.0285/4.1759/+14.963@1493695.832647  +0.014234/0.2401/+1.426@1500709.369186
 -500    24738  +4.2918/5.4451/+17.434@1672526.037481  +0.0048265/0.24556/+1.438@1593539.046913
    0    24737  -0.097361/3.459/-15.307@1892698.690404  -0.0065963/0.2294/+1.2888@1812655.626114
  500    24737  -1.041/3.091/-14.129@1951132.408904  +0.002231/0.23143/+1.4534@2077840.326071
 1000    24737  +0.94073/2.973/+12.323@2193349.438548  +0.001515/0.23021/+1.1124@2152789.130166
 1500    24737  +0.53664/2.7008/+11.128@2279209.640926  +0.0035251/0.22533/-1.2222@2303897.008898
 2000    24737  +0.10877/2.6643/-11.938@2540038.783315  -0.0058796/0.22717/+1.1485@2499065.031008
 2500    24737  +1.267/3.0629/+12.146@2689426.496988  -0.010009/0.23839/+1.2933@2706443.110108

sign        API
  all   802112  +0.0019644/0.22103/+1.4171@1080253.79777
-2000    80211  +0.0059597/0.23964/+1.4171@1080253.79777
-1500    80211  +0.0090259/0.23024/+1.3311@1282314.90478
-1000    80211  +0.013426/0.2215/+1.337@1500710.009937
 -500    80212  +0.0047311/0.22711/+1.4006@1593539.78297
    0    80211  -0.0060871/0.21436/+1.2447@1841452.944534
  500    80211  +0.0019625/0.21585/+1.2526@2048990.35957
 1000    80211  +0.0018164/0.21495/+1.0751@2152789.568958
 1500    80212  +0.0033223/0.21009/-1.1077@2303896.371979
 2000    80211  -0.0051431/0.21161/+1.0765@2499065.722122
 2500    80211  -0.009369/0.22314/-1.2704@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -6.5268e-05/0.010069/-0.087708@1651241.965127  +0.23494/1.224/+6.5697@994626.257423  +0.87342/1.4869/+7.2012@994625.228076
-2000   176440  -0.00027359/0.010978/-0.076019@1086616.252015  +2.463/2.8303/+6.5697@994626.257423  +3.1032/3.4026/+7.2012@994625.228076
-1500   176441  -0.00028539/0.010471/+0.087112@1346898.976763  +0.21679/0.93807/+2.7225@1177954.178379  +0.85667/1.2529/+3.3826@1177954.178379
-1000   176441  -0.00052862/0.010166/+0.076355@1450255.921578  -0.27039/0.89255/-1.9726@1411483.982161  +0.36913/0.92897/+2.2286@1361692.00834
 -500   176441  -0.00011954/0.010343/-0.087708@1651241.965127  -0.16012/0.86507/-1.8472@1540578.474877  +0.47894/0.97775/+2.1643@1674331.858869
    0   176441  +0.00024974/0.0097124/+0.071678@1834670.232978  +0.026663/0.85364/+1.5885@1877072.056391  +0.66523/1.084/+2.3923@1870132.055373
  500   176440  -0.00010805/0.0098146/-0.083183@2077840.817534  +0.12172/0.86724/+1.686@2006001.996472  +0.75985/1.1486/+2.4914@2006001.996472
 1000   176441  -7.162e-05/0.0098411/-0.070824@2181581.825886  +0.11695/0.8712/+1.6857@2101325.98521  +0.75477/1.1488/+2.4922@2128348.016181
 1500   176441  -0.00011282/0.0095777/-0.076828@2371876.832862  +0.050031/0.86827/+1.6459@2271157.9888  +0.68759/1.1086/+2.4418@2271157.9888
 2000   176441  +0.00020137/0.0096696/-0.059497@2516178.19265  -0.046774/0.87189/-1.6323@2629713.0303  +0.59049/1.0541/+2.3617@2461452.994714
 2500   176440  +0.00039586/0.010035/+0.086952@2813904.202678  -0.1685/0.88984/-1.7945@2806485.100063  +0.46839/0.99362/+2.2335@2651746.985062
```

</details>

<details>
<summary>Q480</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011959/0.1014/-0.78298@1293995  -2.124e-05/0.049381/+0.36756@1319318  -4.0437e-05/0.115/-0.65979@1587208  +0.11396/0.12854/+0.8133@1293995
-2000   182625  -0.0037744/0.11319/-0.76942@1092021  -0.00010468/0.056184/-0.32079@1067880  +0.0015367/0.12395/+0.60906@1030246  +0.1272/0.14278/+0.77744@1092021
-1500   182625  -0.0049028/0.10626/-0.78298@1293995  +6.4604e-05/0.051129/+0.36756@1319318  +0.00018889/0.12025/+0.64091@1346903  +0.11935/0.13443/+0.8133@1293995
-1000   182625  -0.0075129/0.10431/-0.75019@1500710  -5.9808e-05/0.050559/+0.33202@1471503  -0.00059002/0.11913/-0.62062@1403172  +0.11696/0.1324/+0.76319@1500710
 -500   182625  -0.0024038/0.10226/-0.71656@1588416  -9.7123e-05/0.049265/+0.34216@1683120  -0.0009534/0.1166/-0.65979@1587208  +0.11495/0.12962/+0.73015@1553421
    0   182625  +0.0037272/0.095869/-0.70056@1812656  +2.0227e-05/0.047456/+0.32497@1860599  -0.00099338/0.11213/-0.56439@1801517  +0.1089/0.1227/+0.70257@1812656
  500   182625  -0.0012246/0.097641/-0.72535@2077841  +1.0013e-05/0.048046/+0.32779@1917224  -0.00069201/0.11148/+0.52997@2004894  +0.11018/0.12413/+0.73484@2077841
 1000   182625  -0.00079472/0.097348/-0.52911@2169873  -4.9047e-05/0.047858/+0.29573@2185524  -5.4493e-06/0.11154/-0.55204@2256967  +0.11007/0.12386/+0.5471@2147222
 1500   182625  -0.0026089/0.095541/+0.57729@2303897  +5.9271e-05/0.047414/+0.33103@2281026  +0.00036282/0.10981/+0.62412@2425321  +0.10855/0.1218/+0.61783@2303897
 2000   182625  +0.0031606/0.097798/-0.63641@2499094  -1.1222e-05/0.04696/+0.27954@2484875  +0.00046088/0.11073/+0.55979@2499091  +0.10972/0.12366/+0.65203@2499094
 2500   182626  +0.0043751/0.10234/-0.7144@2706443  -4.4628e-05/0.048234/+0.35973@2701482  +0.00028064/0.11347/+0.61835@2798097  +0.11373/0.12845/+0.7198@2706443

phase       API  Moon-only
  all   247371  +0.62587/4.0133/+22.855@998733.979513  +0.0023766/0.20092/+1.2856@1092020.893471
-2000    24737  +2.9166/5.7819/+22.855@998733.979513  +0.0077664/0.22665/+1.2856@1092020.893471
-1500    24737  -3.6954/5.1763/-17.165@1259606.928338  +0.0099926/0.21458/+1.2814@1293995.297256
-1000    24737  +1.029/4.1721/+14.89@1492072.092156  +0.014417/0.20818/+1.2703@1500709.369186
 -500    24738  +4.2912/5.4476/+17.489@1672526.037481  +0.0043335/0.20422/+1.1845@1588415.314719
    0    24737  -0.097996/3.4409/-15.376@1892698.690404  -0.0072343/0.18855/+1.1687@1812655.626114
  500    24737  -1.0406/3.0838/-14.046@1951132.408904  +0.0026445/0.19224/+1.2238@2077840.326071
 1000    24737  +0.94059/2.9688/+12.194@2193349.438548  +0.0014605/0.19149/+0.92004@2169872.388381
 1500    24737  +0.53844/2.6869/+11.096@2279209.640926  +0.005299/0.18812/-0.97303@2303897.008898
 2000    24737  +0.10836/2.6504/-11.872@2540038.783315  -0.0063012/0.1915/+1.0811@2499065.031008
 2500    24737  +1.2684/3.0575/+12.154@2689426.496988  -0.0086127/0.19996/+1.2005@2706443.110108

sign        API
  all   802112  +0.0021617/0.18294/+1.2223@1293995.068534
-2000    80211  +0.0068627/0.20497/+1.1287@1092020.341035
-1500    80211  +0.0089105/0.19201/+1.2223@1293995.068534
-1000    80211  +0.013667/0.18769/+1.1715@1500710.009937
 -500    80212  +0.0043607/0.18433/+1.0916@1581830.13459
    0    80211  -0.0068061/0.17277/+1.0693@1812656.324845
  500    80211  +0.0022139/0.17604/+1.0287@2077839.803197
 1000    80211  +0.0014304/0.17564/+0.86496@2169872.458337
 1500    80212  +0.004734/0.17245/-0.873@2303896.371979
 2000    80211  -0.005774/0.17614/+1.0067@2499065.722122
 2500    80211  -0.0079817/0.18472/+1.1166@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.1163e-05/0.0083799/-0.071194@2077840.817534  +0.23493/1.224/+6.5731@994598.312929  +0.87342/1.4869/+7.2033@994598.312929
-2000   176440  -0.00029822/0.0094227/-0.066895@1092021.231673  +2.463/2.8303/+6.5731@994598.312929  +3.1031/3.4026/+7.2033@994598.312929
-1500   176441  -0.00027296/0.008757/+0.070084@1230563.544513  +0.2168/0.93805/+2.728@1178337.145783  +0.85669/1.2528/+3.386@1177954.178379
-1000   176441  -0.00054547/0.0085806/-0.064911@1414877.971828  -0.27041/0.89254/-1.9764@1411483.982161  +0.36911/0.92896/+2.2389@1361692.00834
 -500   176441  -0.00011116/0.0084754/-0.066589@1651241.965127  -0.16011/0.86506/-1.8568@1540578.474877  +0.47895/0.97778/+2.1595@1674331.858869
    0   176441  +0.0002811/0.0079375/-0.062813@1812655.862777  +0.026694/0.85363/+1.5921@1890594.988972  +0.66526/1.084/+2.3887@1870132.055373
  500   176440  -0.00011227/0.008086/-0.071194@2077840.817534  +0.12171/0.86724/+1.6824@2067365.964123  +0.75985/1.1486/+2.4861@2006001.996472
 1000   176441  -5.137e-05/0.0080737/-0.054394@2181581.825886  +0.11698/0.87118/+1.6775@2101325.98521  +0.75479/1.1489/+2.4962@2128348.016181
 1500   176441  -0.00016435/0.0079637/+0.061396@2303896.738672  +0.04998/0.86827/+1.649@2271157.9888  +0.68754/1.1085/+2.4449@2271157.9888
 2000   176441  +0.0002179/0.0080766/-0.059538@2608209.820135  -0.046757/0.87189/-1.6368@2629713.0303  +0.59051/1.0541/+2.3574@2461452.994714
 2500   176440  +0.00034515/0.0083112/+0.067242@2813904.202678  -0.16855/0.88982/-1.796@2806485.100063  +0.46834/0.99359/+2.2333@2658686.980271
```

</details>

<details>
<summary>Q544</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.001197/0.093068/-0.72561@1293995  -2.3428e-05/0.042521/+0.31311@1319318  -4.0335e-05/0.098564/-0.56955@1293997  +0.10177/0.11515/+0.74765@1293995
-2000   182625  -0.0037774/0.10307/-0.63627@1092021  -9.1465e-05/0.048905/-0.27055@1155202  +0.0015336/0.10411/+0.52656@995195  +0.11282/0.12698/+0.64193@1092021
-1500   182625  -0.0049031/0.095697/-0.72561@1293995  +2.8913e-05/0.044461/+0.31311@1319318  +0.00019206/0.10001/-0.56955@1293997  +0.10482/0.11835/+0.74765@1293995
-1000   182625  -0.0075158/0.094062/-0.68188@1500710  -4.0739e-05/0.043157/+0.27379@1363186  -0.00058972/0.099924/-0.55758@1400219  +0.10269/0.11655/+0.69066@1500710
 -500   182625  -0.0024049/0.092822/+0.67011@1553421  -9.7884e-05/0.042013/-0.27896@1685188  -0.00095334/0.099007/-0.49405@1581832  +0.10148/0.1149/+0.67777@1553421
    0   182625  +0.0037257/0.088802/+0.60188@1778045  +8.7294e-06/0.040771/+0.26967@1757271  -0.00099351/0.097604/-0.52331@1888810  +0.097899/0.11085/+0.61701@1778045
  500   182625  -0.0012266/0.090521/-0.6494@2077841  +3.2082e-05/0.041122/+0.28618@1934750  -0.00069214/0.096759/-0.46856@1986634  +0.099166/0.11212/+0.65908@2077841
 1000   182625  -0.00079485/0.090465/-0.50888@2169873  -6.4344e-05/0.040843/+0.22742@2138570  -3.6907e-06/0.096878/-0.44689@2147257  +0.099161/0.11202/+0.51602@2169873
 1500   182625  -0.0026091/0.088561/+0.50949@2303897  +6.3688e-05/0.040754/+0.26661@2281026  +0.00036175/0.095432/+0.51428@2425321  +0.097673/0.11007/+0.55236@2303897
 2000   182625  +0.0031611/0.090085/-0.5406@2517002  -2.4469e-06/0.040797/-0.22227@2521937  +0.00046145/0.095905/+0.47972@2499090  +0.098693/0.11144/+0.5758@2504468
 2500   182626  +0.004375/0.095648/-0.71772@2706443  -7.0817e-05/0.041687/+0.29249@2701482  +0.00028024/0.099715/+0.53868@2798097  +0.10327/0.11721/+0.72002@2706443

phase       API  Moon-only
  all   247371  +0.6258/4.0108/+22.77@998733.979513  +0.0022929/0.18467/+1.1991@2706443.110108
-2000    24737  +2.9163/5.7788/+22.77@998733.979513  +0.0074355/0.20527/+1.0608@1092020.893471
-1500    24737  -3.6955/5.1739/-17.089@1259606.928338  +0.0099186/0.19088/+1.1888@1293995.297256
-1000    24737  +1.0293/4.171/+14.824@1492072.092156  +0.014693/0.18747/+1.1647@1500709.369186
 -500    24738  +4.2914/5.4468/+17.452@1672526.037481  +0.0045535/0.18499/+1.0338@1714422.294898
    0    24737  -0.098114/3.4371/-15.411@1892698.690404  -0.0074046/0.17585/+0.99974@1812655.626114
  500    24737  -1.041/3.0792/-14.183@1951132.408904  +0.0022403/0.17927/+1.1169@2077840.326071
 1000    24737  +0.94041/2.965/+12.079@2193349.438548  +0.0011987/0.17941/+0.88916@2169872.388381
 1500    24737  +0.53839/2.6841/+11.054@2279209.640926  +0.0052546/0.17572/-0.85848@2303897.008898
 2000    24737  +0.10835/2.6483/-11.99@2540038.783315  -0.0063049/0.17786/+0.90839@2504468.654478
 2500    24737  +1.2683/3.0543/+12.118@2689426.496988  -0.0086556/0.18793/+1.1991@2706443.110108

sign        API
  all   802112  +0.0021636/0.16812/+1.133@1293995.068534
-2000    80211  +0.0068658/0.18709/+0.9202@1080253.79777
-1500    80211  +0.0089128/0.17318/+1.133@1293995.068534
-1000    80211  +0.013671/0.16954/+1.0645@1500710.009937
 -500    80212  +0.0043627/0.16751/-0.9958@1553420.459048
    0    80211  -0.0068031/0.16014/-0.93473@1778044.845297
  500    80211  +0.0022172/0.16331/+0.95148@2048990.35957
 1000    80211  +0.0014306/0.16323/+0.83574@2169872.458337
 1500    80212  +0.0047345/0.16/-0.7865@2303896.371979
 2000    80211  -0.0057749/0.16254/+0.85632@2504468.439676
 2500    80211  -0.0079814/0.17279/+1.1097@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.1116e-05/0.0075806/-0.064621@1651241.965127  +0.23493/1.224/+6.5739@994598.312929  +0.87342/1.4869/+7.2041@994598.312929
-2000   176440  -0.00028629/0.0084741/-0.055939@1092021.231673  +2.463/2.8303/+6.5739@994598.312929  +3.1031/3.4026/+7.2041@994598.312929
-1500   176441  -0.00027521/0.0078605/+0.055069@1230563.544513  +0.2168/0.93803/+2.7324@1178145.662357  +0.85668/1.2528/+3.386@1177954.178379
-1000   176441  -0.00055309/0.0076364/+0.060059@1357618.05183  -0.27041/0.89253/-1.9738@1411483.982161  +0.3691/0.92895/+2.2397@1361692.00834
 -500   176441  -0.00011985/0.0075712/-0.064621@1651241.965127  -0.16012/0.86505/-1.855@1540578.474877  +0.47894/0.97777/+2.1522@1674331.858869
    0   176441  +0.00028313/0.0072329/-0.057205@1835305.875765  +0.026696/0.85362/+1.5852@1890594.988972  +0.66526/1.084/+2.3838@1870132.055373
  500   176440  -0.00010959/0.0073421/-0.063957@2077840.817534  +0.12172/0.86724/+1.6802@2067365.964123  +0.75985/1.1486/+2.4834@2006001.996472
 1000   176441  -4.1049e-05/0.0073603/+0.045853@2112642.21941  +0.11699/0.87118/+1.6772@2101325.98521  +0.7548/1.1489/+2.4967@2128348.016181
 1500   176441  -0.00016482/0.0072477/+0.055361@2303896.738672  +0.049979/0.86826/+1.6458@2271157.9888  +0.68754/1.1085/+2.4417@2271157.9888
 2000   176441  +0.00021646/0.0073516/-0.054537@2608209.820135  -0.046758/0.87189/-1.631@2629713.0303  +0.59051/1.0541/+2.3607@2454868.008889
 2500   176440  +0.00033914/0.0076454/+0.062263@2813904.202678  -0.16855/0.88982/-1.7971@2806485.100063  +0.46834/0.99358/+2.2315@2658686.980271
```

</details>

<details>
<summary>Q608</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011646/0.082216/-0.6576@2706443  -1.9306e-05/0.03942/-0.28134@1155202  -3.5766e-05/0.084456/+0.49704@2499856  +0.089977/0.10177/+0.66472@1500710
-2000   182625  -0.0051427/0.089763/-0.5622@1080282  -3.9602e-05/0.045443/-0.28134@1155202  +0.0016898/0.089434/+0.45268@995195  +0.099199/0.11141/+0.56633@1080282
-1500   182625  -0.0035896/0.083617/-0.63662@1293995  -5.8451e-06/0.04121/+0.27437@1319318  +0.00028473/0.085592/-0.47663@1293968  +0.0921/0.10388/+0.66097@1293995
-1000   182625  -0.0078163/0.083406/-0.6565@1500710  -4.9528e-05/0.039877/+0.26143@1471503  -0.00056131/0.08574/-0.47848@1478032  +0.090848/0.10324/+0.66472@1500710
 -500   182625  -0.0023911/0.081799/+0.61282@1657192  -5.2569e-05/0.038554/+0.24637@1718143  -0.0010618/0.084122/-0.44708@1587207  +0.089352/0.10104/+0.61464@1657192
    0   182625  +0.0033081/0.078351/+0.51975@1778045  -3.8129e-05/0.037262/+0.2519@1860599  -0.0010677/0.083341/+0.44323@1830693  +0.086144/0.097576/+0.53552@1778045
  500   182625  -0.001251/0.081302/-0.53336@2077840  +4.6147e-05/0.037752/+0.2701@1917224  -0.00058917/0.082933/+0.46081@2044406  +0.088419/0.10002/+0.54129@2077841
 1000   182625  -0.00042807/0.079794/+0.53236@2112642  -3.3391e-05/0.037851/+0.23935@2198695  +8.0158e-05/0.082581/+0.39254@2149891  +0.087535/0.098756/+0.5387@2112642
 1500   182625  -0.0030254/0.077813/+0.46357@2402960  +1.0002e-05/0.038121/+0.23987@2281026  +0.00031683/0.081615/+0.46075@2425321  +0.086265/0.097023/+0.48496@2303897
 2000   182625  +0.0036357/0.080464/-0.46946@2499065  +3.341e-05/0.038198/-0.20609@2597327  +0.00033931/0.082571/+0.49704@2499856  +0.088136/0.099425/+0.50247@2504468
 2500   182626  +0.0050543/0.085163/-0.6576@2706443  -6.3555e-05/0.039256/+0.25211@2701482  +0.00021157/0.086338/-0.48671@2804420  +0.091773/0.10454/+0.65835@2706443

phase       API  Moon-only
  all   247371  +0.62577/4.0101/+22.618@998733.979513  +0.0022433/0.16146/+1.1103@1500709.369186
-2000    24737  +2.9191/5.7811/+22.618@998733.979513  +0.010285/0.17753/+0.98103@1080282.400675
-1500    24737  -3.6982/5.1724/-17.102@1259606.928338  +0.0072341/0.16489/+1.0371@1293995.297256
-1000    24737  +1.0299/4.1666/+14.591@1492072.092156  +0.015245/0.16443/+1.1103@1500709.369186
 -500    24738  +4.2917/5.4482/+17.364@1672526.037481  +0.0046593/0.16159/-0.98353@1657192.245637
    0    24737  -0.097398/3.4329/-15.419@1892698.690404  -0.0066916/0.15374/+0.87729@1812655.626114
  500    24737  -1.041/3.0785/-14.111@1951132.408904  +0.0022932/0.15875/+0.93105@2077840.326071
 1000    24737  +0.93981/2.9656/+12.08@2127023.769701  +0.00057467/0.15653/-0.86944@2112642.359301
 1500    24737  +0.53909/2.6804/+11.237@2279209.640926  +0.0059535/0.1532/-0.76291@2303897.008898
 2000    24737  +0.10746/2.6481/-12.106@2540038.783315  -0.0071971/0.15692/+0.79688@2499065.031008
 2500    24737  +1.2671/3.0561/+11.923@2689426.496988  -0.0099238/0.16552/+1.1005@2706443.110108

sign        API
  all   802112  +0.0021046/0.14845/+1.0252@1500710.009937
-2000    80211  +0.0093522/0.16308/+0.80315@1080253.79777
-1500    80211  +0.0065203/0.15111/+0.99284@1293995.068534
-1000    80211  +0.014219/0.15013/+1.0252@1500710.009937
 -500    80212  +0.0043378/0.14764/-0.93151@1657192.18631
    0    80211  -0.0060425/0.14125/-0.7993@1778044.845297
  500    80211  +0.0022625/0.14674/+0.79787@2077839.803197
 1000    80211  +0.00076117/0.14402/+0.76701@2169872.458337
 1500    80212  +0.0054929/0.14052/-0.70866@2303896.371979
 2000    80211  -0.006639/0.14512/+0.74111@2504468.439676
 2500    80211  -0.0092189/0.15353/+1.0197@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.5509e-05/0.0067563/+0.058498@2814289.284135  +0.23493/1.2239/+6.5719@994598.312929  +0.87341/1.4868/+7.2021@994598.312929
-2000   176440  -0.00038456/0.0074858/+0.051651@1012301.791133  +2.4629/2.8302/+6.5719@994598.312929  +3.103/3.4025/+7.2021@994598.312929
-1500   176441  -0.00018988/0.0069795/+0.053421@1230563.544513  +0.21688/0.93809/+2.7377@1178145.662357  +0.85677/1.2529/+3.3829@1177954.178379
-1000   176441  -0.00057943/0.0068292/+0.05481@1357618.05183  -0.27044/0.89252/-1.9735@1411483.982161  +0.36908/0.92892/+2.2347@1361692.00834
 -500   176441  -0.00012972/0.0067222/-0.05632@1651241.965127  -0.16013/0.86503/-1.8575@1540578.474877  +0.47893/0.97775/+2.1522@1674331.858869
    0   176441  +0.00025204/0.0064142/-0.049911@1835305.875765  +0.026665/0.85361/+1.5924@1877072.056391  +0.66523/1.084/+2.3828@1870132.055373
  500   176440  -0.00011917/0.0065939/-0.054394@2077840.817534  +0.12171/0.86725/+1.6884@2067365.964123  +0.75984/1.1486/+2.4864@2006001.996472
 1000   176441  -3.0045e-05/0.0065297/+0.048397@2112642.21941  +0.117/0.87116/+1.6779@2101325.98521  +0.75481/1.1489/+2.4932@2128348.016181
 1500   176441  -0.00019501/0.0064124/+0.048885@2303896.738672  +0.049949/0.86824/+1.6555@2271157.9888  +0.68751/1.1085/+2.4514@2271157.9888
 2000   176441  +0.00023891/0.0066219/-0.048424@2608209.820135  -0.046736/0.87188/-1.6366@2616190.076921  +0.59053/1.0541/+2.3584@2454868.008889
 2500   176440  +0.00038179/0.006905/+0.058498@2814289.284135  -0.16851/0.88979/-1.7975@2806485.100063  +0.46838/0.9936/+2.2274@2651938.466595

phase       API minus two linear terms  one extra correction
  all   247371  +0.43529/2.5069/-9.1679@1128446.906266  +0.27296/3.1578/+17.209@998733.979513
-2000    24737  +0.64642/2.7686/-9.1679@1128446.906266  +2.4052/4.789/+17.209@998733.979513
-1500    24737  +0.5934/2.7145/-9.0563@1196396.723471  -4.1707/4.9796/-16.623@1213465.589454
-1000    24737  +0.55457/2.6018/+9.0365@1453756.11995  +0.57945/3.2615/-12.365@1374768.708974
 -500    24738  +0.45411/2.5019/+8.9739@1550941.238916  +3.9279/4.5241/+12.412@1666686.559694
    0    24737  +0.4059/2.4605/+9.0863@1738312.747103  -0.42332/2.5481/+9.556@1740837.994883
  500    24737  +0.34514/2.4208/+9.0343@1960678.005452  -1.32/2.2047/-9.6012@1980146.181178
 1000    24737  +0.34174/2.3978/-8.8695@2099855.717312  +0.65463/1.7154/-6.2229@2129770.428839
 1500    24737  +0.33949/2.3861/+9.0562@2420646.397803  +0.25578/1.2792/+5.3383@2325912.352819
 2000    24737  +0.32328/2.3806/+9.0608@2626533.673612  -0.15887/1.327/-6.4686@2539241.225583
 2500    24737  +0.34886/2.3996/+8.8289@2767970.569699  +0.97939/1.786/+6.7594@2694771.146307
```

</details>

<details>
<summary>Q640</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011637/0.078896/-0.6151@2706443  -1.6679e-05/0.03625/-0.26474@1155202  -3.5676e-05/0.080498/-0.47144@1293968  +0.085695/0.096946/+0.61895@2706443
-2000   182625  -0.0051364/0.085867/-0.52248@1080282  -3.7755e-05/0.04124/-0.26474@1155202  +0.0016899/0.08493/+0.43702@1082136  +0.093848/0.10556/+0.52321@1080282
-1500   182625  -0.0035824/0.080323/-0.56922@1293995  +1.8751e-06/0.037476/+0.23892@1319318  +0.00028533/0.081604/-0.47144@1293968  +0.087482/0.098843/+0.59736@1293995
-1000   182625  -0.0078146/0.079504/-0.58971@1500710  -6.0651e-05/0.036912/+0.23623@1471503  -0.00056176/0.081289/-0.44451@1478032  +0.086219/0.097898/+0.59726@1500710
 -500   182625  -0.0023956/0.078748/+0.58451@1657192  -4.4162e-05/0.035916/-0.22881@1685187  -0.0010613/0.080359/-0.41616@1657190  +0.085455/0.096679/+0.58694@1657192
    0   182625  +0.0033017/0.074801/+0.50259@1778045  -3.0834e-05/0.034906/+0.22328@1860599  -0.0010676/0.079261/-0.40293@1888810  +0.08203/0.092843/+0.51433@1778046
  500   182625  -0.0012553/0.078409/-0.47437@1945248  +4.7247e-05/0.035167/+0.2381@1934750  -0.00058894/0.07929/-0.42234@2044477  +0.084744/0.095852/+0.49996@2048990
 1000   182625  -0.00042698/0.076477/+0.50536@2112642  -5.1526e-05/0.034918/+0.20809@2198695  +7.9269e-05/0.07865/-0.38391@2177069  +0.08327/0.094034/+0.51122@2112642
 1500   182625  -0.0030197/0.07523/+0.43694@2402960  +5.6374e-06/0.034916/+0.22331@2281026  +0.00031732/0.078275/+0.41328@2303900  +0.0826/0.092916/+0.44097@2303897
 2000   182625  +0.0036401/0.077139/-0.43628@2499065  +4.7105e-05/0.034831/-0.20149@2504439  +0.00033939/0.078641/+0.44089@2499091  +0.083782/0.094536/+0.46844@2504468
 2500   182626  +0.0050522/0.08183/-0.6151@2706443  -4.3725e-05/0.035729/+0.22425@2701482  +0.00021158/0.082435/-0.46574@2804420  +0.087515/0.099606/+0.61895@2706443

phase       API  Moon-only
  all   247371  +0.62576/4.0083/+22.444@998733.979513  +0.0022418/0.15526/+1.0308@2706443.110108
-2000    24737  +2.9191/5.7792/+22.444@998733.979513  +0.010275/0.16991/+0.91439@1080282.400675
-1500    24737  -3.6982/5.1706/-17.12@1259606.928338  +0.0072206/0.15865/+0.92511@1293995.297256
-1000    24737  +1.0299/4.1658/-14.528@1374783.997761  +0.01524/0.15732/+0.99709@1500709.369186
 -500    24738  +4.2916/5.447/+17.314@1672526.037481  +0.0046698/0.15583/-0.93636@1657192.245637
    0    24737  -0.097384/3.4302/-15.328@1892698.690404  -0.0066776/0.14726/-0.81705@1778046.11458
  500    24737  -1.041/3.0763/-14.092@1951132.408904  +0.0023004/0.15353/+0.81893@2077840.326071
 1000    24737  +0.9398/2.9636/+12.056@2127023.769701  +0.00057017/0.15033/-0.82594@2112642.359301
 1500    24737  +0.53908/2.6775/+11.202@2279209.640926  +0.0059438/0.14845/-0.68877@2303897.008898
 2000    24737  +0.10745/2.6453/-12.019@2540038.783315  -0.0072058/0.15066/+0.74097@2499065.031008
 2500    24737  +1.2671/3.0536/+11.992@2689426.496988  -0.0099179/0.15938/+1.0308@2706443.110108

sign        API
  all   802112  +0.0021029/0.14251/+0.95634@2706443.203955
-2000    80211  +0.0093407/0.15579/+0.74817@1080253.79777
-1500    80211  +0.0065072/0.14513/+0.88727@1293995.068534
-1000    80211  +0.014216/0.14325/+0.92082@1500710.009937
 -500    80212  +0.0043462/0.14213/-0.88718@1657192.18631
    0    80211  -0.0060309/0.13496/-0.77012@1778044.845297
  500    80211  +0.0022704/0.14169/+0.74688@1945248.060309
 1000    80211  +0.00075906/0.13812/-0.70409@2112642.776861
 1500    80212  +0.0054822/0.13594/-0.65422@2402959.361798
 2000    80211  -0.0066471/0.13924/+0.69081@2499065.722122
 2500    80211  -0.0092153/0.14769/+0.95634@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.5873e-05/0.0064329/+0.054943@2814289.284135  +0.23493/1.2239/+6.5749@994598.312929  +0.87341/1.4868/+7.205@994598.312929
-2000   176440  -0.00038193/0.0070688/+0.045746@1012301.791133  +2.4629/2.8302/+6.5749@994598.312929  +3.103/3.4025/+7.205@994598.312929
-1500   176441  -0.00019033/0.006638/+0.049973@1230563.544513  +0.21688/0.93805/+2.7352@1178145.662357  +0.85677/1.2529/+3.3773@1177954.178379
-1000   176441  -0.00058398/0.0064687/+0.054291@1357618.05183  -0.27044/0.89262/-1.9749@1411483.982161  +0.36907/0.92901/+2.2346@1361692.00834
 -500   176441  -0.00013263/0.0064273/-0.054855@1651241.965127  -0.16013/0.8649/-1.8587@1540578.474877  +0.47893/0.97764/+2.1531@1674331.858869
    0   176441  +0.00024965/0.0061147/-0.044807@1835305.875765  +0.026663/0.85372/+1.5879@1877072.056391  +0.66523/1.084/+2.3858@1876689.087639
  500   176440  -0.00011802/0.0063136/-0.048801@2077840.817534  +0.12171/0.86722/+1.6897@2067365.964123  +0.75984/1.1486/+2.4868@2006001.996472
 1000   176441  -2.7069e-05/0.0062178/+0.045677@2112642.21941  +0.117/0.8711/+1.6803@2101325.98521  +0.75482/1.1488/+2.4927@2128348.016181
 1500   176441  -0.00019238/0.0061468/+0.044521@2303896.738672  +0.049952/0.8683/+1.6535@2271157.9888  +0.68751/1.1085/+2.4494@2271157.9888
 2000   176441  +0.00023815/0.0062934/-0.046209@2608209.820135  -0.046737/0.87184/-1.6375@2616190.076921  +0.59053/1.0541/+2.3578@2454868.008889
 2500   176440  +0.00037982/0.0065828/+0.054943@2814289.284135  -0.16851/0.88979/-1.7953@2806485.100063  +0.46838/0.99359/+2.2273@2658686.980271
```

</details>

<details>
<summary>Q672</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011636/0.074747/-0.58852@1500710  -1.6831e-05/0.035108/-0.24814@1155202  -3.568e-05/0.074757/-0.43061@1293968  +0.081091/0.091769/+0.59779@1500710
-2000   182625  -0.0051588/0.082159/-0.50112@1080282  -4.0394e-05/0.040302/-0.24814@1155202  +0.0016893/0.079364/+0.4003@1082136  +0.089688/0.10089/+0.50385@1092021
-1500   182625  -0.003565/0.075883/-0.54633@1293995  -1.2739e-06/0.036274/+0.22886@1319318  +0.00028511/0.075484/-0.43061@1293968  +0.082589/0.09332/+0.5739@1293995
-1000   182625  -0.0078086/0.075383/-0.58852@1500710  -6.3188e-05/0.03584/+0.22845@1471503  -0.00056151/0.075524/+0.4166@1449908  +0.081649/0.092768/+0.59779@1500710
 -500   182625  -0.002416/0.074756/+0.56975@1553421  -4.6573e-05/0.03477/-0.22586@1685188  -0.0010613/0.074691/-0.38785@1657190  +0.080864/0.09164/+0.5758@1553421
    0   182625  +0.0033129/0.07064/+0.46318@1778045  -3.3906e-05/0.033874/+0.2091@1860599  -0.0010674/0.07354/-0.35843@1888839  +0.077543/0.087695/+0.47049@1778045
  500   182625  -0.0012301/0.074168/-0.45385@2048990  +4.3851e-05/0.033907/+0.23486@1934750  -0.00058844/0.073432/-0.40738@2044477  +0.080034/0.090525/+0.49116@2048990
 1000   182625  -0.00044877/0.07208/+0.44649@2112642  -5.3536e-05/0.033687/+0.19128@2198695  +7.8497e-05/0.072781/-0.35094@2177069  +0.078479/0.088587/+0.45441@2112642
 1500   182625  -0.0030356/0.070904/+0.41557@2402960  +7.2037e-06/0.034022/+0.21173@2281026  +0.00031699/0.072488/+0.35346@2428628  +0.078008/0.087677/+0.41651@2402960
 2000   182625  +0.0036636/0.072925/-0.43723@2608210  +5.3457e-05/0.033523/-0.19594@2504439  +0.00034044/0.072943/+0.40324@2499091  +0.079055/0.089252/+0.4656@2608210
 2500   182626  +0.0050505/0.077842/-0.57988@2706443  -3.3953e-05/0.034338/+0.21119@2701482  +0.00021144/0.077038/+0.4047@2816389  +0.083001/0.094544/+0.58187@2706443

phase       API  Moon-only
  all   247371  +0.62575/4.0058/+22.436@998733.979513  +0.0022416/0.14627/+1.0027@1500709.369186
-2000    24737  +2.9192/5.778/+22.436@998733.979513  +0.010321/0.1619/+0.87153@1080282.400675
-1500    24737  -3.6982/5.1692/-17.136@1259606.928338  +0.0071857/0.14909/+0.88246@1293995.297256
-1000    24737  +1.0298/4.1639/+14.606@1510765.016539  +0.015226/0.14829/+1.0027@1500709.369186
 -500    24738  +4.2916/5.4453/+17.255@1672526.037481  +0.0047119/0.14706/-0.8752@1553421.718282
    0    24737  -0.09741/3.427/-15.344@1892698.690404  -0.0067025/0.13811/+0.78043@1812655.626114
  500    24737  -1.041/3.0728/-14.066@1951132.408904  +0.0022502/0.14424/-0.73363@1980050.009084
 1000    24737  +0.93984/2.9597/+12.044@2193349.438548  +0.00061233/0.14079/-0.73421@2112642.359301
 1500    24737  +0.53911/2.6736/+11.191@2279209.640926  +0.005976/0.13914/+0.63736@2325912.352819
 2000    24737  +0.1074/2.6412/-11.922@2540038.783315  -0.0072529/0.14172/+0.73745@2499065.031008
 2500    24737  +1.2671/3.0501/+12.029@2689426.496988  -0.0099118/0.15084/+0.97217@2706443.110108

sign        API
  all   802112  +0.0021026/0.13503/+0.91898@1500710.009937
-2000    80211  +0.0093804/0.14919/+0.74609@1092020.341035
-1500    80211  +0.0064757/0.13714/+0.85025@1293995.068534
-1000    80211  +0.014206/0.13582/+0.91898@1500710.009937
 -500    80212  +0.0043835/0.13485/-0.84428@1553420.459048
    0    80211  -0.0060516/0.12744/-0.71329@1778044.845297
  500    80211  +0.0022245/0.13407/+0.70651@2048990.35957
 1000    80211  +0.00079874/0.13021/-0.63027@2112642.776861
 1500    80212  +0.0055111/0.12811/-0.61639@2402959.361798
 2000    80211  -0.0066897/0.13165/+0.69262@2608210.714487
 2500    80211  -0.0092123/0.14044/+0.90244@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.5091e-05/0.0061641/+1.0014@2539097.339528  +0.23493/1.2239/+6.5759@994598.312929  +0.87341/1.4868/+7.2061@994598.312929
-2000   176440  -0.00038244/0.0067922/-0.044327@1092021.231673  +2.4629/2.8302/+6.5759@994598.312929  +3.103/3.4025/+7.2061@994598.312929
-1500   176441  -0.00018884/0.0063073/+0.048767@1230563.544513  +0.21688/0.93804/+2.7345@1178145.662357  +0.85677/1.2529/+3.3761@1177954.178379
-1000   176441  -0.0005836/0.0061675/+0.048737@1357618.05183  -0.27044/0.89262/-1.9747@1411483.982161  +0.36907/0.92901/+2.2365@1361692.00834
 -500   176441  -0.00013336/0.0061082/-0.055252@1651241.965127  -0.16013/0.8649/-1.8608@1540578.474877  +0.47893/0.97763/+2.1529@1674331.858869
    0   176441  +0.00025008/0.0058083/-0.044388@1835305.875765  +0.026663/0.85372/+1.5883@1877072.056391  +0.66523/1.084/+2.388@1876689.087639
  500   176440  -0.00011496/0.0059859/-0.04525@2077840.817534  +0.12171/0.86722/+1.6879@2067365.964123  +0.75985/1.1486/+2.4865@2006001.996472
 1000   176441  -2.9693e-05/0.0058745/+0.039719@2112642.21941  +0.117/0.8711/+1.6817@2101325.98521  +0.75481/1.1488/+2.4897@2128348.016181
 1500   176441  -0.00019195/0.0058314/-0.041815@2325913.239726  +0.049952/0.8683/+1.6529@2271157.9888  +0.68751/1.1085/+2.4488@2271157.9888
 2000   176441  +0.00024394/0.0064225/+1.0014@2539097.339528  -0.046731/0.87184/-1.6367@2616190.076921  +0.59053/1.0541/+2.356@2454868.008889
 2500   176440  +0.0003799/0.0062739/+0.052944@2814289.284135  -0.16851/0.88979/-1.7957@2806485.100063  +0.46838/0.99359/+2.227@2658686.980271
```

</details>

<details>
<summary>Q5</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011971/0.11903/-0.78361@1500710  -2.3428e-05/0.042521/+0.31311@1319318  -4.0335e-05/0.098564/-0.56955@1293997  +0.1199/0.13691/+0.79058@1500710
-2000   182625  -0.0037764/0.127/-0.69141@1092021  -9.1465e-05/0.048905/-0.27055@1155202  +0.0015336/0.10411/+0.52656@995195  +0.12903/0.14698/+0.69627@1092021
-1500   182625  -0.004905/0.12327/-0.75707@1293995  +2.8913e-05/0.044461/+0.31311@1319318  +0.00019206/0.10001/-0.56955@1293997  +0.12419/0.1415/+0.7781@1293995
-1000   182625  -0.0075209/0.11901/-0.78361@1500710  -4.0739e-05/0.043157/+0.27379@1363186  -0.00058972/0.099924/-0.55758@1400219  +0.12025/0.13739/+0.79058@1500710
 -500   182625  -0.0024065/0.11943/+0.63213@1565160  -9.7884e-05/0.042013/-0.27896@1685188  -0.00095334/0.099007/-0.49405@1581832  +0.11999/0.13721/+0.63479@1565160
    0   182625  +0.0037272/0.11607/-0.65319@1812656  +8.7294e-06/0.040771/+0.26967@1757271  -0.00099351/0.097604/-0.52331@1888810  +0.11693/0.13362/+0.65435@1812656
  500   182625  -0.0012284/0.11714/-0.64685@2077841  +3.2082e-05/0.041122/+0.28618@1934750  -0.00069214/0.096759/-0.46856@1986634  +0.1177/0.13445/+0.65659@2077841
 1000   182625  -0.00079485/0.11722/-0.59447@2184095  -6.4344e-05/0.040843/+0.22742@2138570  -3.6907e-06/0.096878/-0.44689@2147257  +0.11786/0.13447/+0.5974@2184095
 1500   182625  -0.0026075/0.11575/-0.55394@2325914  +6.3688e-05/0.040754/+0.26661@2281026  +0.00036175/0.095432/+0.51428@2425321  +0.11672/0.13284/+0.58344@2325914
 2000   182625  +0.0031647/0.11369/-0.55276@2516207  -2.4469e-06/0.040797/-0.22227@2521937  +0.00046145/0.095905/+0.47972@2499090  +0.11514/0.13118/+0.57058@2516207
 2500   182626  +0.0043766/0.1211/-0.67144@2706443  -7.0817e-05/0.041687/+0.29249@2701482  +0.00028024/0.099715/+0.53868@2798097  +0.12114/0.13868/+0.67421@2706443

phase       API  Moon-only
  all   247371  +0.6258/4.0223/+22.829@998733.979513  +0.0022935/0.23211/+1.3367@1500709.369186
-2000    24737  +2.9163/5.7921/+22.829@998733.979513  +0.0074363/0.24975/+1.1669@1080282.400675
-1500    24737  -3.6955/5.184/-17.092@1259606.928338  +0.0099245/0.24173/+1.246@1293995.297256
-1000    24737  +1.0293/4.1763/+14.799@1492072.092156  +0.014701/0.23255/+1.3367@1500709.369186
 -500    24738  +4.2914/5.4524/+17.372@1672526.037481  +0.0045595/0.23255/-1.0556@1565160.168124
    0    24737  -0.09811/3.4456/-15.506@1892698.690404  -0.0074014/0.22495/+1.0919@1812655.626114
  500    24737  -1.041/3.0913/-14.267@1951132.408904  +0.0022374/0.22722/+1.1113@2077840.326071
 1000    24737  +0.94041/2.9785/+12.161@2193349.438548  +0.001197/0.22783/+0.9065@2096422.082616
 1500    24737  +0.53841/2.7013/+10.983@2279209.640926  +0.0052572/0.22544/+0.97135@2412495.590828
 2000    24737  +0.10835/2.6702/-12.071@2540038.783315  -0.0063139/0.22147/+0.94461@2516207.169216
 2500    24737  +1.2683/3.0768/+11.911@2694262.082006  -0.0086621/0.23614/+1.1293@2706443.110108

sign        API
  all   802112  +0.0021636/0.21587/+1.2236@1500710.009937
-2000    80211  +0.0068632/0.23096/+1.0146@1019722.312953
-1500    80211  +0.0089149/0.22385/+1.1832@1293995.068534
-1000    80211  +0.013681/0.21547/+1.2236@1500710.009937
 -500    80212  +0.0043655/0.21628/+0.98328@1652651.663728
    0    80211  -0.0068052/0.21032/+0.9966@1812656.324845
  500    80211  +0.0022199/0.2123/+0.94375@2077839.803197
 1000    80211  +0.0014309/0.21262/+1.0355@2184095.128935
 1500    80212  +0.0047319/0.21019/+0.87778@2412494.697249
 2000    80211  -0.0057821/0.20606/+0.90203@2604494.566995
 2500    80211  -0.0079841/0.21953/+1.051@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -7.1158e-05/0.0093688/+0.068451@1012301.791133  +0.23493/1.2239/+6.5658@994789.798222  +0.87342/1.4868/+7.1927@994598.312929
-2000   176440  -0.00029086/0.01015/+0.068451@1012301.791133  +2.463/2.8302/+6.5658@994789.798222  +3.1031/3.4025/+7.1927@994598.312929
-1500   176441  -0.00027156/0.009779/-0.059143@1282315.056882  +0.2168/0.93794/+2.7405@1178145.662357  +0.85669/1.2528/+3.3873@1177954.178379
-1000   176441  -0.0005562/0.0093649/-0.066238@1414877.971828  -0.27042/0.89241/-1.9678@1397768.565522  +0.3691/0.92883/+2.2428@1361692.00834
 -500   176441  -0.00011621/0.009416/-0.061081@1651241.965127  -0.16012/0.86496/-1.8467@1540578.474877  +0.47894/0.97769/+2.1442@1674331.858869
    0   176441  +0.00028104/0.0091214/-0.059456@1812655.862777  +0.026694/0.85352/+1.5932@1883656.001804  +0.66526/1.0839/+2.3874@1870132.055373
  500   176440  -0.00010727/0.0091856/-0.063675@2077840.817534  +0.12172/0.86711/+1.6864@2067365.964123  +0.75985/1.1485/+2.4895@2006001.996472
 1000   176441  -4.2326e-05/0.0091835/-0.050934@2184094.94553  +0.11698/0.87109/+1.6806@2148811.971061  +0.7548/1.1488/+2.4943@2128348.016181
 1500   176441  -0.00016434/0.0091021/-0.060749@2325913.239726  +0.04998/0.86817/+1.6512@2271157.9888  +0.68754/1.1085/+2.4471@2271157.9888
 2000   176441  +0.00021643/0.0089377/-0.059532@2516207.198371  -0.046758/0.87177/-1.6365@2629713.0303  +0.59051/1.054/+2.3595@2454868.008889
 2500   176440  +0.00033972/0.0093852/+0.060898@2814289.284135  -0.16855/0.88973/-1.7926@2806485.100063  +0.46834/0.9935/+2.2352@2658686.980271
```

</details>

<details>
<summary>Q24</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.00026465/0.091755/-0.72945@2706443  -2.3428e-05/0.042521/+0.31311@1319318  -4.0335e-05/0.098564/-0.56955@1293997  +0.10085/0.1141/+0.74585@1293995
-2000   182625  -0.00060682/0.10177/-0.63643@1092021  -9.1465e-05/0.048905/-0.27055@1155202  +0.0015336/0.10411/+0.52656@995195  +0.11192/0.12593/+0.64209@1092021
-1500   182625  -0.0016761/0.094381/-0.72375@1293995  +2.8913e-05/0.044461/+0.31311@1319318  +0.00019206/0.10001/-0.56955@1293997  +0.10391/0.1173/+0.74585@1293995
-1000   182625  -0.0045128/0.092294/-0.67674@1500710  -4.0739e-05/0.043157/+0.27379@1363186  -0.00058972/0.099924/-0.55758@1400219  +0.10143/0.11513/+0.68563@1500710
 -500   182625  +0.00011272/0.092249/+0.67013@1553421  -9.7884e-05/0.042013/-0.27896@1685188  -0.00095334/0.099007/-0.49405@1581832  +0.10107/0.11444/+0.67779@1553421
    0   182625  +0.0055355/0.087606/-0.60553@1812656  +8.7294e-06/0.040771/+0.26967@1757271  -0.00099351/0.097604/-0.52331@1888810  +0.09703/0.1099/+0.61523@1778045
  500   182625  -0.0002836/0.08906/-0.66046@2077841  +3.2082e-05/0.041122/+0.28618@1934750  -0.00069214/0.096759/-0.46856@1986634  +0.098157/0.11095/+0.66991@2077841
 1000   182625  -0.00080546/0.089078/-0.51465@2169873  -6.4344e-05/0.040843/+0.22742@2138570  -3.6907e-06/0.096878/-0.44689@2147257  +0.098214/0.11091/+0.52167@2169873
 1500   182625  -0.0035742/0.087508/+0.50599@2303897  +6.3688e-05/0.040754/+0.26661@2281026  +0.00036175/0.095432/+0.51428@2425321  +0.096973/0.10923/+0.54914@2303897
 2000   182625  +0.0013277/0.088441/-0.5592@2504468  -2.4469e-06/0.040797/-0.22227@2521937  +0.00046145/0.095905/+0.47972@2499090  +0.097469/0.11012/+0.59549@2504468
 2500   182626  +0.0018364/0.094216/-0.72945@2706443  -7.0817e-05/0.041687/+0.29249@2701482  +0.00028024/0.099715/+0.53868@2798097  +0.10228/0.11605/+0.73162@2706443

phase       API  Moon-only
  all   247371  +0.62397/4.0096/+22.753@998733.979513  +0.00046036/0.18262/+1.2164@2706443.110108
-2000    24737  +2.9101/5.7748/+22.753@998733.979513  +0.001203/0.20312/+1.0603@1092020.893471
-1500    24737  -3.7018/5.1774/-17.106@1259606.928338  +0.0035766/0.18882/+1.187@1293995.297256
-1000    24737  +1.0234/4.1683/+14.774@1492072.092156  +0.0087907/0.18464/+1.153@1500709.369186
 -500    24738  +4.2865/5.442/+17.434@1672526.037481  -0.00039656/0.1846/+1.0494@1714422.294898
    0    24737  -0.10167/3.4359/-15.437@1892698.690404  -0.010963/0.17414/+1.0094@1812655.626114
  500    24737  -1.0429/3.0791/-14.145@1951132.408904  +0.00038733/0.17704/+1.1366@2077840.326071
 1000    24737  +0.94043/2.9642/+12.063@2193349.438548  +0.0012193/0.17718/+0.90493@2169872.388381
 1500    24737  +0.54029/2.6839/+11.052@2279209.640926  +0.007152/0.17414/-0.85252@2303897.008898
 2000    24737  +0.11195/2.6479/-11.985@2540038.783315  -0.002701/0.1752/+0.9403@2504468.654478
 2500    24737  +1.2733/3.0557/+12.094@2689426.496988  -0.0036647/0.1853/+1.2164@2706443.110108

sign        API
  all   802112  +0.00046538/0.16571/+1.1304@1293995.068534
-2000    80211  +0.0010914/0.18467/+0.91547@1092020.341035
-1500    80211  +0.0030346/0.17075/+1.1304@1293995.068534
-1000    80211  +0.0082016/0.16629/+1.0566@1500710.009937
 -500    80212  -0.0002232/0.16647/-0.98807@1553420.459048
    0    80211  -0.010099/0.15792/-0.92961@1778044.845297
  500    80211  +0.00049972/0.16066/+0.96222@2077839.803197
 1000    80211  +0.0014499/0.1607/+0.85008@2169872.458337
 1500    80212  +0.0064922/0.15807/-0.78509@2303896.371979
 2000    80211  -0.0024354/0.15952/+0.88763@2504468.439676
 2500    80211  -0.0033577/0.17015/+1.1238@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -6.8424e-06/0.0074862/-0.065201@1651241.965127  +0.23499/1.224/+6.5729@994598.312929  +0.87348/1.4869/+7.203@994598.312929
-2000   176440  -6.828e-05/0.0083764/-0.056046@1092021.231673  +2.4632/2.8305/+6.5729@994598.312929  +3.1034/3.4028/+7.203@994598.312929
-1500   176441  -5.1818e-05/0.0077619/+0.055954@1230563.544513  +0.21702/0.93809/+2.7346@1178145.662357  +0.85691/1.253/+3.3884@1177954.178379
-1000   176441  -0.00034645/0.0075068/-0.059921@1489798.020967  -0.27021/0.89246/-1.9718@1411483.982161  +0.36931/0.92902/+2.2401@1361692.00834
 -500   176441  +5.3667e-05/0.007526/-0.065201@1651241.965127  -0.15995/0.86501/-1.8526@1540578.474877  +0.47911/0.97785/+2.1545@1720572.568511
    0   176441  +0.00040894/0.0071439/-0.057861@1835305.875765  +0.026822/0.85363/+1.5847@1890568.077936  +0.66539/1.0841/+2.3814@1870132.055373
  500   176440  -4.5054e-05/0.007239/-0.065002@2077840.817534  +0.12178/0.86726/+1.6778@2067365.964123  +0.75991/1.1487/+2.4807@2060425.971232
 1000   176441  -4.2318e-05/0.0072675/+0.047066@2112642.21941  +0.11698/0.87118/+1.679@2101325.98521  +0.7548/1.1489/+2.495@2128348.016181
 1500   176441  -0.00023087/0.0071729/+0.05514@2303896.738672  +0.049913/0.86825/+1.6427@2271157.9888  +0.68747/1.1085/+2.4387@2271157.9888
 2000   176441  +8.9822e-05/0.0072412/-0.055151@2608209.820135  -0.046885/0.87189/-1.6315@2616190.076921  +0.59038/1.054/+2.3582@2454868.008889
 2500   176440  +0.00016394/0.0075428/+0.062004@2813904.202678  -0.16873/0.88986/-1.7997@2806485.100063  +0.46816/0.99351/+2.2287@2658686.980271
```

</details>

<details>
<summary>Rslow</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0011283/0.84584/-5.94@1170688  -5.4156e-06/0.20927/+1.2303@1146549  -6.8606e-08/1.5746/+8.4395@1243547  +1.0746/1.2154/+6.0465@1170688
-2000   182625  -0.011652/0.98937/-5.94@1170688  +4.8224e-05/0.24015/+1.2303@1146549  +0.0023271/1.6119/+7.8464@1035170  +1.1829/1.3373/+6.0465@1170688
-1500   182625  -0.00031279/0.92822/+4.7491@1342163  -0.00017631/0.23116/+1.1233@1336844  -0.0004626/1.6032/+8.4395@1243547  +1.1415/1.2879/+5.0284@1324637
-1000   182625  +0.0033582/0.88162/+4.5294@1502144  +0.00039973/0.21664/-1.0338@1371809  -0.00072441/1.5904/+8.3741@1421026  +1.1033/1.2475/+4.8924@1421025
 -500   182625  -0.0016815/0.85978/-5.4985@1591116  -0.00011286/0.20687/+1.1497@1540664  -0.0007539/1.5712/+7.8126@1624846  +1.0827/1.2233/+5.5202@1591116
    0   182625  -0.0019374/0.82147/-5.0363@1768594  -0.0001704/0.20403/+1.1772@1744484  -0.00095081/1.5675/+7.7142@1849712  +1.0574/1.1949/+5.0646@1768594
  500   182625  -0.0013106/0.80756/+4.8724@1921993  +0.00011484/0.20132/+0.97355@2008045  -0.00056953/1.5689/+7.7441@2053532  +1.0489/1.1855/+4.9162@1921993
 1000   182625  +0.0022319/0.79705/+4.827@2112642  -7.0762e-06/0.19729/+1.0918@2254713  -0.00023221/1.5595/+8.2077@2231011  +1.0398/1.1742/+4.8349@2112642
 1500   182625  +0.0016154/0.7748/+4.7655@2445747  -0.00022582/0.19638/-1.0081@2351044  +0.0013081/1.5491/+7.6607@2439388  +1.0221/1.1552/+4.8632@2303870
 2000   182625  -0.00044708/0.79374/-4.7005@2570349  -3.1962e-05/0.19663/+1.0332@2522152  -0.00085921/1.5624/+7.8129@2586796  +1.0382/1.1733/+4.7798@2623254
 2500   182626  -0.0011469/0.77774/+4.3965@2636425  +0.00010748/0.197/+1.0407@2675140  +0.00091676/1.5603/+8.2692@2643208  +1.0291/1.162/+4.7405@2643208

phase       API  Moon-only
  all   247371  +0.62586/4.3405/+25.022@1059958.134707  +0.0021973/1.6321/-8.3566@1047297.203764
-2000    24737  +2.9318/6.1184/+25.022@1059958.134707  +0.02253/1.8596/-8.3566@1047297.203764
-1500    24737  -3.7039/5.488/-21.353@1334268.215969  +0.0014317/1.7617/-7.5621@1224776.098241
-1000    24737  +1.0078/4.437/-17.218@1357619.120217  -0.0066766/1.6826/+7.5223@1484260.689737
 -500    24738  +4.2893/5.7117/+19.501@1624553.2767  +0.0025825/1.657/-8.1419@1657192.245637
    0    24737  -0.086404/3.8174/-18.623@1899726.972724  +0.0035312/1.5933/-7.299@1847841.730329
  500    24737  -1.0399/3.5032/-16.409@1922347.547246  +0.0031751/1.5743/-8.2472@1921992.876767
 1000    24737  +0.9356/3.3108/+15.487@2142689.787847  -0.0039501/1.5604/-7.7878@2112642.359301
 1500    24737  +0.52969/3.0914/+14.374@2334402.242389  -0.0033973/1.5196/-7.6125@2445747.529144
 2000    24737  +0.11499/3.0417/-16.987@2458918.242289  +0.00029598/1.5582/-7.2583@2458918.242289
 2500    24737  +1.2795/3.452/-15.441@2814289.292083  +0.0024512/1.5204/-6.4822@2759347.204251

sign        API
  all   802112  +0.0020376/1.5264/+9.5298@1170658.969779
-2000    80211  +0.021237/1.7835/+9.5298@1170658.969779
-1500    80211  +0.00051137/1.6753/-7.9706@1342162.626161
-1000    80211  -0.0061226/1.5891/-7.2638@1502144.169817
 -500    80212  +0.0030646/1.5505/+8.4986@1591115.182308
    0    80211  +0.0034971/1.4825/+8.1047@1768593.914416
  500    80211  +0.0023585/1.4578/-7.6998@1921992.827
 1000    80211  -0.0040769/1.4401/+6.8991@2149891.813662
 1500    80212  -0.0029615/1.3998/-7.4037@2303868.917071
 2000    80211  +0.00080152/1.4337/+7.0353@2570348.089276
 2500    80211  +0.002067/1.404/-7.0086@2636425.12173

rise        shared  true axes  WGS84
  all  1764407  -0.00034043/0.063542/+0.50192@1047296.757958  +0.23466/1.2208/+6.62@994599.340916  +0.87315/1.4841/+7.249@994598.312929
-2000   176440  -0.00096633/0.073476/+0.50192@1047296.757958  +2.4623/2.8301/+6.62@994599.340916  +3.1025/3.4022/+7.249@994598.312929
-1500   176441  -0.00011176/0.069114/+0.47252@1346871.02387  +0.21696/0.93675/+2.8891@1178309.202647  +0.85685/1.2519/+3.5108@1178309.202647
-1000   176441  -0.000207/0.065791/+0.43219@1502144.055426  -0.27007/0.88841/-2.1173@1397767.530714  +0.36945/0.92512/+2.2891@1423029.045138
 -500   176441  -0.00023579/0.064249/+0.471@1657191.314568  -0.16024/0.86004/-1.9344@1601587.41333  +0.47882/0.97334/+2.3484@1674687.904487
    0   176441  -0.00047152/0.061711/+0.43423@1847841.271257  +0.025942/0.84785/+1.7434@1878507.827335  +0.66451/1.079/+2.4504@1863520.167203
  500   176440  -0.00030583/0.061009/+0.42404@2038490.174786  +0.12152/0.86099/+1.7832@1999391.157615  +0.75965/1.1439/+2.5969@1999391.157615
 1000   176441  -0.00017803/0.060311/+0.43971@2112642.21941  +0.11685/0.86507/+1.7884@2210176.987068  +0.75467/1.144/+2.5794@2264191.08347
 1500   176441  -0.00021005/0.058686/+0.45282@2303869.843791  +0.049934/0.86245/+1.7013@2311893.459975  +0.68749/1.104/+2.5143@2338888.567859
 2000   176441  -0.00030341/0.060332/+0.41683@2623254.1434  -0.047278/0.86682/-1.8201@2575288.028485  +0.58999/1.0493/+2.4554@2522790.075604
 2500   176440  -0.00041456/0.059093/+0.44285@2636425.188442  -0.16931/0.8859/-1.926@2779080.109306  +0.46758/0.9896/+2.3421@2706362.465012
```

</details>

<details>
<summary>R256</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.001137/0.17235/-1.2676@1581830  -1.856e-05/0.077617/+0.59985@1336844  -3.6271e-05/0.22053/+1.3137@2303901  +0.19764/0.22319/+1.2705@1581830
-2000   182625  -0.0036578/0.18378/-1.0718@1056995  -0.00010917/0.085218/+0.54274@1016024  +0.0015241/0.22891/+1.2078@1138728  +0.21065/0.23707/+1.0999@1056995
-1500   182625  -0.0055438/0.17749/-1.2138@1293995  +6.712e-05/0.080112/+0.59985@1336844  +0.00021835/0.22445/+1.2342@1346903  +0.20331/0.22909/+1.2688@1293995
-1000   182625  -0.0068204/0.17343/-1.0855@1500710  -5.4535e-05/0.08032/+0.50728@1471503  -0.00060168/0.22439/+1.128@1391619  +0.19944/0.22612/+1.1164@1500710
 -500   182625  -0.0022921/0.17972/-1.2676@1581830  -0.0001087/0.078082/+0.54788@1683120  -0.00097446/0.22748/+1.188@1595439  +0.20446/0.23107/+1.2705@1581830
    0   182625  +0.0021111/0.16827/+1.1749@1878509  +3.22e-05/0.075429/+0.52446@1817780  -0.0010053/0.21892/+1.2805@1883473  +0.19361/0.21881/+1.193@1878509
  500   182625  -0.00085301/0.17023/+1.04@1981481  -2.5629e-06/0.075627/+0.53554@1934750  -0.00062027/0.21721/-1.0776@1941534  +0.19495/0.21989/+1.0437@1981481
 1000   182625  -0.00018403/0.16679/+1.034@2234518  -4.2937e-05/0.075297/+0.48798@2238207  -6.0937e-07/0.21591/+1.0914@2111206  +0.1925/0.21674/+1.0817@2234518
 1500   182625  -0.0019867/0.16771/+1.0858@2303897  +7.006e-05/0.075977/+0.53881@2281026  +0.00032328/0.21435/+1.3137@2303901  +0.19307/0.21725/+1.1036@2303897
 2000   182625  +0.0023351/0.16272/-1.053@2498268  -4.485e-05/0.074997/+0.4398@2619506  +0.00046431/0.21424/+1.0856@2583105  +0.18913/0.21304/+1.0541@2498268
 2500   182626  +0.005522/0.17231/+1.1554@2816386  +7.7758e-06/0.074428/+0.55119@2718979  +0.00030955/0.21881/+1.2165@2724328  +0.19529/0.22163/+1.1562@2816386

phase       API  Moon-only
  all   247371  +0.62562/4.035/+22.622@998733.979513  +0.0021181/0.33842/+2.1297@1714422.294898
-2000    24737  +2.9159/5.7962/+22.622@998733.979513  +0.0071445/0.36362/-1.6922@1144703.830838
-1500    24737  -3.6948/5.2086/-17.856@1259606.928338  +0.010663/0.35166/+1.9311@1293995.297256
-1000    24737  +1.0275/4.1869/-14.848@1374783.997761  +0.012912/0.34146/+1.8445@1500709.369186
 -500    24738  +4.2912/5.4477/+17.626@1672526.037481  +0.0042714/0.35319/+2.1297@1714422.294898
    0    24737  -0.094612/3.4762/-15.548@1892698.690404  -0.00391/0.32918/-1.9571@1878509.286451
  500    24737  -1.0411/3.1235/-14.437@1922347.547246  +0.0021394/0.33402/+1.7264@2077840.326071
 1000    24737  +0.9392/2.9953/+12.41@2104624.76041  -5.6731e-06/0.32614/-1.4325@2222805.846008
 1500    24737  +0.53655/2.7072/+11.179@2279209.640926  +0.003429/0.32788/-1.8312@2303897.008898
 2000    24737  +0.10935/2.682/-11.853@2540038.783315  -0.0053006/0.31876/+1.5174@2498267.378637
 2500    24737  +1.2668/3.0897/+12.431@2689426.496988  -0.010162/0.3356/-1.8901@2816385.524802

sign        API
  all   802112  +0.0020541/0.3103/+1.9955@1581830.13459
-2000    80211  +0.006647/0.3311/-1.6782@1164683.917099
-1500    80211  +0.010079/0.32037/+1.8844@1293995.068534
-1000    80211  +0.012405/0.31156/+1.6992@1498256.019195
 -500    80212  +0.0041592/0.3236/+1.9955@1581830.13459
    0    80211  -0.0038641/0.30258/-1.7617@1837124.913339
  500    80211  +0.0015363/0.30638/-1.6227@1981481.223179
 1000    80211  +0.00031824/0.30045/-1.7734@2234517.284169
 1500    80212  +0.0036/0.30206/-1.6005@2303896.371979
 2000    80211  -0.0042688/0.29306/+1.6057@2498268.606414
 2500    80211  -0.01007/0.3098/-1.8256@2816357.854279

rise        shared  true axes  WGS84
  all  1764407  -0.00032654/0.014047/+0.11325@2813904.202678  +0.23467/1.224/+6.5686@994626.257423  +0.87316/1.4868/+7.1918@994625.228076
-2000   176440  -0.00041698/0.015136/-0.095337@1072649.232971  +2.4629/2.8303/+6.5686@994626.257423  +3.103/3.4026/+7.1918@994625.228076
-1500   176441  -0.00049483/0.014555/+0.096268@1241475.159916  +0.21658/0.93836/+2.7276@1177954.178379  +0.85646/1.253/+3.3876@1177954.178379
-1000   176441  -0.00075717/0.014261/+0.098923@1450255.921578  -0.27062/0.89268/-1.9836@1411483.982161  +0.3689/0.92893/+2.2179@1361692.00834
 -500   176441  -0.00023685/0.014587/-0.10135@1654929.799614  -0.16024/0.86519/-1.8615@1540414.942727  +0.47882/0.97775/+2.1637@1720381.080993
    0   176441  -0.00023145/0.013588/-0.094627@1841453.049146  +0.026182/0.8536/+1.5991@1890568.077936  +0.66475/1.0837/+2.3822@1876880.572553
  500   176440  -0.0002998/0.013783/-0.09874@1915988.04176  +0.12153/0.86721/+1.6896@2039962.015602  +0.75966/1.1485/+2.4894@2006001.996472
 1000   176441  -0.0003567/0.013685/+0.098059@2257552.302221  +0.11667/0.87117/+1.6875@2101325.98521  +0.75449/1.1487/+2.4896@2128348.016181
 1500   176441  -0.0004585/0.013633/+0.1071@2303897.79692  +0.049686/0.86831/+1.6416@2278098.006158  +0.68724/1.1084/+2.4284@2277742.976281
 2000   176441  -9.3658e-05/0.013302/-0.10216@2516178.19265  -0.047069/0.87196/-1.6452@2575288.028485  +0.5902/1.0539/+2.3534@2461452.994714
 2500   176440  +8.0554e-05/0.013835/+0.11325@2813904.202678  -0.16881/0.88998/-1.8077@2813424.090284  +0.46808/0.99358/+2.2502@2651938.466595
```

</details>

<details>
<summary>portable</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0012003/0.41871/-3.0055@1092021  -1.1255e-05/0.14852/+0.90372@1683120  +2.3058e-05/0.48115/-3.0326@1536330  +0.44935/0.51381/+3.0541@1092022
-2000   182625  -0.0079379/0.47422/-3.0055@1092021  +9.0259e-05/0.16062/+0.86325@1016024  +0.0023562/0.5211/+2.9566@1170657  +0.50127/0.57349/+3.0541@1092022
-1500   182625  -0.00092026/0.45174/-2.8291@1282286  +2.196e-05/0.15451/-0.8542@1203396  -0.00027145/0.50037/+2.7386@1214311  +0.47916/0.54769/+2.9028@1282286
-1000   182625  -0.006206/0.43309/+2.6066@1415454  +0.00018092/0.15297/+0.85181@1471503  -0.00062607/0.4952/-3.0326@1536330  +0.46369/0.53061/+2.6007@1415454
 -500   182625  -0.0044972/0.42848/+2.6543@1657192  -0.0001408/0.15142/+0.90372@1683120  -0.00079853/0.48772/+2.8396@1591084  +0.45955/0.52435/+2.6654@1657192
    0   182625  +5.4615e-05/0.4154/+2.6783@1878509  +7.8703e-05/0.1472/+0.85624@1817780  -0.00095372/0.47913/+2.4742@1883474  +0.44659/0.51008/+2.6969@1878509
  500   182625  -0.0010494/0.40164/-2.4166@1945248  -5.3925e-05/0.14577/-0.78043@2067342  -0.00075424/0.47025/-2.6413@1938228  +0.43462/0.49609/+2.437@1945249
 1000   182625  +0.003517/0.39801/-2.4522@2261492  -0.00012754/0.14212/-0.78887@2221758  -0.00030828/0.46739/+2.4746@2189019  +0.43162/0.49134/+2.4691@2261492
 1500   182625  -0.00056113/0.38801/-2.2996@2365676  +2.9071e-05/0.14307/+0.85608@2273230  +0.0012957/0.46345/+2.5627@2303901  +0.42355/0.48255/+2.4193@2365676
 2000   182625  +0.00019559/0.39169/+2.3665@2458918  -0.00010493/0.14285/+0.71992@2484846  -0.00070014/0.46081/-2.5808@2536134  +0.42552/0.48476/+2.3652@2458918
 2500   182626  +0.0054013/0.39597/+2.6512@2724326  -8.6269e-05/0.14348/+0.84979@2701482  +0.00099104/0.46231/+2.5863@2730914  +0.42792/0.48894/+2.6873@2724326

phase       API  Moon-only
  all   247371  +0.62578/4.1024/+23.172@1019205.848047  +0.0022677/0.81468/+5.0091@1092020.893471
-2000    24737  +2.9249/5.8893/+23.172@1019205.848047  +0.016061/0.92596/+5.0091@1092020.893471
-1500    24737  -3.7027/5.2801/-18.107@1259606.928338  +0.0023732/0.88248/+4.8302@1282286.258374
-1000    24737  +1.0262/4.2377/+15.275@1502429.401192  +0.011688/0.84256/+4.1716@1512447.881995
 -500    24738  +4.2957/5.5109/+17.519@1666545.639769  +0.0084776/0.8353/-4.205@1657192.245637
    0    24737  -0.091257/3.5522/-16.029@1892698.690404  -0.0005053/0.81304/-4.4717@1878509.286451
  500    24737  -1.0416/3.185/-15.539@1911436.004153  +0.0021376/0.78243/+4.0315@1945247.974158
 1000    24737  +0.93171/3.0319/-13.185@2216317.043133  -0.0077348/0.77364/+3.881@2261491.075933
 1500    24737  +0.53329/2.7544/-12.86@2407446.433803  +0.00056965/0.75011/-3.4317@2303897.008898
 2000    24737  +0.11365/2.7652/-13.677@2458918.242289  -0.0011033/0.75763/-3.9429@2458918.242289
 2500    24737  +1.2677/3.1967/-13.113@2814289.292083  -0.0092877/0.76471/-3.7703@2758077.885821

sign        API
  all   802112  +0.0021699/0.75397/+4.4207@1282285.455822
-2000    80211  +0.014457/0.85404/+4.4017@1092020.341035
-1500    80211  +0.0016403/0.81385/+4.4207@1282285.455822
-1000    80211  +0.011293/0.77908/-4.1608@1415453.437719
 -500    80212  +0.0081718/0.77074/-3.9949@1657192.18631
    0    80211  -0.00011179/0.74853/-3.9868@1878508.565564
  500    80211  +0.0018863/0.72277/+3.8117@1945248.060309
 1000    80211  -0.0064202/0.71758/+3.5827@2187369.630313
 1500    80212  +0.0010055/0.69906/-3.5118@2372450.962467
 2000    80211  -0.00037278/0.70529/-3.6439@2580598.117403
 2500    80211  -0.0098494/0.71295/-4.0181@2724325.179817

rise        shared  true axes  WGS84
  all  1764407  -0.00032988/0.032948/-0.27199@1092021.231673  +0.23467/1.2243/+6.5899@994598.312929  +0.87316/1.487/+7.22@994598.312929
-2000   176440  -0.00075091/0.037513/-0.27199@1092021.231673  +2.4625/2.8301/+6.5899@994598.312929  +3.1027/3.4023/+7.22@994598.312929
-1500   176441  -0.00015876/0.035529/+0.26106@1236764.510699  +0.21691/0.939/+2.7793@1178145.662357  +0.8568/1.2536/+3.4329@1177954.178379
-1000   176441  -0.00074895/0.034204/+0.23917@1415453.466115  -0.27061/0.89309/-2.0369@1397767.530714  +0.36891/0.92934/+2.2368@1361500.532749
 -500   176441  -0.00037074/0.034039/+0.26059@1657191.314568  -0.16037/0.8656/-1.8575@1547518.468974  +0.47869/0.97811/+2.2234@1674687.904487
    0   176441  -0.00037601/0.032582/+0.25432@1834670.232978  +0.026037/0.85421/+1.6744@1878507.827335  +0.6646/1.0842/+2.4292@1870105.151262
  500   176440  -0.00028008/0.031826/-0.24098@1945248.885228  +0.12155/0.86761/+1.7296@2067365.964123  +0.75968/1.1488/+2.5173@2067365.964123
 1000   176441  -5.2031e-05/0.031201/-0.22973@2261714.347565  +0.11697/0.87162/+1.7356@2142228.022927  +0.75479/1.1491/+2.5222@2196296.978006
 1500   176441  -0.00037704/0.030455/-0.23413@2365675.863525  +0.049767/0.86861/+1.6764@2284682.99665  +0.68732/1.1086/+2.4404@2332166.953987
 2000   176441  -0.00024545/0.030771/+0.22082@2458946.190437  -0.04722/0.87235/-1.7205@2575288.028485  +0.59004/1.0541/+2.3692@2522816.980659
 2500   176440  +6.1146e-05/0.030579/+0.25626@2724325.910944  -0.16883/0.89017/-1.8404@2772523.071395  +0.46806/0.99377/+2.2654@2665626.989099
```

</details>

<details>
<summary>B128</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.00039476/0.39917/+2.6415@1236764  -1.1291e-05/0.12451/+0.80138@1683120  -3.5832e-05/0.35747/+2.1832@1170657  +0.39466/0.45993/+2.656@1236764
-2000   182625  +0.0010668/0.65722/-2.6219@1056969  +5.4114e-05/0.13221/+0.77746@1016025  +0.0015402/0.37867/+2.1832@1170657  +0.62063/0.69963/+2.6413@1056969
-1500   182625  +0.00041963/0.53302/+2.6415@1236764  -5.6225e-05/0.12755/+0.71655@1319318  +0.00020077/0.36903/+1.9395@1175012  +0.5142/0.58227/+2.656@1236764
-1000   182625  -0.0022319/0.44374/-2.1826@1512448  +9.0919e-05/0.12934/-0.73248@1530771  -0.00059744/0.36818/+2.047@1394897  +0.44259/0.5025/+2.19@1512448
 -500   182625  +0.0009254/0.3771/+2.343@1657192  -0.00021196/0.12832/+0.80138@1683120  -0.00098757/0.36724/+2.0968@1595439  +0.39217/0.44449/+2.3526@1657192
    0   182625  +0.0011086/0.33494/+2.4104@1834670  +4.7603e-05/0.12536/+0.75622@1886940  -0.00099423/0.36082/-1.9583@1878123  +0.35778/0.40678/+2.4198@1834670
  500   182625  +0.001099/0.30173/+1.9336@1908822  -2.4729e-05/0.12394/-0.70818@1943787  -0.00061565/0.35084/+1.9185@2057474  +0.3332/0.37681/+1.9472@1908822
 1000   182625  -0.0004976/0.29127/+1.9775@2112642  -5.2352e-05/0.12115/+0.74603@2199934  +8.8937e-06/0.34986/-1.8529@2158141  +0.32569/0.36729/+1.9959@2112642
 1500   182625  -0.0017109/0.28636/-1.923@2365676  +0.00012439/0.12041/+0.75763@2281055  +0.00030414/0.34438/+1.9932@2303901  +0.32014/0.36169/+1.9695@2365676
 2000   182625  -0.0010706/0.28466/-1.9015@2498268  -2.698e-05/0.11849/-0.66009@2554864  +0.00047203/0.3404/+1.7331@2495812  +0.31704/0.35863/+1.9077@2498268
 2500   182626  +0.0048391/0.29514/+2.0435@2813904  -5.7681e-05/0.11748/+0.79194@2701482  +0.00031058/0.34305/+1.9665@2724328  +0.32319/0.36742/+2.0627@2813904

phase       API  Moon-only
  all   247371  +0.62272/4.0248/+23.447@995839.816088  -0.00083037/0.79256/+4.4075@1056968.410688
-2000    24737  +2.9073/5.6975/+23.447@995839.816088  -0.0013477/1.2996/+4.4075@1056968.410688
-1500    24737  -3.7054/5.1606/-17.776@1201675.950139  -0.00037856/1.0541/-4.2952@1236735.874488
-1000    24737  +1.0186/4.1559/-14.765@1357745.028285  +0.0041129/0.8773/+3.6469@1512447.881995
 -500    24738  +4.2849/5.4604/+17.102@1666545.639769  -0.0022641/0.74843/-3.7964@1657192.245637
    0    24737  -0.093203/3.5152/-15.279@1892698.690404  -0.0024112/0.66725/-3.8887@1834671.019269
  500    24737  -1.0455/3.1456/-14.933@1922347.547246  -0.0022102/0.6034/-3.2885@1908822.172245
 1000    24737  +0.93954/2.9932/+12.456@2104624.76041  +0.00030578/0.58352/-3.2572@2112642.359301
 1500    24737  +0.53587/2.7101/+11.729@2334402.242389  +0.0027308/0.57153/+2.9657@2365675.017555
 2000    24737  +0.11617/2.7119/-12.73@2458918.242289  +0.0015138/0.56955/-2.9946@2458918.242289
 2500    24737  +1.2687/3.1468/-13.289@2814289.292083  -0.0083551/0.59224/-3.0341@2813905.187837

sign        API
  all   802112  -0.00073584/0.72273/+4.1616@1056969.106529
-2000    80211  -0.0019481/1.1954/+4.1616@1056969.106529
-1500    80211  -0.00079611/0.96755/-3.9792@1236735.955316
-1000    80211  +0.0040478/0.80333/+3.391@1356539.194443
 -500    80212  -0.0017051/0.68132/-3.5846@1657192.18631
    0    80211  -0.0020364/0.6042/-3.7206@1834670.902406
  500    80211  -0.0020217/0.54366/-2.9497@1908821.595694
 1000    80211  +0.00089219/0.52566/-2.8214@2112642.776861
 1500    80212  +0.0030987/0.51605/-2.7076@2303896.371979
 2000    80211  +0.0019344/0.51274/+2.8438@2498268.606414
 2500    80211  -0.0088242/0.53141/-3.1848@2813903.850565

rise        shared  true axes  WGS84
  all  1764407  -3.2532e-05/0.030788/+0.2563@1236764.510699  +0.23497/1.2244/+6.5736@994598.312929  +0.87345/1.4875/+7.2038@994598.312929
-2000   176440  +0.00047158/0.049277/+0.24457@1047297.817744  +2.4637/2.8314/+6.5736@994598.312929  +3.1039/3.4039/+7.2038@994598.312929
-1500   176441  +0.00036746/0.040221/+0.2563@1236764.510699  +0.21744/0.93886/+2.7403@1178309.202647  +0.85733/1.2544/+3.3969@1177954.178379
-1000   176441  -0.00014586/0.033991/+0.21336@1467724.574175  -0.27001/0.89293/-2.0362@1397768.565522  +0.36951/0.93017/+2.2111@1361500.532749
 -500   176441  +0.00024592/0.029477/+0.21423@1657191.314568  -0.15976/0.86529/-1.8659@1547518.468974  +0.4793/0.97861/+2.2@1720381.080993
    0   176441  -0.00015763/0.026268/+0.22661@1834670.232978  +0.026255/0.85377/+1.6332@1878507.827335  +0.66482/1.0842/+2.415@1870132.055373
  500   176440  -8.7734e-05/0.024111/-0.1801@1945248.885228  +0.12174/0.86736/+1.7089@2040343.958285  +0.75987/1.1488/+2.5009@2006001.996472
 1000   176441  -0.00031742/0.023369/+0.17497@2112642.21941  +0.11671/0.87147/+1.7242@2223699.931221  +0.75453/1.1489/+2.5024@2121599.506203
 1500   176441  -0.0004453/0.023006/-0.19768@2365675.863525  +0.049699/0.86863/+1.6475@2285036.999136  +0.68726/1.1086/+2.4234@2271157.9888
 2000   176441  -0.0003135/0.022734/-0.17131@2516178.19265  -0.047288/0.87218/-1.6754@2575288.028485  +0.58998/1.054/+2.34@2461644.478703
 2500   176440  +5.7168e-05/0.023342/+0.21213@2813904.202678  -0.16884/0.89012/-1.8271@2813424.090284  +0.46805/0.99376/+2.2494@2651938.466595
```

</details>

<details>
<summary>B608</summary>

```text
position    λ  β  range  joint
  all  1826251  +0.00033474/0.27211/-1.2791@1056995  -1.9306e-05/0.03942/-0.28134@1155202  -3.5766e-05/0.084456/+0.49704@2499856  +0.20326/0.27815/+1.2865@1056995
-2000   182625  +0.00070078/0.57108/-1.2791@1056995  -3.9602e-05/0.045443/-0.28134@1155202  +0.0016898/0.089434/+0.45268@995195  +0.51641/0.57374/+1.2865@1056995
-1500   182625  +0.0028644/0.43845/+1.0704@1236736  -5.8451e-06/0.04121/+0.27437@1319318  +0.00028473/0.085592/-0.47663@1293968  +0.39707/0.44193/+1.0776@1293995
-1000   182625  -0.0034567/0.32615/-1.0064@1403168  -4.9528e-05/0.039877/+0.26143@1471503  -0.00056131/0.08574/-0.47848@1478032  +0.29706/0.33118/+1.0068@1403168
 -500   182625  -0.00041844/0.23156/-0.75966@1593540  -5.2569e-05/0.038554/+0.24637@1718143  -0.0010618/0.084122/-0.44708@1587207  +0.21306/0.23865/+0.76938@1593540
    0   182625  +0.0040985/0.15534/-0.68569@1737073  -3.8129e-05/0.037262/+0.2519@1860599  -0.0010677/0.083341/+0.44323@1830693  +0.14685/0.16565/+0.68689@1737073
  500   182625  -0.00075757/0.10606/-0.5739@2077840  +4.6147e-05/0.037752/+0.2701@1917224  -0.00058917/0.082933/+0.46081@2044406  +0.10648/0.12093/+0.58986@2048990
 1000   182625  -0.00036708/0.083153/+0.5581@2112642  -3.3391e-05/0.037851/+0.23935@2198695  +8.0158e-05/0.082581/+0.39254@2149891  +0.089825/0.10148/+0.56399@2112642
 1500   182625  -0.0039008/0.076407/+0.46101@2402960  +1.0002e-05/0.038121/+0.23987@2281026  +0.00031683/0.081615/+0.46075@2425321  +0.08529/0.095904/+0.48801@2303897
 2000   182625  +0.0017916/0.078066/-0.48418@2504468  +3.341e-05/0.038198/-0.20609@2597327  +0.00033931/0.082571/+0.49704@2499856  +0.086395/0.097503/+0.52397@2504468
 2500   182626  +0.0027926/0.088566/-0.64671@2706443  -6.3555e-05/0.039256/+0.25211@2701482  +0.00021157/0.086338/-0.48671@2804420  +0.094153/0.10732/+0.64755@2706443

phase       API  Moon-only
  all   247371  +0.62284/3.9736/+21.871@995839.816088  -0.00071387/0.53765/+2.4842@1002646.993376
-2000    24737  +2.9076/5.6554/+21.871@995839.816088  -0.0012485/1.1288/+2.4842@1002646.993376
-1500    24737  -3.7105/5.1059/-17.768@1196396.723471  -0.0054908/0.86646/+1.8422@1260781.290831
-1000    24737  +1.0212/4.1077/+15.445@1492072.092156  +0.0066527/0.64457/+1.6651@1403140.181766
 -500    24738  +4.2878/5.4252/+16.78@1672526.037481  +0.00076415/0.45821/-1.2457@1556603.34018
    0    24737  -0.099026/3.4246/-15.204@1892698.690404  -0.0082589/0.30677/+1.1005@1737072.271493
  500    24737  -1.042/3.0755/-14.304@1951132.408904  +0.0013195/0.20843/+0.99993@2077840.326071
 1000    24737  +0.93969/2.9656/+12.02@2193349.438548  +0.00045582/0.16387/-0.91904@2112642.359301
 1500    24737  +0.54082/2.6809/+11.237@2279209.640926  +0.0076821/0.15092/-0.76838@2303897.008898
 2000    24737  +0.1111/2.6486/-12.094@2540038.783315  -0.0035572/0.15249/+0.82144@2504468.654478
 2500    24737  +1.2715/3.0582/+11.937@2689426.496988  -0.0054576/0.17293/+1.0789@2706443.110108

sign        API
  all   802112  -0.00062645/0.49676/+2.2753@1002646.951266
-2000    80211  -0.001283/1.0436/+2.2753@1002646.951266
-1500    80211  -0.0052362/0.80089/+1.7722@1179353.664308
-1000    80211  +0.0062715/0.59547/+1.5818@1403167.51996
 -500    80212  +0.00074318/0.42274/-1.2493@1543377.23811
    0    80211  -0.0074817/0.28278/+1.0219@1737073.478258
  500    80211  +0.0013643/0.19242/+0.87518@2048990.35957
 1000    80211  +0.00065045/0.15028/-0.78904@2112642.776861
 1500    80212  +0.0070872/0.13791/-0.71646@2303896.371979
 2000    80211  -0.0032802/0.14065/+0.77413@2504468.439676
 2500    80211  -0.0051001/0.15992/+0.99687@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  +0.0002097/0.020154/+0.12308@1012301.791133  +0.23521/1.2242/+6.5372@994598.312929  +0.8737/1.4874/+7.1674@994598.312929
-2000   176440  +0.00060053/0.04203/+0.12308@1012301.791133  +2.4639/2.8313/+6.5372@994598.312929  +3.104/3.4039/+7.1674@994598.312929
-1500   176441  +0.00069393/0.03218/+0.11014@1230563.544513  +0.21776/0.93829/+2.7156@1178145.662357  +0.85765/1.2541/+3.368@1177954.178379
-1000   176441  +4.3655e-05/0.023986/+0.075546@1434219.900922  -0.26982/0.89233/-1.9902@1404543.988757  +0.3697/0.92973/+2.2162@1361692.00834
 -500   176441  +0.00022151/0.017288/+0.06636@1576899.521756  -0.15978/0.86492/-1.8694@1540578.474877  +0.47928/0.97825/+2.1669@1720572.568511
    0   176441  +0.0004388/0.011712/-0.056068@1812655.862777  +0.026852/0.85356/+1.5956@1877072.056391  +0.66542/1.0842/+2.3873@1876689.087639
  500   176440  -1.6314e-05/0.0083545/-0.058056@2077840.817534  +0.12181/0.86728/+1.6879@2067365.964123  +0.75994/1.1488/+2.4878@2060425.971232
 1000   176441  -1.1906e-06/0.0067585/+0.051159@2112642.21941  +0.11703/0.87117/+1.6823@2101325.98521  +0.75484/1.1489/+2.4938@2128348.016181
 1500   176441  -0.00025072/0.0063218/+0.049252@2303896.738672  +0.049893/0.86823/+1.6523@2271157.9888  +0.68745/1.1085/+2.4482@2271157.9888
 2000   176441  +0.00011547/0.006469/-0.049713@2608209.820135  -0.046859/0.87189/-1.6374@2616190.076921  +0.59041/1.054/+2.3554@2454868.008889
 2500   176440  +0.0002513/0.0071551/+0.064693@2814289.284135  -0.16864/0.88985/-1.7972@2806485.100063  +0.46825/0.9936/+2.2264@2651938.466595
```

</details>

<details>
<summary>N30</summary>

```text
position    λ  β  range  joint
  all  1826251  -0.0002636/0.10004/-0.78124@1293995  -2.124e-05/0.049381/+0.36756@1319318  -4.0437e-05/0.115/-0.65979@1587208  +0.113/0.12747/+0.81163@1293995
-2000   182625  -0.00060398/0.11176/-0.76684@1092021  -0.00010468/0.056184/-0.32079@1067880  +0.0015367/0.12395/+0.60906@1030246  +0.12619/0.14166/+0.77491@1092021
-1500   182625  -0.0016756/0.10522/-0.78124@1293995  +6.4604e-05/0.051129/+0.36756@1319318  +0.00018889/0.12025/+0.64091@1346903  +0.11862/0.13361/+0.81163@1293995
-1000   182625  -0.0045098/0.1028/-0.74505@1500710  -5.9808e-05/0.050559/+0.33202@1471503  -0.00059002/0.11913/-0.62062@1403172  +0.1158/0.13122/+0.75817@1500710
 -500   182625  +0.00011424/0.10139/-0.72366@1588416  -9.7123e-05/0.049265/+0.34216@1683120  -0.0009534/0.1166/-0.65979@1587208  +0.11435/0.12894/+0.73253@1588416
    0   182625  +0.0055372/0.094243/-0.70601@1812656  +2.0227e-05/0.047456/+0.32497@1860599  -0.00099338/0.11213/-0.56439@1801517  +0.10779/0.12144/+0.70796@1812656
  500   182625  -0.00028173/0.096204/-0.73749@2077841  +1.0013e-05/0.048046/+0.32779@1917224  -0.00069201/0.11148/+0.52997@2004894  +0.10916/0.12301/+0.74675@2077841
 1000   182625  -0.00080561/0.096286/-0.53354@2169873  -4.9047e-05/0.047858/+0.29573@2185524  -5.4493e-06/0.11154/-0.55204@2256967  +0.10931/0.12303/+0.55267@2147222
 1500   182625  -0.0035742/0.094551/+0.57486@2303897  +5.9271e-05/0.047414/+0.33103@2281026  +0.00036282/0.10981/+0.62412@2425321  +0.10787/0.12102/+0.61557@2303897
 2000   182625  +0.0013269/0.095934/-0.63184@2504468  -1.1222e-05/0.04696/+0.27954@2484875  +0.00046088/0.11073/+0.55979@2499091  +0.1084/0.12219/+0.65938@2504468
 2500   182626  +0.0018365/0.10058/-0.7254@2706443  -4.4628e-05/0.048234/+0.35973@2701482  +0.00028064/0.11347/+0.61835@2798097  +0.11254/0.12705/+0.73065@2706443

phase       API  Moon-only
  all   247371  +0.62404/4.0127/+22.842@998733.979513  +0.00054406/0.19845/+1.2805@1092020.893471
-2000    24737  +2.9104/5.7782/+22.842@998733.979513  +0.0015343/0.22384/+1.2805@1092020.893471
-1500    24737  -3.7018/5.1803/-17.18@1259606.928338  +0.0036501/0.21245/+1.2794@1293995.297256
-1000    24737  +1.0231/4.17/+14.844@1492072.092156  +0.0085153/0.20523/+1.2589@1500709.369186
 -500    24738  +4.2862/5.4433/+17.479@1672526.037481  -0.00061751/0.20294/+1.1994@1588415.314719
    0    24737  -0.10155/3.4404/-15.397@1892698.690404  -0.010793/0.18579/+1.1754@1812655.626114
  500    24737  -1.0425/3.0845/-14.013@1951132.408904  +0.00079182/0.18972/+1.2458@2077840.326071
 1000    24737  +0.94061/2.9688/+12.169@2193349.438548  +0.0014814/0.18942/+0.93361@2169872.388381
 1500    24737  +0.54034/2.6876/+11.092@2279209.640926  +0.007197/0.18631/-0.96892@2303897.008898
 2000    24737  +0.11196/2.6508/-11.868@2540038.783315  -0.0026967/0.18834/+1.0799@2504468.654478
 2500    24737  +1.2734/3.0597/+12.131@2689426.496988  -0.0036217/0.19673/+1.2166@2706443.110108

sign        API
  all   802112  +0.00046354/0.18043/+1.2198@1293995.068534
-2000    80211  +0.0010887/0.20232/+1.1206@1092020.341035
-1500    80211  +0.003032/0.19002/+1.2198@1293995.068534
-1000    80211  +0.0081964/0.18484/+1.1635@1500710.009937
 -500    80212  -0.00022593/0.18275/+1.1029@1581830.13459
    0    80211  -0.010103/0.1698/+1.0793@1812656.324845
  500    80211  +0.00049667/0.17339/+1.0472@2077839.803197
 1000    80211  +0.0014502/0.1736/+0.87725@2169872.458337
 1500    80212  +0.0064921/0.17059/-0.87025@2303896.371979
 2000    80211  -0.0024339/0.17275/+1.0133@2504468.439676
 2500    80211  -0.0033581/0.18155/+1.1296@2706443.203955

rise        shared  true axes  WGS84
  all  1764407  -6.5158e-06/0.0082977/+0.66155@2448725.057468  +0.23499/1.224/+6.5723@994598.312929  +0.87348/1.4869/+7.2025@994598.312929
-2000   176440  -8.0153e-05/0.0093159/-0.066757@1092021.231673  +2.4632/2.8305/+6.5723@994598.312929  +3.1033/3.4028/+7.2025@994598.312929
-1500   176441  -4.9622e-05/0.0086755/+0.070175@1230563.544513  +0.21702/0.9381/+2.7303@1178337.145783  +0.85691/1.253/+3.3889@1177954.178379
-1000   176441  -0.00033878/0.008469/-0.064865@1489798.020967  -0.2702/0.89246/-1.9746@1411483.982161  +0.36932/0.92903/+2.2392@1361692.00834
 -500   176441  +6.2348e-05/0.0084094/-0.066757@1651241.965127  -0.15994/0.86502/-1.8549@1540578.474877  +0.47912/0.97786/+2.1577@1674331.858869
    0   176441  +0.00040706/0.0078198/-0.063263@1812655.862777  +0.02682/0.85364/+1.591@1890594.988972  +0.66539/1.0841/+2.3855@1870132.055373
  500   176440  -4.7726e-05/0.0079861/-0.072342@2077840.817534  +0.12178/0.86726/+1.6798@2046900.992143  +0.75991/1.1487/+2.4825@2006001.996472
 1000   176441  -5.2837e-05/0.0080023/-0.054695@2181581.825886  +0.11697/0.87119/+1.6797@2114849.948672  +0.75479/1.1489/+2.4942@2128348.016181
 1500   176441  -0.00022663/0.0080496/+0.66155@2448725.057468  +0.049917/0.86826/+1.7734@2448725.057468  +0.68747/1.1085/+2.4412@2271157.9888
 2000   176441  +9.1261e-05/0.0079533/-0.060354@2608209.820135  -0.046884/0.8719/-1.6363@2629713.0303  +0.59038/1.054/+2.3542@2454868.008889
 2500   176440  +0.00016992/0.0081859/+0.066631@2813904.202678  -0.16872/0.88987/-1.7986@2806485.100063  +0.46817/0.99351/+2.2299@2658686.980271
```

</details>
