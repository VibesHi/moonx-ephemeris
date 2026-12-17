# Test suite

Native, dependency-free beyond one vendored framework: **Catch2 v3.16.0**, checked in as the
official two-file amalgamated distribution under [third_party/catch2/](third_party/catch2/)
(BSL-1.0; provenance and upgrade notes in its README). Chosen 2026-09-02 after a
maintenance/usage review of GoogleTest, Catch2 and doctest. Built to pin the **current**
behavior of the engine before any refactoring — bugs included, asserted deliberately. Since the
accuracy phase (2026-09-02) those bug assertions have been *flipped*: each one now asserts the
fixed behavior, and the flip list below records the outcome of every single row.

```bash
tests/run_tests.sh                 # build + run everything
tests/run_tests.sh "[phase]"       # one area by tag: [utils] [transform] [position] [phase]
                                   #   [newmoon] [riseset] [moonday] [zodiac] [v2] [char] [oracle] [astro]
                                   #   [planets]
tests/run_tests.sh "phase_*"       # or by test-name glob
tests/run_tests.sh --reporter junit  # JUnit XML for CI (any Catch2 CLI flag works)
tests/coverage.sh                  # instrumented build + llvm-cov line report for src/
tests/run_tidy.sh                  # clang-tidy under the committed config (must be 0 findings)
tests/check_exports.sh             # symbol hygiene: only mdc* exported (-fvisibility=hidden)
tests/run_tsan.sh                  # ThreadSanitizer: the thread-safety contract (must be 0 races)
tests/check_wasm_split.sh          # modules: core-only WASM unchanged by the other modules (em++)
tests/gen_sofa_goldens.sh <tarball>  # regenerate goldens/sofa_astro.h from the pinned IAU SOFA release
python3 -I tests/gen_usno_sidereal.py  # regenerate goldens/usno_sidereal.h from USNO's service
python3 -I tests/gen_usno_seasons.py   # regenerate goldens/usno_seasons.h (1700-2100, cached)
tests/gen_iae_ayanamsa.sh <IAE2026.zip>  # goldens/iae_ayanamsa.h from the official IAE (macOS PDFKit)
tests/gen_de441_node.sh <sofa tarball> <horizons dir>  # goldens/de441_moon_node.h (queries in the script)
VENV/bin/python -I tests/gen_swe_houses.py   # goldens/swe_houses.h (needs pyswisseph in VENV)
python3 -I tests/gen_nasa_eclipses.py <dir>  # goldens/nasa_eclipses.h from NASA's two canon catalogues
python3 -I tests/gen_de441_earth.py <dir>    # goldens/de441_earth.h + the core Sun's DE441 correction rows
tests/gen_de441_moon.sh <horizons dir>        # goldens/de441_moon.h + the core Moon's DE441 correction rows
python3 -I tests/gen_horizons_planets.py <dir> 7 29  # goldens/horizons_planets.h (planets vs JPL Horizons)
python3 -I tests/gen_horizons_stations.py <dir>      # goldens/horizons_stations.h (stations from Horizons)
python3 -I tests/gen_horizons_chiron.py <dir>        # goldens/horizons_chiron.h (Chiron vs Horizons)
python3 -I tests/gen_horizons_ingress.py <dir>       # goldens/horizons_ingress.h (sign changes from Horizons)
# goldens/de441_planets.h, de441_stations.h, de441_ingress.h and src/planets/planet_data.cpp: tools/planets/README.md
# Solar and lunar fits, position nutation and GAST minus ERA in src/ — see tools/sunmoon/README.md
```

State (2026-10-21, 3.3.0): **159 test cases, 118 377 assertions, 0 failures**
natively; tidy 0 findings, exports clean (`mdc*` only), TSan 0 races. The **assertion count is
libm-dependent** — 118 366 under emscripten/musl, also all green — because a few sweeps assert per data-dependent
hit (the G55 clamp sweep fires on 10 latitudes under Apple libm, 8 under musl); the case count
and the pass/fail verdict are not. History of the count: it fell from
110 to 90 when the deprecated `mc*` surface went and took its scaffolding with it —
`api_tests.cpp` (16 cases pinning v1's object model), six `v2_tests` cases that existed only to
prove v2 == v1 bitwise, and three `phase_tests` cases asserting v1's `NextPhase` cursor
semantics — while assertions rose because the survivors sweep wider grids; the removal era also
added the two `mdcLmst` cases and `phase_usno_agreement_boundary_is_the_deltat_model_G57` with
its far-year goldens (`kUsnoPhasesFar`). The 3.1.0 expansion (_analysis/15) added six cases: the
octant convention truths, the even-boundaries-are-the-phase-events bit-identity, an independent
fine-scan first-boundary verifier spanning the whole domain, semidiameter asin-self-consistency
with measured range bands, the `mdcNextMoonLongitude` contract (residual, zodiac agreement,
strict-next and plateau semantics), one more characterization case — plus the five entry points'
arms in the validation tests. The astro module's first step (3.2.0, _analysis/16 §13) added seven
`[astro]` cases in `astro_tests.cpp`: IAU 2000B against SOFA (its own validation value, and 731
epochs over the domain), GAST and EO against SOFA in era bands, SOFA's `iauGst06a` case, USNO's
sidereal-time service, the ERA definition, and the astro API contract. The second step (§14) added
eight cases in `astro_chart_tests.cpp` — the Ascendant, Midheaven and each house system checked
against its definition over pole-to-pole frame grids, the polar fallback, the chart API contract —
and one characterization case, `characterization_astro_matches_snapshot` (the `kCharAstro` table,
appended to the golden with every earlier line byte-identical). The third step (§15) added eight
cases in `astro_points_tests.cpp` — the ayanamsa against the IAE 2026 table and its printed means and
against SOFA's precession, the mean node against SOFA, the true node against JPL DE441, the rates as
derivatives, the API contract — and `characterization_astro_points_match_snapshot`. The fourth (§16)
added four cases in `astro_crossings_tests.cpp` (the Sun against USNO's equinoxes and solstices
1700–2100, residuals and strict-next over the domain, the sidereal searches, the contract) and
`characterization_astro_crossings_match_snapshot`. The Swiss Ephemeris cross-check of the houses
(§14) added two cases to `astro_chart_tests.cpp`. Aspects (§17) added five in
`astro_aspects_tests.cpp`, against the definition of an orb. Eclipses (§18) added two in
`astro_eclipses_tests.cpp` (NASA's canons in eight complete windows, the contract) and
`characterization_astro_eclipses_match_snapshot`. The core Sun-latitude fix (§19) added
`sun_earth_matches_de441_by_era` in `sun_jpl_tests.cpp` (the core Earth against JPL DE441, latitude and
whole direction per era) and regenerated the characterization golden, a reviewed change of existing
numbers; `oracle_tests.cpp` now checks the transcribed series against the engine and the correction
separately. The Sun's longitude fix (§20) added longitude bands to that case and regenerated the
golden again. The Moon's DE441 correction (§21) added `moon_matches_de441_by_era` in
`moon_jpl_tests.cpp`, ran the oracle's Moon rows with zero offsets (still bit-identical), tightened the
true-node and eclipse bands, and regenerated the golden a third time. The planets module (§22) added
eight `[planets]` cases in `planets_tests.cpp`: the packed data against raw DE441, apparent and
astrometric places against JPL Horizons, stations against those timed from Horizons' own longitudes,
stations and cycles against the same solvers on exact DE441 (eleven windows, −1999…2999), NAOJ's
right-ascension stations, and the API contract with both domain edges. It changed no existing number.
Chiron (§23) added four more: its data against its Horizons source, its places and stations against
Horizons, and its contract over JPL's 1600–2500 span. The review pass before the owner's review
(_analysis/16 §24) added three: `astro_eo_and_gast_are_sofas_procedure_given_its_nutation` (the
equation of the origins and GAST against SOFA's own procedure, given SOFA's nutation),
`astro_sidereal_returns_are_the_next_revolution`, and `characterization_planets_match_snapshot` (a
planets table in the characterization golden). It tightened `CharClose` to 1e-12 relative, with a
stated absolute band for solver instants and finite-difference fields, and regenerated the golden
(eight eclipse peaks moved ≤ 0.19 s by the mean-syzygy fix). It also added checks to existing cases:
the Porphyry IC, each retrograde cycle against its own definition, eclipse duplicates, and the
chart grid's poles. Planet sign changes (3.3.0, _analysis/17) added five:
`planets_zodiac_ingress_matches_horizons` (the 2 276 crossings of 1990–2050 from JPL Horizons' hourly
longitudes, compared in longitude after Horizons' frame offset),
`planets_zodiac_ingress_matches_exact_de441` (every crossing of the station windows and two tangent
windows against the same solver on exact DE441), `planets_zodiac_ingress_named_cases` (Mercury's 2025
triple, Pluto's 2023–2024 quintuple, the Saturn tangent pair of 2905, three near misses),
`planets_zodiac_ingress_from_either_side_of_a_boundary` (one representable instant before and after a
crossing) and `characterization_planet_ingress_match_snapshot`, a new snapshot table (no existing value
changed).
The API contract case gained the call's checks.
Constellations (_analysis/22) added nine `[astro]` cases in
`astro_constellations_tests.cpp`: Roman's eight worked examples, every band of the table and the poles,
the J2000 zodiac starts against Davenhall and Leggett's year-2000 boundaries (CDS VI/49), the
closed-form starts against Roman's search along the ecliptic every 25 years over the whole domain,
the three lookup functions against each other and the nutation, the Sun's and Moon's next-change
searches against their definition, against a scan in six eras and at a start, and the API contract. No
existing number changed. State on 2026-12-16: **168 cases, 246 969 assertions, 0 failures** natively,
168 cases (246 958 assertions) under emscripten.

**Run on a second libm, 2026-09-07 — the first time.** The whole suite was compiled to
WebAssembly (emscripten 6.0.3) and run under node: **96 cases, 0 failures on musl's libm**,
including the characterization goldens, whose `CharClose` 1e-9 *relative* tolerance (1e-12 since
the 3.2.0 review) existed for
exactly this cross-libm case and had never been exercised by one. It held — no golden field
needed the tolerance's slack beyond last-ulp drift. The exercise also caught one **test**
asserting a host-libm property rather than a library property:
`transform_safe_asin_clamps_at_exact_zenith_and_nadir_G55` checked that a bare
`std::asin(1 + ulp)` returns NaN — true on Apple's libm, false on musl, which returns a finite
value for the same out-of-domain input. The shipping `SafeAsin` clamp produced identical results
on both libms; only the test's self-justification was non-portable, and it is gone (the
`if (cosZenith > 1.0)` guard and the `clamped >= 1` count already carry that argument).

**Both are CI jobs since 2026-09-07** (`emscripten`, `android-ndk` in
[`.github/workflows/tests.yml`](../.github/workflows/tests.yml)) — the emscripten job builds the
library under `-fno-exceptions` and **runs the whole suite under node**, the android-ndk job
builds the library for both shipping ABIs and links the suite binary. Reproduce locally with the
same commands (bash, from the repo root; the CI blocks were executed verbatim in a clean
worktree before they were committed):

```bash
. tests/sources.sh
# emscripten: build the suite to WASM and run it on musl's libm
emcc -std=c99 -O2 -c tests/third_party/astronomy/astronomy.c -o /tmp/astro.o
em++ -std=c++17 -O2 -I. $MDC_SRCS $MDC_TESTS \
    tests/third_party/catch2/catch_amalgamated.cpp /tmp/astro.o \
    -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=4MB -o /tmp/mc_tests.js
node /tmp/mc_tests.js          # 96 cases, 0 failures

# Android NDK: the library under the shipping contract flags, then the suite binary
NDKBIN=$ANDROID_HOME/ndk/28.0.13004108/toolchains/llvm/prebuilt/darwin-x86_64/bin
$NDKBIN/aarch64-linux-android35-clang++ -std=c++17 -O2 -fno-exceptions -I. -c $MDC_SRCS
$NDKBIN/aarch64-linux-android35-clang -std=c99 -O2 -c \
    tests/third_party/astronomy/astronomy.c -o /tmp/astro-ndk.o
$NDKBIN/aarch64-linux-android35-clang++ -std=c++17 -O2 -I. $MDC_SRCS $MDC_TESTS \
    tests/third_party/catch2/catch_amalgamated.cpp /tmp/astro-ndk.o -llog -o /tmp/mc_tests_android
```

Two toolchain gotchas worth keeping: emscripten's **default** exception mode is required unless
its cache is writable (`-fwasm-exceptions` needs a compiler-rt variant Homebrew ships no sources
for, so it tries to rebuild and fails); and the NDK link needs **`-llog`**, because Catch2's
debug-console path calls `__android_log_write`. **Bionic's libm is still unexercised**: running
that binary needs a device or emulator, so the android-ndk job compiles and links but does not
run — musl, via the emscripten job, is the second libm this suite actually executes on.

Coverage of `src/`, measured 2026-10-21 at 3.3.0: **97.40 % lines / 94.91 % regions / 89.36 %
branches** (97.64 / 95.39 / 90.24 at 3.2.0, after its review pass, _analysis/16 §24) across the 25 shipping translation units (12 core, 7 astro, 6 planets; the full
IAU 2000B, `math/nutation2000b.cpp`, counts as core since it moved there for the planets) — 97.68 /
96.77 / 93.82 before the planets module. The planets TUs run every line but three groups: the station
scan's exhaustion (untaken over the 106 776 searches of _analysis/16 §22.4); the review's restart when
the rate at `from` is exactly 0.0 (five lines: such a zero exists only in a ~1e-4 s window at some
stations, and whether it does depends on the libm and FMA, so no portable test lands on it; checked
by probe at Pluto's 2026 station, which it then skips correctly); and the frame bias's `constexpr`
matrix product in `planets/apparent.cpp` (eight lines the compiler evaluates, the artifact below). The
sign-change search (3.3.0) adds three of the same kind: its own restart on an exact-zero rate at
`from`; a longitude exactly on a boundary in its own arithmetic (the regression case of _analysis/17
§8 lands a few ulp from it); and the 40-year cap (the longest real gap is 30.3 years, Pluto).
Their missed regions and branch sides are failure returns, an ephemeris lookup outside the data,
which no in-domain call reaches (the domain edges are tested). The core's missed
set is unchanged from 3.1.0. The astro TUs miss only their `constexpr` table constructors (below) and
four defensive branch sides in `astro/chart.cpp`, censused in _analysis/16 §14.4. The crossing solver
(`astro/crossings.h`, a header template outside the per-file table) carries the core solver's
defensive sides, censused untaken over 2.13 M searches (§16.4); `astro/eclipses.cpp` misses only its
never-exhausted search return and the path-end iteration cap, censused untaken over 269 510 searches
(§18.4).
At 3.1.0 it read 97.51 / 96.17 / 91.86 over the 11 core TUs. The story of these percentages is
`core.cpp`'s defensive branches, and it is fully accounted in
[_analysis/13](../_analysis/13-untested-defensive-branches.md): every untaken branch side there
(33 at 3.1.0 — the 19 the 2026-09-03 solver pass left, censused unreachable over a 2.9 M-call
sweep, plus the 14 the 3.1.0 solvers added, censused the same way over 1.3 M calls before
landing) is a loop cap, bracket-escape/degenerate-slope safeguard, numeric clamp, or domain
guard whose triggering input no in-contract call constructs. Coverage runs at the current
constants should show **exactly that missed set**; a different one means the solvers changed —
re-run the census before touching the guards. (History of the triple: 98.13 / 98.23 / 96.52
measured before the solver pass; 98.20 / 97.22 / 94.05 after it, when the pass's armor landed;
the 3.1.0 dip is the new solvers' armor plus their odd-twin sampling shadows, with `mdc.cpp`
back at 100 % on all four measures.) Three functions report 0 %: the `constexpr` constructors of
the VSOP tables in `sun/solar_series.cpp`, which build compile-time tables and cannot execute at
runtime. That is a coverage artifact, not a gap; do not "fix" it. The astro tables add three more
of the same kind: the `Term` constructors in `math/nutation2000b.cpp` and `astro/sidereal.cpp`,
and the latter's `constexpr` `Width`.

Vendored TUs — Catch2 and the astronomy-engine oracle — are compiled uninstrumented and are not in
the report. Runtime ≈ 8 s (plus a one-time cached compile of the Catch2 and astronomy-engine TUs),
≈ 40 s instrumented. Project-local test utilities live in [testing.h](testing.h) (engine time
helpers and `CivilDayStart` via [test_helpers.h](test_helpers.h), a `PhasesInRange` wrapper, an
`InRange` matcher, printf-style `Str()` for `INFO`).

## Layers

| layer | files | oracle | purpose |
|---|---|---|---|
| Unit | `utils_tests`, `transform_tests` | math identities, published constants | pin the math layer incl. its traps (HMS ×15, azimuth conventions) and the published GMST value the +64 s bias used to miss |
| External truth | `position_tests`, `phase_tests`, `newmoon_tests`, `riseset_tests` | **USNO** golden headers in [goldens/](goldens/) | measure accuracy against almanac truth; tolerance bands = today's measured error + margin |
| Contract | `moonday_zodiac_tests`, parts of `phase_tests` and `v2_tests` | the documented API contract | status codes, ranges, NaN semantics, caching, input rejection, the behaviors that were quirks D3/D4/D7/D8 until the accuracy phase, and **termination**: `v2_next_lunar_day_start_terminates_at_the_domain_edge` pins it. v1's equivalent once hung on valid input near the top of the domain; that surface is gone, but the same exposure existed in this core (it returned a time 2 114 s PAST the domain top) and was fixed 2026-09-03 |
| Definitions (astro) | `astro_chart_tests`, `astro_aspects_tests` (tag `[astro]`) | the spherical definitions of the Ascendant, the Midheaven and each house system; Swiss Ephemeris ([goldens/swe_houses.h](goldens/swe_houses.h)) as a cross-check; the definition of an aspect orb | each output checked as the property that defines it, over frame grids from pole to pole; sweeps assert once on their worst frame |
| External truth (astro) | `astro_tests`, `astro_points_tests`, `astro_crossings_tests`, `astro_eclipses_tests` (tag `[astro]`) | **IAU SOFA** 2023-10-11 ([goldens/sofa_astro.h](goldens/sofa_astro.h)), **USNO** ([goldens/usno_sidereal.h](goldens/usno_sidereal.h)), the **Indian Astronomical Ephemeris** ([goldens/iae_ayanamsa.h](goldens/iae_ayanamsa.h)), **JPL DE441** ([goldens/de441_moon_node.h](goldens/de441_moon_node.h)) | the astro module's nutation, sidereal time, ayanamsa, nodes, Sun crossings (USNO seasons, [goldens/usno_seasons.h](goldens/usno_seasons.h)) and eclipses (NASA's canons, [goldens/nasa_eclipses.h](goldens/nasa_eclipses.h)) against the authorities; bands are measured values, by era |
| External truth (planets) | `planets_tests` (tag `[planets]`) | **JPL DE441** ([goldens/de441_planets.h](goldens/de441_planets.h), [goldens/de441_stations.h](goldens/de441_stations.h), [goldens/de441_ingress.h](goldens/de441_ingress.h)), **JPL Horizons** ([goldens/horizons_planets.h](goldens/horizons_planets.h), [goldens/horizons_stations.h](goldens/horizons_stations.h), [goldens/horizons_chiron.h](goldens/horizons_chiron.h), [goldens/horizons_ingress.h](goldens/horizons_ingress.h)), **NAOJ** (in the file) | the packed data against raw DE441; apparent and astrometric places against Horizons; stations, shadows and sign changes against the module's own solvers on exact DE441, so the difference is the data's compression; sign changes against Horizons' own; bands are measured values |
| Characterization | `characterization_tests` | the engine itself ([goldens/engine_characterization.h](goldens/engine_characterization.h)) | regression lock over the core, astro and planets: any output change beyond 1e-12 relative fails until deliberately regenerated (solver instants and finite-difference fields have a stated absolute band instead, `characterization_tests.cpp`) |
| Surface | `v2_tests` | USNO + vector-algebra crosscheck | validation contract, window semantics, D7-immunity proof, corrected earthshine/bright-limb functions |
| Port compatibility | `oracle_tests` (tag `[oracle]`) | [Astronomy Engine](third_party/astronomy/README.md), linked only into tests | 60 000 samples over −2000…+3000 check the zero-offset Moon at matched nutation, the VSOP87 Earth, ΔT and the apparent Sun’s conversion to true axes at the engine’s TT. Another 20 000 samples over 1900…2100 check the MoonPos and SunPos time and unit conversions. The engine cannot validate the DE441 fits. |
| Concurrency | `thread_safety_check.cpp` (via `run_tsan.sh`, not part of the Catch2 suite) | ThreadSanitizer | prove — not assert — that the surface is thread-safe by construction, with every source in the binary instrumented |

**Position and clock conventions.** The constellation starts, true Lahiri ayanamsa and mean
node include the position nutation in longitude. The Moon’s equatorial coordinates use the
corresponding true obliquity. Chart RAMC and standalone LAST each use ERA minus the equation
of the origins plus longitude. The chart uses position nutation and LAST uses IAU 2000B, so
the chart test checks their difference against the two origin terms.

**Planet events.** Regenerate the station, cycle and ingress tables with
[the exact DE441 backend](../tools/planets/README.md#regenerate) whenever the apparent frame
or solvers change. These tables isolate compression error. The independent station and
ingress checks use Horizons hourly longitudes.

## Tolerance philosophy

Two kinds of assertions, explicitly marked in comments:

1. **Truth assertions** — things that must hold for any correct engine (status codes, identities,
   monotonicity, round-trips, self-consistency). Never loosen.
2. **Current-state assertions** — tolerance bands that encode today's measured errors
   (docs/accuracy.md). They exist so silent *worsening* fails CI. The accuracy phase revisited
   every one of them (the flip list); they may only ever tighten from here.

## The flip list (the accuracy phase's own checklist — all rows closed 2026-09-02)

| test | documented | outcome |
|---|---|---|
| ~~`phase_every_usno_2020_2030_matched_within_8min`~~ | ±8 min tolerance | **done** — renamed `phase_every_usno_2020_2030_matched_within_1min`, band ±1.5 min |
| `phase_current_accuracy_documented` | mean +1.6 / RMS 3.0 min bands | **done** — same name, now pins the fixed state: 0/545 beyond 5 min, **RAW** by construction (the test computes the unrounded error). Until 3.0.0 it ran on the v1 enumerator: mean +0.0580, RMS 0.2925 min; since then it runs on the `mdc*` surface and prints mean +0.07, RMS 0.30 min (3.2.0). The v2 surface over the same 545 rows before 3.2.0: **RAW** mean +0.0793 / RMS 0.2987, **ROUNDED** mean +0.0642 / RMS 0.2675. Quoting a v1 RAW mean beside a v2 ROUNDED one, unlabelled, is what the audit caught here |
| ~~`phase_seed_skip_bug_documented_D7`~~ | the seed skip | **done** — flipped to `phase_seed_skip_fixed_D7`; new truth test `phase_first_event_is_always_the_next_one` (400+ starts) supersedes the whole bug class |
| ~~`phase_complete_semantics_documented_D8`~~ | two indistinguishable Complete flavors | **done** — early exit removed; flipped to `phase_complete_always_carries_a_range_checkable_event_D8` (`phase_complete_with_payload_flavor_D8` covers the surviving flavor) |
| ~~`api_stale_planetshine_bug_D3_documented`~~ | stale cache | **done** — flipped to `api_planetshine_cache_invalidated_by_settime_D3`: a reused object must differ from its own stale value *and* be bit-identical to a fresh one |
| `riseset_usno_grid_within_documented_bands` | +5/−7 min bias bands, 3 presence exceptions | **done** — same name, all four bands now ±1 min (worst measured 32 s on 2026-12-03; 35 s when first measured); the presence exceptions deleted, the engine agrees with USNO on every event in the grid |
| ~~`riseset_noon_anchored_window_documented_D4`~~ | morning query → previous day | **done** — flipped to `riseset_window_is_the_local_civil_day_D4`, asserting the morning and afternoon queries are now bit-identical |
| ~~`riseset_events_lie_on_the_altitude_zero_crossing`~~ | geometric centre at altitude 0 | **done** — renamed `…_on_the_upper_limb_horizon_crossing`; asserts the USNO convention itself (Sun centre at −50′, Moon centre at −(34′ + semidiameter)) plus the crossing direction |
| ~~`transform_gmst_j2000_documents_64s_bias`~~ | +64.18 s GMST | **done** — flipped to `transform_gmst_matches_published_j2000_value`, ±0.005 s of the published 67310.548, marked a truth assertion that may never be loosened |
| ~~`transform_time_equation_…`~~ | broken dead code | done — deleted with the function (A9, refactor phase) |
| `newmoon_most_recent_at_or_before` | ±8 min | **done** — ±1 min. The figure justifying the band is **34.88 s** (35.29 s before 3.2.0), the worst \|engine − USNO\| over 2020–2030 at the four probe offsets the test uses (+1 h, +2 d, +14 d, +28 d), of which ±30 s is USNO's own minute rounding. The older 32.6 s came from a narrower 2024–2026 sample and must not be re-quoted |
| ~~`newmoon_agrees_with_enumerator_within_solver_slop_D14`~~ | ~90 s of "solver slop" against the enumerator | **done** — D14 fixed (exit on the residual, not on step size); renamed `newmoon_agrees_with_enumerator_D14`, band 15 s, since the slop it was named after no longer exists |
| `position_sun_longitude_at_usno_cardinal_instants` | −15…+75″ band | **done** — band ±2.5″, measured worst 1.58″ (1.57″ before 3.2.0) |
| `position_moon_elongation_at_usno_new_moons` | ±0.07° | **done** — band ±0.006°, measured worst 0.00492° (0.00495° before 3.2.0; USNO minute-rounding floor, not engine error) |
| ~~`api_nonfinite_inputs_documented_D16`~~ | non-finite input accepted with Success | **done** — flipped to `api_rejects_nonfinite_and_out_of_domain_inputs_D16`, which also pins the declared time domain and that the wide range consumers rely on still works |
| ~~`api_riseset_without_settime_quirk`~~ | rise/set without `mcSetTime` returned Success | **done** — flipped to `api_riseset_requires_settime_G52` (now `InvalidDate`); joined by the new `api_init_rejects_null_buffer_G49` |
| `api_sun_horizontal_stable_across_calls_D6` | a sun-horizontal cache that never engaged (wrong status bit) | **done** — D6 was wasted work, never a wrong value, so the assertion it makes (stability across repeated calls) held before and after and is unchanged; the fix is in the cache bit |
| `goldens/engine_characterization.h` | every current output | **done** — regenerated ONCE at the end of the phase, diff reviewed field by field (below) |

### One row the flip list could not have contained: the hang

Added after the coverage sweep, by the post-phase audit rather than the phase's own checklist.
v1's `mcGetNextMoonDayStart` probed forward one synodic month at a time and ignored `SetTime`'s
status: near the top of the supported time domain the probe steps outside it, `SetTime` rejects
and leaves the object's cached new moon untouched, and the loop **spun forever on valid input**.
It is now bounded and status-checking, and `api_next_moon_day_start_terminates_at_the_domain_edge`
is the regression test — a termination test, so it is a truth assertion, never to be loosened. Any
document claiming every loop in this library was provably bounded was wrong until this landed.

## The one golden regeneration

Project rule: an output change requires a *reviewed* regeneration of the characterization golden,
and the accuracy phase was allowed exactly one. It happened in the phase's last commit, after
every fix had landed — so the four characterization tests were deliberately red from the position
swap until then, and no fix could hide inside another's diff.

The diff is 34 changed scenario lines. It was reviewed as code, not eyeballed: **every field's
largest delta had to trace to the fix that caused it**, and none was left unexplained. The
tracing, per field:

- Positions (`eclLon` 1.59′, `eclLat` 2.56′, `eclDist` 255 km, `ra`/`dec` 1.74′/2.60′,
  `elong` 2.36′) — the position swap; the old truncated series was up to ~4.5′ off in longitude
  and ~540 km RMS in distance.
- Derived v1 scalars (`phase` 0.000109 = the elongation change ÷ 360°, `age` 0.08 h,
  `luminance` 0.000269, `planetshine` 0.000301, `posAngle` 6.62′) — that snapshot was taken through
  v1, which kept its own documented formulas, so these moved only with their inputs. The golden was
  rebased onto `mdc*` on 2026-09-03 and no longer carries these columns.
- `gmst`/`lmst` 64.175 s — exactly the D5 UT-feed fix, and nothing else.
- Horizontal (`sunAlt` 12.22′, `moonAlt` 14.33′, `sunAz` 14.9′, `moonAz` 28.33′) — the D5 hour
  angle shift plus the positions. The azimuth pair straddles north, so the raw numbers look like
  a 2π jump; verified to be a 15′ move across the wrap, not a sign error.
- `rise`/`set` ~24 h — D4: the events now belong to the correct local civil day.
- `newMoon` 8.4 min — the position swap plus the D14 residual exit.
- `riseCount` 1 — Tromsø polar night, from the rise/set convention and window changes.
- `t`/`lon`/`lat`/`tz` unchanged, as inputs must be.

Three NaN transitions, each checked individually and each a fix: Tromsø 2025-08-15 `moonRise` and
`moonSet` went value → NaN (two of the exact three cases where the engine used to claim an event
on a UTC day where USNO lists none — the presence exceptions deleted from `riseset_tests`), and
Greenwich 1970 `moonRise` went NaN → a time (the D4 window fix moved the 24 h span onto the civil
day that actually contains a moonrise).

The same commit also repaired `regen_characterization.sh`, which still carried the pre-vendoring
source list and could no longer link now that the position funnels reference the ephemeris.

## Goldens

- `goldens/usno_phases.h` (595 rows: 1997 + 2020–2030) and `goldens/usno_riseset.h`
  (5 locations × 8 dates, tz=0) — regenerate with `tests/gen_usno_goldens.py`
  (network; caches JSON in `tests/.usno_cache/`, gitignored). USNO publishes UT rounded
  to the minute, which is the accuracy floor of every comparison against them.
- `goldens/engine_characterization.h` — regenerate with `tests/regen_characterization.sh`
  **only** when an engine output change is intended; review the diff like code, as above.

## Conventions

- All times handled as engine seconds (consumer J2000 epoch, 2000-01-01T11:58:56Z) via
  [test_helpers.h](test_helpers.h) — no OS timezone/`timegm` involvement anywhere.
- Rise/set comparisons query at 18:00 UTC with tz=0. Since the D4 fix the window is the local
  civil day, so any hour of that day selects the same events; the 18:00 choice is retained from
  the noon-anchored era, where it was what made the window equal the USNO UTC day.
- (v1's `mcGetRelativePlanetshine` and its stale-cache defect D3 went with that surface on
  2026-09-03; `mdcEarthshine` is stateless and has nothing to invalidate.)
