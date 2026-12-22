# MoonDataCalculator

MoonDataCalculator is an embeddable C++17 library for developers building calendars,
sky displays and charts. Its C interface works offline. All ephemeris data needed at
run time are compiled into the modules you link.

| Link | Include | What you can calculate |
|---|---|---|
| `mcApi` | [mdc.h](src/mdc.h) | Sun and Moon positions and geographic subpoints, lunar parallactic angle, illumination, physical phase angle, phase events, octants, the phase name of a day by two systems, USNO day names, rise and set in variable windows, twilight, next and windowed Moon transits, complete lunar days including polar gaps, tithis, previous and next Moon longitude crossings and mean sidereal time |
| `mcApiAstro` | [mdc_astro.h](src/mdc_astro.h) | Seasons, previous and next Sun crossings, sign lookup and complete Sun and Moon sign intervals, sidereal longitudes with four ayanamsas, lunar and solar eclipses with contacts and local visibility, constellations, apparent sidereal time, chart angles, the Lot of Fortune by day and night, house cusps and assignment by longitude, aspects, lunar nodes and mean or osculating apogee as an element or a sky direction |
| `mcApiPlanets` | [mdc_planets.h](src/mdc_planets.h) | Positions, rates, stations, retrograde cycles and tropical sign changes for Mercury through Pluto, excluding Earth, plus Chiron, Ceres, Pallas, Juno and Vesta. Exact Moon aspects to these bodies and the Sun. Void-of-course intervals, from the Moon's last exact aspect in a sign until it leaves the sign |

Each optional module depends only on the core. The Sun is fitted directly to JPL DE441.
The Moon combines a lunar series with a DE441 fit. Both directions are apparent,
including light time. The planet tables represent DE441 and the small-body tables use
JPL Horizons. Positions share an IAU 2006 frame and a common nutation model.
[Where the results come from](docs/sources.md) names, for every result, the authority
whose data or definition it uses and how closely it matches that authority.

## Read a phase and the Moon's age

The phase fraction measures progress in longitude around the cycle. The illuminated
fraction measures the visible disc. Age requires a separate search for the latest new moon.

```c
#include "src/mdc.h"
#include <stdio.h>

int main(void) {
    double t = 0.0;  /* 2000-01-01 11:58:56 UTC */
    double phase, lit, days;
    if (mdcPhaseInfo(t, &phase, &lit) || mdcMoonAge(t, &days))
        return 1;
    printf("Cycle %.3f, lit %.1f%%, age %.2f days\n", phase, 100 * lit, days);
    return 0;
}
```

The library is written in C++, so compile this file as C and link it with a C++ compiler. With
the example saved as `moon.c` in the repository root, run in Bash:

```bash
. tests/sources.sh
clang -std=c99 -I. -c moon.c -o moon.o
clang++ -std=c++17 -O2 -I. moon.o $MDC_CORE_SRCS -o moon
./moon
```

For Unix timestamps, use `t = unixSeconds - 946727936.0`. The library treats the
input clock as UT1 and applies a model of ΔT internally. Pass radians and use east-positive
longitude. Read [time and coordinates](docs/time-and-coordinates.md) before comparing
civil times, especially for historical or future dates.

## Build and test

From the repository root with CMake 3.13 or later and a C++17 compiler, build the
static libraries and run the [demo](demo.cpp). The same sources build with Emscripten
for WebAssembly and with the Android NDK; the [test guide](tests/README.md) has the
commands.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/mcApi-demo
```

With a multi-config generator such as Visual Studio or Xcode, the demo is in
`build/Release/` instead.

For a direct build, run the following in Bash. Add `$MDC_ASTRO_SRCS` or
`$MDC_PLANETS_SRCS` for programs that use those modules.

```bash
. tests/sources.sh
clang++ -std=c++17 -O2 -I. demo.cpp $MDC_CORE_SRCS -o demo
./demo
bash tests/run_tests.sh
bash tests/check_exports.sh
```

The [test guide](tests/README.md) covers reference data, offline input validation
and regression checks.
[Performance](docs/performance.md) gives native and WebAssembly sizes and timings
for the native calls.

## Engineering contract

- Functions have C linkage, use caller-owned output storage and return an integer
  status. Check it before reading any output. An absent local event is a successful
  result with a NaN time.
- The library allocates no heap storage, throws no exceptions and maintains no mutable
  global state. Calls can run concurrently with separate output buffers. Results depend
  on the arguments and floating-point implementation. No clock, network or file access
  is required.
- Do not build with `-ffast-math` or `-ffinite-math-only`: an absent event is NaN, and
  the searches test for it.
- The input interval is −40 through +10 Julian centuries from the engine epoch.
  The five small bodies cover 1600–2500. Search limits and continuation rules vary by
  function. See the [API guide](docs/api.md).
- Accuracy depends on the observable, epoch, reference frame and time scale.
  [Measured accuracy](docs/accuracy.md) separates errors at equal Terrestrial Time
  from differences against published almanac times.
- Not included: topocentric or heliocentric planets, other asteroids, eclipse path maps,
  house systems other than Placidus, Porphyry and Whole Sign, and ayanamsas other
  than Lahiri, Fagan–Bradley, Krishnamurti and Raman.

See the [documentation index](docs/README.md), [definitions](docs/conventions.md),
[data sources](docs/sources.md), [primary references](docs/references.md),
[changes in each release](CHANGELOG.md), [contribution guide](CONTRIBUTING.md) and
[licence and credits](LICENSE).
