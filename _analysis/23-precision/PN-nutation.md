# PN · How many nutation terms should the core use?

2026-12-17 · Same-epoch comparison with IAU 2000B · All tests used copies

**Use all 77 terms, with one Earth tilt evaluation per body.** This removes the core’s truncation error and uses the same model as astro and planets. Among the shared-table builds that evaluate tilt once, the 77-term core-only WASM is just 3 bytes larger than the smallest. Reusing the tilt is what makes the speed acceptable.

- With one evaluation, native Sun and Moon calls took **1.71× and 1.67×** the current runtime. Phase searches took 1.70× and rise/set scans about 1.59×. Core-only WASM grew **2,874 B (7.1%)**.
- A direct substitution that leaves two evaluations in each position costs **2.71× and 2.55×** for the Sun and Moon. That exceeds the study’s approximate 2× total limit.
- This recommendation assumes the other precision changes fit the remaining budget. At this run’s speeds, about 94 ns for the Sun and 119 ns for the Moon remain before doubling. If the combined build exceeds the limit, **30 terms** is my fallback. At 1.28× and 1.26×, it keeps every tested 15° solar event within 0.30 s of the full model and removes the slow bias visible through 20 terms.

## What this means

The benefit is mainly in solar events and consistency between modules. With today’s five terms the March equinox of year 47 came out **6.52 s early** relative to the same calculation with 77. Over all seasons the difference was 2.04 s RMS. For lunar phases it was only **0.26 milliseconds** RMS. At 45°N the refined rise/set shifts were about 5–6 ms RMS. At 70°N a grazing moonrise moved by 2.19 s. Changing the term count alone cannot fix other errors in the ephemerides, time scale or horizon model.

## Which reference and which terms?

All signed differences below are **N minus 77**. A negative event difference means earlier. RMS includes the mean. “Worst” selects the largest absolute difference and retains its sign where shown. Zero at 77 means zero *additional truncation*.

The [IERS Conventions, chapter 5, §5.6.1, p. 19](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf#page=19) put **IAU 2000B within about 1 milliarcsecond (mas) of IAU 2000A** for celestial pole motion in **1995–2050**. [IAU SOFA, `iauNut00b`, notes 4 and 7](https://www.iausofa.org/2023-10-11c) gives 1.001 mas maximum for that interval excluding free core nutation, and describes roughly 1 mas performance over 1900–2100. The pole metric combines the two angles, with longitude projected by approximately sin ε. The literature gives no such guarantee for either individual component or for the ancient and future dates in this sweep. I used 2000B as the requested numerical target throughout.

**Where the core differs.** `Nutation2000B` (`21337aa:src/math/nutation.cpp:38`) spells out five harmonics and both planetary offsets. `EarthTiltAt` (`21337aa:src/math/nutation.cpp:81`) calls it. `mdcNutation` (`21337aa:src/astro/mdc_astro.cpp:177`) instead calls `Nutation2000BFull` (`21337aa:src/math/nutation2000b.cpp:117`). The latter lives in **math**, with 77 rows extracted from USNO NOVAS C 3.1. `MDC_CORE_SRCS` (`21337aa:tests/sources.sh:25–28`) already includes its translation unit. The core can call it without linking astro.

**Ranking.** I ranked by the larger of each row’s longitude and obliquity harmonic amplitudes at J2000, before secular rates. This is `hypot(ψ_sin, ψ_cos)` in all 77 rows. Both angles use the same fixed subset, each with its rates, quadrature coefficients, linear Delaunay arguments and the common −0.135/+0.388 mas offsets. Source order differs from amplitude order. One-based source rows through 40 are

```text
1 2 3 4 5 7 6 8 9 10 13 11 12 19 14 16 15 17 22 18
20 21 23 26 24 27 31 25 35 30 29 28 32 33 37 34 36 38 48 40
```

### Angular error over −2000 through +3000

Each cell gives **signed mean / RMS / signed worst and TT date**, in mas (1,000 mas = 1″).

| N | Δψ (mas) | Δε (mas) |
| --- | --- | --- |
| 5 | -0.935 / 76.28 / -270.8 on 0763-09-23 | -0.831 / 26.01 / +95.88 on -1879-08-08 |
| 8 | -0.936 / 33.68 / -131.7 on -1028-10-22 | -0.831 / 14.14 / +52.62 on -1379-08-18 |
| 10 | -0.936 / 20.79 / -84.09 on -0506-10-15 | -0.831 / 8.065 / +32.43 on -1954-08-10 |
| 13 | -0.936 / 12.38 / +49.28 on 2621-02-23 | -0.831 / 5.183 / +20.32 on -1943-05-15 |
| 16 | -0.936 / 9.818 / +37.79 on 2692-02-20 | -0.831 / 4.246 / +16.6 on -1704-11-23 |
| 20 | -0.936 / 6.749 / -28.5 on -0993-09-27 | -0.831 / 2.591 / -10.53 on 1335-11-14 |
| 30 | +8.69e-05 / 3.002 / -13.19 on 2176-11-19 | +5.22e-05 / 1.342 / -4.407 on -1106-09-09 |
| 40 | +5.72e-05 / 1.637 / -6.852 on 2308-11-02 | +6.52e-05 / 0.692 / -2.494 on 2401-03-14 |
| 77 | 0 / 0 / 0 | 0 / 0 / 0 |

- **14,612,624 TT instants**, every 3 h from −2000-01-01 00 through 3000-12-31 21, proleptic Gregorian with year zero. The series can be evaluated outside this interval. This is the entire requested calendar span, including all of +3000. No ΔT enters.
- I summed the negative omitted terms and checked each N daily by direct subtraction against SOFA. At **every** 3 h epoch I also ran the original SOFA C routine with the two-part date (2451545.0, TT days since J2000). The 77-term implementation agreed within 1.07 × 10⁻¹⁴″ in Δψ and 5.33 × 10⁻¹⁵″ in Δε. The original unrolled five and the five-row evaluator agreed to the same respective tolerances on the daily grid.
- Means and RMS use the uniform grid. For **only these two angular maxima**, I also searched between samples. If the omitted sum has second derivative bounded by M, linear interpolation on h days can miss by at most Mh²/8. I summed per-term bounds in arcseconds per day squared, using `(|a| + 41|b| + |c|)ω² + 2|bω|/36525` for amplitudes `a + bT`, quadrature `c`, angular frequency ω in rad/day and |T| < 41 centuries. I bisected any interval that could improve the absolute peak by over 10⁻¹⁰″. This tolerance controls interpolation, subject to floating-point rounding. Dates are given to the day.
- The five-term longitude result **0.07628″ RMS, 0.27077″ worst** reproduces the earlier rounded 0.08″ / 0.27″. The mean shifts abruptly between 20 and 30 because row 21 (rank 22) has argument `2(F − D + Ω − l′)` with a period of about 10,468 years in this model. Its 3.2481 mas longitude and −1.3870 mas obliquity coefficients do not average away over the study.

## Effect on positions and times

The following cells give **RMS / absolute worst**. Times come from actual searches. The GAST column is a separate sensitivity test. Daily maxima are sampled, while the event columns cover every occurrence of the specified targets within the API domain.

| N | Sun λ (mas) | 15° crossings (s) | Seasons (s) | Elongation (µas) | Quarter times (ms) | GAST if shortened (ms) |
| --- | --- | --- | --- | --- | --- | --- |
| 5 | 76.28 / 270.4 | 1.857 / 6.516 | 2.038 / 6.516 | 134.9 / 459.9 | 0.2643 / 0.8087 | 4.592 / 16.42 |
| 8 | 33.68 / 131.5 | 0.8199 / 3.088 | 0.8232 / 2.668 | 92.43 / 249.5 | 0.1821 / 0.4578 | 2.028 / 8 |
| 10 | 20.79 / 83.87 | 0.5061 / 1.988 | 0.5106 / 1.762 | 37.29 / 138.2 | 0.07558 / 0.2747 | 1.252 / 5.112 |
| 13 | 12.39 / 48.87 | 0.3014 / 1.161 | 0.3081 / 1.104 | 33.03 / 131.8 | 0.06851 / 0.2747 | 0.7457 / 2.986 |
| 16 | 9.818 / 37.65 | 0.2391 / 0.854 | 0.2469 / 0.8062 | 26.11 / 92.23 | 0.05262 / 0.2136 | 0.591 / 2.303 |
| 20 | 6.749 / 28.07 | 0.1643 / 0.6626 | 0.1751 / 0.6626 | 21.15 / 76.23 | 0.04318 / 0.1831 | 0.406 / 1.684 |
| 30 | 3.002 / 13.07 | 0.07308 / 0.2975 | 0.07235 / 0.2564 | 7.152 / 32.11 | 0.01681 / 0.09155 | 0.1807 / 0.7993 |
| 40 | 1.637 / 6.85 | 0.03983 / 0.1547 | 0.04037 / 0.1471 | 4.937 / 21.89 | 0.01264 / 0.09155 | 0.09859 / 0.4189 |
| 77 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

**Sun and Moon.** In the frame rotation (`21337aa:src/math/frames.cpp:87–94`), rotating back by true obliquity undoes the final obliquity rotation. In ecliptic coordinates the remaining nutation is just **+Δψ** in longitude. Δε cancels and latitude and distance stay unchanged. I ran `mdcSunEcliptic` and `mdcMoonEcliptic` at all 1,826,250 supported UT midnights. The two longitude shifts each tracked the negative sum of the omitted terms at the body’s own TT within 4.6 × 10⁻¹⁰″. Moon RMS agrees with the Sun to the precision shown. See the era tables for separate peaks.

**Solar events.** For a target longitude the first-order time shift is −δλ divided by the Sun’s angular rate, roughly −24 s per positive arcsecond. I reran `mdcNextSunLongitude` (`21337aa:src/astro/mdc_astro.cpp:271`) for all 24 targets spaced 15° apart, including the four seasons. The 120,003 crossings and their 20,001 seasonal subset reflect the actual rate and seasonal sampling. Among the tested counts, 16 is the first below 1 s worst on both sets. This says nothing about total seasonal accuracy against observations.

**Phases.** `ElongationAt` (`21337aa:src/core.cpp:183`) subtracts the solar longitude from the lunar one. With both bodies evaluated at the same TT, the change in the difference stayed below 4.1 × 10⁻¹⁰″ on all 1,826,578 daily TT comparisons per N. The public path is slightly different. The Moon (`21337aa:src/moon/moonpos.cpp:28`) uses TT(UT), while the apparent Sun (`21337aa:src/sun/solar_series.cpp:425`) evaluates the whole frame at TT(UT − 499.005 s). Thus the surviving term is `δψ(tMoon) − δψ(tSun)`. That expression reproduced the measured residual within 7.5 × 10⁻¹⁰″. The same longitude difference enters illumination.

I matched all 247,371 returns of `mdcNextPhaseAfter` (`21337aa:src/mdc.cpp:161–165`, `21337aa:src/core.cpp:464`) by kind, covering new, first quarter, full and last quarter. All four kinds stayed in sequence. Two additional Newton steps on `mdcElongation` with a ±60 s rate check gave 0.264 ms RMS and 0.778 ms worst at five terms, close to the API result. Near the oldest dates one representable engine-time step is about 15 µs, relevant at the smallest differences.

**Sidereal time.** A core-only change leaves all four sidereal clocks unchanged. `mdcGmst` and `mdcLmst` give mean time. `mdcGast` and `mdcLast` already use full B. If apparent time used N too, the leading equation-of-the-equinoxes change would be `δψ cos ε` in arcseconds, or that value divided by 15 in sidereal seconds. I measured the full change daily at 00 TT using `EquationOfOrigins` (`21337aa:src/astro/sidereal.cpp:189`) with both component pairs. Greenwich apparent sidereal time equals the Earth rotation angle minus the equation of the origins (EO). At fixed Earth rotation and mean sidereal time, the change in the equation of the equinoxes is therefore `EO₇₇ − EO_N`. This retains the matrix geometry at distant epochs. The table’s last column is in **milliseconds of sidereal time**.

### Rise and set

I ran `mdcSunRiseSet` and `mdcMoonRiseSet` (`21337aa:src/mdc.cpp:140–152`) in all **1,826,249 complete UT days** at longitude 0°, latitudes 45°N and 70°N. The sites represent ordinary and shallow crossings. For each N the scans returned exactly the same event presence by day, body and direction as 77. I paired rise with rise and set with set, excluded mutual absences, and pooled the individual events. These two sites do not bound all locations. Close enough to tangency a small change can create or remove a crossing.

The horizontal path (`21337aa:src/core.cpp:267–283`) uses mean obliquity and mean sidereal time (`21337aa:src/math/transform.cpp:27–59`). It therefore sees the ecliptic longitude shift, with **no** additional GAST change or direct Δε term. In a true-of-date horizontal system part of the change in right ascension would cancel against the change in apparent sidereal time. In either system the local sensitivity is `δt ≈ −δh / (dh/dt)`. Shallow crossings amplify small altitude shifts.

**Change of the underlying crossing**, RMS / absolute worst in milliseconds. Starting from each returned event I refined the same limb-height zero with the public horizontal functions, the core’s refraction, semidiameter and lunar parallax conventions, and a ±1 s slope. I applied up to three Newton corrections, stopping after a correction smaller than 0.1 ms.

| N | Sun 45° | Moon 45° | Sun 70° | Moon 70° |
| --- | --- | --- | --- | --- |
| 5 | 5.312 / 23.79 | 5.624 / 23.16 | 10.81 / 643.4 | 10.76 / 2194 |
| 8 | 2.342 / 11.69 | 2.472 / 11.78 | 4.806 / 281 | 4.396 / 702.3 |
| 10 | 1.44 / 7.416 | 1.536 / 7.248 | 2.975 / 230.6 | 2.734 / 443.8 |
| 13 | 0.8666 / 4.341 | 0.9115 / 4.501 | 1.768 / 203.7 | 1.638 / 299 |
| 16 | 0.6874 / 3.338 | 0.7223 / 3.311 | 1.391 / 104.6 | 1.325 / 151 |
| 20 | 0.4735 / 2.502 | 0.4951 / 2.579 | 0.9452 / 88.29 | 0.9433 / 96.37 |
| 30 | 0.2107 / 1.157 | 0.2204 / 1.114 | 0.4366 / 40.22 | 0.4233 / 97.19 |
| 40 | 0.1146 / 0.6056 | 0.1201 / 0.6065 | 0.235 / 12.6 | 0.2382 / 54.4 |
| 77 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

**Change in the time returned to callers**, RMS / absolute worst in milliseconds. This includes the solver’s stopping rule.

| N | Sun 45° | Moon 45° | Sun 70° | Moon 70° |
| --- | --- | --- | --- | --- |
| 5 | 5.354 / 904 | 5.624 / 23.16 | 10.81 / 643.4 | 10.76 / 2192 |
| 8 | 2.394 / 773.6 | 2.472 / 11.78 | 4.806 / 281 | 4.396 / 702.2 |
| 10 | 1.468 / 548.8 | 1.567 / 587.5 | 2.975 / 230.6 | 2.734 / 443.8 |
| 13 | 0.9127 / 547.3 | 0.9115 / 4.826 | 1.768 / 203.7 | 1.638 / 299 |
| 16 | 0.7444 / 546.2 | 0.7223 / 3.296 | 1.391 / 104.6 | 1.325 / 151.1 |
| 20 | 0.5534 / 547.4 | 0.7059 / 945.2 | 0.9452 / 88.31 | 0.9433 / 96.34 |
| 30 | 0.461 / 560.1 | 0.361 / 537.1 | 0.4366 / 40.22 | 0.4233 / 97.22 |
| 40 | 0.3088 / 548 | 0.1201 / 0.6104 | 0.6626 / 956 | 0.2382 / 54.44 |
| 77 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |

Some peaks in the second table come from `RefineCrossing` (`21337aa:src/core.cpp:329`). It stops at a 2 s bracket and falls back to the midpoint if its last secant estimate is at an endpoint. For sunrise at 45°N on 2020-08-24, a trace showed the 77-term estimate equalled the left endpoint of a 1.096002 s bracket. The 40-term estimate was interior. The answers differed by −0.547981 s, though the refined difference was about +0.000020 s. In contrast, the five-term Moon rise on −1115-12-27 at 70°N moved by about −2.19 s even after refinement.

## Cost and sharing

All times are **ns per call** on this arm64 Mac, Apple clang 21.0.0, C++17 `-O2`. “Pair” is just the TT-to-(Δψ, Δε) kernel. Sun, Moon, phase and R/S are `mdcSunEcliptic`, `mdcMoonEcliptic`, `mdcNextPhaseAfter` and the two public rise/set scans. The last three columns are **bytes**. Numeric rows use one evaluation and the shared table. `stock` is today’s two calls to the unrolled five, `once` reuses that five-term tilt, and `twice77` is the direct substitution.

| Build | Pair | Sun | Moon | Phase | Sun R/S | Moon R/S | `__text` | `__const` | WASM |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| stock | 46 | 323 | 361 | 3334 | 8101 | 8839 | 26484 | 9416 | 40622 |
| once | 45 | 286 | 325 | 3014 | 7458 | 8243 | 26548 | 9416 | 40631 |
| twice77 | 315 | 874 | 921 | 8546 | 18188 | 18926 | 25780 | 9176 | 43487 |
| 5 | 82 | 329 | 369 | 3412 | 8228 | 9062 | 26372 | 9184 | 43493 |
| 8 | 91 | 334 | 379 | 3480 | 8370 | 9231 | 26372 | 9184 | 43493 |
| 10 | 99 | 347 | 388 | 3544 | 8500 | 9329 | 26372 | 9188 | 43501 |
| 13 | 107 | 352 | 401 | 3642 | 8671 | 9544 | 26372 | 9192 | 43505 |
| 16 | 114 | 354 | 406 | 3744 | 9199 | 10415 | 26372 | 9192 | 43502 |
| 20 | 128 | 371 | 415 | 3835 | 9100 | 9943 | 26372 | 9196 | 43509 |
| 30 | 157 | 413 | 456 | 4215 | 9722 | 10532 | 26372 | 9208 | 43518 |
| 40 | 188 | 484 | 542 | 4742 | 10630 | 11186 | 26372 | 9216 | 43529 |
| 77 | 308 | 552 | 603 | 5676 | 12919 | 14042 | 25844 | 9176 | 43496 |

**Why the speed difference.** The Sun (`21337aa:src/sun/solar_series.cpp:409–413`) and the Moon (`21337aa:src/moon/lunar_series.cpp:517–522`) both call `Nutate(eqm, tt, …)` and `EarthTiltAt(tt)`. `Nutate` (`21337aa:src/math/frames.cpp:152–155`) goes through `NutationRot(tt, …)`, which calls `EarthTiltAt(tt)` again. The copy computes `tilt` once and uses the existing `Rotate(NutationRot(tilt, …), eqm)` overload plus `tilt.tobl`. For 77, `EarthTiltAt` then calls the unchanged full evaluator. No global cache or API change is needed.

**What links.** The current five terms are literals. Each shared row (`21337aa:src/math/nutation2000b.cpp:16–30`) is 32 B including padding (six 32-bit coefficients and five signed bytes). Independent prefix tables would contain **160, 256, 320, 416, 512, 640, 960, 1,280 or 2,464 B** in N order, before evaluator code. The measured shorter builds instead use an N-byte index list into the single 2,464 B array, keeping the full evaluator’s row order intact. Even five indexed terms retain that whole array in a core-only link. At 77 there is no index list and no second evaluator.

- The study’s `-Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared` dylib and `size -m` count `__TEXT,__text` and `__TEXT,__const`. Exported C++ symbols keep the full evaluator even in today’s dylib. Replacing the unrolled five with the shared full implementation and reusing tilt therefore **saves 640 B of text and 240 B of constants** versus this run’s baseline. The compiler differs from the older baseline in `docs/performance.md`.
- Core-only clients that strip unused functions lose today’s ability to discard the full model. Using the WASM split test’s flags (`21337aa:tests/check_wasm_split.sh:28–30`), Emscripten 6.0.3 `-Oz`, the file grew from **40,622 to 43,496 B**. For both builds the core-only exports were byte-identical with just core sources and with all module sources linked. There is no dependency on the astro API. In Node v24.13.0, Sun/Moon calls including one longitude read went from 836/1,593 to 1,207/1,954 ns (1.44×/1.23×).
- Timings follow the project harness (`21337aa:tests/bench/bench.cpp:54`). Warm up with 2,000 calls, take the best of seven batches of 20,000 varying times, and consume results. The native table gives the median of three such passes, reversing build order in the middle pass. The WASM check used one pass. R/S timing uses the harness’s Minsk coordinates. Treat small differences as measurement noise.

## Coverage, provenance and reproduction

- The TT experiment uses the full requested calendar interval. The event and daily public experiments use the full accepted engine-time domain (`21337aa:src/math/utils.h:34–35`), −40 to +10 Julian centuries from 2000-01-01 11:58:56 UT. This is **−2001-12-02 11:58:56 to 3000-01-08 11:58:56 UT**. It starts 29½ days earlier and excludes most of calendar +3000. Both sides use identical UT input, modelled ΔT and solar light time. Physical ΔT uncertainty is outside these paired differences. All reported dates are proleptic Gregorian with astronomical years.
- [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), `sofa_c-20231011.tar.gz`, 3,055,571 B, SHA-256 `d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2` per the cached source record. I reused the 2026-12-03 capture, 19,250 B, SHA-256 `fa4714ec0018a324d4ca760b292baf95a3152344f079b71a6be9195c3e7b01fd`. Removing only its provenance line gives `nut00b.c`, 19,043 B, SHA-256 `d48fa9f8e50725b70398c9f29194285d2bd451e10c13cdafe57dd25816911d9c`. The probe supplies the math header and required SOFA constants. Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical Union Standards of Fundamental Astronomy.
- [IERS chapter 5](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf#page=19), checked 2026-12-17. Local text extraction dated 2026-12-03, 114,786 B, SHA-256 `a53c9f8907c3c854d0c9b4b02ea0207b007f1efbb80ed03468f9c58d658f8d35`. This hash covers the text file.
- Library copy from local `21337aac4d523573d39427ce4d64e463f5de81be` on 2026-12-17. The 57 `src/` files total 6,022,601 B. SHA-256 of the sorted per-file `sources.sha256` manifest is `ebcda28a70deefe33334fef01b3f11282a771ae574351f6424cc124d75e084f8`. The [probe](../23-probes/PN/) creates all copies and raw results in `$TMPDIR/p23/PN/`, where `$TMPDIR` is the scratch directory. No library file was changed.

Run from the repository root with `SOFA_ZIP` naming the long-name SOFA ZIP (3,686,708 B, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`), from which `run.py` takes `nut00b.c` unchanged. The first command runs all measurements. The next three repeat timing and assemble the tables in the scratch `results/` folder. The last command prints the illustrative solver trace.

```sh
python3 _analysis/23-probes/PN/run.py
python3 _analysis/23-probes/PN/retime.py
node _analysis/23-probes/PN/web.cjs
python3 _analysis/23-probes/PN/tables.py
python3 _analysis/23-probes/PN/run.py trace
```

## Results by era

A covers years before −1000, B −1000…−1, C 0000…0999, D 1000…1899, E 1900…2099 and F 2100 onward, clipped to the coverage above. The table gives **sample counts per N**. Multiply TT days by eight for each nutation component. Use TT days for GAST and UT epochs for Sun, Moon and elongation. Rise/set counts are matched events, pooled across directions. The generated `summary.csv` also separates rise from set.

Each entry below gives **signed mean / RMS / signed worst and date**. Nutation and GAST dates are TT. Other dates are UT, assigned by the reference event or daily sample. R and S identify rise and set. At N = 77 every difference is zero for every era and there is no distinct worst date.

| Era | TT days | UT epochs | 15° | Seasons | Quarters | Sun 45° | Moon 45° | Sun 70° | Moon 70° |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| A | 365,243 | 365,272 | 24,002 | 4,001 | 49,477 | 730,544 | 705,805 | 468,871 | 486,990 |
| B | 365,242 | 365,242 | 24,000 | 4,000 | 49,473 | 730,484 | 705,747 | 472,136 | 490,412 |
| C | 365,243 | 365,243 | 24,000 | 4,000 | 49,474 | 730,486 | 705,750 | 475,852 | 494,953 |
| D | 328,718 | 328,718 | 21,600 | 3,600 | 44,525 | 657,436 | 635,173 | 431,712 | 447,037 |
| E | 73,049 | 73,049 | 4,800 | 800 | 9,895 | 146,098 | 141,151 | 96,398 | 100,389 |
| F | 329,083 | 328,726 | 21,601 | 3,600 | 44,527 | 657,450 | 635,186 | 435,884 | 450,701 |
| All | 1,826,578 | 1,826,250 | 120,003 | 20,001 | 247,371 | 3,652,498 | 3,528,812 | 2,380,853 | 2,470,482 |

<details>
<summary>Nutation and apparent sidereal time</summary>

| Era | N | Δψ (mas) | Δε (mas) | GAST if shortened (ms) |
| --- | --- | --- | --- | --- |
| A | 5 | -3.19 / 77.03 / +263.2 on -1068-03-10 | +0.105 / 26.75 / +95.88 on -1879-08-08 | -0.187 / 4.532 / -15.41 on -1042-09-15 |
| A | 8 | -3.19 / 33.96 / -131.7 on -1028-10-22 | +0.105 / 14.4 / +52.62 on -1379-08-18 | -0.187 / 1.998 / -7.738 on -1028-10-22 |
| A | 10 | -3.19 / 20.74 / -83.06 on -1046-10-11 | +0.106 / 8.041 / +32.43 on -1954-08-10 | -0.187 / 1.22 / -4.855 on -1046-10-12 |
| A | 13 | -3.19 / 12.48 / -47.82 on -1214-10-08 | +0.106 / 5.122 / +20.32 on -1943-05-15 | -0.187 / 0.7341 / -2.761 on -1568-10-18 |
| A | 16 | -3.19 / 9.991 / -37.3 on -1117-10-14 | +0.106 / 4.164 / +16.6 on -1704-11-23 | -0.187 / 0.5875 / -2.139 on -1099-10-26 |
| A | 20 | -3.19 / 7.112 / -27.91 on -1011-09-15 | +0.107 / 2.464 / +9.747 on -1960-05-23 | -0.187 / 0.4177 / -1.624 on -1011-09-16 |
| A | 30 | +0.000365 / 2.918 / +12.8 on -1291-01-19 | +0.000607 / 1.386 / -4.407 on -1106-09-09 | +2.42e-05 / 0.1711 / +0.7533 on -1291-01-19 |
| A | 40 | +0.000657 / 1.615 / +6.715 on -1069-01-26 | +0.000438 / 0.6918 / +2.486 on -1760-06-19 | +4.11e-05 / 0.09502 / +0.388 on -1069-01-27 |
| B | 5 | -2.78 / 76.65 / +267.4 on -0046-03-14 | -0.682 / 26.37 / +93.62 on -0782-08-08 | -0.167 / 4.567 / +16.04 on -0046-03-15 |
| B | 8 | -2.78 / 33.82 / -131.6 on -0860-10-26 | -0.681 / 14.27 / +51.83 on -0764-08-18 | -0.167 / 2.016 / -7.772 on -0338-10-19 |
| B | 10 | -2.78 / 20.78 / -84.09 on -0506-10-15 | -0.681 / 8.047 / +31.95 on -0764-08-17 | -0.167 / 1.238 / -4.942 on -0338-10-19 |
| B | 13 | -2.78 / 12.44 / -48.33 on -0117-10-08 | -0.681 / 5.145 / +19.65 on -0764-08-17 | -0.167 / 0.7418 / -2.822 on -0117-10-08 |
| B | 16 | -2.78 / 9.918 / -36.91 on -0577-10-19 | -0.68 / 4.198 / +15.61 on -0596-08-21 | -0.167 / 0.5913 / -2.156 on -0577-10-19 |
| B | 20 | -2.77 / 6.951 / -28.5 on -0993-09-27 | -0.681 / 2.516 / -10.14 on -0300-01-16 | -0.167 / 0.4146 / -1.684 on -0825-10-01 |
| B | 30 | -0.000233 / 2.982 / +13.03 on -0751-01-21 | -0.000118 / 1.349 / -4.39 on -0566-09-13 | -1.44e-05 / 0.1775 / +0.7646 on -0751-01-22 |
| B | 40 | +0.000109 / 1.626 / +6.818 on -0901-01-29 | +3.64e-05 / 0.6922 / +2.444 on -0256-08-10 | +6.17e-06 / 0.0969 / +0.402 on -0901-01-30 |
| C | 5 | -1.39 / 76.22 / -270.8 on 0763-09-23 | -1.23 / 26.01 / +90.02 on 0001-08-12 | -0.0844 / 4.608 / -16.41 on 0838-09-19 |
| C | 8 | -1.39 / 33.62 / -130.4 on 0759-10-20 | -1.23 / 14.15 / -48.34 on 0831-12-30 | -0.0844 / 2.033 / -7.875 on 0591-10-16 |
| C | 10 | -1.39 / 20.71 / -83.19 on 0184-10-11 | -1.23 / 8.095 / +30.02 on 0948-08-18 | -0.0844 / 1.252 / -5.008 on 0759-10-20 |
| C | 13 | -1.39 / 12.27 / -48.4 on 0591-10-15 | -1.23 / 5.231 / +18.21 on 0048-06-05 | -0.0844 / 0.7417 / -2.885 on 0423-10-12 |
| C | 16 | -1.39 / 9.672 / -37.3 on 0520-10-18 | -1.23 / 4.302 / -15.95 on 0611-01-03 | -0.0844 / 0.5849 / -2.201 on 0688-10-22 |
| C | 20 | -1.39 / 6.536 / -27.03 on 0812-10-03 | -1.23 / 2.682 / -10.39 on 0240-01-21 | -0.0845 / 0.3953 / -1.63 on 0980-10-07 |
| C | 30 | +0.000258 / 3.029 / +12.93 on 0886-01-25 | -0.00053 / 1.323 / +4.28 on 0924-05-21 | +1.46e-05 / 0.1831 / +0.7794 on 0514-01-26 |
| C | 40 | -0.000147 / 1.636 / +6.647 on 0922-02-17 | -0.00044 / 0.6918 / -2.471 on 0811-09-26 | -9.3e-06 / 0.09893 / +0.4035 on 0922-02-17 |
| D | 5 | +0.394 / 75.93 / +270.1 on 1834-03-18 | -1.36 / 25.67 / +87.28 on 1574-04-24 | +0.024 / 4.634 / +16.41 on 1759-03-22 |
| D | 8 | +0.394 / 33.52 / +128.8 on 1763-02-22 | -1.36 / 14.04 / -48.35 on 1185-12-20 | +0.024 / 2.046 / +7.831 on 1763-02-23 |
| D | 10 | +0.394 / 20.75 / +83.42 on 1391-02-22 | -1.36 / 8.105 / +30.35 on 1649-04-21 | +0.024 / 1.266 / +5.085 on 1391-02-23 |
| D | 13 | +0.392 / 12.25 / +47.19 on 1002-03-02 | -1.36 / 5.251 / +18.14 on 1817-04-25 | +0.0239 / 0.7475 / +2.86 on 1002-03-03 |
| D | 16 | +0.392 / 9.617 / +36.41 on 1834-02-20 | -1.36 / 4.333 / -15.93 on 1893-11-28 | +0.0239 / 0.5869 / +2.205 on 1462-02-20 |
| D | 20 | +0.389 / 6.396 / +27.57 on 1878-03-13 | -1.36 / 2.727 / -10.53 on 1335-11-14 | +0.0237 / 0.3903 / +1.634 on 1878-03-14 |
| D | 30 | +0.000671 / 3.048 / -13.06 on 1618-11-05 | +0.000509 / 1.316 / +4.343 on 1655-07-09 | +4.14e-05 / 0.186 / -0.7923 on 1804-11-20 |
| D | 40 | +0.000271 / 1.647 / -6.835 on 1768-10-28 | +0.000398 / 0.692 / -2.447 on 1861-03-10 | +1.66e-05 / 0.1005 / -0.4117 on 1768-10-28 |
| E | 5 | +1.41 / 75.68 / +269.6 on 2002-03-21 | -1.25 / 25.44 / +85.81 on 2021-04-21 | +0.0861 / 4.629 / +16.42 on 2002-03-22 |
| E | 8 | +1.41 / 33.45 / +130.7 on 1931-02-27 | -1.25 / 13.92 / -47.86 on 2008-12-08 | +0.086 / 2.046 / +7.993 on 1931-02-27 |
| E | 10 | +1.41 / 20.83 / +83.77 on 1931-02-27 | -1.25 / 8.066 / +29.73 on 2096-04-17 | +0.086 / 1.274 / +5.112 on 2099-03-02 |
| E | 13 | +1.41 / 12.34 / +48.38 on 2099-03-01 | -1.25 / 5.213 / +17.95 on 1910-05-03 | +0.0865 / 0.755 / +2.957 on 2099-03-02 |
| E | 16 | +1.41 / 9.719 / +37.55 on 2002-02-23 | -1.25 / 4.295 / -15.91 on 2061-12-02 | +0.0864 / 0.5944 / +2.278 on 2002-02-24 |
| E | 20 | +1.41 / 6.506 / +26.89 on 2046-03-16 | -1.25 / 2.663 / -10.23 on 2045-01-27 | +0.0864 / 0.3979 / +1.629 on 2046-03-17 |
| E | 30 | -0.00553 / 3.045 / -13.01 on 2008-11-15 | -0.00106 / 1.32 / +4.245 on 2003-05-11 | -0.000339 / 0.1863 / -0.7955 on 2008-11-16 |
| E | 40 | -0.000797 / 1.654 / -6.72 on 1936-11-01 | -0.00101 / 0.6917 / -2.412 on 2047-03-24 | -4.93e-05 / 0.1011 / -0.397 on 1954-11-13 |
| F | 5 | +2.26 / 75.57 / +267.8 on 2374-03-22 | -0.972 / 25.24 / +89.43 on 2932-05-04 | +0.138 / 4.617 / -16.31 on 2121-10-03 |
| F | 8 | +2.26 / 33.48 / +131.2 on 2453-02-18 | -0.972 / 13.85 / +48.12 on 2932-05-04 | +0.138 / 2.045 / +8 on 2453-02-19 |
| F | 10 | +2.26 / 20.95 / +83.32 on 2506-03-05 | -0.971 / 8.039 / +30.69 on 2914-04-26 | +0.138 / 1.28 / +5.09 on 2506-03-06 |
| F | 13 | +2.26 / 12.49 / +49.28 on 2621-02-23 | -0.972 / 5.165 / +18.78 on 2996-07-28 | +0.138 / 0.7628 / +2.986 on 2789-02-27 |
| F | 16 | +2.26 / 9.893 / +37.79 on 2692-02-20 | -0.972 / 4.229 / -15.72 on 2247-12-17 | +0.138 / 0.6044 / +2.303 on 2170-02-27 |
| F | 20 | +2.26 / 6.738 / +27.94 on 2975-03-13 | -0.972 / 2.552 / -10.06 on 2450-11-24 | +0.138 / 0.4116 / +1.673 on 2975-03-14 |
| F | 30 | +0.000606 / 3.032 / -13.19 on 2176-11-19 | +6.17e-05 / 1.334 / +4.312 on 2195-07-13 | +3.73e-05 / 0.1853 / -0.7993 on 2176-11-19 |
| F | 40 | -0.000464 / 1.659 / -6.852 on 2308-11-02 | +0.00015 / 0.6921 / -2.494 on 2401-03-14 | -2.81e-05 / 0.1014 / -0.4189 on 2308-11-02 |
| All | 5 | -0.935 / 76.28 / -270.8 on 0763-09-23 | -0.831 / 26.01 / +95.88 on -1879-08-08 | -0.0549 / 4.592 / +16.42 on 2002-03-22 |
| All | 8 | -0.936 / 33.68 / -131.7 on -1028-10-22 | -0.831 / 14.14 / +52.62 on -1379-08-18 | -0.0549 / 2.028 / +8 on 2453-02-19 |
| All | 10 | -0.936 / 20.79 / -84.09 on -0506-10-15 | -0.831 / 8.065 / +32.43 on -1954-08-10 | -0.0549 / 1.252 / +5.112 on 2099-03-02 |
| All | 13 | -0.936 / 12.38 / +49.28 on 2621-02-23 | -0.831 / 5.183 / +20.32 on -1943-05-15 | -0.0549 / 0.7457 / +2.986 on 2789-02-27 |
| All | 16 | -0.936 / 9.818 / +37.79 on 2692-02-20 | -0.831 / 4.246 / +16.6 on -1704-11-23 | -0.0549 / 0.591 / +2.303 on 2170-02-27 |
| All | 20 | -0.936 / 6.749 / -28.5 on -0993-09-27 | -0.831 / 2.591 / -10.53 on 1335-11-14 | -0.0549 / 0.406 / -1.684 on -0825-10-01 |
| All | 30 | +8.69e-05 / 3.002 / -13.19 on 2176-11-19 | +5.22e-05 / 1.342 / -4.407 on -1106-09-09 | +5.49e-06 / 0.1807 / -0.7993 on 2176-11-19 |
| All | 40 | +5.72e-05 / 1.637 / -6.852 on 2308-11-02 | +6.52e-05 / 0.692 / -2.494 on 2401-03-14 | +3.55e-06 / 0.09859 / -0.4189 on 2308-11-02 |

</details>

<details>
<summary>Public longitudes and elongation</summary>

| Era | N | Sun (mas) | Moon (mas) | Elongation (µas) |
| --- | --- | --- | --- | --- |
| A | 5 | -3.2 / 77.03 / +263.1 on -1068-03-10 | -3.2 / 77.03 / +263.1 on -1068-03-10 | +0.00146 / 134 / -452.3 on -1549-12-12 |
| A | 8 | -3.19 / 33.96 / -131.5 on -1028-10-22 | -3.19 / 33.96 / -131.5 on -1028-10-22 | +0.000194 / 92.21 / -246.8 on -1160-12-04 |
| A | 10 | -3.19 / 20.74 / -82.23 on -1214-10-08 | -3.19 / 20.74 / -82.23 on -1214-10-08 | -1.03e-05 / 37.11 / -136.2 on -1028-10-19 |
| A | 13 | -3.19 / 12.48 / -47.82 on -1214-10-08 | -3.19 / 12.48 / -47.82 on -1214-10-08 | -0.000186 / 32.84 / -128.8 on -1531-12-22 |
| A | 16 | -3.19 / 9.991 / -37.09 on -1285-10-12 | -3.19 / 9.991 / -37.09 on -1285-10-12 | -8.71e-05 / 25.95 / +91.88 on -1666-02-03 |
| A | 20 | -3.19 / 7.112 / -27.23 on -1161-09-23 | -3.19 / 7.112 / -27.24 on -1161-09-23 | -0.000114 / 21.14 / +75.9 on -1529-02-03 |
| A | 30 | +0.000422 / 2.918 / +12.74 on -1123-01-21 | +0.000422 / 2.918 / +12.73 on -1123-01-21 | +0.000126 / 7.142 / +32.11 on -1516-01-27 |
| A | 40 | +0.000676 / 1.615 / +6.576 on -1069-01-26 | +0.000676 / 1.615 / +6.581 on -1069-01-26 | +3.48e-05 / 4.882 / +21.59 on -1666-02-04 |
| B | 5 | -2.78 / 76.65 / +267 on -0046-03-15 | -2.78 / 76.65 / +267 on -0046-03-15 | +0.000785 / 134.5 / -450 on -0080-12-13 |
| B | 8 | -2.78 / 33.82 / -131.3 on -0860-10-26 | -2.78 / 33.82 / -131.3 on -0860-10-26 | -0.000179 / 92.32 / -248.4 on -0638-11-28 |
| B | 10 | -2.78 / 20.78 / -83.87 on -0506-10-15 | -2.78 / 20.78 / -83.88 on -0506-10-15 | +0.000438 / 37.21 / -136.1 on -0117-10-06 |
| B | 13 | -2.78 / 12.44 / -47.79 on -0117-10-08 | -2.78 / 12.44 / -47.82 on -0117-10-08 | +9.89e-05 / 32.94 / -129.3 on -0620-12-08 |
| B | 16 | -2.78 / 9.918 / -36.82 on -0577-10-19 | -2.78 / 9.918 / -36.83 on -0577-10-19 | +4.99e-06 / 26.03 / +91.36 on -0976-01-31 |
| B | 20 | -2.77 / 6.951 / -28.07 on -0453-10-01 | -2.77 / 6.951 / -28.09 on -0453-10-01 | -7.74e-05 / 21.15 / +76.23 on -0357-01-31 |
| B | 30 | -0.000226 / 2.982 / +12.88 on -0919-01-18 | -0.000226 / 2.982 / +12.88 on -0919-01-18 | -0.000171 / 7.146 / +31.02 on -0826-01-24 |
| B | 40 | +0.000112 / 1.626 / +6.684 on -0883-02-10 | +0.000112 / 1.626 / +6.681 on -0883-02-10 | -4.66e-05 / 4.909 / +21.88 on -0976-02-01 |
| C | 5 | -1.39 / 76.22 / -270.4 on 0763-09-23 | -1.39 / 76.22 / -270.4 on 0763-09-23 | -0.00265 / 134.9 / -457.5 on 0796-12-23 |
| C | 8 | -1.39 / 33.62 / -130.1 on 0591-10-16 | -1.39 / 33.62 / -130.1 on 0591-10-16 | -0.000393 / 92.36 / -248.8 on 0981-11-21 |
| C | 10 | -1.39 / 20.71 / -83.01 on 0016-10-08 | -1.39 / 20.71 / -83.01 on 0016-10-08 | -0.000363 / 37.27 / -138 on 0294-02-25 |
| C | 13 | -1.39 / 12.27 / -47.87 on 0423-10-12 | -1.39 / 12.27 / -47.88 on 0423-10-12 | -0.000206 / 33.02 / -131.6 on 0088-12-15 |
| C | 16 | -1.39 / 9.672 / -36.64 on 0520-10-18 | -1.39 / 9.672 / -36.66 on 0520-10-18 | -4.89e-05 / 26.1 / +91.24 on 0214-02-07 |
| C | 20 | -1.39 / 6.536 / -26.8 on 0087-10-04 | -1.39 / 6.536 / -26.8 on 0087-10-04 | +0.00013 / 21.14 / +76.04 on 0351-02-08 |
| C | 30 | +0.000252 / 3.029 / +12.91 on 0514-01-26 | +0.000252 / 3.029 / +12.91 on 0514-01-26 | +0.000102 / 7.149 / +31.08 on 0121-01-31 |
| C | 40 | -0.000147 / 1.636 / +6.642 on 0922-02-17 | -0.000147 / 1.636 / +6.643 on 0922-02-17 | +1.02e-05 / 4.936 / +21.12 on 0475-02-18 |
| D | 5 | +0.394 / 75.93 / -269.5 on 1006-09-23 | +0.394 / 75.93 / -269.5 on 1006-09-23 | +0.00342 / 135.4 / -454.2 on 1893-12-23 |
| D | 8 | +0.394 / 33.52 / +128.1 on 1763-02-23 | +0.394 / 33.52 / +128.1 on 1763-02-23 | +0.00176 / 92.61 / -248.2 on 1707-12-10 |
| D | 10 | +0.394 / 20.75 / +83.33 on 1391-02-23 | +0.394 / 20.75 / +83.32 on 1391-02-23 | +0.00064 / 37.39 / -137 on 1895-02-08 |
| D | 13 | +0.392 / 12.25 / +46.98 on 1002-03-03 | +0.392 / 12.25 / +46.96 on 1002-03-03 | +0.000507 / 33.13 / -131 on 1707-12-10 |
| D | 16 | +0.392 / 9.617 / +36.11 on 1462-02-20 | +0.392 / 9.617 / +36.11 on 1462-02-20 | +0.000319 / 26.2 / +91.22 on 1843-10-29 |
| D | 20 | +0.389 / 6.396 / +26.74 on 1878-03-14 | +0.389 / 6.396 / +26.72 on 1878-03-14 | +0.000189 / 21.17 / +74.71 on 1224-10-27 |
| D | 30 | +0.000677 / 3.048 / -12.96 on 1804-11-20 | +0.000677 / 3.048 / -12.96 on 1804-11-20 | -7.94e-05 / 7.157 / +30.14 on 1693-11-03 |
| D | 40 | +0.000272 / 1.647 / -6.73 on 1768-10-28 | +0.000272 / 1.647 / -6.734 on 1768-10-28 | -2.56e-06 / 4.962 / +21.48 on 1843-10-28 |
| E | 5 | +1.41 / 75.68 / +268.6 on 2002-03-22 | +1.41 / 75.68 / +268.5 on 2002-03-22 | -0.00532 / 135.5 / -451.9 on 1968-12-20 |
| E | 8 | +1.41 / 33.45 / +130.7 on 1931-02-27 | +1.41 / 33.45 / +130.7 on 1931-02-27 | -0.00479 / 92.44 / -247.9 on 2060-11-10 |
| E | 10 | +1.41 / 20.83 / +83.58 on 2099-03-02 | +1.41 / 20.83 / +83.57 on 2099-03-02 | -0.000301 / 37.39 / -137.7 on 1913-02-19 |
| E | 13 | +1.41 / 12.34 / +48.35 on 2099-03-02 | +1.41 / 12.34 / +48.34 on 2099-03-02 | +0.000543 / 33.14 / -128.5 on 1912-01-04 |
| E | 16 | +1.41 / 9.719 / +37.25 on 2002-02-24 | +1.41 / 9.719 / +37.24 on 2002-02-24 | +0.000124 / 26.22 / +92.04 on 2029-11-11 |
| E | 20 | +1.41 / 6.506 / +26.64 on 2046-03-17 | +1.41 / 6.506 / +26.62 on 2046-03-17 | +8.65e-05 / 21.13 / +75.1 on 1988-02-12 |
| E | 30 | -0.00555 / 3.045 / -13.01 on 2008-11-16 | -0.00555 / 3.045 / -13.01 on 2008-11-16 | +0.00019 / 7.159 / +28.93 on 1990-11-08 |
| E | 40 | -0.000805 / 1.654 / -6.496 on 1954-11-13 | -0.000805 / 1.654 / -6.491 on 1954-11-13 | +7.4e-05 / 4.979 / +20.9 on 2011-10-31 |
| F | 5 | +2.26 / 75.58 / -266.7 on 2121-10-03 | +2.26 / 75.58 / -266.7 on 2121-10-03 | +0.00121 / 135.9 / -459.9 on 2601-12-31 |
| F | 8 | +2.26 / 33.48 / +130.9 on 2621-02-23 | +2.26 / 33.48 / +131 on 2621-02-23 | +0.00156 / 92.71 / -249.5 on 2957-02-04 |
| F | 10 | +2.26 / 20.95 / +83.27 on 2506-03-06 | +2.26 / 20.95 / +83.26 on 2506-03-06 | +0.000373 / 37.49 / -138.2 on 2621-02-26 |
| F | 13 | +2.26 / 12.49 / +48.87 on 2789-02-27 | +2.26 / 12.49 / +48.86 on 2789-02-27 | +0.000205 / 33.23 / -131.8 on 2415-12-17 |
| F | 16 | +2.26 / 9.894 / +37.65 on 2170-02-27 | +2.26 / 9.894 / +37.65 on 2170-02-27 | +7.87e-05 / 26.29 / +92.23 on 2551-11-05 |
| F | 20 | +2.26 / 6.739 / +27.3 on 2975-03-14 | +2.26 / 6.739 / +27.27 on 2975-03-14 | +0.000136 / 21.17 / +75.92 on 2582-11-07 |
| F | 30 | +0.000482 / 3.033 / -13.07 on 2176-11-19 | +0.000482 / 3.033 / -13.07 on 2176-11-19 | +1.34e-05 / 7.165 / +31.48 on 2401-11-11 |
| F | 40 | -0.000242 / 1.66 / -6.85 on 2308-11-02 | -0.000242 / 1.66 / -6.85 on 2308-11-02 | +4.94e-05 / 4.994 / +21.89 on 2958-11-07 |
| All | 5 | -0.937 / 76.28 / -270.4 on 0763-09-23 | -0.937 / 76.28 / -270.4 on 0763-09-23 | +0.000539 / 134.9 / -459.9 on 2601-12-31 |
| All | 8 | -0.937 / 33.68 / -131.5 on -1028-10-22 | -0.937 / 33.68 / -131.5 on -1028-10-22 | +0.00033 / 92.43 / -249.5 on 2957-02-04 |
| All | 10 | -0.937 / 20.79 / -83.87 on -0506-10-15 | -0.937 / 20.79 / -83.88 on -0506-10-15 | +0.000183 / 37.29 / -138.2 on 2621-02-26 |
| All | 13 | -0.937 / 12.39 / +48.87 on 2789-02-27 | -0.937 / 12.39 / +48.86 on 2789-02-27 | +9.12e-05 / 33.03 / -131.8 on 2415-12-17 |
| All | 16 | -0.937 / 9.818 / +37.65 on 2170-02-27 | -0.937 / 9.818 / +37.65 on 2170-02-27 | +5.04e-05 / 26.11 / +92.23 on 2551-11-05 |
| All | 20 | -0.937 / 6.749 / -28.07 on -0453-10-01 | -0.937 / 6.749 / -28.09 on -0453-10-01 | +4.99e-05 / 21.15 / +76.23 on -0357-01-31 |
| All | 30 | +7.64e-05 / 3.002 / -13.07 on 2176-11-19 | +7.64e-05 / 3.002 / -13.07 on 2176-11-19 | +7.03e-06 / 7.152 / +32.11 on -1516-01-27 |
| All | 40 | +0.000101 / 1.637 / -6.85 on 2308-11-02 | +0.000101 / 1.637 / -6.85 on 2308-11-02 | +1.11e-05 / 4.937 / +21.89 on 2958-11-07 |

</details>

<details>
<summary>Solar and phase events</summary>

| Era | N | 15° crossings (s) | Seasons (s) | Quarters (ms) |
| --- | --- | --- | --- | --- |
| A | 5 | +0.0779 / 1.876 / -6.273 on -1608-03-05 | +0.0171 / 2.07 / -6.181 on -1050-03-21 | -0.000269 / 0.2631 / +0.7935 on -1867-12-15 |
| A | 8 | +0.0778 / 0.8259 / +3.088 on -1028-10-22 | +0.113 / 0.8306 / -2.609 on -1289-03-22 | -0.00049 / 0.1824 / +0.4578 on -1867-12-15 |
| A | 10 | +0.0777 / 0.5048 / +1.943 on -1214-10-08 | +0.121 / 0.5134 / +1.729 on -1400-09-23 | -0.000472 / 0.07677 / -0.2747 on -1678-10-21 |
| A | 13 | +0.0778 / 0.3038 / +1.161 on -1996-06-07 | +0.121 / 0.3191 / +1.051 on -1438-06-23 | -0.000563 / 0.06966 / +0.2747 on -1292-12-22 |
| A | 16 | +0.0777 / 0.2433 / +0.854 on -1863-06-08 | +0.121 / 0.2618 / +0.7921 on -1772-09-22 | -0.000274 / 0.05405 / -0.2136 on -1564-09-20 |
| A | 20 | +0.0777 / 0.1731 / +0.6512 on -1161-09-23 | +0.121 / 0.1981 / +0.6512 on -1161-09-23 | -0.000258 / 0.04519 / -0.1831 on -1290-03-03 |
| A | 30 | -1.45e-05 / 0.07097 / -0.2975 on -1105-01-03 | +0.000107 / 0.072 / -0.2564 on -1664-12-20 | -0.000269 / 0.02055 / +0.09155 on -1830-01-05 |
| A | 40 | -1.76e-05 / 0.03927 / -0.1526 on -1644-01-19 | +0.000107 / 0.0393 / -0.1471 on -1593-06-24 | -0.000297 / 0.01685 / +0.09155 on -1712-05-19 |
| B | 5 | +0.0675 / 1.866 / -6.421 on -0325-03-20 | +0.026 / 2.049 / -6.421 on -0325-03-20 | -0.00055 / 0.2634 / +0.7629 on -0527-12-15 |
| B | 8 | +0.0676 / 0.8233 / +3.043 on -0170-10-23 | +0.105 / 0.8251 / -2.621 on -0564-03-21 | -0.000579 / 0.1819 / -0.4578 on -0435-11-11 |
| B | 10 | +0.0676 / 0.5062 / +1.957 on -0356-10-07 | +0.104 / 0.5131 / +1.753 on -0542-09-23 | -0.000667 / 0.07552 / -0.2747 on -0483-10-18 |
| B | 13 | +0.0676 / 0.3027 / +1.132 on -0117-10-08 | +0.104 / 0.3138 / +1.104 on -0341-06-23 | -0.000693 / 0.06842 / +0.2289 on -0934-12-12 |
| B | 16 | +0.0676 / 0.2415 / +0.8437 on -0595-10-08 | +0.104 / 0.255 / +0.7985 on -0781-09-23 | -0.000323 / 0.05267 / -0.1831 on -0931-10-02 |
| B | 20 | +0.0675 / 0.1693 / +0.6626 on -0303-09-22 | +0.104 / 0.1875 / +0.6626 on -0303-09-22 | -0.000403 / 0.04338 / -0.1526 on -0992-10-16 |
| B | 30 | +2.23e-05 / 0.07259 / -0.2828 on -0919-01-18 | +4.37e-06 / 0.07237 / -0.2467 on -0806-12-20 | -0.000346 / 0.01729 / +0.07629 on -0997-02-12 |
| B | 40 | +1.2e-05 / 0.03955 / -0.1547 on -0547-01-19 | -3.8e-05 / 0.0398 / -0.1314 on -0868-06-23 | -0.000341 / 0.01317 / +0.06104 on -0997-02-12 |
| C | 5 | +0.0338 / 1.856 / -6.516 on 0047-03-21 | +0.0227 / 2.034 / -6.516 on 0047-03-21 | -0.000458 / 0.2641 / +0.7782 on 0331-12-16 |
| C | 8 | +0.0338 / 0.819 / +3.011 on 0202-10-23 | +0.0612 / 0.8204 / -2.566 on 0290-03-20 | -0.000575 / 0.1818 / -0.4501 on 0108-02-06 |
| C | 10 | +0.0338 / 0.5044 / +1.979 on 0016-10-07 | +0.0507 / 0.5069 / +1.681 on 0985-03-20 | -0.000578 / 0.07523 / -0.2594 on 0028-02-20 |
| C | 13 | +0.0337 / 0.2991 / +1.105 on 0255-10-08 | +0.0506 / 0.3012 / +1.013 on 0192-03-20 | -0.000626 / 0.06818 / +0.2289 on 0331-12-16 |
| C | 16 | +0.0337 / 0.2355 / +0.8341 on 0874-10-08 | +0.0507 / 0.237 / +0.7617 on 0316-09-23 | -0.000254 / 0.0523 / -0.1755 on 0109-10-17 |
| C | 20 | +0.0338 / 0.1591 / +0.6422 on 0794-09-23 | +0.0512 / 0.161 / +0.6422 on 0794-09-23 | -0.000273 / 0.04278 / -0.1526 on 0312-03-04 |
| C | 30 | -1.83e-05 / 0.07373 / -0.27 on 0636-04-20 | -9.37e-05 / 0.07223 / -0.2341 on 0291-12-21 | -0.000352 / 0.01608 / -0.06866 on 0113-09-18 |
| C | 40 | -8.65e-06 / 0.03983 / -0.143 on 0011-02-03 | -4.44e-05 / 0.04071 / -0.1326 on 0604-03-21 | -0.00032 / 0.01174 / -0.05341 on 0090-09-17 |
| D | 5 | -0.00957 / 1.849 / +6.426 on 1378-09-23 | -0.00947 / 2.033 / +6.426 on 1378-09-23 | -0.000502 / 0.2649 / +0.7858 on 1280-01-10 |
| D | 8 | -0.00961 / 0.8168 / +3.02 on 1299-10-23 | -0.0201 / 0.8248 / +2.501 on 1378-09-23 | -0.000609 / 0.1822 / -0.4411 on 1892-11-11 |
| D | 10 | -0.00957 / 0.5054 / -1.982 on 1409-03-05 | -0.014 / 0.5049 / -1.671 on 1537-09-23 | -0.000608 / 0.07514 / -0.248 on 1293-02-22 |
| D | 13 | -0.00953 / 0.2978 / -1.113 on 1170-03-06 | -0.0141 / 0.2955 / -1.004 on 1728-03-20 | -0.000681 / 0.06808 / +0.2217 on 1893-12-23 |
| D | 16 | -0.00954 / 0.2342 / -0.8422 on 1648-03-04 | -0.0142 / 0.2314 / -0.713 on 1728-03-20 | -0.000303 / 0.052 / -0.1755 on 1051-03-14 |
| D | 20 | -0.00947 / 0.1557 / -0.6289 on 1728-03-20 | -0.0141 / 0.1511 / -0.6289 on 1728-03-20 | -0.000304 / 0.04233 / -0.145 on 1113-10-10 |
| D | 30 | -1.41e-05 / 0.07421 / -0.2816 on 1494-04-20 | +3.33e-05 / 0.07216 / +0.228 on 1858-12-22 | -0.000381 / 0.01481 / -0.05341 on 1003-10-11 |
| D | 40 | -4.08e-06 / 0.04008 / +0.1399 on 1546-09-23 | -3.99e-06 / 0.04118 / +0.1399 on 1546-09-23 | -0.000377 / 0.01015 / -0.04196 on 1077-09-17 |
| E | 5 | -0.0344 / 1.842 / +6.293 on 1993-09-23 | +0.0232 / 1.967 / +6.293 on 1993-09-23 | -0.000449 / 0.2652 / +0.76 on 1968-12-19 |
| E | 8 | -0.0342 / 0.8139 / -3.027 on 2081-02-18 | -0.0127 / 0.7811 / +2.508 on 1989-09-23 | -0.000576 / 0.1818 / -0.4388 on 1967-11-09 |
| E | 10 | -0.0344 / 0.5066 / -1.939 on 2024-03-05 | -0.0496 / 0.5093 / +1.637 on 2082-03-20 | -0.000578 / 0.07503 / -0.2433 on 2012-10-22 |
| E | 13 | -0.0345 / 0.3019 / -1.083 on 2024-03-05 | -0.0502 / 0.3058 / -0.9301 on 1913-09-23 | -0.000668 / 0.06807 / +0.216 on 2061-12-26 |
| E | 16 | -0.0345 / 0.2364 / -0.8011 on 2020-03-05 | -0.0504 / 0.2381 / -0.7488 on 1967-03-21 | -0.000273 / 0.05194 / -0.1681 on 2046-10-06 |
| E | 20 | -0.0345 / 0.1582 / -0.6181 on 1971-03-21 | -0.051 / 0.1609 / -0.6181 on 1971-03-21 | -0.000283 / 0.04209 / -0.1416 on 2099-02-28 |
| E | 30 | +9.9e-05 / 0.07407 / +0.2673 on 1972-11-22 | +4.09e-05 / 0.07171 / +0.2209 on 1972-12-21 | -0.000369 / 0.01444 / -0.04482 on 2077-03-17 |
| E | 40 | -9.63e-06 / 0.04034 / +0.1383 on 1972-11-22 | -0.000168 / 0.04138 / +0.129 on 1918-09-23 | -0.000367 / 0.00974 / -0.03529 on 1960-06-24 |
| F | 5 | -0.0553 / 1.84 / +6.484 on 2475-09-22 | -0.0364 / 2.012 / +6.484 on 2475-09-22 | -0.000513 / 0.2659 / +0.8087 on 2749-01-11 |
| F | 8 | -0.0552 / 0.8152 / -3.045 on 2639-03-06 | -0.0928 / 0.8234 / +2.668 on 2714-09-23 | -0.000632 / 0.1824 / -0.4463 on 2507-11-12 |
| F | 10 | -0.0551 / 0.51 / -1.988 on 2506-03-05 | -0.0814 / 0.5148 / -1.762 on 2692-03-20 | -0.000612 / 0.07527 / -0.248 on 2941-10-18 |
| F | 13 | -0.0551 / 0.3036 / -1.145 on 2267-03-06 | -0.0813 / 0.31 / -1.101 on 2863-06-20 | -0.000687 / 0.06823 / +0.2213 on 2583-12-20 |
| F | 16 | -0.0551 / 0.2409 / -0.8372 on 2506-03-05 | -0.0812 / 0.2484 / -0.8062 on 2825-03-20 | -0.000301 / 0.05208 / -0.1755 on 2896-03-13 |
| F | 20 | -0.055 / 0.164 / -0.6148 on 2586-03-20 | -0.0811 / 0.1742 / -0.6148 on 2586-03-20 | -0.000309 / 0.04218 / -0.1488 on 2882-03-04 |
| F | 30 | -2.25e-06 / 0.07383 / +0.2782 on 2530-12-07 | -5.49e-06 / 0.07317 / +0.2532 on 2716-12-22 | -0.000348 / 0.01466 / -0.05341 on 2842-03-11 |
| F | 40 | +1.39e-05 / 0.04036 / +0.1477 on 2697-11-22 | +5.03e-05 / 0.04073 / -0.1345 on 2781-12-22 | -0.00037 / 0.01015 / -0.04196 on 2889-06-19 |
| All | 5 | +0.0228 / 1.857 / -6.516 on 0047-03-21 | +0.00583 / 2.038 / -6.516 on 0047-03-21 | -0.000456 / 0.2643 / +0.8087 on 2749-01-11 |
| All | 8 | +0.0228 / 0.8199 / +3.088 on -1028-10-22 | +0.0352 / 0.8232 / +2.668 on 2714-09-23 | -0.000575 / 0.1821 / +0.4578 on -1867-12-15 |
| All | 10 | +0.0228 / 0.5061 / -1.988 on 2506-03-05 | +0.036 / 0.5106 / -1.762 on 2692-03-20 | -0.000586 / 0.07558 / -0.2747 on -1678-10-21 |
| All | 13 | +0.0228 / 0.3014 / +1.161 on -1996-06-07 | +0.036 / 0.3081 / +1.104 on -0341-06-23 | -0.000649 / 0.06851 / +0.2747 on -1292-12-22 |
| All | 16 | +0.0228 / 0.2391 / +0.854 on -1863-06-08 | +0.036 / 0.2469 / -0.8062 on 2825-03-20 | -0.00029 / 0.05262 / -0.2136 on -1564-09-20 |
| All | 20 | +0.0228 / 0.1643 / +0.6626 on -0303-09-22 | +0.0361 / 0.1751 / +0.6626 on -0303-09-22 | -0.000308 / 0.04318 / -0.1831 on -1290-03-03 |
| All | 30 | -1.09e-06 / 0.07308 / -0.2975 on -1105-01-03 | +1.02e-05 / 0.07235 / -0.2564 on -1664-12-20 | -0.00034 / 0.01681 / +0.09155 on -1830-01-05 |
| All | 40 | -1.47e-06 / 0.03983 / -0.1547 on -0547-01-19 | +6.54e-06 / 0.04037 / -0.1471 on -1593-06-24 | -0.000341 / 0.01264 / +0.09155 on -1712-05-19 |

</details>

<details>
<summary>Refined crossings at 45°N</summary>

| Era | N | Sun (ms) | Moon (ms) |
| --- | --- | --- | --- |
| A | 5 | -0.218 / 5.39 / +23.07 on -1236-03-06 S | -0.224 / 5.686 / +22.66 on -1440-03-09 S |
| A | 8 | -0.219 / 2.372 / -11.61 on -1382-11-02 R | -0.22 / 2.495 / -11.78 on -1439-11-15 S |
| A | 10 | -0.219 / 1.439 / -7.37 on -1028-10-21 R | -0.221 / 1.536 / -7.202 on -1621-10-04 S |
| A | 13 | -0.219 / 0.8752 / -4.227 on -1028-10-21 R | -0.22 / 0.9207 / -4.501 on -1978-06-19 S |
| A | 16 | -0.219 / 0.7013 / -3.296 on -1117-10-14 R | -0.22 / 0.7357 / -3.311 on -1285-10-11 S |
| A | 20 | -0.219 / 0.5008 / -2.457 on -1011-09-15 R | -0.22 / 0.5221 / -2.533 on -1011-09-15 S |
| A | 30 | +2.18e-05 / 0.205 / +1.099 on -1291-01-18 S | +8.83e-05 / 0.2149 / +1.099 on -1309-01-07 S |
| A | 40 | +2.26e-05 / 0.1139 / +0.5951 on -1441-01-25 S | +0.000116 / 0.1192 / +0.5951 on -1051-02-05 R |
| B | 5 | -0.19 / 5.342 / +23.51 on -0046-03-14 S | -0.192 / 5.655 / +23.16 on -0750-03-06 S |
| B | 8 | -0.19 / 2.354 / -11.69 on -0860-10-26 R | -0.192 / 2.484 / -11.7 on -0935-10-29 S |
| B | 10 | -0.19 / 1.44 / -7.416 on -0506-10-15 R | -0.192 / 1.537 / -7.248 on -0524-10-03 S |
| B | 13 | -0.19 / 0.8717 / -4.272 on -0117-10-08 R | -0.192 / 0.9165 / -4.333 on -0881-06-20 S |
| B | 16 | -0.19 / 0.6952 / -3.25 on -0949-10-18 R | -0.191 / 0.7299 / -3.265 on -0763-10-03 S |
| B | 20 | -0.19 / 0.4885 / -2.502 on -0993-09-27 R | -0.191 / 0.51 / -2.579 on -0843-09-19 S |
| B | 30 | -4.01e-05 / 0.2094 / +1.144 on -0751-01-21 S | +6.27e-05 / 0.2191 / +1.114 on -0769-01-11 S |
| B | 40 | +1.99e-06 / 0.114 / +0.5951 on -0901-01-29 S | +9.5e-05 / 0.1195 / +0.5951 on -0901-01-29 R |
| C | 5 | -0.0946 / 5.299 / -23.79 on 0763-09-23 R | -0.0959 / 5.619 / +23.01 on 0887-03-10 S |
| C | 8 | -0.0948 / 2.334 / -11.53 on 0237-10-26 R | -0.0956 / 2.467 / -11.56 on 0237-10-26 R |
| C | 10 | -0.0949 / 1.435 / -7.339 on 0184-10-11 R | -0.0959 / 1.53 / -7.133 on 0016-10-07 S |
| C | 13 | -0.0947 / 0.8579 / -4.265 on 0591-10-15 R | -0.0956 / 0.9024 / -4.066 on 0087-11-01 R |
| C | 16 | -0.0947 / 0.6766 / -3.296 on 0520-10-18 R | -0.0956 / 0.7117 / -3.242 on 0148-10-17 S |
| C | 20 | -0.0948 / 0.4578 / -2.357 on 0087-10-04 R | -0.0957 / 0.4796 / -2.373 on 0794-09-23 S |
| C | 30 | +3.09e-06 / 0.2126 / +1.129 on 0886-01-25 S | +5.42e-05 / 0.2222 / -1.06 on 0185-10-28 S |
| C | 40 | -2.2e-05 / 0.1143 / +0.5798 on 0196-01-29 S | +2.36e-05 / 0.1199 / +0.6027 on 0197-02-16 R |
| D | 5 | +0.027 / 5.274 / +23.68 on 1834-03-18 S | +0.0268 / 5.596 / +22.93 on 1055-03-14 S |
| D | 8 | +0.027 / 2.326 / +11.38 on 1763-02-22 S | +0.0273 / 2.46 / +11.34 on 1895-02-05 S |
| D | 10 | +0.027 / 1.436 / +7.355 on 1391-02-22 S | +0.0272 / 1.532 / +7.057 on 1409-03-06 R |
| D | 13 | +0.0268 / 0.8559 / +4.158 on 1002-03-02 S | +0.0271 / 0.9007 / +4.034 on 1895-02-05 S |
| D | 16 | +0.0268 / 0.6721 / -3.216 on 1228-10-25 R | +0.0271 / 0.7075 / +3.141 on 1834-02-20 R |
| D | 20 | +0.0266 / 0.4472 / +2.408 on 1878-03-13 S | +0.0269 / 0.4693 / +2.378 on 1710-03-10 R |
| D | 30 | +4.24e-05 / 0.2138 / -1.148 on 1618-11-05 R | +3.76e-05 / 0.2234 / +1.095 on 1240-02-13 R |
| D | 40 | +2.04e-05 / 0.1149 / -0.6056 on 1768-10-28 R | +1.13e-05 / 0.1206 / -0.6065 on 1228-10-24 S |
| E | 5 | +0.0952 / 5.258 / +23.67 on 2002-03-21 S | +0.0989 / 5.573 / -22.4 on 2082-09-29 S |
| E | 8 | +0.0954 / 2.321 / +11.45 on 1931-02-26 S | +0.0968 / 2.452 / +11.57 on 2081-02-18 S |
| E | 10 | +0.0954 / 1.441 / +7.37 on 1931-02-27 S | +0.0969 / 1.536 / +7.137 on 1913-02-16 S |
| E | 13 | +0.0965 / 0.8624 / +4.239 on 2099-03-01 S | +0.0974 / 0.9068 / +4.03 on 1913-02-16 S |
| E | 16 | +0.0965 / 0.6791 / +3.316 on 2002-02-23 S | +0.0974 / 0.7141 / +3.181 on 2095-03-02 S |
| E | 20 | +0.0964 / 0.4551 / +2.36 on 2046-03-16 S | +0.0973 / 0.4768 / +2.278 on 1914-04-04 R |
| E | 30 | -0.000359 / 0.2135 / -1.124 on 1990-11-06 R | -0.000411 / 0.223 / -1.078 on 1990-11-05 S |
| E | 40 | -4.16e-05 / 0.1153 / -0.5901 on 1936-11-01 R | -8.26e-05 / 0.121 / -0.598 on 1936-11-01 S |
| F | 5 | +0.154 / 5.255 / -23.35 on 2121-10-03 R | +0.156 / 5.565 / -22.75 on 2325-09-30 R |
| F | 8 | +0.154 / 2.325 / +11.59 on 2453-02-18 S | +0.156 / 2.454 / +11.59 on 2528-02-16 R |
| F | 10 | +0.154 / 1.45 / +7.307 on 2506-03-05 S | +0.156 / 1.545 / +7.107 on 2603-02-13 S |
| F | 13 | +0.154 / 0.8725 / +4.341 on 2621-02-23 S | +0.156 / 0.9175 / +4.192 on 2863-06-20 R |
| F | 16 | +0.154 / 0.6916 / +3.338 on 2692-02-20 S | +0.156 / 0.7268 / +3.254 on 2878-03-06 R |
| F | 20 | +0.154 / 0.4718 / +2.445 on 2975-03-13 S | +0.156 / 0.4936 / +2.422 on 2993-03-23 R |
| F | 30 | +3.2e-05 / 0.2125 / -1.157 on 2158-11-09 R | -2.4e-05 / 0.2222 / -1.083 on 2194-11-30 R |
| F | 40 | -1.66e-05 / 0.1158 / -0.6008 on 2308-11-02 R | -7.77e-05 / 0.1214 / -0.6046 on 2493-10-27 S |
| All | 5 | -0.0641 / 5.312 / -23.79 on 0763-09-23 R | -0.0656 / 5.624 / +23.16 on -0750-03-06 S |
| All | 8 | -0.0643 / 2.342 / -11.69 on -0860-10-26 R | -0.0646 / 2.472 / -11.78 on -1439-11-15 S |
| All | 10 | -0.0643 / 1.44 / -7.416 on -0506-10-15 R | -0.065 / 1.536 / -7.248 on -0524-10-03 S |
| All | 13 | -0.0643 / 0.8666 / +4.341 on 2621-02-23 S | -0.0646 / 0.9115 / -4.501 on -1978-06-19 S |
| All | 16 | -0.0643 / 0.6874 / +3.338 on 2692-02-20 S | -0.0646 / 0.7223 / -3.311 on -1285-10-11 S |
| All | 20 | -0.0643 / 0.4735 / -2.502 on -0993-09-27 R | -0.0646 / 0.4951 / -2.579 on -0843-09-19 S |
| All | 30 | -4.03e-06 / 0.2107 / -1.157 on 2158-11-09 R | +2.71e-05 / 0.2204 / +1.114 on -0769-01-11 S |
| All | 40 | -4.55e-07 / 0.1146 / -0.6056 on 1768-10-28 R | +3.17e-05 / 0.1201 / -0.6065 on 1228-10-24 S |

</details>

<details>
<summary>Refined crossings at 70°N</summary>

| Era | N | Sun (ms) | Moon (ms) |
| --- | --- | --- | --- |
| A | 5 | -0.231 / 10.55 / +435.9 on -1601-07-31 R | -0.143 / 11.6 / -2194 on -1115-12-27 R |
| A | 8 | -0.188 / 4.867 / +253.8 on -1601-07-31 R | -0.203 / 4.514 / -437 on -1115-12-27 R |
| A | 10 | -0.129 / 2.97 / +141.4 on -1601-07-31 R | -0.203 / 2.683 / +160 on -1115-12-27 R |
| A | 13 | -0.128 / 1.744 / +82.11 on -1601-07-31 R | -0.209 / 1.661 / -147.8 on -1720-08-14 S |
| A | 16 | -0.128 / 1.375 / -48.4 on -1546-05-16 S | -0.21 / 1.37 / -151 on -1248-01-06 R |
| A | 20 | -0.128 / 0.9414 / -42.97 on -1473-07-31 R | -0.209 / 0.9916 / -96.37 on -1248-01-06 R |
| A | 30 | +4.8e-05 / 0.4187 / +14.33 on -1319-05-16 S | -0.00144 / 0.4159 / -44.59 on -1115-12-27 R |
| A | 40 | +4.26e-05 / 0.2331 / +9.155 on -1601-07-31 R | -0.00168 / 0.255 / -54.4 on -1115-12-27 R |
| B | 5 | -0.193 / 10.89 / +496.9 on -0171-07-30 R | -0.154 / 10.72 / +627.2 on -0114-02-26 S |
| B | 8 | -0.155 / 4.845 / +237.4 on -0171-07-30 R | -0.177 / 4.385 / -328.2 on -0942-12-13 S |
| B | 10 | -0.114 / 3.001 / +185.2 on -0171-07-30 R | -0.179 / 2.844 / +198.5 on -0420-03-08 S |
| B | 13 | -0.115 / 1.779 / +99.25 on -0171-07-30 R | -0.182 / 1.671 / -98.54 on -0452-12-15 R |
| B | 16 | -0.115 / 1.411 / -104.6 on -0047-01-17 S | -0.183 / 1.351 / -78.89 on -0427-09-12 S |
| B | 20 | -0.115 / 0.9772 / -88.29 on -0113-01-17 S | -0.182 / 0.9942 / -84.81 on -0006-03-18 R |
| B | 30 | +4.93e-05 / 0.439 / +34.03 on -0080-01-18 S | -0.0012 / 0.4204 / +33.62 on -0622-10-25 S |
| B | 40 | +2.21e-05 / 0.2368 / +12.47 on -0080-01-18 S | -0.00148 / 0.2385 / -17.16 on -0078-04-08 S |
| C | 5 | -0.0948 / 11.03 / -624.7 on 0246-01-17 S | -0.0808 / 10.55 / -1171 on 0388-11-07 R |
| C | 8 | -0.0773 / 4.867 / +241.9 on 0799-01-17 S | -0.0877 / 4.461 / -702.3 on 0388-11-07 R |
| C | 10 | -0.0583 / 2.978 / +145.5 on 0926-07-29 R | -0.0892 / 2.724 / -370.8 on 0388-11-07 R |
| C | 13 | -0.0589 / 1.789 / +122.6 on 0865-01-16 S | -0.0903 / 1.604 / -145.2 on 0388-11-07 R |
| C | 16 | -0.059 / 1.404 / +92.63 on 0865-01-16 S | -0.0906 / 1.297 / -52.97 on 0084-08-03 S |
| C | 20 | -0.059 / 0.9446 / -51.8 on 0279-01-17 S | -0.0909 / 0.9145 / -42.87 on 0500-08-11 R |
| C | 30 | +3.16e-05 / 0.4407 / -21.99 on 0246-01-17 S | -0.000548 / 0.4131 / +21.29 on 0330-09-19 S |
| C | 40 | -1.35e-05 / 0.233 / -10.14 on 0246-01-17 S | -0.000729 / 0.2359 / +17.88 on 0388-11-07 R |
| D | 5 | +0.0267 / 10.84 / +445.7 on 1059-01-17 S | +0.0305 / 10.83 / -1345 on 1685-06-20 S |
| D | 8 | +0.0215 / 4.768 / +281 on 1059-01-17 S | +0.0289 / 4.484 / -658.1 on 1685-06-20 S |
| D | 10 | +0.0162 / 2.959 / +192.9 on 1059-01-17 S | +0.027 / 2.78 / -443.8 on 1685-06-20 S |
| D | 13 | +0.0173 / 1.744 / +89.58 on 1059-01-17 S | +0.0278 / 1.698 / -299 on 1685-06-20 S |
| D | 16 | +0.0173 / 1.372 / +62.31 on 1698-05-15 S | +0.0273 / 1.322 / -144.7 on 1685-06-20 S |
| D | 20 | +0.0173 / 0.9233 / +58.56 on 1499-11-25 R | +0.0269 / 0.8988 / -59.69 on 1685-06-20 S |
| D | 30 | +4.31e-06 / 0.4427 / +23.54 on 1092-01-17 S | +0.000467 / 0.4653 / +97.19 on 1434-07-23 R |
| D | 40 | +1.4e-05 / 0.2361 / +12.42 on 1684-11-24 R | +0.00027 / 0.2354 / +19.04 on 1434-07-23 R |
| E | 5 | +0.104 / 11.2 / +643.4 on 2017-11-25 R | +0.0783 / 10.56 / +576.8 on 1972-12-17 S |
| E | 8 | +0.0842 / 4.816 / +149.6 on 1992-01-17 S | +0.0989 / 4.335 / +322.3 on 1972-12-17 S |
| E | 10 | +0.0667 / 2.978 / +88.47 on 1992-01-17 S | +0.0971 / 2.702 / +163.5 on 1972-12-17 S |
| E | 13 | +0.0616 / 1.745 / +46.49 on 1992-01-17 S | +0.0984 / 1.554 / +95.69 on 1972-12-17 S |
| E | 16 | +0.0618 / 1.365 / +43.04 on 2091-11-25 R | +0.0975 / 1.257 / +45.57 on 1944-08-03 S |
| E | 20 | +0.0619 / 0.9401 / +49.44 on 2091-11-25 R | +0.0967 / 0.8819 / +39.35 on 1972-12-17 S |
| E | 30 | -0.000248 / 0.4443 / +19.07 on 2091-11-25 R | +0.000497 / 0.4039 / -16.78 on 1984-07-23 S |
| E | 40 | -0.000181 / 0.2353 / +8.351 on 2091-11-25 R | +0.000609 / 0.2306 / +8.543 on 1918-08-14 R |
| F | 5 | +0.165 / 10.62 / +641.5 on 2272-11-25 R | +0.155 / 10.04 / +582.6 on 2521-03-06 S |
| F | 8 | +0.133 / 4.663 / -250.9 on 2932-05-15 S | +0.151 / 4.124 / +180.8 on 2521-03-06 S |
| F | 10 | +0.101 / 2.966 / +230.6 on 2741-11-26 R | +0.152 / 2.637 / +130.7 on 2748-04-22 S |
| F | 13 | +0.102 / 1.789 / +203.7 on 2741-11-26 R | +0.152 / 1.572 / +71.19 on 2642-06-02 R |
| F | 16 | +0.102 / 1.395 / +102.3 on 2741-11-26 R | +0.152 / 1.296 / +54.95 on 2337-11-23 R |
| F | 20 | +0.102 / 0.9372 / +75.12 on 2741-11-26 R | +0.152 / 0.9203 / +58.15 on 2748-04-22 S |
| F | 30 | -4.54e-05 / 0.4407 / +40.22 on 2741-11-26 R | +0.00131 / 0.4058 / -38.46 on 2452-12-29 R |
| F | 40 | -1.74e-05 / 0.2358 / -12.6 on 2918-11-26 R | +0.00125 / 0.2258 / -9.928 on 2450-12-30 R |
| All | 5 | -0.0634 / 10.81 / +643.4 on 2017-11-25 R | -0.0381 / 10.76 / -2194 on -1115-12-27 R |
| All | 8 | -0.0515 / 4.806 / +281 on 1059-01-17 S | -0.0561 / 4.396 / -702.3 on 0388-11-07 R |
| All | 10 | -0.0356 / 2.975 / +230.6 on 2741-11-26 R | -0.0569 / 2.734 / -443.8 on 1685-06-20 S |
| All | 13 | -0.0354 / 1.768 / +203.7 on 2741-11-26 R | -0.0586 / 1.638 / -299 on 1685-06-20 S |
| All | 16 | -0.0354 / 1.391 / -104.6 on -0047-01-17 S | -0.0591 / 1.325 / -151 on -1248-01-06 R |
| All | 20 | -0.0354 / 0.9452 / -88.29 on -0113-01-17 S | -0.0592 / 0.9433 / -96.37 on -1248-01-06 R |
| All | 30 | +7.96e-06 / 0.4366 / +40.22 on 2741-11-26 R | -0.000288 / 0.4233 / +97.19 on 1434-07-23 R |
| All | 40 | +2.11e-06 / 0.235 / -12.6 on 2918-11-26 R | -0.000469 / 0.2382 / -54.4 on -1115-12-27 R |

</details>

<details>
<summary>Returned rise and set at 45°N</summary>

| Era | N | Sun (ms) | Moon (ms) |
| --- | --- | --- | --- |
| A | 5 | -0.218 / 5.39 / +23.07 on -1236-03-06 S | -0.224 / 5.686 / +22.64 on -1440-03-09 S |
| A | 8 | -0.219 / 2.372 / -11.6 on -1382-11-02 R | -0.22 / 2.495 / -11.78 on -1439-11-15 S |
| A | 10 | -0.219 / 1.439 / -7.37 on -1028-10-21 R | -0.221 / 1.536 / -7.217 on -1621-10-04 S |
| A | 13 | -0.219 / 0.8752 / -4.227 on -1028-10-21 R | -0.22 / 0.9207 / -4.501 on -1049-06-16 S |
| A | 16 | -0.219 / 0.7013 / -3.311 on -1117-10-14 R | -0.22 / 0.7357 / -3.296 on -1285-10-11 S |
| A | 20 | -0.219 / 0.5008 / -2.441 on -1011-09-15 R | -0.22 / 0.5221 / -2.502 on -1011-09-15 S |
| A | 30 | +2e-05 / 0.2051 / +1.114 on -1291-01-18 S | +0.000111 / 0.215 / +1.144 on -1309-01-07 S |
| A | 40 | +4.11e-05 / 0.1139 / +0.5951 on -1441-01-25 S | +0.000158 / 0.1192 / +0.6104 on -1051-02-05 R |
| B | 5 | -0.19 / 5.342 / +23.51 on -0046-03-14 S | -0.192 / 5.655 / +23.16 on -0750-03-06 S |
| B | 8 | -0.19 / 2.354 / -11.67 on -0860-10-26 R | -0.192 / 2.484 / -11.69 on -0935-10-29 S |
| B | 10 | -0.19 / 1.44 / -7.446 on -0506-10-15 R | -0.192 / 1.537 / -7.248 on -0524-10-03 S |
| B | 13 | -0.19 / 0.8717 / -4.257 on -0117-10-08 R | -0.192 / 0.9166 / -4.333 on -0881-06-20 S |
| B | 16 | -0.19 / 0.6952 / -3.265 on -0577-10-19 R | -0.191 / 0.7299 / -3.25 on -0763-10-03 S |
| B | 20 | -0.19 / 0.4886 / -2.518 on -0453-10-01 R | -0.191 / 0.51 / -2.579 on -0843-09-19 S |
| B | 30 | -2.66e-05 / 0.2094 / +1.144 on -0751-01-21 S | +4.14e-05 / 0.2192 / +1.129 on -0769-01-11 S |
| B | 40 | +2.45e-06 / 0.1141 / +1.312 on -0332-05-06 S | +8.51e-05 / 0.1196 / +0.6104 on -0343-02-12 R |
| C | 5 | -0.0946 / 5.299 / -23.78 on 0763-09-23 R | -0.0959 / 5.619 / +23.01 on 0887-03-10 S |
| C | 8 | -0.0938 / 2.504 / +773.6 on 0632-11-28 S | -0.0956 / 2.467 / -11.55 on 0237-10-26 R |
| C | 10 | -0.0949 / 1.435 / -7.339 on 0184-10-11 R | -0.0959 / 1.53 / -7.133 on 0016-10-07 S |
| C | 13 | -0.0947 / 0.8579 / -4.272 on 0591-10-15 R | -0.0956 / 0.9024 / -4.066 on 0087-11-01 R |
| C | 16 | -0.0947 / 0.6766 / -3.296 on 0520-10-18 R | -0.0956 / 0.7117 / -3.25 on 0148-10-17 S |
| C | 20 | -0.0948 / 0.4578 / -2.357 on 0087-10-04 R | -0.0957 / 0.4796 / -2.373 on 0794-09-23 S |
| C | 30 | +1.38e-06 / 0.2126 / +1.129 on 0886-01-25 S | +5.89e-05 / 0.2222 / -1.06 on 0167-10-18 S |
| C | 40 | -2.07e-05 / 0.1143 / +0.5798 on 0904-02-06 S | +3.99e-05 / 0.12 / +0.5951 on 0179-02-06 R |
| D | 5 | +0.0256 / 5.391 / -904 on 1403-11-17 R | +0.0268 / 5.596 / +22.93 on 1055-03-14 S |
| D | 8 | +0.027 / 2.325 / +11.38 on 1763-02-22 S | +0.0273 / 2.46 / +11.34 on 1895-02-05 S |
| D | 10 | +0.027 / 1.436 / +7.359 on 1391-02-22 S | +0.0272 / 1.532 / +7.057 on 1409-03-06 R |
| D | 13 | +0.0268 / 0.8559 / +4.154 on 1002-03-02 S | +0.0271 / 0.9007 / +4.826 on 1265-11-02 S |
| D | 16 | +0.0268 / 0.6721 / +4.299 on 1081-05-15 S | +0.0271 / 0.7075 / +3.139 on 1834-02-20 R |
| D | 20 | +0.0266 / 0.4473 / +2.611 on 1677-03-18 S | +0.0269 / 0.4693 / +2.378 on 1710-03-10 R |
| D | 30 | -0.000801 / 0.7231 / -560.1 on 1762-08-16 S | +3.36e-05 / 0.2234 / +1.091 on 1240-02-13 R |
| D | 40 | +2.15e-05 / 0.1149 / +2.327 on 1677-03-18 S | +8.43e-06 / 0.1206 / -0.6065 on 1228-10-24 S |
| E | 5 | +0.0865 / 5.775 / -728.3 on 2002-04-21 S | +0.0989 / 5.573 / -22.4 on 2082-09-29 S |
| E | 8 | +0.0916 / 2.728 / -548 on 2020-08-24 R | +0.0968 / 2.452 / +11.57 on 2081-02-18 S |
| E | 10 | +0.0916 / 2.034 / -548.8 on 2020-08-24 R | +0.0968 / 1.536 / +7.137 on 1913-02-16 S |
| E | 13 | +0.0928 / 1.672 / -547.3 on 2020-08-24 R | +0.0974 / 0.9068 / +4.03 on 1913-02-16 S |
| E | 16 | +0.0928 / 1.582 / -546.2 on 2020-08-24 R | +0.0974 / 0.7141 / +3.181 on 2095-03-02 S |
| E | 20 | +0.0927 / 1.503 / -547.4 on 2020-08-24 R | +0.104 / 2.561 / +945.2 on 1981-01-03 S |
| E | 30 | -0.00411 / 1.45 / -548.1 on 2020-08-24 R | -0.000411 / 0.223 / -1.078 on 1990-11-05 S |
| E | 40 | -0.00379 / 1.438 / -548 on 2020-08-24 R | -8.2e-05 / 0.121 / -0.598 on 1936-11-01 S |
| F | 5 | +0.154 / 5.255 / -23.35 on 2121-10-03 R | +0.156 / 5.565 / -22.75 on 2325-09-30 R |
| F | 8 | +0.154 / 2.325 / +11.58 on 2453-02-18 S | +0.156 / 2.454 / +11.59 on 2528-02-16 R |
| F | 10 | +0.154 / 1.45 / +7.309 on 2506-03-05 S | +0.155 / 1.712 / -587.5 on 2415-06-11 S |
| F | 13 | +0.154 / 0.8725 / +4.345 on 2621-02-23 S | +0.156 / 0.9175 / +4.189 on 2863-06-20 R |
| F | 16 | +0.154 / 0.6916 / +3.338 on 2692-02-20 S | +0.156 / 0.7268 / +3.25 on 2878-03-06 R |
| F | 20 | +0.154 / 0.4718 / +2.445 on 2975-03-13 S | +0.156 / 0.4936 / +2.422 on 2993-03-23 R |
| F | 30 | +3.2e-05 / 0.2125 / -1.157 on 2158-11-09 R | -0.00087 / 0.7096 / -537.1 on 2405-06-10 R |
| F | 40 | -1.81e-05 / 0.1158 / -0.6027 on 2865-10-28 R | -7.41e-05 / 0.1214 / -0.6084 on 2493-10-27 S |
| All | 5 | -0.0647 / 5.354 / -904 on 1403-11-17 R | -0.0656 / 5.624 / +23.16 on -0750-03-06 S |
| All | 8 | -0.0642 / 2.394 / +773.6 on 0632-11-28 S | -0.0646 / 2.472 / -11.78 on -1439-11-15 S |
| All | 10 | -0.0644 / 1.468 / -548.8 on 2020-08-24 R | -0.0652 / 1.567 / -587.5 on 2415-06-11 S |
| All | 13 | -0.0644 / 0.9127 / -547.3 on 2020-08-24 R | -0.0646 / 0.9115 / +4.826 on 1265-11-02 S |
| All | 16 | -0.0644 / 0.7444 / -546.2 on 2020-08-24 R | -0.0646 / 0.7223 / -3.296 on -1285-10-11 S |
| All | 20 | -0.0644 / 0.5534 / -547.4 on 2020-08-24 R | -0.0643 / 0.7059 / +945.2 on 1981-01-03 S |
| All | 30 | -0.000304 / 0.461 / -560.1 on 1762-08-16 S | -0.000125 / 0.361 / -537.1 on 2405-06-10 R |
| All | 40 | -0.000147 / 0.3088 / -548 on 2020-08-24 R | +4.14e-05 / 0.1201 / +0.6104 on -1051-02-05 R |

</details>

<details>
<summary>Returned rise and set at 70°N</summary>

| Era | N | Sun (ms) | Moon (ms) |
| --- | --- | --- | --- |
| A | 5 | -0.231 / 10.55 / +435.9 on -1601-07-31 R | -0.143 / 11.6 / -2192 on -1115-12-27 R |
| A | 8 | -0.188 / 4.867 / +253.9 on -1601-07-31 R | -0.203 / 4.514 / -436.8 on -1115-12-27 R |
| A | 10 | -0.129 / 2.97 / +141.4 on -1601-07-31 R | -0.203 / 2.683 / +159.9 on -1115-12-27 R |
| A | 13 | -0.128 / 1.744 / +82.11 on -1601-07-31 R | -0.209 / 1.661 / -147.8 on -1720-08-14 S |
| A | 16 | -0.128 / 1.375 / -48.4 on -1546-05-16 S | -0.21 / 1.37 / -151.1 on -1248-01-06 R |
| A | 20 | -0.128 / 0.9414 / -42.97 on -1473-07-31 R | -0.209 / 0.9915 / -96.34 on -1248-01-06 R |
| A | 30 | +8.24e-05 / 0.4187 / +14.28 on -1319-05-16 S | -0.00145 / 0.4159 / -44.95 on -1115-12-27 R |
| A | 40 | +7.28e-05 / 0.2331 / +9.171 on -1601-07-31 R | -0.00167 / 0.2549 / -54.44 on -1115-12-27 R |
| B | 5 | -0.193 / 10.89 / +496.9 on -0171-07-30 R | -0.154 / 10.72 / +627.2 on -0114-02-26 S |
| B | 8 | -0.155 / 4.845 / +237.4 on -0171-07-30 R | -0.177 / 4.386 / -328.2 on -0942-12-13 S |
| B | 10 | -0.114 / 3.001 / +185.2 on -0171-07-30 R | -0.179 / 2.844 / +198.6 on -0420-03-08 S |
| B | 13 | -0.115 / 1.779 / +99.26 on -0171-07-30 R | -0.182 / 1.671 / -98.53 on -0452-12-15 R |
| B | 16 | -0.115 / 1.411 / -104.6 on -0047-01-17 S | -0.183 / 1.351 / -78.89 on -0427-09-12 S |
| B | 20 | -0.115 / 0.9773 / -88.31 on -0113-01-17 S | -0.182 / 0.9942 / -84.72 on -0006-03-18 R |
| B | 30 | +3.49e-05 / 0.439 / +34.03 on -0080-01-18 S | -0.00121 / 0.4204 / +33.63 on -0622-10-25 S |
| B | 40 | +4.14e-05 / 0.2368 / +12.46 on -0080-01-18 S | -0.0015 / 0.2385 / -17.13 on -0078-04-08 S |
| C | 5 | -0.095 / 11.04 / -624.7 on 0246-01-17 S | -0.0808 / 10.55 / -1171 on 0388-11-07 R |
| C | 8 | -0.0772 / 4.867 / +241.8 on 0799-01-17 S | -0.0877 / 4.461 / -702.2 on 0388-11-07 R |
| C | 10 | -0.0583 / 2.978 / +145.4 on 0926-07-29 R | -0.0892 / 2.725 / -370.9 on 0388-11-07 R |
| C | 13 | -0.0589 / 1.789 / +122.6 on 0865-01-16 S | -0.0903 / 1.604 / -145.1 on 0388-11-07 R |
| C | 16 | -0.059 / 1.404 / +92.62 on 0865-01-16 S | -0.0906 / 1.297 / -52.96 on 0084-08-03 S |
| C | 20 | -0.059 / 0.9446 / -51.79 on 0279-01-17 S | -0.0909 / 0.9145 / -42.85 on 0500-08-11 R |
| C | 30 | +3.48e-05 / 0.4407 / -21.99 on 0246-01-17 S | -0.000542 / 0.4131 / +21.33 on 0330-09-19 S |
| C | 40 | -7.39e-06 / 0.233 / -10.14 on 0246-01-17 S | -0.000732 / 0.2359 / +17.93 on 0388-11-07 R |
| D | 5 | +0.0268 / 10.84 / +445.7 on 1059-01-17 S | +0.0305 / 10.83 / -1345 on 1685-06-20 S |
| D | 8 | +0.0215 / 4.768 / +281 on 1059-01-17 S | +0.0289 / 4.484 / -658.1 on 1685-06-20 S |
| D | 10 | +0.0162 / 2.959 / +192.9 on 1059-01-17 S | +0.027 / 2.78 / -443.8 on 1685-06-20 S |
| D | 13 | +0.0173 / 1.744 / +89.58 on 1059-01-17 S | +0.0278 / 1.698 / -299 on 1685-06-20 S |
| D | 16 | +0.0173 / 1.373 / +62.31 on 1698-05-15 S | +0.0273 / 1.322 / -144.7 on 1685-06-20 S |
| D | 20 | +0.0173 / 0.9233 / +58.56 on 1499-11-25 R | +0.0269 / 0.8988 / -59.69 on 1685-06-20 S |
| D | 30 | -1.07e-06 / 0.4426 / +23.54 on 1092-01-17 S | +0.000472 / 0.4653 / +97.22 on 1434-07-23 R |
| D | 40 | +1.01e-05 / 0.236 / +12.42 on 1684-11-24 R | +0.000269 / 0.2353 / +19.04 on 1434-07-23 R |
| E | 5 | +0.104 / 11.2 / +643.4 on 2017-11-25 R | +0.0783 / 10.56 / +576.9 on 1972-12-17 S |
| E | 8 | +0.0842 / 4.816 / +149.6 on 1992-01-17 S | +0.0989 / 4.335 / +322.3 on 1972-12-17 S |
| E | 10 | +0.0667 / 2.978 / +88.46 on 1992-01-17 S | +0.0971 / 2.702 / +163.5 on 1972-12-17 S |
| E | 13 | +0.0616 / 1.745 / +46.48 on 1992-01-17 S | +0.0984 / 1.554 / +95.69 on 1972-12-17 S |
| E | 16 | +0.0618 / 1.365 / +43.04 on 2091-11-25 R | +0.0975 / 1.257 / +45.57 on 1944-08-03 S |
| E | 20 | +0.0619 / 0.9401 / +49.44 on 2091-11-25 R | +0.0967 / 0.8819 / +39.35 on 1972-12-17 S |
| E | 30 | -0.000248 / 0.4443 / +19.06 on 2091-11-25 R | +0.000497 / 0.4038 / -16.78 on 1984-07-23 S |
| E | 40 | -0.00018 / 0.2353 / +8.35 on 2091-11-25 R | +0.000609 / 0.2306 / +8.542 on 1918-08-14 R |
| F | 5 | +0.165 / 10.62 / +641.5 on 2272-11-25 R | +0.155 / 10.04 / +582.6 on 2521-03-06 S |
| F | 8 | +0.133 / 4.663 / -250.9 on 2932-05-15 S | +0.151 / 4.124 / +180.8 on 2521-03-06 S |
| F | 10 | +0.101 / 2.966 / +230.6 on 2741-11-26 R | +0.152 / 2.637 / +130.7 on 2748-04-22 S |
| F | 13 | +0.102 / 1.789 / +203.7 on 2741-11-26 R | +0.152 / 1.572 / +71.17 on 2642-06-02 R |
| F | 16 | +0.102 / 1.395 / +102.3 on 2741-11-26 R | +0.152 / 1.296 / +54.95 on 2337-11-23 R |
| F | 20 | +0.102 / 0.9372 / +75.13 on 2741-11-26 R | +0.152 / 0.9203 / +58.11 on 2748-04-22 S |
| F | 30 | -4.27e-05 / 0.4407 / +40.22 on 2741-11-26 R | +0.00131 / 0.4057 / -38.47 on 2452-12-29 R |
| F | 40 | -0.00221 / 1.467 / -956 on 2996-03-17 R | +0.00125 / 0.2258 / -9.911 on 2450-12-30 R |
| All | 5 | -0.0634 / 10.81 / +643.4 on 2017-11-25 R | -0.0381 / 10.76 / -2192 on -1115-12-27 R |
| All | 8 | -0.0514 / 4.806 / +281 on 1059-01-17 S | -0.0561 / 4.396 / -702.2 on 0388-11-07 R |
| All | 10 | -0.0356 / 2.975 / +230.6 on 2741-11-26 R | -0.0569 / 2.734 / -443.8 on 1685-06-20 S |
| All | 13 | -0.0354 / 1.768 / +203.7 on 2741-11-26 R | -0.0586 / 1.638 / -299 on 1685-06-20 S |
| All | 16 | -0.0354 / 1.391 / -104.6 on -0047-01-17 S | -0.0591 / 1.325 / -151.1 on -1248-01-06 R |
| All | 20 | -0.0354 / 0.9452 / -88.31 on -0113-01-17 S | -0.0592 / 0.9433 / -96.34 on -1248-01-06 R |
| All | 30 | +1.2e-05 / 0.4366 / +40.22 on 2741-11-26 R | -0.000289 / 0.4233 / +97.22 on 1434-07-23 R |
| All | 40 | -0.00039 / 0.6626 / -956 on 2996-03-17 R | -0.000472 / 0.2382 / -54.44 on -1115-12-27 R |

</details>
