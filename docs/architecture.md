# Architecture

For developers embedding or maintaining MoonX Ephemeris, this page maps the
public calls to the code and data they need.

## Linking and ownership

[CMake](../CMakeLists.txt) builds three static targets. [tests/sources.sh](../tests/sources.sh)
lists the same translation units for direct builds. Link either optional target
with `mcApi`, or link both. Neither optional target requires the other.

| Header | Entry points | Implementation |
|---|---|---|
| [mdc.h](../src/mdc.h) | [mdc.cpp](../src/mdc.cpp) | [core.cpp](../src/core.cpp), [math](../src/math/), [moon](../src/moon/), [sun](../src/sun/) |
| [mdc_astro.h](../src/mdc_astro.h) | [mdc_astro.cpp](../src/astro/mdc_astro.cpp) | [astro](../src/astro/) plus core |
| [mdc_planets.h](../src/mdc_planets.h) | [mdc_planets.cpp](../src/planets/mdc_planets.cpp) | [planets](../src/planets/) plus core |

The C wrappers validate arguments, convert units and write into caller-owned
storage. Computations use local variables and read-only tables. No initialization,
shared cache, heap allocation or cleanup is required. The C++17 implementation
can be built with exceptions disabled. Use a C++ linker even for C callers.

## From time to an event

1. The wrapper checks the engine time. The [time conversion](time-and-coordinates.md)
   provides UT for rotation and TT for the ephemeris.
2. The core evaluates the [solar fit](sun-position.md) and the
   [lunar series](moon-position.md) with its fit to JPL DE441.
   The optional planet module evaluates packed segments,
   forms the observer and target vectors and applies apparent-place corrections.
3. Position calculations share the Fukushima–Williams frame and position nutation.
   The astro module also exposes a separate IAU 2000B clock. For the local horizon
   the core uses a fit of GAST minus the Earth rotation angle.
4. Searches repeatedly evaluate the relevant continuous quantity. For example,
   phases use a longitude difference and local events use a limb height. The core
   shares its crossing scanner between fixed and variable windows, next rise
   and lunar days. These Moon searches share a time grid so the
   same rise supplies the count, bounds and next event. Local eclipse
   visibility uses the same limb criteria.
   The [API guide](api.md) describes the endpoint rules.

## Data and checks

The [Sun and Moon generator](../tools/sunmoon/README.md) produces the two fit
includes, the nutation argument indices and the horizon rotation coefficients.
[Planet and small-body tables](../tools/planets/README.md),
[annual ayanamsas](../tools/ayanamsa/README.md) and [constellation boundaries](../tools/constellations/README.md)
have their own generators. The compiler consumes the checked-in outputs directly.

Run `bash tests/run_tests.sh` for the native suite, including offline tests
of the input and documentation checks. `bash tests/check_exports.sh`
checks C headers, exports and module independence, and the version and changelog against the
latest release tag. With Emscripten installed,
`bash tests/check_wasm_split.sh` compares core-only exports built with each
source selection. `bash tests/run_all.sh` runs these and the other checks that a pull request
must pass. [Performance](performance.md) explains the size measurement.

The test-only Astronomy Engine copy checks shared arithmetic. The characterization
snapshot detects output changes. Astronomical comparisons and their limits are in
[accuracy](accuracy.md). See the
[third-party notices](../THIRD_PARTY_NOTICES.md).
