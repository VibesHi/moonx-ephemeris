# Performance and build size

For developers choosing modules or budgeting a calendar calculation, this page
gives native call costs and linked sizes. The results describe one arm64
macOS host. Measure again with the compiler, exports and inputs of your
target, especially for mobile or WebAssembly.

## Linked size

Bytes with Apple clang 21.0.0 and Emscripten 6.0.3-git. The native subtotal
adds the three named Mach-O sections. It excludes padding, stubs, unwind
information, headers and link metadata. The WebAssembly column counts
the complete `.wasm` file, excluding JavaScript.

| Linked modules | `__text` | `__TEXT,__const` | `__DATA_CONST,__const` | Native subtotal | WebAssembly |
|---|---:|---:|---:|---:|---:|
| Core | 44,988 | 27,024 | 0 | 72,012 | 71,614 |
| Core + astro | 78,860 | 37,128 | 704 | 116,692 | 116,711 |
| Core + astro + planets | 93,376 | 2,409,416 | 1,600 | 2,504,392 | 2,503,829 |

The core includes the position fits, horizon rotation coefficients and
shared nutation table. Most of the planets module is read-only ephemeris
data. With only core exports the WebAssembly binary was byte-identical
whether the linker received core sources or all three modules.

[tests/measure_sizes.sh](../tests/measure_sizes.sh) prints every figure in the table for the
current sources. Run it before and after a change. For one native row by hand, run in Bash from
the repository root, appending `$MDC_ASTRO_SRCS` or substituting `$MDC_SRCS` for the other rows.

```bash
. tests/sources.sh
mkdir -p tests/.build
clang++ -std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip \
    -shared $MDC_CORE_SRCS -o tests/.build/core.dylib
size -m tests/.build/core.dylib
```

The WebAssembly builds, in the script and in [the split check](../tests/check_wasm_split.sh), use
`em++ -Oz`, exceptions and RTTI disabled, modularized output for web and Node, and exports from
the selected headers plus `malloc` and `free`. Linkers, export choices and compiler versions
affect sizes.

## Native calls

[The benchmark](../tests/bench/bench.cpp) warms up each case with 2,000
calls, then reports the fastest of seven batches of 20,000 calls, divided
by the batch size. The unit is shown in each cell. The timed input begins
at engine second 820454464 and advances by 0.027321582 day per call.
Location-dependent cases use Greenwich, 51.48° N, 0° E, unless indicated.
The eclipse detail and local calls cycle over the first 32 eclipses of
the corresponding body after the starting instant. The global search
runs outside the timer.
The harness consumes the outputs and varies the arguments. These are batch
averages under favourable conditions. Individual searches can take longer,
particularly when the distance to the next event varies.

| Call or workload | `-O2` | `-Os` |
|---|---:|---:|
| `mdcGmst` | 5.717 ns | 2.456 ns |
| `mdcLmst` | 9.373 ns | 4.719 ns |
| `mdcMoonEcliptic` | 723.306 ns | 951.367 ns |
| `mdcSunEcliptic` | 525.744 ns | 451.188 ns |
| `mdcMoonEquatorial` | 733.735 ns | 985.600 ns |
| `mdcSunEquatorial` | 539.700 ns | 488.406 ns |
| `mdcElongation` | 865.092 ns | 1.082 µs |
| `mdcElongationPrecise` | 872.644 ns | 1.110 µs |
| `mdcMoonSemidiameter` | 717.452 ns | 955.846 ns |
| `mdcSunSemidiameter` | 523.504 ns | 461.242 ns |
| `mdcPhaseOctant` | 866.519 ns | 1.090 µs |
| `mdcPhaseUsno` | 938.933 ns | 1.160 µs |
| `mdcTithi` | 8.056 µs | 10.172 µs |
| `mdcPhaseInfo` | 930.094 ns | 1.149 µs |
| `mdcEarthshine` | 922.765 ns | 1.157 µs |
| `mdcMoonPhaseAngle` | 2.607 µs | 3.325 µs |
| `mdcMoonHorizontal` | 778.625 ns | 1.060 µs |
| `mdcSunHorizontal` | 592.794 ns | 538.319 ns |
| `mdcMoonBrightLimbAngle` | 1.202 µs | 1.434 µs |
| `mdcMoonParallacticAngle` | 787.252 ns | 1.075 µs |
| `mdcSunMoonSubpoints` | 1.253 µs | 1.499 µs |
| `mdcNutation` | 313.517 ns | 394.317 ns |
| `mdcGast` | 680.367 ns | 792.004 ns |
| `mdcLast` | 680.965 ns | 794.415 ns |
| `mdcChartAngles` | 626.617 ns | 650.819 ns |
| `mdcParsFortunae` | 2.421 µs | 2.683 µs |
| `mdcHouseCusps` (Placidus) | 3.085 µs | 3.181 µs |
| `mdcHouseOfLongitude` | 48.023 ns | 44.429 ns |
| `mdcHouseCusps` (Placidus, 66 N) | 3.361 µs | 3.317 µs |
| `mdcAyanamsa` (Lahiri) | 182.140 ns | 162.450 ns |
| `mdcAyanamsa` (Krishnamurti) | 175.540 ns | 157.777 ns |
| `mdcAyanamsa` (Raman) | 176.469 ns | 152.527 ns |
| `mdcMoonNode` (mean) | 502.885 ns | 456.802 ns |
| `mdcMoonNode` (true) | 2.204 µs | 2.979 µs |
| `mdcMoonApogee` (mean) | 499.804 ns | 466.158 ns |
| `mdcMoonApogee` (osculating) | 16.313 µs | 24.722 µs |
| `mdcMoonApogeeEcliptic` (mean) | 548.077 ns | 513.775 ns |
| `mdcMoonApogeeEcliptic` (osculating) | 16.178 µs | 24.720 µs |
| `mdcNextSunLongitude` | 3.295 µs | 3.011 µs |
| `mdcNextSunLongitudeSidereal` (Lahiri) | 2.290 µs | 2.089 µs |
| `mdcNextSunLongitudeSidereal` (Krishnamurti) | 2.365 µs | 2.165 µs |
| `mdcNextSunLongitudeSidereal` (Raman) | 2.369 µs | 2.161 µs |
| `mdcNextMoonLongitudeSidereal` (Lahiri) | 3.453 µs | 5.290 µs |
| `mdcNextMoonLongitudeSidereal` (Krishnamurti) | 3.663 µs | 5.489 µs |
| `mdcNextMoonLongitudeSidereal` (Raman) | 3.660 µs | 5.536 µs |
| `mdcConstellation` | 359.300 ns | 404.702 ns |
| `mdcZodiacConstellation` | 527.933 ns | 516.013 ns |
| `mdcZodiacConstellationStarts` | 513.842 ns | 511.277 ns |
| `mdcZodiacPosition` (tropical) | 25.363 ns | 30.154 ns |
| `mdcZodiacPosition` (Lahiri) | 195.523 ns | 190.229 ns |
| `mdcZodiacPosition` (KP) | 209.996 ns | 200.506 ns |
| `mdcZodiacPosition` (Raman) | 200.069 ns | 202.235 ns |
| `mdcZodiacPosition` (astronomical) | 521.656 ns | 520.623 ns |
| `mdcMoonSignBounds` (tropical) | 33.333 µs | 45.653 µs |
| `mdcMoonSignBounds` (Lahiri) | 40.664 µs | 50.735 µs |
| `mdcMoonSignBounds` (KP) | 40.745 µs | 51.785 µs |
| `mdcMoonSignBounds` (Raman) | 43.183 µs | 54.802 µs |
| `mdcMoonSignBounds` (astronomical) | 48.301 µs | 59.590 µs |
| `mdcSunSignBounds` (tropical) | 30.675 µs | 28.064 µs |
| `mdcSunSignBounds` (Lahiri) | 27.492 µs | 26.358 µs |
| `mdcSunSignBounds` (KP) | 27.948 µs | 26.996 µs |
| `mdcSunSignBounds` (Raman) | 41.402 µs | 39.190 µs |
| `mdcSunSignBounds` (astronomical) | 37.421 µs | 36.961 µs |
| `mdcNextSunZodiacConstellation` | 3.326 µs | 3.177 µs |
| `mdcNextMoonZodiacConstellation` | 4.412 µs | 6.366 µs |
| `mdcNextLunarEclipse` | 37.219 µs | 48.088 µs |
| `mdcLunarEclipseDetails` | 123.692 µs | 156.515 µs |
| `mdcLunarEclipseLocal` | 131.354 µs | 166.627 µs |
| `mdcNextSolarEclipse` | 84.977 µs | 105.580 µs |
| `mdcSolarEclipseLocal` | 133.233 µs | 157.409 µs |
| `mdcPlanetEcliptic` (Mercury) | 2.400 µs | 3.288 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.820 µs | 2.734 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.762 µs | 6.506 µs |
| `mdcNextPlanetStation` (Mercury) | 78.426 µs | 108.766 µs |
| `mdcNextPlanetStation` (Mars) | 148.729 µs | 209.440 µs |
| `mdcNextRetrogradeCycle` (Mars) | 331.659 µs | 460.932 µs |
| `mdcPlanetEcliptic` (Chiron) | 1.877 µs | 2.731 µs |
| `mdcPlanetEcliptic` (Pallas) | 1.908 µs | 2.772 µs |
| `mdcNextPlanetStation` (Ceres) | 57.892 µs | 86.257 µs |
| `mdcNextPlanetZodiacIngress` (Vesta) | 59.681 µs | 89.001 µs |
| `mdcNextPlanetStation` (Chiron) | 42.820 µs | 64.411 µs |
| `mdcNextPlanetZodiacIngress` (Mercury) | 76.303 µs | 105.221 µs |
| `mdcNextPlanetZodiacIngress` (Pluto) | 333.461 µs | 500.594 µs |
| `mdcMostRecentMoonAspect` (9 bodies, 5 angles) | 89.723 µs | 125.807 µs |
| `mdcNextMoonAspect` (9 bodies, 5 angles) | 90.623 µs | 126.879 µs |
| `mdcMoonVoidOfCourseInSign` (9 bodies, 5 angles, 48 h) | 424.642 µs | 595.517 µs |
| `mdcAspects` (12 points, default set) | 463.677 ns | 537.135 ns |
| `mdcHouseCusps` (Porphyry) | 688.698 ns | 719.340 ns |
| `mdcMoonAge` | 3.710 µs | 4.715 µs |
| `mdcMostRecentNewMoon` | 3.746 µs | 4.712 µs |
| `mdcNextPhaseAfter` | 4.311 µs | 5.467 µs |
| `mdcNextOctantAfter` | 8.653 µs | 11.065 µs |
| `mdcNextZodiacIngress` | 3.345 µs | 4.441 µs |
| `mdcNextMoonLongitude` | 4.761 µs | 6.446 µs |
| `mdcMostRecentMoonZodiacConstellation` | 4.494 µs | 6.481 µs |
| `mdcMostRecentMoonLongitudeSidereal` (Lahiri) | 3.646 µs | 5.560 µs |
| `mdcMostRecentSunLongitude` | 3.336 µs | 3.130 µs |
| `mdcMostRecentSunLongitudeSidereal` (Lahiri) | 2.290 µs | 2.129 µs |
| `mdcMostRecentSunLongitudeSidereal` (KP) | 2.387 µs | 2.222 µs |
| `mdcMostRecentSunLongitudeSidereal` (Raman) | 2.378 µs | 2.218 µs |
| `mdcMostRecentSunZodiacConstellation` | 3.333 µs | 3.246 µs |
| `mdcMostRecentMoonLongitude` | 4.883 µs | 6.637 µs |
| `mdcPhasesInRange` (one month) | 32.690 µs | 41.973 µs |
| `mdcMoonRiseSet` | 16.079 µs | 21.925 µs |
| `mdcSunRiseSet` | 11.343 µs | 10.303 µs |
| `mdcSunRiseSetWindow` (25 h) | 11.345 µs | 10.325 µs |
| `mdcMoonRiseSetWindow` (23 h) | 16.014 µs | 21.719 µs |
| `mdcSunAltitudeCrossings` (civil) | 11.871 µs | 10.849 µs |
| `mdcMoonTransit` | 12.373 µs | 16.839 µs |
| `mdcNextMoonTransit` (upper) | 7.711 µs | 10.678 µs |
| `mdcNextMoonTransit` (lower) | 7.735 µs | 10.593 µs |
| `mdcMoonTransitsWindow` (25 h) | 26.733 µs | 36.630 µs |
| `mdcMoonNextRise` | 9.719 µs | 13.305 µs |
| `mdcNextLunarDayStart` | 13.548 µs | 18.169 µs |
| `mdcLunarDayNumber` | 101.519 µs | 138.381 µs |
| `mdcLunarDayBounds` | 121.469 µs | 164.148 µs |
| `mdcLunarDayInterval` | 121.591 µs | 164.419 µs |
| `mdcLunarDayInterval` (North Pole) | 80.644 µs | 107.351 µs |

The Krishnamurti and Raman cases shift the timing grid back 36,525 days to exercise
interpolation inside both tables. The Moon aspect cases use the Sun and Mercury through Pluto excluding Earth, with
angles of 0°, 60°, 90°, 120° and 180°.

### Reproduce the timings

Run in Bash from the repository root. Each executable measures the cases
above. The harness covers selected argument sets and entry points. It
does not measure WebAssembly speed, startup time or memory use.

```bash
. tests/sources.sh
mkdir -p tests/.build
for opt in O2 Os; do
    clang++ -std=c++17 -$opt -I. tests/bench/bench.cpp $MDC_SRCS -o "tests/.build/bench-$opt"
    "tests/.build/bench-$opt"
done
```

For the algorithms behind these costs see [phases](phases-and-new-moon.md),
[the local crossing scanner](rise-set.md) and [the module layout](architecture.md).
