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
| Core | 40,728 | 26,976 | 0 | 67,704 | 68,312 |
| Core + astro | 70,400 | 37,032 | 704 | 108,136 | 105,774 |
| Core + astro + planets | 82,332 | 2,409,304 | 1,600 | 2,493,236 | 2,490,705 |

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
| `mdcGmst` | 3.458 ns | 2.660 ns |
| `mdcLmst` | 5.673 ns | 5.181 ns |
| `mdcMoonEcliptic` | 698.850 ns | 947.975 ns |
| `mdcSunEcliptic` | 511.565 ns | 465.425 ns |
| `mdcMoonEquatorial` | 734.185 ns | 987.727 ns |
| `mdcSunEquatorial` | 542.319 ns | 504.492 ns |
| `mdcElongation` | 860.763 ns | 1.085 µs |
| `mdcElongationPrecise` | 866.444 ns | 1.101 µs |
| `mdcMoonSemidiameter` | 709.379 ns | 952.210 ns |
| `mdcSunSemidiameter` | 516.188 ns | 462.421 ns |
| `mdcPhaseOctant` | 846.627 ns | 1.085 µs |
| `mdcPhaseUsno` | 924.065 ns | 1.182 µs |
| `mdcTithi` | 7.064 µs | 9.098 µs |
| `mdcPhaseInfo` | 921.435 ns | 1.146 µs |
| `mdcEarthshine` | 931.660 ns | 1.144 µs |
| `mdcMoonHorizontal` | 786.210 ns | 1.069 µs |
| `mdcSunHorizontal` | 595.944 ns | 552.875 ns |
| `mdcMoonBrightLimbAngle` | 1.216 µs | 1.472 µs |
| `mdcNutation` | 312.373 ns | 370.600 ns |
| `mdcGast` | 677.167 ns | 834.683 ns |
| `mdcLast` | 684.673 ns | 837.127 ns |
| `mdcChartAngles` | 661.269 ns | 696.879 ns |
| `mdcHouseCusps` (Placidus) | 3.173 µs | 3.229 µs |
| `mdcHouseCusps` (Placidus, 66 N) | 3.462 µs | 3.411 µs |
| `mdcAyanamsa` (Lahiri) | 179.037 ns | 158.200 ns |
| `mdcAyanamsa` (Krishnamurti) | 177.921 ns | 159.990 ns |
| `mdcAyanamsa` (Raman) | 176.060 ns | 158.825 ns |
| `mdcMoonNode` (mean) | 522.667 ns | 461.087 ns |
| `mdcMoonNode` (true) | 2.199 µs | 2.963 µs |
| `mdcMoonApogee` (mean) | 514.421 ns | 598.794 ns |
| `mdcMoonApogee` (osculating) | 16.482 µs | 33.531 µs |
| `mdcNextSunLongitude` | 3.367 µs | 3.042 µs |
| `mdcNextSunLongitudeSidereal` (Lahiri) | 2.337 µs | 2.091 µs |
| `mdcNextSunLongitudeSidereal` (Krishnamurti) | 2.412 µs | 2.198 µs |
| `mdcNextSunLongitudeSidereal` (Raman) | 2.439 µs | 2.210 µs |
| `mdcNextMoonLongitudeSidereal` (Lahiri) | 3.541 µs | 5.371 µs |
| `mdcNextMoonLongitudeSidereal` (Krishnamurti) | 3.761 µs | 5.614 µs |
| `mdcNextMoonLongitudeSidereal` (Raman) | 3.764 µs | 5.633 µs |
| `mdcConstellation` | 364.500 ns | 405.377 ns |
| `mdcZodiacConstellation` | 515.746 ns | 509.290 ns |
| `mdcZodiacConstellationStarts` | 519.717 ns | 511.656 ns |
| `mdcNextSunZodiacConstellation` | 3.382 µs | 3.187 µs |
| `mdcNextMoonZodiacConstellation` | 4.518 µs | 6.356 µs |
| `mdcNextLunarEclipse` | 38.057 µs | 49.817 µs |
| `mdcLunarEclipseDetails` | 126.118 µs | 160.438 µs |
| `mdcLunarEclipseLocal` | 134.033 µs | 171.057 µs |
| `mdcNextSolarEclipse` | 86.291 µs | 107.682 µs |
| `mdcSolarEclipseLocal` | 134.572 µs | 160.263 µs |
| `mdcPlanetEcliptic` (Mercury) | 2.447 µs | 3.375 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.841 µs | 2.776 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.822 µs | 6.657 µs |
| `mdcNextPlanetStation` (Mercury) | 79.894 µs | 110.999 µs |
| `mdcNextPlanetStation` (Mars) | 153.219 µs | 213.972 µs |
| `mdcNextRetrogradeCycle` (Mars) | 337.212 µs | 473.266 µs |
| `mdcPlanetEcliptic` (Chiron) | 1.863 µs | 2.813 µs |
| `mdcPlanetEcliptic` (Pallas) | 1.918 µs | 2.869 µs |
| `mdcNextPlanetStation` (Ceres) | 57.358 µs | 89.554 µs |
| `mdcNextPlanetZodiacIngress` (Vesta) | 61.081 µs | 90.956 µs |
| `mdcNextPlanetStation` (Chiron) | 43.981 µs | 65.644 µs |
| `mdcNextPlanetZodiacIngress` (Mercury) | 78.156 µs | 106.557 µs |
| `mdcNextPlanetZodiacIngress` (Pluto) | 508.813 µs | 495.681 µs |
| `mdcMostRecentMoonAspect` (9 bodies, 5 angles) | 71.863 µs | 101.508 µs |
| `mdcNextMoonAspect` (9 bodies, 5 angles) | 71.890 µs | 101.908 µs |
| `mdcAspects` (12 points, default set) | 454.719 ns | 563.792 ns |
| `mdcHouseCusps` (Porphyry) | 677.317 ns | 743.440 ns |
| `mdcMoonAge` | 3.693 µs | 4.708 µs |
| `mdcMostRecentNewMoon` | 3.691 µs | 4.759 µs |
| `mdcNextPhaseAfter` | 4.299 µs | 5.457 µs |
| `mdcNextOctantAfter` | 8.710 µs | 11.022 µs |
| `mdcNextZodiacIngress` | 3.267 µs | 4.382 µs |
| `mdcNextMoonLongitude` | 4.871 µs | 6.683 µs |
| `mdcMostRecentMoonZodiacConstellation` | 4.676 µs | 6.554 µs |
| `mdcMostRecentMoonLongitudeSidereal` (Lahiri) | 3.747 µs | 5.554 µs |
| `mdcMostRecentMoonLongitude` | 5.032 µs | 6.892 µs |
| `mdcPhasesInRange` (one month) | 32.856 µs | 42.615 µs |
| `mdcMoonRiseSet` | 15.276 µs | 20.952 µs |
| `mdcSunRiseSet` | 11.705 µs | 10.632 µs |
| `mdcSunRiseSetWindow` (25 h) | 11.626 µs | 10.644 µs |
| `mdcMoonRiseSetWindow` (23 h) | 14.895 µs | 20.416 µs |
| `mdcSunAltitudeCrossings` (civil) | 12.159 µs | 11.006 µs |
| `mdcMoonTransit` | 12.681 µs | 17.068 µs |
| `mdcMoonNextRise` | 9.294 µs | 12.687 µs |
| `mdcNextLunarDayStart` | 13.285 µs | 17.676 µs |
| `mdcLunarDayNumber` | 103.038 µs | 139.260 µs |
| `mdcLunarDayBounds` | 122.519 µs | 167.696 µs |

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
