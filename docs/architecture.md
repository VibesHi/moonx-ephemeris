# Architecture

## 1. Layering

```
mdc.h / mdc.cpp            v2 PUBLIC surface (2.0.0+): stateless mdc* functions, C-valid
        │                  header, validation + km conversion   ─┐
        ▼                                                        │ both call
core.h / core.cpp          mdc::core — pure functions of (t, lon, lat): positions,
        ▲                  phase scalars, horizontal, windowed rise/set, events
        │ (independent legacy path, pinned quirks)               │
mcapi.h / mcapi.cpp        v1 surface (DEPRECATED, removed 3.0.0): 23 mc* forwards
        ▼                                                        │
mcobject.h / mcobject.cpp  MCObject { Data } — v1 state/caching layer + the v1 quirk
        │                  behaviors, preserved verbatim until removal
        ▼                                                        ▼
sun/sunpos.*  moon/moonpos.*   pure ecliptic position series (T in centuries)
math/transform.*  math/utils.* GMST, obliquity, rotations; angle helpers
status.h                       mcStatus enum (namespace mdc)
```

Dependencies point strictly downward. The two position functions remain the **sole** astronomy
entry points — the pivot the accuracy phase swaps out (handoff §5.2), now upgrading v1 and v2
at once through `core`.

## 2. Object model and ABI (v1 surface only — v2 has no objects)

- The caller owns the memory: `mcGetApiBufferSize()` (= 264 bytes with this compiler; **not** a
  stable constant — always query) → `mcInit` placement-news an `MCObject` into it; `mcDestroy`
  destructs. No allocations inside; the object is trivially relocatable bytes.
- Every entry checks a signature word (`0x4D43414F`, "MCAO" — an explicit constant since A9;
  a zeroed/foreign buffer fails with `InvalidObject` = 2, verified).
- All outputs are by non-const reference; return is always `int(mcStatus)`:
  `Success=0, Complete=1, InvalidObject=2, InvalidDate=3, LocationRequired=4, ArgumentRange=5`
  (all verified; `NotImplemented=−1` is unused). On non-Success returns, out-params are
  unspecified — except the documented NaN convention for absent rise/set events, which comes with
  `Success`.
- Thread-safety: none per object (mutable cache); distinct objects are independent. No
  runtime-initialized globals remain: the former `pi`/`Deg()` are `constexpr` since A7
  (bit-identical values, probe-verified).

## 3. The cache — status bits

`Data::status` guards compute-once members; `SetTime`/`SetLocation` clear dependents:

| bit | guards | reset on SetTime | reset on SetLocation |
|---|---|---|---|
| StatusTime / StatusLocation | inputs valid | — | — |
| StatusSunPosition (0x100) | λ,α,δ,r of Sun | ✓ | – (correct: geocentric) |
| StatusSunHorizontal (0x200) | az/alt of Sun | ✓ | ✓ — but **never set** (D6: wrong bit set by the getter → cache never engages, recomputes every call, results correct) |
| StatusSunRiseSet (0x400) | sun.rise/set | ✓ | ✓ |
| StatusMoonPosition (0x1000) | λ,β,α,δ,r of Moon | ✓ | – |
| StatusMoonHorizontal (0x2000) | az/alt/posAngle | ✓ | ✓ |
| StatusMoonRiseSet (0x4000) | moon.rise/set | ✓ | ✓ |
| StatusMoonPlanetshine (0x8000) | planetshine | **✗ — MISSING (bug D3)**: stale value returned after SetTime (verified) | – (correct) |
| StatusNewMoon (0x10000) | newMoon | ✓ | – (correct: geocentric) |
| Global/LocalStellarTime | GMST/LMST | ✓ | local only ✓ |
| StatusEclipticInclination | ε | ✓ | – |

`RequireTime`/`RequireLocation` turn missing inputs into `InvalidDate`/`LocationRequired`.

## 4. The internal-iteration pattern

Search algorithms (`NextPhase`, `GetNewMoon`, rise/set scans, `GetMoonNextRise`,
`GetNextMoonDayStart`, `GetNextMoonZodiacLon`, `GetRiseCount`) never mutate the public object's
time. They copy `Data` (or default-construct one), then repeatedly `SetTime` + query the copy.
Costs: each probe recomputes positions from scratch (no memoization across probes); since A9
the scan loops reuse a single hoisted `Data` copy. Fine at current scales (a rise/set day
scan ≈ a dozen probes; `GetRiseCount` ≈ 700).

Two initialization subtleties (D12): `timeZone` is the only member without a default initializer.
The object-scope instance is value-initialized (`Data data{}` → 0.0), and locally-constructed
copies always `SetTime` before use — safe today, fragile under refactoring.

## 5. Canonical home

This repo is the standalone home.


Per fix-plan decision 0.1 this repo is the canonical home — the engine is developed here and
vendored out, never the reverse; the refactor phase modifies `src/` under the characterization
invariant (outputs pinned).

## 6. Build

- `CMakeLists.txt`: static lib `mcApi` + `mcApi-demo`, both C++17 (floor raised in A7). Requires CMake ≥ 3.5
  (works with Android SDK cmake 3.31.5 and 4.1.2; verified).
- Or directly: `clang++ -std=c++17 -O2 -I. demo.cpp src/*.cpp src/{sun,moon,math}/*.cpp` — no
  dependencies beyond libm.
- Consumers compile the sources with emscripten (web) / NDK (Android); nothing here may assume a
  hosted OS beyond `<cmath>`.
