# MoonDataCalculator (mcApi)

C++17 library computing Moon/Sun data for embedding: ecliptic/equatorial/horizontal
positions, rise/set, moon phase quantities and phase-event instants, lunar days, zodiac ingresses,
sidereal time. The primary API since 2.0.0 is **[src/mdc.h](src/mdc.h)** — stateless `mdc*`
functions, C-valid header, thread-safe by construction ([docs/api-v2.md](docs/api-v2.md)).
The legacy `mc*` object API ([src/mcapi.h](src/mcapi.h), [docs/api.md](docs/api.md)) is
deprecated and will be removed in 3.0.0. Consumed via WASM on web and JNI on Android.
 The one third-party
component inside `src/` is the vendored ephemeris — see the contract below.

**Accuracy status (measured 2026-09-02, after the accuracy phase).** Positions now come from
the vendored astronomy-engine, and the derived times moved with them. Against this repo's USNO
goldens: phase instants **92.8 % minute-exact on the v2 surface** over 2020–2030 (n = 545) where
they were 12.8 % exact and −5…+7 min. Two comparison methods run through these docs and each is
labelled wherever it appears: **RAW** = engine instant − USNO's published instant (USNO publishes
rounded minutes, so ±0.5 min of any RAW spread is the oracle's own quantisation); **ROUNDED** =
engine instant rounded to the nearest minute in absolute UT − the same published instant, which is
the "does a reader see the same printed minute?" statistic every minute-exact percentage counts.
v2 over those rows: RAW mean +0.0793, RMS 0.2987, range −0.58…+0.64 min; ROUNDED mean +0.0642,
RMS 0.2675, every event within ±1 min. **The deprecated v1 surface scores higher on
minute-exactness — 94.5 % against v2's 92.8 %** (v1 RAW mean +0.0580, RMS 0.2925; ROUNDED mean
+0.0440, RMS 0.2346): same core, same positions, differing only in solver seeding, and the gap is
a fraction of the oracle's own rounding — v2 is not the more accurate surface for phase instants.
Also: **rise/set worst 35 s** across 5 locations × 8 dates including 70 °N, with zero presence
disagreements, where they were ±5–23 min with three; Sun longitude at the 2026 cardinal instants worst
**1.57″** (was −15…+75″). Illuminated fraction and earthshine are now computed from the true
phase angle (max 0.00513 pp against an independent oracle) and `ageDays` is elapsed time since
the actual new moon. **Still unmeasured:** the acceptance measurement against JPL Horizons —
network-blocked in the development sandbox, the rig exists, the number is outstanding and must
not be assumed. **Known growing limitation:** the ephemeris's ΔT model reads +5.87 s high for
2026 and drifts further (+23.78 s by 2050). The full trust table, with every residual and every
accepted approximation, is [docs/accuracy.md](docs/accuracy.md).

## Engineering contract (normative)

The load-bearing rules of this library. A change that violates one is wrong even if every test
passes; deliberately changing a rule requires updating this section, the tests that pin it, and
the consumers. Every claim below is verified by the test suite or a recorded check.

- **Language & ABI.** C++17 sources (floor raised from C++11 in refactor step A7; compile
  verified with `-std=c++17 -fno-exceptions`), flat `extern "C"` API, caller-allocated fixed-size object (`mcGetApiBufferSize` — always query,
  never hardcode). No ownership crosses the boundary. The tree is embedded verbatim by
  emscripten (web) and the NDK (Android): nothing we write in `src/` may assume a hosted OS beyond
  `<cmath>` — no I/O, no clocks, no locale, no OS calls. The vendored ephemeris is the one
  exception, bounded below.
- **Dependencies.** Exactly one, vendored, and it is not optional: **astronomy-engine v2.1.19**
  (MIT, © 2019–2023 Don Cross) under [src/astronomy/](src/astronomy/), copied verbatim from the
  upstream release tag with its sha256 recorded, and compiled as C. It is the ephemeris behind
  every position, and it is the only case where third-party code may enter `src/`: adding another
  requires the same treatment (recorded provenance, checksum, upgrade procedure, gate coverage).
  Because it is verbatim, it is not itself held to the `<cmath>`-only rule: the translation unit
  includes `<math.h>`, `<stdint.h>`, `<stdio.h>`, `<stdlib.h>` and `<string.h>` unconditionally
  plus a conditional clock header, and carries `calloc`/`free` inside features we do not
  use (the gravity simulator, the Pluto segment cache). What we actually reach is three functions
  — `Astronomy_SunPosition`, `Astronomy_EclipticGeoMoon`, `Astronomy_TimeFromDays` — none of which
  allocates, reads a clock or touches those globals; the same call-graph walk backs the
  thread-safety audit below, and a change that pulls a new upstream function into our surface must
  redo it. Exactly one local patch exists
  ([0001-remove-nonatomic-global-counter.patch](src/astronomy/patches/0001-remove-nonatomic-global-counter.patch)), removing a non-atomic
  global counter that ThreadSanitizer proved a real race against v2's thread-safety contract; a
  patch is admissible only when a normative contract here would otherwise be false, and it must
  be recorded and gated. Test-only: Catch2 v3.16.0 (BSL-1.0) under `tests/third_party/`.
- **Errors & safety.** A native fault here surfaces as an opaque crash in JS/Kotlin — so:
  **no exceptions, no `abort`/`exit`, no heap allocation; every failure is an `mcStatus`
  return code** (verified across our sources: zero throw/malloc/abort sites; builds under
  `-fno-exceptions`).
  Out-params are unspecified on non-Success — always check the status. Absent rise/set events
  are NaN *with* Success (the one NaN-by-design case). **The library never answers a question it
  cannot answer correctly:** since 2026-09-02 non-finite input and out-of-domain times are
  *rejected* with `ArgumentRange` (5) at every entry point on both surfaces, instead of being
  accepted (defect D16). The **supported time domain** is −40…+10 Julian centuries from the
  epoch — about years −1999…+3000 — sourced from the published coverage of the ephemeris's
  ΔT model, because the ephemeris itself will not report its own limits (verified: it returns
  success with plausible values from year −3000 to +10000). A null buffer or null out-pointer is
  a status, not a crash.
- **Memory.** Zero dynamic allocation on any call path we reach (our own code has no `malloc`
  site; the vendored engine's allocating features are unreachable, above); all state lives in the
  caller's buffer; there is no global mutable state (the former runtime-initialized constants are
  `constexpr` since A7). Stack is bounded: scans reuse one ~250 B probe copy; the one
  recursion (`NextPhase`) is ≤ ~8 frames.
- **Concurrency.** v2 (`mdc*`) is thread-safe by construction — pure functions, no shared state.
  v1: one object = one thread (mutable cache, no locks); distinct objects share no mutable state
  and are safe on different threads. The vendored engine is held to the same promise by the patch
  above, proven by the [`tests/run_tsan.sh`](tests/run_tsan.sh) gate (measured: 4 race reports
  before the patch, 0 after) — which also catches a future upstream upgrade that forgets it.
- **Determinism.** Output is a pure function of (time, location, tz) and libm — no wall clock,
  no randomness, no environment. Same toolchain ⇒ bit-identical results (the characterization
  golden depends on this); across libms only last-ulp drift is acceptable.
- **Performance.** Position calls are single ephemeris evaluations: **0.32 µs** per Moon call,
  **0.28 µs** per Sun call (measured; 0.08 / 0.05 µs before the swap — the accuracy is paid for
  in cycles). Search calls are bounded scans (costs per call in [docs/api.md](docs/api.md));
  the heaviest is lunar-day counting at ~700 probes, ≈ 0.4 ms. The Moon's **age** is the time
  since the *actual* new moon, so it is a search (≈13.6 µs) and lives in its own call,
  `mdcMoonAge`; `mdcPhaseInfo` returns the two instantaneous scalars for ≈0.71 µs. Budget the
  first as a search, the second as a getter. Every loop is bounded — but only since the
  post-audit fix, and the unqualified form of this claim was false when it was first written.
  `mcGetNewMoon` (D14) was capped and re-based on its residual on 2026-09-02; the audit that
  followed then found v1's `mcGetNextMoonDayStart` **hanging on valid input** — it probed forward
  a synodic month at a time and ignored `SetTime`'s status, so near the top of the supported
  domain the probe is rejected, the cached new moon never changes and the loop spun forever. It is
  now bounded *and* status-checking, pinned by
  `api_next_moon_day_start_terminates_at_the_domain_edge`. Both v1 and v2 day-start probes are in
  the bounded set today.
  WASM size is budgeted; the vendored ephemeris adds ~196 KB of object code at
  `-O2` (measured), so the pre-vendoring ~34 KB WASM figure no longer holds and has not been
  re-measured — any engine change must still report its size delta.
- **Math precision.** Every formula cites a published source ([docs/references.md](docs/references.md));
  accuracy is *measured* against USNO/JPL, never asserted from theory
  ([docs/accuracy.md](docs/accuracy.md)) — the JPL half of that is still owed, see the roadmap;
  test tolerances only tighten, unless a decision is
  recorded in `_analysis/`; any output change requires a reviewed regeneration of the
  characterization golden ([tests/README.md](tests/README.md)).

## Quick start (v2 — C or C++)

```c
#include "src/mdc.h"

/* stateless: no objects, no lifecycle, any thread. radians / kilometers / engine-seconds. */
double t = unixSeconds - 946727936.0;   /* seconds since 2000-01-01T11:58:56Z */
double phase, age, illum, rise, set;
mdcPhaseInfo(t, &phase, &illum);        /* ~0.7 us: the two instantaneous scalars */
mdcMoonAge(t, &ageDays);                /* ~13 us: a new-moon search, only when wanted */
mdcMoonRiseSet(dayStartT, 0.4810, 0.9408, &rise, &set);   /* explicit day window, radians */
```

Full v2 contract: [docs/api-v2.md](docs/api-v2.md). Legacy v1 (`mc*`): [docs/api.md](docs/api.md).
[demo.cpp](demo.cpp) prints both surfaces side by side on the same instants.

## Build

```bash
# library + demo (CMake ≥ 3.5; Android SDK cmake works)
cmake -B build && cmake --build build && ./build/mcApi-demo

# or directly — the library is these sources plus the vendored ephemeris, which is
# compiled as C (upstream's tested configuration):
clang -std=c99 -O2 -c src/astronomy/astronomy.c -o astronomy.o
clang++ -std=c++17 -O2 -I. demo.cpp src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp \
    src/sun/sunpos.cpp src/moon/moonpos.cpp src/math/utils.cpp src/math/transform.cpp \
    astronomy.o -o demo
```

## Tests

```bash
tests/run_tests.sh            # builds and runs the whole suite natively
tests/run_tidy.sh             # clang-tidy under the committed config (must be 0 findings)
tests/check_exports.sh        # symbol hygiene: only mc*/mdc* exported
tests/run_tsan.sh             # ThreadSanitizer on v2's thread-safety contract
tests/coverage.sh             # instrumented build + line-coverage report (llvm-cov)
```

The suite pins behavior against external truth: USNO golden files for phase instants and rise/set
(tolerance bands are the measured errors, and may only tighten), engine characterization goldens
(exact regression lock), unit tests for the math layer, and API-contract tests. State now, after
the coverage sweep (+15 cases) and the audit follow-up (+1 regression test): **104 test cases,
10 578 assertions, 0 failures**; clang-tidy 0 findings, exports clean, ThreadSanitizer 0 races.
Coverage of `src/` (vendored engine excluded), measured after the sweep: `core.cpp` 97.90 %
regions / 100.00 % functions / 98.88 % lines, `mdc.cpp` 100 % on all four measures,
`math/transform.cpp` 100 %; every function in `src/` is now executed. See
[tests/README.md](tests/README.md), including the flip list with each fix's outcome.

## Documentation

[docs/README.md](docs/README.md) is the index: architecture, API contract, time scale &
coordinates, the Sun/Moon series with their book provenance, phases, rise/set, lunar days &
zodiac, measured accuracy, references.

Analysis and planning documents live in [_analysis/](_analysis/) — current-state survey with the
defect register (D1–D16), the phase-accuracy fix handoff, the line-by-line calculation audit, and
the two phase plans.

## Repository layout

```
src/            the engine (the only code consumers embed); this repo is its canonical
                home — formatting governed by .clang-format, lint by .clang-tidy
src/astronomy/  vendored astronomy-engine (MIT) + its checksum, upgrade procedure and one patch
demo.cpp        manual smoke demo: v2 (primary) and v1 (deprecated) on the same instants,
                printed side by side (prints values, asserts nothing)
docs/           reference documentation (see docs/README.md)
tests/          native test suite + goldens + scripts
_analysis/      surveys, defect register, calculation audit, fix planning
```

## Status / roadmap

1. ✅ Baseline: documentation + tests pinning current behavior (no engine changes).
2. ✅ **Architecture refactor** ([_analysis/04-architecture-refactor-plan.md](_analysis/04-architecture-refactor-plan.md)),
   2026-09-02: stateless `mdc::core` + v2 `mdc.h` surface (v1 quirks preserved verbatim behind
   the shim), symbol hygiene, C++17, tooling; invariant held — characterization golden never
   moved, zero tolerance changes. CI workflow committed but unexercised until the first push.
3. ✅ **Accuracy & correctness fix** ([_analysis/02-fix-plan.md](_analysis/02-fix-plan.md)),
   2026-09-02, on the checklist of the calculation audit
   ([_analysis/07-calculation-audit.md](_analysis/07-calculation-audit.md)): both position
   funnels swapped to the vendored astronomy-engine, and the pinned behavioral defects fixed —
   D1–D8, D10–D12, D14–D16 (D13 had already been cleared by the refactor), with D9 (`posAngle`)
   deliberately left pinned in v1 until its removal at 3.0.0, since v2's
   `mdcMoonBrightLimbAngle` is the corrected replacement.
   Measured outcome: phase instants 12.8 % → 92.8 % minute-exact on the v2 surface (94.5 % on v1;
   minute-exactness is the ROUNDED statistic), rise/set worst case 23 min → 35 s, the +64.18 s
   GMST bias gone (J2000 GMST now matches the published 67310.548 s), illumination error
   0.228 pp → 0.00513 pp. Breaking changes shipped and
   documented: civil-day rise/set window, input rejection, and v2's redefined `ageDays` and
   illuminated fraction. Characterization golden regenerated exactly once, diff reviewed field
   by field.
4. ⏭ **Outstanding.** Acceptance criterion 2 — measure positions against **JPL Horizons** and
   record the numbers — is unmet, not because the answer is expected to be fine but because the
   fetch is network-blocked here; until it runs, [docs/accuracy.md](docs/accuracy.md) is USNO-only.
   The ΔT drift above is a real, growing error term and will eventually need its own decision.
   The remaining items are the owner's release acts: the repository has never been tagged though
   the version macros say 2.0.0, and the CI workflow stays unexercised until the first push.

Licensed under the [MIT License](LICENSE) (owner's decision, 2026-09-02, closing defect D15);
third-party notices for astronomy-engine and Catch2 are in the same file.
