# MoonDataCalculator (mcApi)

Dependency-free C++17 library computing Moon/Sun data for embedding: ecliptic/equatorial/horizontal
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

## Engineering contract (normative)

The load-bearing rules of this library. A change that violates one is wrong even if every test
passes; deliberately changing a rule requires updating this section, the tests that pin it, and
the consumers. Every claim below is verified by the test suite or a recorded check.

- **Language & ABI.** C++17 sources (floor raised from C++11 in refactor step A7; compile
  verified with `-std=c++17 -fno-exceptions`), flat `extern "C"` API, caller-allocated fixed-size object (`mcGetApiBufferSize` — always query,
  never hardcode). No ownership crosses the boundary. The tree is embedded verbatim by
  emscripten (web) and the NDK (Android): nothing in `src/` may assume a hosted OS beyond
  `<cmath>` — no I/O, no clocks, no locale, no OS calls, no third-party headers.
- **Errors & safety.** A native fault here surfaces as an opaque crash in JS/Kotlin — so:
  **no exceptions, no `abort`/`exit`, no heap allocation; every failure is an `mcStatus`
  return code** (verified: zero throw/malloc/abort sites; builds under `-fno-exceptions`).
  Out-params are unspecified on non-Success — always check the status. Absent rise/set events
  are NaN *with* Success (the one NaN-by-design case). **Precondition: finite inputs.**
  Non-finite time/location are currently accepted and silently yield NaN-with-Success
  (quirk D16) — callers must not rely on that; the fix phase adds rejection.
- **Memory.** Zero dynamic allocation in the engine; all state lives in the caller's buffer;
  there is no global mutable state (the former runtime-initialized constants are
  `constexpr` since A7). Stack is bounded: scans reuse one ~250 B probe copy; the one
  recursion (`NextPhase`) is ≤ ~8 frames.
- **Concurrency.** One object = one thread (mutable cache, no locks). Distinct objects share
  no mutable state and are safe on different threads.
- **Determinism.** Output is a pure function of (time, location, tz) and libm — no wall clock,
  no randomness, no environment. Same toolchain ⇒ bit-identical results (the characterization
  golden depends on this); across libms only last-ulp drift is acceptable.
- **Performance.** Plain getters are O(1) series evaluations (microseconds). Search calls are
  bounded scans (costs per call in [docs/api.md](docs/api.md); worst is `mcGetRiseCount`,
  ≈ 700 evaluations). Every loop must stay provably bounded — `mcGetNewMoon`'s uncapped loop
  is the known exception to close (D14). WASM size is budgeted (~34 KB today);
  any engine change must report its size delta.
- **Math precision.** Every formula cites a published source ([docs/references.md](docs/references.md));
  accuracy is *measured* against USNO/JPL, never asserted from theory
  ([docs/accuracy.md](docs/accuracy.md)); test tolerances only tighten, unless a decision is
  recorded in `_analysis/`; any output change requires a reviewed regeneration of the
  characterization golden ([tests/README.md](tests/README.md)).

## Quick start (v2 — C or C++)

```c
#include "src/mdc.h"

/* stateless: no objects, no lifecycle, any thread. radians / kilometers / engine-seconds. */
double t = unixSeconds - 946727936.0;   /* seconds since 2000-01-01T11:58:56Z */
double phase, age, illum, rise, set;
mdcPhaseInfo(t, &phase, &age, &illum);
mdcMoonRiseSet(dayStartT, 0.4810, 0.9408, &rise, &set);   /* explicit day window, radians */
```

Full v2 contract: [docs/api-v2.md](docs/api-v2.md). Legacy v1 (`mc*`): [docs/api.md](docs/api.md).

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
as documented current behavior. State after the refactor phase: **86 tests, ~6 700 checks,
0 failures, 100.00 % line and function coverage of `src/`** (v1 + v2 surfaces). See
[tests/README.md](tests/README.md), including the flip list for the fix phase.

## Documentation

[docs/README.md](docs/README.md) is the index: architecture, API contract, time scale &
coordinates, the Sun/Moon series with their book provenance, phases, rise/set, lunar days &
zodiac, measured accuracy, references.

Analysis and planning documents live in [_analysis/](_analysis/) — current-state survey with the
defect register (D1–D16), the phase-accuracy fix handoff, and the two phase plans.

## Repository layout

```
src/            the engine (the only code consumers embed); this repo is its canonical
                home — formatting governed by .clang-format, lint by .clang-tidy
demo.cpp        manual smoke demo of the DEPRECATED v1 surface (prints values, asserts nothing)
docs/           reference documentation (see docs/README.md)
tests/          native test suite + goldens + scripts
_analysis/      surveys, defect register, fix planning
```

## Status / roadmap

1. ✅ Baseline: documentation + tests pinning current behavior (this state; no engine changes).
2. ✅ **Architecture refactor** ([_analysis/04-architecture-refactor-plan.md](_analysis/04-architecture-refactor-plan.md)),
   2026-09-02: stateless `mdc::core` + v2 `mdc.h` surface (v1 quirks preserved verbatim behind
   the shim), symbol hygiene, C++17, tooling; invariant held — characterization golden never
   moved, zero tolerance changes. CI workflow committed but unexercised until the first push.
3. ⏭ **Accuracy & correctness fix** ([_analysis/02-fix-plan.md](_analysis/02-fix-plan.md)):
   swap the core's position functions for the production-proven astronomy-engine and fix the
   pinned behavioral defects; bug-documenting tests flip from "documents bug" to "asserts
   fix". Reviewed as: numbers changed, structure untouched. Separate phase; never mixed with 2.

No license file is present; add one before any external distribution (D15).
