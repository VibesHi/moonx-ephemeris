# MoonDataCalculator (mcApi)

Dependency-free C++11 library computing Moon/Sun data for embedding: ecliptic/equatorial/horizontal
positions, rise/set, moon phase quantities and phase-event instants, lunar days, zodiac ingresses,
sidereal time. The primary API since 2.0.0 is **[src/mdc.h](src/mdc.h)** — stateless `mdc*`
functions, C-valid header, thread-safe by construction ([docs/api-v2.md](docs/api-v2.md)).
The legacy `mc*` object API ([src/mcapi.h](src/mcapi.h), [docs/api.md](docs/api.md)) is
deprecated and will be removed in 3.0.0. Consumed via WASM on web and JNI on Android.


**⚠️ Accuracy status (measured 2026-09-02, unchanged code):** the underlying series are the
low-precision Montenbruck & Pfleger routines, so *times* computed by solving positions are minutes
off published almanacs — phase instants **−5…+7 min** (12.8 % minute-exact vs USNO 2020–2030),
rise/set **±5–23 min** (no refraction/semidiameter convention). Illuminated-fraction values are
accurate. The full trust table is [docs/accuracy.md](docs/accuracy.md); the planned fix is
[_analysis/01-handoff-phase-accuracy-fix.md](_analysis/01-handoff-phase-accuracy-fix.md).

## Quick start

```cpp
#include "src/mcapi.h"

void* api = malloc(mcGetApiBufferSize());
mcInit(api);
mcSetLocation(api, 27.559, 53.901);                 // lon E+, lat N+ (degrees)
mcSetTime(api, unixSeconds - 946727936.0, 3.0);     // seconds since 2000-01-01T11:58:56Z, tz hours

double phase, age, luminance;
mcGetPhaseInformation(api, phase, age, luminance);  // radians/fractions; see docs/api.md

mcDestroy(api); free(api);
```

Time convention, units, and every function's contract: [docs/api.md](docs/api.md).

## Build

```bash
# library + demo (CMake ≥ 3.5; Android SDK cmake works)
cmake -B build && cmake --build build && ./build/mcApi-demo

# or directly — the library is just these sources:
clang++ -std=c++17 -O2 -I. demo.cpp src/mcapi.cpp src/mcobject.cpp \
    src/sun/sunpos.cpp src/moon/moonpos.cpp src/math/utils.cpp src/math/transform.cpp -o demo
```

## Tests

```bash
tests/run_tests.sh            # builds and runs the whole suite natively
tests/coverage.sh             # same + line-coverage report (llvm-cov)
```

The suite pins the **current** behavior: USNO golden files for phase instants and rise/set
(tolerances document today's measured errors), engine characterization goldens (exact regression
lock), unit tests for the math layer, and API-contract tests including the known bugs asserted
as documented current behavior. State at creation: **71 tests, ~4 880 checks, 0 failures,
99.08 % line coverage** (only dead code uncovered). See [tests/README.md](tests/README.md),
including the flip list for the fix phase.

## Documentation

[docs/README.md](docs/README.md) is the index: architecture, API contract, time scale &
coordinates, the Sun/Moon series with their book provenance, phases, rise/set, lunar days &
zodiac, measured accuracy, references.

Analysis and planning documents live in [_analysis/](_analysis/) — current-state survey with the
defect register (D1–D15), and the phase-accuracy fix handoff.

## Repository layout

```
src/            the engine (the only code consumers embed) — kept byte-diffable, do not
                reformat casually; see docs/architecture.md §5
demo.cpp        manual smoke demo (prints values, asserts nothing)
docs/           reference documentation (see docs/README.md)
tests/          native test suite + goldens + scripts
_analysis/      surveys, defect register, fix planning
```

## Status / roadmap

1. ✅ Baseline: documentation + tests pinning current behavior (this state; no engine changes).
2. ⏭ Accuracy fix: port astronomy-engine positions + phase
   refinement or extend the series in place — decision record and landmines in the
   [handoff](_analysis/01-handoff-phase-accuracy-fix.md) §6–§7. Known defects D1–D15 to be
   addressed there with tests flipped from "documents bug" to "asserts fix".

No license file is present; add one before any external distribution (D15).
