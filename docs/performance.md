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
| Core | 35,656 | 26,960 | 0 | 62,616 | 64,437 |
| Core + astro | 54,140 | 36,280 | 704 | 91,124 | 93,467 |
| Core + astro + planets | 64,212 | 2,142,600 | 1,344 | 2,208,156 | 2,210,664 |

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
Location-dependent cases use 53.9006° N, 27.559° E unless indicated.
The harness consumes the outputs and varies the arguments. These are batch
averages under favourable conditions. Individual searches can take longer,
particularly when the distance to the next event varies.

| Call or workload | `-O2` | `-Os` |
|---|---:|---:|
| `mdcGmst` | 8.898 ns | 2.860 ns |
| `mdcLmst` | 12.269 ns | 5.562 ns |
| `mdcMoonEcliptic` | 677.737 ns | 981.850 ns |
| `mdcSunEcliptic` | 500.367 ns | 480.354 ns |
| `mdcMoonEquatorial` | 701.069 ns | 1.040 µs |
| `mdcElongation` | 817.733 ns | 1.121 µs |
| `mdcMoonSemidiameter` | 681.398 ns | 984.212 ns |
| `mdcSunSemidiameter` | 491.348 ns | 483.765 ns |
| `mdcPhaseOctant` | 831.971 ns | 1.143 µs |
| `mdcPhaseInfo` | 903.348 ns | 1.199 µs |
| `mdcEarthshine` | 881.690 ns | 1.191 µs |
| `mdcMoonHorizontal` | 757.198 ns | 1.088 µs |
| `mdcMoonBrightLimbAngle` | 1.203 µs | 1.517 µs |
| `mdcNutation` | 317.321 ns | 397.256 ns |
| `mdcGast` | 648.027 ns | 870.804 ns |
| `mdcLast` | 688.860 ns | 896.998 ns |
| `mdcChartAngles` | 649.358 ns | 746.869 ns |
| `mdcHouseCusps` (Placidus) | 3.040 µs | 3.349 µs |
| `mdcHouseCusps` (Placidus, 66 N) | 3.325 µs | 3.614 µs |
| `mdcAyanamsa` | 182.508 ns | 165.615 ns |
| `mdcMoonNode` (mean) | 517.900 ns | 469.375 ns |
| `mdcMoonNode` (true) | 2.172 µs | 2.942 µs |
| `mdcNextSunLongitude` | 3.289 µs | 3.171 µs |
| `mdcNextSunLongitudeSidereal` | 2.267 µs | 2.098 µs |
| `mdcNextMoonLongitudeSidereal` | 3.388 µs | 5.523 µs |
| `mdcConstellation` | 353.852 ns | 413.346 ns |
| `mdcZodiacConstellation` | 481.040 ns | 526.635 ns |
| `mdcZodiacConstellationStarts` | 487.613 ns | 517.385 ns |
| `mdcNextSunZodiacConstellation` | 3.239 µs | 3.303 µs |
| `mdcNextMoonZodiacConstellation` | 4.346 µs | 6.561 µs |
| `mdcNextLunarEclipse` | 36.711 µs | 50.398 µs |
| `mdcNextSolarEclipse` | 83.717 µs | 108.868 µs |
| `mdcPlanetEcliptic` (Mercury) | 2.277 µs | 3.176 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.757 µs | 2.621 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.519 µs | 6.288 µs |
| `mdcNextPlanetStation` (Mercury) | 75.507 µs | 105.122 µs |
| `mdcNextPlanetStation` (Mars) | 144.972 µs | 201.986 µs |
| `mdcNextRetrogradeCycle` (Mars) | 323.350 µs | 446.823 µs |
| `mdcPlanetEcliptic` (Chiron) | 1.780 µs | 2.650 µs |
| `mdcNextPlanetStation` (Chiron) | 42.251 µs | 62.254 µs |
| `mdcNextPlanetZodiacIngress` (Mercury) | 74.720 µs | 102.461 µs |
| `mdcNextPlanetZodiacIngress` (Pluto) | 326.448 µs | 490.187 µs |
| `mdcAspects` (12 points, default set) | 472.137 ns | 531.829 ns |
| `mdcHouseCusps` (Porphyry) | 706.312 ns | 780.606 ns |
| `mdcMoonAge` | 3.771 µs | 4.823 µs |
| `mdcMostRecentNewMoon` | 3.783 µs | 4.865 µs |
| `mdcNextPhaseAfter` | 4.386 µs | 5.609 µs |
| `mdcNextOctantAfter` | 8.936 µs | 11.435 µs |
| `mdcNextZodiacIngress` | 3.350 µs | 4.518 µs |
| `mdcNextMoonLongitude` | 4.857 µs | 6.598 µs |
| `mdcMoonRiseSet` | 15.465 µs | 21.033 µs |
| `mdcSunRiseSet` | 11.689 µs | 10.870 µs |
| `mdcMoonNextRise` | 9.444 µs | 12.868 µs |
| `mdcNextLunarDayStart` | 13.744 µs | 17.901 µs |
| `mdcLunarDayNumber` | 107.087 µs | 141.283 µs |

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
