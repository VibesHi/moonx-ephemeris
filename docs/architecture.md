# Architecture

## 1. Layering

```
mdc.h / mdc.cpp
  THE PUBLIC surface (3.0.0+): stateless mdc* functions, C-valid header,
  validation (finite + supported domain), km conversion
        │
        ▼
core.h / core.cpp
  mdc::core — pure functions of (t, lon, lat): positions, phase scalars,
  horizontal, windowed rise/set, events
        │
        ▼
sun/sunpos.cpp   moon/moonpos.cpp   THE TWO POSITION FUNNELS — every astronomy call in the
                       │            library converges here. Thin adapters: engine-time → UT
                       ▼            bridge ut = (t − 64)/86400, unit normalization
sun/solar_series.*   moon/lunar_series.*   THE EPHEMERIS. VSOP87 (Earth) and the Improved Lunar
                       │                   Ephemeris, each with the frame chain that carries its
                       ▼                   output to the true ecliptic of date (ECT)
math/deltat.*  math/nutation.*  math/frames.*   ΔT (Espenak/Meeus); IAU 2000B nutation and IAU
                                    2006 mean obliquity; precession/nutation/obliquity rotations
                                    between EQJ, EQM, EQD and ECT

math/transform.*  math/utils.*      GMST/LMST, obliquity, rotations; angle helpers; the
                                    supported-time-domain predicate TimeSupported
status.h                            mcStatus enum (namespace mdc)
```

Dependencies point strictly downward. The two position functions remain the **sole** astronomy
entry points, and that is what made both large ephemeris changes one-place swaps: on 2026-09-02
both were repointed at the then-vendored astronomy-engine (defects D1/D2, audit G6/G9/G51),
upgrading both surfaces in the same commit; on 2026-09-03 both were repointed again, at this repo's
own transcription of that engine, with **no output change at all**. The layers above kept their
structure through both; their own corrections — the rise/set convention, the solver exit
conditions, the phase seeding, input validation — landed as separate commits and are documented
per function in [api.md](api.md).

**`src/` contains no vendored code.** The four ephemeris files above are this repo's own,
transcribed term for term from astronomy-engine v2.1.19 (so its MIT notice covers them, [LICENSE](../LICENSE))
and cited to the models they implement
(Brown's lunar theory via Montenbruck & Pfleger, VSOP87, IAU 2000B, IAU 2006, Espenak/Meeus)
rather than to the file they were copied from — see
[_analysis/09-port-vs-vendor.md](../_analysis/09-port-vs-vendor.md). The engine itself is retained
as a **test-only oracle** at
[`tests/third_party/astronomy/`](../tests/third_party/astronomy/README.md), where
[`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp) compares the two on every test run. Since
3.2.0 the published Sun and Moon add DE441-fitted corrections, so it checks the transcription
underneath them: the lunar series with zero offsets and ΔT bit-identical, the solar frame chain
bit-identical on the library's own Earth, the Earth series within 6 × 10⁻⁵ m. (At 3.0.0 the published
Moon was bit-identical and the Sun within 2.0 × 10⁻¹⁰ arcsec.) It is never compiled into the
library, and `tests/check_exports.sh` fails if an `Astronomy_*` symbol reaches one.

## 2. There is no object model

Until 2026-09-03 this section described one: the deprecated `mc*` surface handed the caller a
fixed-size buffer (`mcGetApiBufferSize` → `mcInit` → `mcDestroy`), placement-new'd an `MCObject`
into it, and carried a four-bit status cache that had to be invalidated on every `mcSetTime` and
`mcSetLocation`. A whole section used to document that cache, bit by bit, including the two defects it caused
(D3's stale planetshine, D6's never-engaging sun-horizontal bit).

**All of it is gone.** Every entry point is a pure function of its arguments:

- No allocation, no lifecycle, no ownership crossing the boundary. Nothing to initialise, nothing
  to destroy, nothing to invalidate.
- Outputs are by pointer, and every pointer is null-checked; the return is always `int(mcStatus)`,
  with `ArgumentRange` (5) for any non-finite or out-of-domain argument.
- Thread-safety is **by construction** rather than by discipline: no shared mutable state exists,
  so there is no per-object rule to get wrong. `tests/run_tsan.sh` proves it rather than asserting
  it — four threads over every entry point that reaches the ephemeris, 0 races.

The whole class of defect that section documented — a cached value outliving the input it was computed
for — cannot occur in a design with no cache. That is the main thing the removal bought.

## 3. The internal-iteration pattern

Search algorithms (`NextPhase`, `GetNewMoon`, rise/set scans, `GetMoonNextRise`,
`GetNextMoonDayStart`, `GetNextMoonZodiacLon`, `GetRiseCount`) never mutate the public object's
time. They copy `Data` (or default-construct one), then repeatedly `SetTime` + query the copy.
Costs: each probe recomputes positions from scratch (no memoization across probes); since A9
the scan loops reuse a single hoisted `Data` copy. Fine at current scales (a rise/set day
scan ≈ a dozen probes; the lunar-day counter ≈ 700 grid points, ~55 % evaluated —
[performance.md](performance.md)), though a probe costs the full ephemeris: hundreds of
nanoseconds per position, a measured ~2.8×/~24× (Moon/Sun) over the truncated series it
replaced — the current figures and the same-harness swap table live only in
[performance.md](performance.md). (An earlier revision quoted 0.08/0.05 µs pre-swap costs here;
those came from the deleted first harness and did not reproduce.)

Every one of these loops is bounded **now** (audit G53): iteration caps on the solvers, a flat 30 h
horizon on next-rise (G23), and a public surface that rejects times outside the supported domain.
The new-moon solver additionally exits on the *residual* rather than the step size (D14/G27).

That sentence was **false when it was first written here**, and v1's `GetNextMoonDayStart` — which
it listed among the bounded loops — was the counter-example. The post-refactor audit found a **hang**
there on valid in-domain input: the function probed forward a synodic month at a time until the
"most recent" new moon lands at or after `dateFrom`, and it ignored `SetTime`'s status, so near the
top of the supported domain every probe was rejected, the copy kept its previous time *and* its
cached new moon, the exit condition could never become true, and the loop spun forever. It is
bounded now (that surface is gone; the same exposure was found in `core.cpp` on 2026-09-03 — it
returned a time 2 114 s past the domain top — and both its branches are now domain-checked)
(historical: `mcobject.cpp` used at most eight passes, `SetTime` and `GetNewMoon`
statuses checked, break on the first failure; the worst real case needs three passes, the probe step
being slightly shorter than the longest synodic month, 29.83 d), and the fix is pinned by
`api_next_moon_day_start_terminates_at_the_domain_edge` — a test that hangs rather than fails if the
check is ever removed. The lesson is in the sentence above: rejecting out-of-domain times at the
public surface is a *necessary* condition for termination, not a sufficient one. Here it was the
thing that created the hang.

Two consequences of the copy-and-`SetTime` pattern are worth knowing:

- The scan probes (rise/set, next-rise, `GetRiseCount`) still ignore `SetTime`'s status; only
  `GetNextMoonDayStart`, where ignoring it hung, checks it. Ignoring it is not *harmless* — it is
  survivable in a fixed-length scan, where an out-of-domain probe silently reuses the previous
  probe's time and the loop ends after its fixed number of steps anyway, and fatal in a loop whose
  exit condition depends on the probe having moved. Measured one hour below the domain maximum:
  v1's `mcMoonGetRiseSet` reported no rise where the window scan (which computes past the edge
  instead) finds one. Windows within a day of either endpoint are outside what either surface
  promises.
- `timeZone` used to be the only member without a default initializer (D12/G33). It has one now,
  so a locally constructed `Data` is fully value-initialized whether or not `SetTime` runs first.

## 4. Canonical home

This repo is the standalone home.



Every figure this project asserts is
measured in this repo against USNO, JPL or a compiled oracle. Per fix-plan
decision 0.1 this repo is the canonical home — the engine is developed here and vendored out,
never the reverse.

## 5. Build

- `CMakeLists.txt`: `project(mcApi CXX)` — **one language**. It was `project(mcApi C CXX)` with a
  `file(GLOB_RECURSE C_SOURCE src/*.c)` while the C99 astronomy-engine was compiled into the
  library; both existed solely for that one TU and were removed with it on 2026-09-03.
  `CXX_STANDARD 17`, static lib `mcApi` + `mcApi-demo`. Requires CMake ≥ 3.5 (works with Android
  SDK cmake 3.31.5 and 4.1.2; verified).
- **Modules (since 3.2.0).** `mcApi` is the core (`mdc.h`) and builds alone; `mcApiAstro` is
  `src/astro/` (`mdc_astro.h`) and `mcApiPlanets` is `src/planets/` (`mdc_planets.h`), each linking
  only `mcApi`. `tests/sources.sh` carries the same split (`MDC_CORE_SRCS`, `MDC_ASTRO_SRCS`,
  `MDC_PLANETS_SRCS`, and `MDC_SRCS` for all). The rules shared by the surfaces — argument
  validation, status codes — live in one internal header, `src/api_common.h`. The full IAU 2000B
  nutation (`src/math/nutation2000b.cpp`) also sits among the core's files, so that the astro and
  planets modules share it without depending on each other; no core function calls it. The planets module's
  2.1 MB of data is two generated translation units written by `tools/planets/gen_planets.py`:
  `src/planets/planet_data.cpp` from JPL DE441 and `src/planets/chiron_data.cpp` from JPL Horizons
  ([tools/planets/README.md](../tools/planets/README.md)).
  Design: [_analysis/16](../_analysis/16-astrology-extension.md) §11.
- Or directly — one step, and no dependency to build first:

  ```
  clang++ -std=c++17 -O2 -I. demo.cpp src/*.cpp src/{sun,moon,math}/*.cpp
  ```

- Size, measured 2026-09-03, both ends under one recipe: a binary taking the address of every
  exported `mc*`/`mdc*` entry point, built `-O2 -fvisibility=hidden -Wl,-dead_strip` (Apple
  clang 17, arm64), summing every non-zero section from `size -m`. **48 837 bytes**, against
  60 429 for the same binary with the vendored engine — the port gave back 11 592 bytes (−19 %),
  nearly all of it `__const` coefficient tables for planets this library never computes. `__text`
  differs by 204 bytes either way: the linker was already dead-stripping 96 % of the engine, so
  its ~196 KB object was never the shipped cost. Absolute totals are recipe-dependent (file bytes
  vs section bytes, and how the API is kept alive, each shift them by tens of KB) — compare only
  numbers measured the same way.
- **The constraints the vendored TU imposed on consumers are gone.** It rejected `-ffast-math`
  with an `#error` (upstream issue 245), pulled in a platform clock header for
  `Astronomy_CurrentTime` unless `ASTRONOMY_ENGINE_NO_CURRENT_TIME` was defined, included
  `<stdio.h>`/`<stdlib.h>`/`<string.h>` unconditionally, and carried four `calloc`/`free` sites in
  features we never called. The library now needs nothing beyond `<cmath>` and has no allocation
  site at all. (`-ffast-math` is still a bad idea against an ephemeris — it is simply no longer
  refused at compile time, so nothing warns you.)
- Consumers compile the sources with emscripten (web) / NDK (Android) — C++ only now.

## 6. Gates

The invariants above are machine-checked; each script is standalone and runs from the repo root.

| gate | what it holds | current |
|---|---|---|
| `tests/run_tests.sh` | the full Catch2 suite: characterization goldens (regenerated only for intended output changes, reviewed mechanically), USNO comparisons, the API contract, the flipped defect tests, and the `[oracle]` port comparison | all green — current counts live in [tests/README.md](../tests/README.md), one home |
| `tests/run_tests.sh "[oracle]"` | **the port is a faithful transcription, rechecked not trusted**: this repo's ephemeris against the reference engine over 80 000 samples spanning years −2000…+3000, compared at matched Terrestrial Time so the check survives a future ΔT decision | zero-offset lunar series, ΔT and the solar frame chain bit-identical; Earth series ≤ 6.1e−05 m, against gates of 1e−6 arcsec / 1 m (the published Sun and Moon add DE441 corrections since 3.2.0) |
| `tests/run_tsan.sh` | **v2's thread-safety contract, proved not asserted**: the v2 surface on four concurrent threads under ThreadSanitizer, with every source in the binary instrumented (there is no third-party TU left to hide a race) | 0 race reports |
| `tests/check_exports.sh` | with `-fvisibility=hidden`, a shared build exports only `mdc*` (the `mc*` half of this rule left with v1 at 3.0.0; internals in namespace `mdc` stay out of consumers' symbol tables), **and contains no `Astronomy_*` symbol at all** — checked over the whole symbol table, so a statically-linked-but-hidden engine cannot pass. Since 3.2.0 also: every module header compiles as C11, the core builds alone and exports exactly the functions `mdc.h` declares, and astro and planets each link with the core alone; an undefined symbol fails these links on Linux too (`-Wl,-z,defs`) | clean |
| `tests/check_wasm_split.sh` (also CI job `emscripten`) | **the modules cost a core-only client nothing**: a WASM build exporting only `mdc.h` is byte-identical whether given the core sources or every module's. Version-independent, unlike an absolute byte count | identical; sizes in [performance.md](performance.md) |
| `tests/run_tidy.sh` | clang-tidy over every shipping TU with the committed config, the ported ephemeris included (`tests/third_party/` excluded — not ours to fix) | 0 findings |
| `tests/coverage.sh` | line coverage over `src/` (every shipping TU, both modules), vendored Catch2 and the oracle linked uninstrumented | the current triple lives in [tests/README.md](../tests/README.md), with the untaken-defensive-branch accounting |
| `tests/regen_characterization.sh` | the golden regenerates **bit-identical** from a build containing only shipping sources; the suite compares it to 1e−12 relative (cross-build last-bit drift only) | regenerated for reviewed changes only (3.2.0: the DE441 corrections, the eclipse seed, the planets table added) |
| CI job `emscripten` (no local script — the toolchain is the point) | the library builds under the shipping `-fno-exceptions` config for WASM, and **the whole suite runs on a second libm** (musl, under node): the only gate that exercises the characterization goldens' cross-libm tolerance (1e−12 relative) | 159 cases green (2026-10-21, run locally) |
| CI job `android-ndk` | the library compiles for **both shipping ABIs** (arm64-v8a, x86_64) under the contract config, and the test binary links | builds clean; not executed — bionic's libm needs a device ([tests/README.md](../tests/README.md)) |

`run_tsan.sh` originally existed because vendoring introduced exactly one real data race
(upstream's non-atomic `_CalcMoonCount`), removed by a recorded patch. That engine no longer
ships, so the gate now proves the simpler and stronger thing: our own ephemeris holds no mutable
state. The normative claim in [api.md](api.md) is only as good as the check that reproves it.
