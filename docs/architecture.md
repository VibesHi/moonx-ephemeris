# Architecture

## 1. Layering

```
mdc.h / mdc.cpp                     mcapi.h / mcapi.cpp
  v2 PUBLIC surface (2.0.0+):         v1 surface (DEPRECATED, removed 3.0.0):
  stateless mdc* functions,           23 mc* forwards over one object
  C-valid header, validation                  │
  (finite + supported domain)                 ▼
  + km conversion                     mcobject.h / mcobject.cpp
        │                               MCObject { Data } — v1 state/caching layer and the
        ▼                               pinned v1 quirk behaviors, kept until removal
core.h / core.cpp                             │
  mdc::core — pure functions of                │  (independent legacy path: same expressions,
  (t, lon, lat): positions, phase              │   its own copy, no dependency on core)
  scalars, horizontal, windowed                │
  rise/set, events                             │
        │                                      │
        └──────────────┬───────────────────────┘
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

math/transform.*  math/utils.*      shared below both paths: GMST, obliquity, rotations; angle
                                    helpers; the supported-time-domain predicate TimeSupported
status.h                            mcStatus enum (namespace mdc)
```

Dependencies point strictly downward. The two position functions remain the **sole** astronomy
entry points, and that is what made both large ephemeris changes one-place swaps: on 2026-09-02
both were repointed at the then-vendored astronomy-engine (defects D1/D2, audit G6/G9/G51),
upgrading v1 and v2 in the same commit; on 2026-09-03 both were repointed again, at this repo's
own transcription of that engine, with **no output change at all**. The layers above kept their
structure through both; their own corrections — the rise/set convention, the solver exit
conditions, the phase seeding, input validation — landed as separate commits and are documented
per function in [api.md](api.md) and [api-v2.md](api-v2.md).

**`src/` contains no third-party code.** The four ephemeris files above are this repo's own,
transcribed term for term from astronomy-engine v2.1.19 and cited to the models they implement
(Brown's lunar theory via Montenbruck & Pfleger, VSOP87, IAU 2000B, IAU 2006, Espenak/Meeus)
rather than to the file they were copied from — see
[_analysis/09-port-vs-vendor.md](../_analysis/09-port-vs-vendor.md). The engine itself is retained
as a **test-only oracle** at
[`tests/third_party/astronomy/`](../tests/third_party/astronomy/README.md), where
[`tests/oracle_tests.cpp`](../tests/oracle_tests.cpp) compares the two on every test run: the
Moon's whole chain and ΔT come out bit-identical, the Sun to 2.0 × 10⁻¹⁰ arcsec. It is never
compiled into the library, and `tests/check_exports.sh` fails if an `Astronomy_*` symbol reaches
one.

## 2. Object model and ABI (v1 surface only — v2 has no objects)

- The caller owns the memory: `mcGetApiBufferSize()` (= 264 bytes with this compiler, re-verified
  2026-09-02; **not** a stable constant — always query) → `mcInit` placement-news an `MCObject`
  into it; `mcDestroy` destructs. No allocations inside; the object is trivially relocatable bytes.
- Every entry checks a signature word (`0x4D43414F`, "MCAO" — an explicit constant since A9;
  a zeroed/foreign buffer fails with `InvalidObject` = 2, verified). Since 2026-09-02 that check
  also covers `mcInit` itself (audit G49): `mcInit(nullptr)` returns `InvalidObject` instead of
  dereferencing the null — it was the one entry point that could crash rather than return a status.
- All outputs are by non-const reference; return is always `int(mcStatus)`:
  `Success=0, Complete=1, InvalidObject=2, InvalidDate=3, LocationRequired=4, ArgumentRange=5`
  (all verified; `NotImplemented=−1` is unused). On non-Success returns, out-params are
  unspecified — except the documented NaN convention for absent rise/set events, which comes with
  `Success`.
- Thread-safety: **none per object** on v1 (mutable cache); distinct objects are independent. v2 is
  thread-safe by construction and that claim is now *enforced* rather than asserted — see §7. No
  runtime-initialized globals remain: the former `pi`/`Deg()` are `constexpr` since A7
  (bit-identical values, probe-verified), and the one global the vendored engine brought in left
  the tree with the engine itself (it had already been patched out).

## 3. The cache — status bits (v1 only)

`Data::status` guards compute-once members; `SetTime`/`SetLocation` clear dependents:

| bit | guards | reset on SetTime | reset on SetLocation |
|---|---|---|---|
| StatusTime / StatusLocation | inputs valid | — | — |
| StatusSunPosition (0x100) | λ,α,δ,r of Sun | ✓ | – (correct: geocentric) |
| StatusSunHorizontal (0x200) | az/alt of Sun | ✓ | ✓ |
| StatusSunRiseSet (0x400) | sun.rise/set | ✓ | ✓ |
| StatusMoonPosition (0x1000) | λ,β,α,δ,r of Moon | ✓ | – |
| StatusMoonHorizontal (0x2000) | az/alt/posAngle | ✓ | ✓ |
| StatusMoonRiseSet (0x4000) | moon.rise/set | ✓ | ✓ |
| StatusMoonPlanetshine (0x8000) | planetshine | ✓ | – (correct) |
| StatusNewMoon (0x10000) | newMoon | ✓ | – (correct: geocentric) |
| Global/LocalStellarTime | GMST/LMST | ✓ | local only ✓ |
| StatusEclipticInclination | ε | ✓ | – |

Two rows changed on 2026-09-02 and the table now describes the fixed engine:

- **D3/G31** — `StatusMoonPlanetshine` was missing from the `StatusResetTime` mask, so
  `mcGetRelativePlanetshine` returned the value computed at the *first* time ever queried on the
  object, for the life of the object. It is in the mask now (verified: the value changes across a
  `mcSetTime` from a new moon to a full moon).
- **D6/G32** — `GetSunHorizontalPosition` set `StatusSunPosition` (the geocentric bit, already set
  by `RequireSunPosition`) instead of `StatusSunHorizontal`, so its cache never engaged and the
  value was recomputed on every call — correct results, ~700 wasted recomputes per
  `mcGetRiseCount`. It sets its own bit now.

`RequireTime`/`RequireLocation` turn missing inputs into `InvalidDate`/`LocationRequired`; since
audit G52 the two rise/set getters call `RequireTime` as well, instead of silently computing the
2000-01-01 epoch day.

## 4. The internal-iteration pattern

Search algorithms (`NextPhase`, `GetNewMoon`, rise/set scans, `GetMoonNextRise`,
`GetNextMoonDayStart`, `GetNextMoonZodiacLon`, `GetRiseCount`) never mutate the public object's
time. They copy `Data` (or default-construct one), then repeatedly `SetTime` + query the copy.
Costs: each probe recomputes positions from scratch (no memoization across probes); since A9
the scan loops reuse a single hoisted `Data` copy. Fine at current scales (a rise/set day
scan ≈ a dozen probes; `GetRiseCount` ≈ 700 probes ≈ 0.4 ms), though a probe now costs the full
ephemeris: 0.32 µs for a Moon position and 0.28 µs for the Sun, against 0.08/0.05 µs for the
truncated series they replaced.

Every one of these loops is bounded **now** (audit G53): iteration caps on the solvers, a flat 30 h
horizon on next-rise (G23), and a public surface that rejects times outside the supported domain.
The new-moon solver additionally exits on the *residual* rather than the step size (D14/G27).

That sentence was **false when it was first written here**, and v1's `GetNextMoonDayStart` — which
it listed among the bounded loops — was the counter-example. The post-refactor audit found a **hang**
there on valid in-domain input: the function probes forward a synodic month at a time until the
"most recent" new moon lands at or after `dateFrom`, and it ignored `SetTime`'s status, so near the
top of the supported domain every probe was rejected, the copy kept its previous time *and* its
cached new moon, the exit condition could never become true, and the loop spun forever. It is
bounded and status-checked now (`mcobject.cpp`: at most eight passes, `SetTime` and `GetNewMoon`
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
  v1's `mcMoonGetRiseSet` reports no rise where v2's window scan (which computes past the edge
  instead) finds one. Windows within a day of either endpoint are outside what either surface
  promises.
- `timeZone` used to be the only member without a default initializer (D12/G33). It has one now,
  so a locally constructed `Data` is fully value-initialized whether or not `SetTime` runs first.

## 5. Canonical home

This repo is the standalone home.



Every figure this project asserts is
measured in this repo against USNO, JPL or a compiled oracle. Per fix-plan
decision 0.1 this repo is the canonical home — the engine is developed here and vendored out,
never the reverse.

## 6. Build

- `CMakeLists.txt`: `project(mcApi CXX)` — **one language**. It was `project(mcApi C CXX)` with a
  `file(GLOB_RECURSE C_SOURCE src/*.c)` while the C99 astronomy-engine was compiled into the
  library; both existed solely for that one TU and were removed with it on 2026-09-03.
  `CXX_STANDARD 17`, static lib `mcApi` + `mcApi-demo`. Requires CMake ≥ 3.5 (works with Android
  SDK cmake 3.31.5 and 4.1.2; verified).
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

## 7. Gates

The invariants above are machine-checked; each script is standalone and runs from the repo root.

| gate | what it holds | current |
|---|---|---|
| `tests/run_tests.sh` | the full Catch2 suite: characterization goldens (regenerated once at the accuracy swap and reviewed field by field — they pin the fixed engine now, not the as-found one), USNO comparisons, the API contract, the v1↔v2 equivalences, the flipped defect tests, and the `[oracle]` port comparison | 109 cases / 11 763 assertions, all green |
| `tests/run_tests.sh "[oracle]"` | **the port is a faithful transcription, rechecked not trusted**: this repo's ephemeris against the reference engine over 80 000 samples spanning years −2000…+3000, compared at matched Terrestrial Time so the check survives a future ΔT decision | Moon chain and ΔT bit-identical; Sun ≤ 2.0e−10 arcsec / 9.2e−05 m, against gates of 1e−6 arcsec / 1 m |
| `tests/run_tsan.sh` | **v2's thread-safety contract, proved not asserted**: the v2 surface on four concurrent threads under ThreadSanitizer, with every source in the binary instrumented (there is no third-party TU left to hide a race) | 0 race reports |
| `tests/check_exports.sh` | with `-fvisibility=hidden`, a shared build exports only `mc*`/`mdc*` (internals in namespace `mdc` stay out of consumers' symbol tables), **and contains no `Astronomy_*` symbol at all** — checked over the whole symbol table, so a statically-linked-but-hidden engine cannot pass | clean |
| `tests/run_tidy.sh` | clang-tidy over every shipping TU with the committed config, the ported ephemeris included (`tests/third_party/` excluded — not ours to fix) | 0 findings |
| `tests/coverage.sh` | line coverage over `src/`, vendored Catch2 and the oracle linked uninstrumented | 98.81 % lines / 98.22 % functions / 95.95 % regions over all thirteen shipping TUs |
| `tests/regen_characterization.sh` | the golden regenerates **bit-identical** from a build containing only shipping sources — the proof that porting the engine out changed no output | sha256 unchanged |

`run_tsan.sh` originally existed because vendoring introduced exactly one real data race
(upstream's non-atomic `_CalcMoonCount`), removed by a recorded patch. That engine no longer
ships, so the gate now proves the simpler and stronger thing: our own ephemeris holds no mutable
state. The normative claim in [api-v2.md](api-v2.md) is only as good as the check that reproves it.
