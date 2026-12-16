# MoonDataCalculator (mcApi)

C++17 library computing Moon/Sun data for embedding: ecliptic/equatorial/horizontal
positions, rise/set, moon phase quantities and phase-event instants, lunar days, zodiac ingresses,
sidereal time. The API is **[src/mdc.h](src/mdc.h)** — stateless `mdc*` functions, C-valid header,
thread-safe by construction ([docs/api.md](docs/api.md)). Since **3.2.0 (2026-10-21)** two optional
modules sit beside it, each with its own header: astrology chart math, ayanamsa, lunar nodes,
crossings, aspects and eclipses ([src/mdc_astro.h](src/mdc_astro.h)), and the planets Mercury–Pluto
from JPL DE441 plus Chiron, with stations, retrograde cycles and (since 3.3.0) sign changes
([src/mdc_planets.h](src/mdc_planets.h)).
A client links only what it calls. The legacy `mc*` object API was **removed on 2026-09-03 at
3.0.0**. `src/` contains no vendored code: its ephemeris
is a transcription of parts of astronomy-engine and its full IAU 2000B nutation table comes from
USNO's NOVAS, both under the notices in [LICENSE](LICENSE) — see the contract below.

**Where every result comes from, and which parts are NASA's:** [docs/sources.md](docs/sources.md).
Planets come from NASA JPL's DE441; the Moon and Sun are established theories of motion (Brown's
lunar theory, VSOP87) with their constants fitted to DE441;
ΔT and the eclipse definitions are NASA's; the Earth's orientation follows IAU standards; phase,
rise and set definitions are the U.S. Naval Observatory's. That page links every source and lists
which statements about the library are accurate.

**Accuracy status (USNO figures first measured 2026-09-02 and JPL figures 2026-09-03; both
re-measured 2026-10-20 with 3.2.0's DE441 corrections, as each figure says).** Positions come
from the series in `src/math/`, `src/moon/` and
`src/sun/` — transcribed from astronomy-engine and verified bit-for-bit against it at 3.0.0; since
3.2.0 the published Sun and Moon are those series plus DE441-fitted corrections — and the derived
times moved with them when they replaced the old truncated series. Against this repo's USNO
goldens: phase instants **93.0 % minute-exact** over 2020–2030 (n = 545; 92.8 % before 3.2.0) where
they were 12.8 % exact and −5…+7 min. Two comparison methods run through these docs and each is
labelled wherever it appears: **RAW** = engine instant − USNO's published instant (USNO publishes
rounded minutes, so ±0.5 min of any RAW spread is the oracle's own quantisation); **ROUNDED** =
engine instant rounded to the nearest minute in absolute UT − the same published instant, which is
the "does a reader see the same printed minute?" statistic every minute-exact percentage counts.
Over those rows: RAW mean +0.0749, RMS 0.2975, range −0.58…+0.63 min; ROUNDED mean +0.0624,
RMS 0.2641, every event within ±1 min.
Also: **rise/set worst 32 s** across 5 locations × 8 dates including 70 °N, with zero presence
disagreements, where they were ±5–23 min with three; Sun longitude at the 2026 cardinal instants worst
**1.58″** (was −15…+75″). Illuminated fraction and earthshine are now computed from the true
phase angle (against JPL Horizons, 1700–2300: RMS 0.0017, worst 0.0031 percentage points) and
`ageDays` is elapsed time since the actual new moon. **Measured against JPL Horizons on 2026-09-03** (TT-pinned, so ΔT stays out
of the residual; method and full tables in
[_analysis/11-jpl-horizons.md](_analysis/11-jpl-horizons.md)): Moon ecliptic longitude RMS
**0.84″** over 2020–2030 — a parabola by era (14.1″ at 1700, 7.3″ at 2200), so no arcsecond claim
stands without its century. Since 3.2.0 the Sun and Moon carry DE441-fitted corrections that remove
that drift: 0.81″ over 2020–2030, ≤ 1.3″ in every century 1700–2300 and ≤ 2.3″ in every 500 years
of the domain ([docs/moon-position.md](docs/moon-position.md) §7) — Moon distance mean −10.5 km, RMS 10.6 km against DE441's
geometric range in every era (Horizons' light-time-aberrated "delta" reads 29 km RMS, a convention), and
topocentric altitude RMS 0.45′–1.45′ airless, the Sun's +0.10′…+0.14′ bias being exactly the 8.8″
solar parallax we do not apply. **Known growing limitation:** the ephemeris's ΔT model reads
+5.87 s high for 2026 and drifts further (+23.78 s by 2050); measured across USNO's whole
published range, agreement with USNO holds through about **2055** and then the two ΔT
extrapolations diverge — −88.7 s by 2100, none of it the ephemeris
([docs/conventions.md](docs/conventions.md) §3). The full trust table, with every residual and
every accepted approximation, is [docs/accuracy.md](docs/accuracy.md).

**The modules (3.2.0; sign changes 3.3.0): accuracy and limits.** Every figure is a test against the named authority's
published data, and no other library is used as evidence. The one comparison with software, Swiss
Ephemeris for the houses, is a cross-check: no authority publishes house cusps, so the evidence is
each house system's own definition. Full tables:
[docs/accuracy.md](docs/accuracy.md) §11 (astro) and §12 (planets).

| what | checked against | result |
|---|---|---|
| planets, astrometric direction | JPL Horizons, −2000…+3000 | 0.002–0.039″ RMS per planet over the whole domain, within 0.01″ of that in every millennium |
| planets, apparent place | JPL Horizons, 1962–2026 | 0.055–0.069″ RMS (0.03″ is the data; the rest is Horizons' older frame) |
| stations | timed from Horizons' longitudes, 2019–2026 | worst 5–36 s per body |
| stations, whole domain | the same solver on exact JPL DE441 | 2.6–7 s RMS, worst 87 s (Mars, at a data-segment join) |
| Mercury stations | NAOJ almanac, 2026 | −11…+24 s (NAOJ prints minutes) |
| Chiron | JPL Horizons, 1600–2500 | 0.011″ RMS; stations worst 25 s |
| planet sign changes (3.3.0) | JPL Horizons, 1990–2050 | the same 2 276 crossings, signs and directions; longitude 0.003–0.026″ RMS after Horizons' frame offset |
| planet sign changes, whole domain | the same solver on exact JPL DE441 | 188 911 crossings, one to one; p90 0.8–6.5 s for every body |
| eclipses | NASA Five Millennium Canons, 1900–2100 | all 457 lunar and 451 of 452 solar found, types equal, greatest eclipse RMS 2–4 s |
| houses | their definitions; Swiss Ephemeris cross-check 1850–2050 | ≤ 0.034″ |
| Lahiri ayanamsa | Indian Astronomical Ephemeris 2026 | 0.029″ RMS (printed to 0.1″) |
| true lunar node | JPL DE441, 2020–2030 | 5.3″ RMS |
| apparent sidereal time | IAU SOFA; USNO | SOFA's procedure to < 2e−6″; USNO within 0.00017 s |

Limits that ship ([docs/conventions.md](docs/conventions.md) §4):
- **Event times carry the ΔT model:** +5.87 s high in 2026, +23.78 s by 2050. Positions at a given
  instant do not.
- **Eclipses before 500 AD:** NASA's canon times run up to ~6 min earlier than ours. That is NASA's
  older ephemeris: on the eclipses checked directly against DE441, ours is within 10 s of DE441's own.
- **Chiron exists only 1600–2500**, JPL's integration span (`ArgumentRange` outside, and in the
  span's first ~1.2 h).
- **Mars–Pluto are system barycentres**, at most ~0.1″ from the planet's centre (Pluto).
- **The core Sun and Moon use a 5-term nutation**, the planets and chart angles the full IAU 2000B:
  a sidereal Sun or Moon can sit up to 0.27″ from the planets' frame.
- **Station, cycle and sign-change searches never answer outside the domain** (or Chiron's span):
  they return `ArgumentRange` where the core's searches may answer past the domain top.
- **A sign change's time is position error over speed:** seconds for most, more near a station, where
  the planet barely moves. Against an IAU 1976 frame such as JPL Horizons' it differs by 0.047″ ÷
  speed by convention: under a second for Mercury, about a minute for Pluto.
- **Not included:** topocentric or heliocentric planets, other asteroids, eclipse contacts,
  magnitudes, paths or local visibility, house systems other than Placidus, Porphyry and Whole Sign,
  and ayanamsas other than Lahiri.

## Engineering contract (normative)

The load-bearing rules of this library. A change that violates one is wrong even if every test
passes; deliberately changing a rule requires updating this section, the tests that pin it, and
the consumers. Every claim below is verified by the test suite or a recorded check.

- **Language & ABI.** C++17 sources (floor raised from C++11 in refactor step A7; compile
  verified with `-std=c++17 -fno-exceptions`), flat `extern "C"` API, **no object and no
  allocation** — every entry point is a pure function of its arguments. No ownership crosses the
  boundary. The tree is embedded verbatim by
  emscripten (web) and the NDK (Android): nothing in `src/` may assume a hosted OS beyond
  `<cmath>` — no I/O, no clocks, no locale, no OS calls. There is no longer any exception to
  this rule.
- **Dependencies.** **None.** The shipped library is `src/*.cpp` and nothing else: one C++17
  compiler, `<cmath>`, no link-time dependency, no C translation unit, no vendored code. Shipped
  data, all credited in [LICENSE](LICENSE): the planets module's `src/planets/planet_data.cpp` (JPL
  DE441) and `src/planets/chiron_data.cpp` (JPL Horizons), generated in this repo by
  `tools/planets/`; the full IAU 2000B table in `src/math/nutation2000b.cpp` (from USNO's NOVAS); and
  the core's DE441-fitted correction rows. Data, not code.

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

  **No number moved in that port (3.0.0).** The transcription is verified mechanically, not
  trusted: the engine is retained under [tests/third_party/astronomy/](tests/third_party/astronomy/)
  as a **test-only oracle** — the same category as Catch2, never compiled into the library — and
  [tests/oracle_tests.cpp](tests/oracle_tests.cpp) compares the two over 80 000 samples spanning
  years −2000…+3000 on every test run. Since 3.2.0 the published Sun and Moon add DE441-fitted
  corrections (by design, so they now differ from the engine); what the oracle checks is the
  transcription underneath: the lunar series with zero offsets and ΔT **bit-identical**, the
  engine's solar frame chain on the library's Earth bit-identical, the Earth series within
  6 × 10⁻⁵ m (the engine's auto-vectorized `VsopCoords`). `tests/check_exports.sh` fails if a
  single `Astronomy_*` symbol reaches the built library.

  Test-only dependencies: Catch2 v3.16.0 (BSL-1.0) and astronomy-engine, both under
  `tests/third_party/`. Adding third-party code to `src/` requires recorded provenance, checksum,
  upgrade procedure and gate coverage — and, on the evidence above, a reason it cannot be a
  test-only oracle instead.
- **Errors & safety.** A native fault here surfaces as an opaque crash in JS/Kotlin — so:
  **no exceptions, no `abort`/`exit`, no heap allocation; every failure is a status code
  return code** (verified across our sources: zero throw/malloc/abort sites; builds under
  `-fno-exceptions`).
  Out-params are unspecified on non-Success — always check the status. Absent rise/set events
  are NaN *with* Success (the one NaN-by-design case). **The library never answers a question it
  cannot answer correctly:** since 2026-09-02 non-finite input and out-of-domain times are
  *rejected* with `ArgumentRange` (5) at every entry point, instead of being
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
- **Concurrency.** Thread-safe by construction — pure functions, no shared state, no caches
  and are safe on different threads. The ephemeris underneath holds no mutable state, caches
  nothing and takes no locks; [`tests/run_tsan.sh`](tests/run_tsan.sh) proves it, now with every
  source in the binary instrumented because every source in it is ours. (Historically this gate
  existed to hold the vendored engine to the same promise: it reported 4 races from a non-atomic
  counter in upstream's `CalcMoon`, and 0 after the local patch that removed it.)
- **Determinism.** Output is a pure function of (time, location, tz) and libm — no wall clock,
  no randomness, no environment. Same toolchain ⇒ bit-identical results (the characterization
  golden depends on this); across libms only last-ulp drift is acceptable.
- **Performance.** All figures and the reproducible harness live in
  [docs/performance.md](docs/performance.md) — one place, because they were previously quoted into
  six documents from a harness that was then deleted. Position calls are single ephemeris
  evaluations: **~370 ns** per Moon call, **~320 ns** per Sun call at `-O2`. Searches are single-
  digit microseconds since the 2026-09-03 solver pass; the heaviest call is `mdcLunarDayNumber` at
  **~123 µs** (~700 hourly grid points, ~55 % evaluated under the provable-sign skip).
  `-Os` costs 1.6–1.8× on the Moon chain and ~8 % on the Sun. Code size of the core: `__text`
  **26 872 bytes** dead-stripped at 3.2.0 (25 368 at 3.1.0; the difference is the DE441
  corrections and the shared full-nutation table, which no core function calls and a static or
  WASM link drops; method on that page). Against the pre-swap truncated series, measured
  in a worktree with the same harness: **~2.8× on the Moon and ~24× on the Sun** per position —
  size-optimised consumers should budget from the `-Os` column of that page. Bought ~90× the
  angular accuracy, and the 2026-09-03 solver pass pulled the event searches back to 1.3–3.4× of
  their pre-swap cost.
- **Math precision.** Every formula cites a published source ([docs/references.md](docs/references.md));
  accuracy is *measured* against USNO/JPL, never asserted from theory
  ([docs/accuracy.md](docs/accuracy.md));
  test tolerances only tighten, unless a decision is
  recorded in `_analysis/`; any output change requires a reviewed regeneration of the
  characterization golden ([tests/README.md](tests/README.md)).

## Quick start (C or C++)

```c
#include "src/mdc.h"

/* stateless: no objects, no lifecycle, any thread. radians / kilometers / engine-seconds. */
double t = unixSeconds - 946727936.0;   /* seconds since 2000-01-01T11:58:56Z */
double phase, ageDays, illum, rise, set;
mdcPhaseInfo(t, &phase, &illum);        /* ~0.7 us: the two instantaneous scalars */
mdcMoonAge(t, &ageDays);                /* ~4 us: a new-moon search, only when wanted */
mdcMoonRiseSet(dayStartT, 0.4810, 0.9408, &rise, &set);   /* explicit day window, radians */
```

Full API contract: [docs/api.md](docs/api.md).
[demo.cpp](demo.cpp) prints the whole surface on a few instants (prints values, asserts nothing).

## Build

```bash
# library + demo (CMake ≥ 3.5; Android SDK cmake works)
cmake -B build && cmake --build build && ./build/mcApi-demo

# or directly — one compiler invocation, no dependency to build first:
clang++ -std=c++17 -O2 -I. demo.cpp src/core.cpp src/mdc.cpp \
    src/sun/sunpos.cpp src/moon/moonpos.cpp src/math/utils.cpp src/math/transform.cpp \
    src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
    src/moon/lunar_series.cpp src/sun/solar_series.cpp src/math/nutation2000b.cpp -o demo
# the astro module (mdc_astro.h), if you call it, adds:
#   src/astro/mdc_astro.cpp src/astro/sidereal.cpp src/astro/chart.cpp
#   src/astro/ayanamsa.cpp src/astro/lunar_node.cpp src/astro/aspects.cpp src/astro/eclipses.cpp
#   src/astro/constellations.cpp src/astro/constellation_data.cpp
# the planets module (mdc_planets.h; ~2.1 MB of JPL data), if you call it, adds:
#   src/planets/mdc_planets.cpp src/planets/ephemeris.cpp src/planets/apparent.cpp
#   src/planets/stations.cpp src/planets/planet_data.cpp src/planets/chiron_data.cpp
```

## Tests

```bash
tests/run_tests.sh            # builds and runs the whole suite natively
tests/run_tests.sh "[oracle]" # just the port-vs-reference-engine comparison
tests/run_tidy.sh             # clang-tidy under the committed config (must be 0 findings)
tests/check_exports.sh        # symbol hygiene: only mdc* exported, no Astronomy_* at all
tests/check_wasm_split.sh     # core-only WASM build unchanged by the other modules (needs em++)
tests/run_tsan.sh             # ThreadSanitizer on the thread-safety contract
tests/coverage.sh             # instrumented build + line-coverage report (llvm-cov)
```

The suite pins behavior against external truth: USNO golden files for phase instants and rise/set
(tolerance bands are the measured errors, and may only tighten), engine characterization goldens
(exact regression lock), the `[oracle]` comparison against the reference engine, unit tests for
the math layer, and API-contract tests; the astro module adds IAU SOFA and USNO goldens, the planets
module JPL DE441, JPL Horizons and NAOJ ones. State now,
3.3.0 (2026-10-21): **159 test cases, 118 377 assertions, 0 failures** natively (2026-10-21; the count is libm-dependent — 118 366 under emscripten/musl, both green) — the earlier drop from 110 cases with the `mc*`
scaffolding and the 3.1.0 growth are both accounted case by case in
[tests/README.md](tests/README.md); clang-tidy 0 findings, exports clean
(`mdc*` only), ThreadSanitizer 0 races. Coverage of `src/` (test-only oracle and Catch2
excluded), measured 2026-10-21: **97.40 % lines / 94.91 % regions / 89.36 % branches**
over the 25 shipping translation units (12 core, 7 astro, 6 planets) — the distance from 100 % is the solvers' censused
defensive armor, accounted side by side in
[tests/README.md](tests/README.md). See that page too for the flip list with each fix's outcome.

## Documentation

[docs/README.md](docs/README.md) is the index: architecture, API contract, time scale &
coordinates, the Sun/Moon series with their book provenance, phases, rise/set, lunar days &
zodiac, measured accuracy, references.

Analysis and planning documents live in [_analysis/](_analysis/) — dated records, one per phase:
the current-state survey with the defect register (D1–D16), the calculation audit, the JPL Horizons
campaign, the astrology extension (16), planet sign changes (17) and the Moon-phase-type analysis
(18). They record how each decision was reached; the pages in `docs/` state what is current.

## Repository layout

```
src/            the engine (the only code consumers embed, and now all of it); this repo is
                its canonical home — formatting governed by .clang-format, lint by .clang-tidy
src/math/       time scale (ΔT), nutation/obliquity, and the frame rotations
src/moon/       the lunar series and the Moon position funnel
src/sun/        the solar (Earth VSOP87) series and the Sun position funnel
src/astro/      the astro module (mdc_astro.h, 3.2.0): nutation, sidereal time, chart angles, houses,
                ayanamsa, lunar nodes, Sun and sidereal longitude crossings, aspects, eclipses
src/planets/    the planets module (mdc_planets.h, 3.2.0): Mercury-Pluto from JPL DE441 and Chiron
                (1600-2500) from JPL's small-body solution: apparent places, longitude rates,
                stations, retrograde cycles and shadows, sign changes (3.3.0)
tools/planets/  the generator of the planets module's data from JPL (tool-only)
demo.cpp        manual smoke demo of the mdc* surface (prints values, asserts nothing)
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
5. ✅ **v3.0.0 and the external-truth campaign**, 2026-09-03: the deprecated `mc*` surface
   removed outright (owner's decision — no deprecation window), the version macros raised to
   3.0.0, the repository tagged `v3.0.0`, and the CI workflow live since the first push (it runs
   on every push; six job definitions *then* — eight since item 7, the test job on a macOS +
   Linux matrix). Acceptance
   criterion 2 was discharged the same day: positions measured against **JPL Horizons**
   ([_analysis/11-jpl-horizons.md](_analysis/11-jpl-horizons.md)) — geocentric per era, across
   the whole declared domain, and topocentric — and phase instants against USNO's whole
   published range, which located the **~2055 ΔT boundary** now pinned by test
   ([docs/conventions.md](docs/conventions.md) §3). The audit's gap register G1–G60 is closed,
   and the solver-efficiency pass ([_analysis/12-solver-efficiency.md](_analysis/12-solver-efficiency.md))
   pulled the event searches back to 1.3–3.4× their pre-swap cost.
6. ✅ **3.1.0 surface expansion**, 2026-09-07
   ([_analysis/15](_analysis/15-octant-semidiameter-longitude-api.md)):
   the 8-phase **octant**
   (`mdcPhaseOctant`/`mdcNextOctantAfter` — a convention fixed here, even boundaries bit-identical
   to the phase events by construction), apparent **semidiameters** (verified against JPL
   Horizons' angular diameters at 0.141″/0.0078″ RMS with identical radius constants), and the
   generic **longitude crossing** `mdcNextMoonLongitude` (sidereal ingresses become solvable
   downstream; the ayanamsa model deliberately stays the caller's). No existing code path
   changed — the characterization golden's pre-existing columns regenerated byte-identical,
   mechanically verified. The campaign also validated the shared solver seeding guard
   domain-wide for the first time (drift reaches 1.35 d at the −2000 edge against the 1.5 d
   guard; an independent whole-domain check found 0/2 500 mismatches).
7. ✅ **The ship toolchains, gated**, 2026-09-07: CI now builds both toolchains consumers
   actually ship through (`emscripten` and `android-ndk` jobs, eight in all). The emscripten job
   compiles the library under the shipping `-fno-exceptions` config and **runs the whole suite
   under node — 96 cases, 0 failures on musl's libm**, which is the first time the
   characterization goldens' 1e-9 cross-libm tolerance has ever met a second libm; it held. The
   android-ndk job compiles the library for **both shipping ABIs** (arm64-v8a, x86_64) and links
   the test binary. The first manual run produced exactly the finding the gap existed to find,
   and it was in a *test*: `transform_safe_asin_clamps_at_exact_zenith_and_nadir_G55` asserted
   that a bare `std::asin(1 + ulp)` returns NaN — true on Apple's libm, false on musl. The
   shipping clamp behaved identically on both, so the non-portable assertion was the whole
   defect; it is gone ([tests/README.md](tests/README.md)). **The one honest hole left:**
   bionic's libm is compiled against but never executed — running that binary needs a device or
   emulator, deliberately not wired into CI rather than committed as a slow, unverifiable gate.
8. ✅ **3.2.0, the astrology extension**, 2026-10-21
   ([_analysis/16](_analysis/16-astrology-extension.md)): two new modules beside an unchanged core
   API. The **astro** module (`mdc_astro.h`): IAU 2000B nutation and sidereal time, chart angles
   and Placidus / Porphyry / Whole Sign houses, the Lahiri ayanamsa, mean and true lunar nodes, Sun
   and sidereal crossings, aspects and eclipses — checked against IAU SOFA, USNO, the Indian
   Astronomical Ephemeris and NASA's eclipse canons. The **planets** module (`mdc_planets.h`):
   apparent positions, rates, stations and retrograde cycles of Mercury–Pluto from JPL DE441 over
   the whole domain, and Chiron over JPL's 1600–2500 — checked against DE441 itself, JPL Horizons and
   NAOJ. The core's Sun and Moon gained DE441-fitted corrections, so existing outputs moved, by
   design and reviewed: the Moon's longitude now holds ≤ 2.3″ RMS in every 500 years of the
   domain, where across it it had read 1 366″ RMS, worst 1.22°. A review pass by independent agents found and fixed 53 issues before release
   (_analysis/16 §24). The core-only WASM build is byte-identical whatever else is linked.
9. ✅ **3.3.0, planet sign changes**, 2026-10-21 ([_analysis/17](_analysis/17-planet-ingress.md)),
   `mdcNextPlanetZodiacIngress`, every crossing of a 30° boundary by
   Mercury–Pluto and Chiron, each direction its own event. It is checked against JPL Horizons
   (1990–2050, the same 2 276 crossings) and, for Mercury–Pluto, against exact DE441 over the whole
   domain (188 911, one to one). Saturn–Pluto's data was tightened for it (owner's decision, +25 KB,
   _analysis/17 §6): every body's sign changes are within 6.5 s of exact DE441 at the 90th percentile.
   That moved those four bodies' 3.2.0 positions toward DE441 by up to 0.08″, their stations by up to
   3 s; nothing else changed.
   The post-2055 ΔT divergence is documented and machine-checked rather than chased
   ([docs/conventions.md](docs/conventions.md) §3). Nothing else is on file: new work starts
   with its own `_analysis/` note.

Licensed under the [MIT License](LICENSE) (owner's decision, 2026-09-02, closing defect D15);
third-party notices and data credits (astronomy-engine, Catch2, NOVAS, JPL, IAU SOFA, NASA, IAE,
USNO, NAOJ, Swiss Ephemeris) are in the same file.
