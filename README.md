# MoonDataCalculator (mcApi)

C++17 library computing Moon/Sun data for embedding: ecliptic/equatorial/horizontal
positions, rise/set, moon phase quantities and phase-event instants, lunar days, zodiac ingresses,
sidereal time. The primary API since 2.0.0 is **[src/mdc.h](src/mdc.h)** — stateless `mdc*`
functions, C-valid header, thread-safe by construction ([docs/api-v2.md](docs/api-v2.md)).
The legacy `mc*` object API ([src/mcapi.h](src/mcapi.h), [docs/api.md](docs/api.md)) is
deprecated and will be removed in 3.0.0. Consumed via WASM on web and JNI on Android.
 `src/` contains no
third-party code at all — see the contract below.

**Accuracy status (measured 2026-09-02, after the accuracy phase; unchanged by the 2026-09-03
port, which moved no number).** Positions come from the series in `src/math/`, `src/moon/` and
`src/sun/` — transcribed from astronomy-engine and verified bit-for-bit against it — and the
derived times moved with them when they replaced the old truncated series. Against this repo's USNO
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
  emscripten (web) and the NDK (Android): nothing in `src/` may assume a hosted OS beyond
  `<cmath>` — no I/O, no clocks, no locale, no OS calls. There is no longer any exception to
  this rule.
- **Dependencies.** **None.** The shipped library is `src/*.cpp` and nothing else: one C++17
  compiler, `<cmath>`, no link-time dependency, no C translation unit, no vendored code.

  This became true again on 2026-09-03. Between 2026-09-02 and that date the ephemeris **was**
  astronomy-engine v2.1.19 (MIT, © 2019–2023 Don Cross), vendored verbatim into `src/astronomy/`,
  brought in to fix two measured position defects (audit G6/G9) that this repo's own truncated
  series could not survive. Of its 13 063 lines and 261 functions, **19 functions and about 800
  lines were ever reachable**; the rest — other planets, eclipses, transits, the Pluto gravity
  simulator, star catalogs, constellations — was dead weight carrying `stdio.h`, `stdlib.h`,
  `calloc`/`free` and a conditional clock header into a library whose whole contract is that it
  has none of those. That reachable part has been **transcribed into this repo's own files**
  (`src/math/`, `src/moon/`, `src/sun/`), with every formula cited to the model it comes from
  rather than to the file it was copied from: the Improved Lunar Ephemeris (Brown) as adapted by
  Montenbruck & Pfleger, VSOP87 truncated for Earth, IAU 2000B nutation, IAU 2006 mean obliquity
  and precession, and the Espenak/Meeus ΔT polynomial. See
  [_analysis/09-port-vs-vendor.md](_analysis/09-port-vs-vendor.md).

  **No number moved in the process.** The transcription is verified mechanically, not trusted:
  the engine is retained under [tests/third_party/astronomy/](tests/third_party/astronomy/) as a
  **test-only oracle** — the same category as Catch2, never compiled into the library — and
  [tests/oracle_tests.cpp](tests/oracle_tests.cpp) compares the two over 80 000 samples spanning
  years −2000…+3000 on every test run. The Moon's entire chain and ΔT are **bit-identical**; the
  Sun agrees to 2.0 × 10⁻¹⁰ arcsec and 9.2 × 10⁻⁵ m, the residual being the engine's own
  auto-vectorized `VsopCoords` rather than any difference in arithmetic. `tests/check_exports.sh`
  fails if a single `Astronomy_*` symbol reaches the built library.

  Test-only dependencies: Catch2 v3.16.0 (BSL-1.0) and astronomy-engine, both under
  `tests/third_party/`. Adding third-party code to `src/` requires recorded provenance, checksum,
  upgrade procedure and gate coverage — and, on the evidence above, a reason it cannot be a
  test-only oracle instead.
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
- **Memory.** Zero dynamic allocation anywhere — there is no `malloc`/`calloc`/`new` site in the
  library at all, which is now a property of the whole tree rather than of a reachability
  argument over someone else's code; all state lives in the
  caller's buffer; there is no global mutable state (the former runtime-initialized constants are
  `constexpr` since A7). Stack is bounded: scans reuse one ~250 B probe copy; the one
  recursion (`NextPhase`) is ≤ ~8 frames.
- **Concurrency.** v2 (`mdc*`) is thread-safe by construction — pure functions, no shared state.
  v1: one object = one thread (mutable cache, no locks); distinct objects share no mutable state
  and are safe on different threads. The ephemeris underneath holds no mutable state, caches
  nothing and takes no locks; [`tests/run_tsan.sh`](tests/run_tsan.sh) proves it, now with every
  source in the binary instrumented because every source in it is ours. (Historically this gate
  existed to hold the vendored engine to the same promise: it reported 4 races from a non-atomic
  counter in upstream's `CalcMoon`, and 0 after the local patch that removed it.)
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
  Measured 2026-09-03, both ends under one recipe: a binary
  taking the address of **every** exported `mc*`/`mdc*` entry point, built
  `-O2 -fvisibility=hidden -Wl,-dead_strip` (Apple clang 17, arm64), summing every non-zero
  section reported by `size -m`. Result **48,837 bytes, against 60,429** for the same binary with
  the vendored engine — **−11,592 bytes (−19 %)**. Almost all of it is constant data (`__const`
  12,512 → 752 bytes: the engine's coefficient tables for seven planets this library never
  computes); `__text` differs by only 204 bytes, because the linker was already dead-stripping
  96 % of the engine, so its ~196 KB object was never the shipped cost. *Absolute size figures
  here are recipe-dependent — how the API is kept alive, and whether the count is file bytes or
  section bytes, each move the total by tens of KB; only compare numbers measured the same way.*
  The pre-vendoring ~34 KB WASM figure still has not been re-measured. Any ephemeris change must
  report its size delta.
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

# or directly — one compiler invocation, no dependency to build first:
clang++ -std=c++17 -O2 -I. demo.cpp src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp \
    src/sun/sunpos.cpp src/moon/moonpos.cpp src/math/utils.cpp src/math/transform.cpp \
    src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
    src/moon/lunar_series.cpp src/sun/solar_series.cpp -o demo
```

## Tests

```bash
tests/run_tests.sh            # builds and runs the whole suite natively
tests/run_tests.sh "[oracle]" # just the port-vs-reference-engine comparison
tests/run_tidy.sh             # clang-tidy under the committed config (must be 0 findings)
tests/check_exports.sh        # symbol hygiene: only mc*/mdc* exported, no Astronomy_* at all
tests/run_tsan.sh             # ThreadSanitizer on v2's thread-safety contract
tests/coverage.sh             # instrumented build + line-coverage report (llvm-cov)
```

The suite pins behavior against external truth: USNO golden files for phase instants and rise/set
(tolerance bands are the measured errors, and may only tighten), engine characterization goldens
(exact regression lock), the `[oracle]` comparison against the reference engine, unit tests for
the math layer, and API-contract tests. State now, after the port (+2 cases): **109 test cases,
11 763 assertions, 0 failures**; clang-tidy 0 findings, exports clean, ThreadSanitizer 0 races.
Coverage of `src/` (vendored oracle and Catch2 excluded), measured 2026-09-03: **98.81 % lines /
98.22 % functions / 95.95 % regions** over all thirteen shipping translation units. See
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
src/            the engine (the only code consumers embed, and now all of it); this repo is
                its canonical home — formatting governed by .clang-format, lint by .clang-tidy
src/math/       time scale (ΔT), nutation/obliquity, and the frame rotations
src/moon/       the lunar series and the Moon position funnel
src/sun/        the solar (Earth VSOP87) series and the Sun position funnel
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
4. ✅ **Port the ephemeris out of the vendored engine**
   ([_analysis/09-port-vs-vendor.md](_analysis/09-port-vs-vendor.md)), 2026-09-03: the 19
   reachable functions (~800 of 13 063 lines) transcribed into `src/math/`, `src/moon/` and
   `src/sun/` with every formula cited to its published model; the engine moved to
   `tests/third_party/astronomy/` as a test-only oracle and removed from every shipping build
   path (CMake is `project(mcApi CXX)` again). Invariant held: the characterization golden
   regenerated **bit-identical**, all pre-existing tests passed unchanged at their existing
   tolerances, and `[oracle]` measures the Moon and ΔT bit-identical to the engine over 80 000
   samples. The library is dependency-free again and 11 592 bytes smaller.
5. ⏭ **Outstanding.** Acceptance criterion 2 — measure positions against **JPL Horizons** and
   record the numbers — is unmet, not because the answer is expected to be fine but because the
   fetch is network-blocked here; until it runs, [docs/accuracy.md](docs/accuracy.md) is USNO-only.
   The ΔT drift above is a real, growing error term and will eventually need its own decision.
   The remaining items are the owner's release acts: the repository has never been tagged though
   the version macros say 2.0.0, and the CI workflow stays unexercised until the first push.

Licensed under the [MIT License](LICENSE) (owner's decision, 2026-09-02, closing defect D15);
third-party notices for astronomy-engine and Catch2 are in the same file.
