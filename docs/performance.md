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
| Core | 40,936 | 26,976 | 0 | 67,912 | 68,381 |
| Core + astro | 72,828 | 37,032 | 704 | 110,564 | 106,126 |
| Core + astro + planets | 84,832 | 2,409,304 | 1,600 | 2,495,736 | 2,491,073 |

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
| `mdcGmst` | 5.140 ns | 3.290 ns |
| `mdcLmst` | 6.700 ns | 7.033 ns |
| `mdcMoonEcliptic` | 700.377 ns | 962.256 ns |
| `mdcSunEcliptic` | 495.117 ns | 455.402 ns |
| `mdcMoonEquatorial` | 716.873 ns | 1.003 µs |
| `mdcSunEquatorial` | 522.808 ns | 485.971 ns |
| `mdcElongation` | 844.737 ns | 1.087 µs |
| `mdcElongationPrecise` | 866.406 ns | 1.119 µs |
| `mdcMoonSemidiameter` | 687.846 ns | 947.504 ns |
| `mdcSunSemidiameter` | 507.354 ns | 454.996 ns |
| `mdcPhaseOctant` | 846.546 ns | 1.097 µs |
| `mdcPhaseUsno` | 897.629 ns | 1.149 µs |
| `mdcTithi` | 8.050 µs | 10.184 µs |
| `mdcPhaseInfo` | 906.212 ns | 1.135 µs |
| `mdcEarthshine` | 920.119 ns | 1.159 µs |
| `mdcMoonHorizontal` | 782.927 ns | 1.047 µs |
| `mdcSunHorizontal` | 587.865 ns | 533.117 ns |
| `mdcMoonBrightLimbAngle` | 1.189 µs | 1.455 µs |
| `mdcNutation` | 309.248 ns | 384.748 ns |
| `mdcGast` | 656.042 ns | 773.315 ns |
| `mdcLast` | 643.969 ns | 782.360 ns |
| `mdcChartAngles` | 662.742 ns | 661.519 ns |
| `mdcHouseCusps` (Placidus) | 2.993 µs | 2.962 µs |
| `mdcHouseCusps` (Placidus, 66 N) | 3.279 µs | 3.281 µs |
| `mdcAyanamsa` (Lahiri) | 182.596 ns | 163.615 ns |
| `mdcAyanamsa` (Krishnamurti) | 169.725 ns | 161.702 ns |
| `mdcAyanamsa` (Raman) | 173.592 ns | 152.048 ns |
| `mdcMoonNode` (mean) | 512.500 ns | 464.579 ns |
| `mdcMoonNode` (true) | 2.174 µs | 2.944 µs |
| `mdcMoonApogee` (mean) | 519.727 ns | 461.625 ns |
| `mdcMoonApogee` (osculating) | 16.309 µs | 24.574 µs |
| `mdcNextSunLongitude` | 3.329 µs | 3.010 µs |
| `mdcNextSunLongitudeSidereal` (Lahiri) | 2.313 µs | 2.033 µs |
| `mdcNextSunLongitudeSidereal` (Krishnamurti) | 2.370 µs | 2.156 µs |
| `mdcNextSunLongitudeSidereal` (Raman) | 2.372 µs | 2.147 µs |
| `mdcNextMoonLongitudeSidereal` (Lahiri) | 3.475 µs | 5.245 µs |
| `mdcNextMoonLongitudeSidereal` (Krishnamurti) | 3.705 µs | 5.455 µs |
| `mdcNextMoonLongitudeSidereal` (Raman) | 3.709 µs | 5.529 µs |
| `mdcConstellation` | 365.887 ns | 407.258 ns |
| `mdcZodiacConstellation` | 514.102 ns | 498.990 ns |
| `mdcZodiacConstellationStarts` | 512.727 ns | 505.673 ns |
| `mdcNextSunZodiacConstellation` | 3.328 µs | 3.160 µs |
| `mdcNextMoonZodiacConstellation` | 4.471 µs | 6.410 µs |
| `mdcNextLunarEclipse` | 37.528 µs | 49.051 µs |
| `mdcLunarEclipseDetails` | 124.374 µs | 156.087 µs |
| `mdcLunarEclipseLocal` | 131.673 µs | 166.184 µs |
| `mdcNextSolarEclipse` | 84.472 µs | 105.023 µs |
| `mdcSolarEclipseLocal` | 131.651 µs | 158.218 µs |
| `mdcPlanetEcliptic` (Mercury) | 2.357 µs | 3.303 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.787 µs | 2.754 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.574 µs | 6.590 µs |
| `mdcNextPlanetStation` (Mercury) | 77.929 µs | 108.980 µs |
| `mdcNextPlanetStation` (Mars) | 151.992 µs | 209.138 µs |
| `mdcNextRetrogradeCycle` (Mars) | 336.065 µs | 461.338 µs |
| `mdcPlanetEcliptic` (Chiron) | 1.870 µs | 2.707 µs |
| `mdcPlanetEcliptic` (Pallas) | 1.909 µs | 2.751 µs |
| `mdcNextPlanetStation` (Ceres) | 57.591 µs | 85.671 µs |
| `mdcNextPlanetZodiacIngress` (Vesta) | 60.642 µs | 89.309 µs |
| `mdcNextPlanetStation` (Chiron) | 43.677 µs | 64.185 µs |
| `mdcNextPlanetZodiacIngress` (Mercury) | 77.691 µs | 105.082 µs |
| `mdcNextPlanetZodiacIngress` (Pluto) | 333.196 µs | 503.283 µs |
| `mdcMostRecentMoonAspect` (9 bodies, 5 angles) | 71.946 µs | 98.394 µs |
| `mdcNextMoonAspect` (9 bodies, 5 angles) | 71.606 µs | 99.435 µs |
| `mdcAspects` (12 points, default set) | 467.908 ns | 530.725 ns |
| `mdcHouseCusps` (Porphyry) | 670.231 ns | 693.640 ns |
| `mdcMoonAge` | 3.658 µs | 4.715 µs |
| `mdcMostRecentNewMoon` | 3.675 µs | 4.812 µs |
| `mdcNextPhaseAfter` | 4.281 µs | 5.504 µs |
| `mdcNextOctantAfter` | 8.701 µs | 11.900 µs |
| `mdcNextZodiacIngress` | 3.319 µs | 4.525 µs |
| `mdcNextMoonLongitude` | 4.760 µs | 6.749 µs |
| `mdcMostRecentMoonZodiacConstellation` | 4.382 µs | 6.691 µs |
| `mdcMostRecentMoonLongitudeSidereal` (Lahiri) | 3.593 µs | 5.778 µs |
| `mdcMostRecentMoonLongitude` | 4.903 µs | 6.854 µs |
| `mdcPhasesInRange` (one month) | 32.584 µs | 44.775 µs |
| `mdcMoonRiseSet` | 14.990 µs | 20.664 µs |
| `mdcSunRiseSet` | 11.272 µs | 11.010 µs |
| `mdcSunRiseSetWindow` (25 h) | 11.391 µs | 10.516 µs |
| `mdcMoonRiseSetWindow` (23 h) | 14.527 µs | 20.108 µs |
| `mdcSunAltitudeCrossings` (civil) | 11.854 µs | 10.976 µs |
| `mdcMoonTransit` | 12.417 µs | 17.141 µs |
| `mdcMoonNextRise` | 9.161 µs | 12.633 µs |
| `mdcNextLunarDayStart` | 13.079 µs | 17.552 µs |
| `mdcLunarDayNumber` | 100.488 µs | 137.297 µs |
| `mdcLunarDayBounds` | 120.346 µs | 165.076 µs |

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
