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
| `mdcGmst` | 3.577 ns | 11.479 ns |
| `mdcLmst` | 6.054 ns | 18.792 ns |
| `mdcMoonEcliptic` | 681.517 ns | 1.003 µs |
| `mdcSunEcliptic` | 498.417 ns | 469.527 ns |
| `mdcMoonEquatorial` | 706.154 ns | 1.042 µs |
| `mdcSunEquatorial` | 523.002 ns | 510.298 ns |
| `mdcElongation` | 827.971 ns | 1.113 µs |
| `mdcElongationPrecise` | 855.175 ns | 1.143 µs |
| `mdcMoonSemidiameter` | 675.600 ns | 971.421 ns |
| `mdcSunSemidiameter` | 506.960 ns | 466.785 ns |
| `mdcPhaseOctant` | 834.785 ns | 1.127 µs |
| `mdcPhaseUsno` | 925.881 ns | 1.196 µs |
| `mdcTithi` | 7.182 µs | 9.572 µs |
| `mdcPhaseInfo` | 896.252 ns | 1.207 µs |
| `mdcEarthshine` | 914.873 ns | 1.194 µs |
| `mdcMoonHorizontal` | 759.115 ns | 1.088 µs |
| `mdcSunHorizontal` | 586.415 ns | 548.144 ns |
| `mdcMoonBrightLimbAngle` | 1.197 µs | 1.488 µs |
| `mdcNutation` | 306.425 ns | 390.625 ns |
| `mdcGast` | 675.565 ns | 872.981 ns |
| `mdcLast` | 671.102 ns | 864.794 ns |
| `mdcChartAngles` | 656.381 ns | 707.925 ns |
| `mdcHouseCusps` (Placidus) | 3.044 µs | 3.227 µs |
| `mdcHouseCusps` (Placidus, 66 N) | 3.289 µs | 3.566 µs |
| `mdcAyanamsa` (Lahiri) | 177.023 ns | 163.250 ns |
| `mdcAyanamsa` (Krishnamurti) | 175.119 ns | 155.071 ns |
| `mdcAyanamsa` (Raman) | 174.998 ns | 157.035 ns |
| `mdcMoonNode` (mean) | 503.915 ns | 467.973 ns |
| `mdcMoonNode` (true) | 2.160 µs | 3.037 µs |
| `mdcMoonApogee` (mean) | 508.640 ns | 470.235 ns |
| `mdcMoonApogee` (osculating) | 16.157 µs | 25.606 µs |
| `mdcNextSunLongitude` | 3.284 µs | 3.090 µs |
| `mdcNextSunLongitudeSidereal` (Lahiri) | 2.293 µs | 2.101 µs |
| `mdcNextSunLongitudeSidereal` (Krishnamurti) | 2.359 µs | 2.222 µs |
| `mdcNextSunLongitudeSidereal` (Raman) | 2.353 µs | 2.218 µs |
| `mdcNextMoonLongitudeSidereal` (Lahiri) | 3.461 µs | 5.432 µs |
| `mdcNextMoonLongitudeSidereal` (Krishnamurti) | 3.667 µs | 5.758 µs |
| `mdcNextMoonLongitudeSidereal` (Raman) | 3.663 µs | 5.729 µs |
| `mdcConstellation` | 356.502 ns | 419.587 ns |
| `mdcZodiacConstellation` | 494.285 ns | 509.265 ns |
| `mdcZodiacConstellationStarts` | 504.977 ns | 513.915 ns |
| `mdcNextSunZodiacConstellation` | 3.327 µs | 3.256 µs |
| `mdcNextMoonZodiacConstellation` | 4.438 µs | 6.583 µs |
| `mdcNextLunarEclipse` | 37.506 µs | 49.959 µs |
| `mdcLunarEclipseDetails` | 124.102 µs | 162.469 µs |
| `mdcLunarEclipseLocal` | 132.146 µs | 173.137 µs |
| `mdcNextSolarEclipse` | 85.180 µs | 109.487 µs |
| `mdcSolarEclipseLocal` | 132.741 µs | 164.072 µs |
| `mdcPlanetEcliptic` (Mercury) | 2.441 µs | 3.415 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.850 µs | 2.817 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.823 µs | 6.764 µs |
| `mdcNextPlanetStation` (Mercury) | 80.039 µs | 113.129 µs |
| `mdcNextPlanetStation` (Mars) | 149.976 µs | 218.311 µs |
| `mdcNextRetrogradeCycle` (Mars) | 337.488 µs | 481.773 µs |
| `mdcPlanetEcliptic` (Chiron) | 1.901 µs | 2.818 µs |
| `mdcPlanetEcliptic` (Pallas) | 1.928 µs | 2.855 µs |
| `mdcNextPlanetStation` (Ceres) | 58.139 µs | 90.077 µs |
| `mdcNextPlanetZodiacIngress` (Vesta) | 61.452 µs | 92.703 µs |
| `mdcNextPlanetStation` (Chiron) | 44.426 µs | 66.954 µs |
| `mdcNextPlanetZodiacIngress` (Mercury) | 79.018 µs | 109.630 µs |
| `mdcNextPlanetZodiacIngress` (Pluto) | 336.412 µs | 522.732 µs |
| `mdcMostRecentMoonAspect` (9 bodies, 5 angles) | 73.494 µs | 103.109 µs |
| `mdcNextMoonAspect` (9 bodies, 5 angles) | 73.198 µs | 102.528 µs |
| `mdcAspects` (12 points, default set) | 463.806 ns | 548.404 ns |
| `mdcHouseCusps` (Porphyry) | 702.229 ns | 759.175 ns |
| `mdcMoonAge` | 3.807 µs | 4.907 µs |
| `mdcMostRecentNewMoon` | 3.793 µs | 4.928 µs |
| `mdcNextPhaseAfter` | 4.446 µs | 5.700 µs |
| `mdcNextOctantAfter` | 8.977 µs | 11.515 µs |
| `mdcNextZodiacIngress` | 3.341 µs | 4.611 µs |
| `mdcNextMoonLongitude` | 4.860 µs | 6.702 µs |
| `mdcMostRecentMoonZodiacConstellation` | 4.550 µs | 6.574 µs |
| `mdcMostRecentMoonLongitudeSidereal` (Lahiri) | 3.705 µs | 5.657 µs |
| `mdcMostRecentMoonLongitude` | 4.993 µs | 6.938 µs |
| `mdcPhasesInRange` (one month) | 33.618 µs | 43.751 µs |
| `mdcMoonRiseSet` | 15.358 µs | 21.066 µs |
| `mdcSunRiseSet` | 11.685 µs | 10.776 µs |
| `mdcSunRiseSetWindow` (25 h) | 11.774 µs | 10.803 µs |
| `mdcMoonRiseSetWindow` (23 h) | 14.884 µs | 20.609 µs |
| `mdcSunAltitudeCrossings` (civil) | 12.314 µs | 11.274 µs |
| `mdcMoonTransit` | 12.875 µs | 17.457 µs |
| `mdcMoonNextRise` | 9.404 µs | 12.901 µs |
| `mdcNextLunarDayStart` | 13.441 µs | 17.883 µs |
| `mdcLunarDayNumber` | 103.667 µs | 141.647 µs |
| `mdcLunarDayBounds` | 123.836 µs | 168.443 µs |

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
