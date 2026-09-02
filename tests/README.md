# Test suite

Native, dependency-free beyond one vendored framework: **Catch2 v3.16.0**, checked in as the
official two-file amalgamated distribution under [third_party/catch2/](third_party/catch2/)
(BSL-1.0; provenance and upgrade notes in its README). Chosen 2026-09-02 after a
maintenance/usage review of GoogleTest, Catch2 and doctest. Built to pin the **current**
behavior of the engine before any refactoring — bugs included, asserted deliberately.

```bash
tests/run_tests.sh                 # build + run everything
tests/run_tests.sh "[phase]"       # one area by tag: [utils] [transform] [position] [phase]
                                   #   [newmoon] [riseset] [moonday] [zodiac] [api] [char]
tests/run_tests.sh "phase_*"       # or by test-name glob
tests/run_tests.sh --reporter junit  # JUnit XML for CI (any Catch2 CLI flag works)
tests/coverage.sh                  # instrumented build + llvm-cov line report for src/
tests/run_tidy.sh                  # clang-tidy under the committed config (must be 0 findings)
tests/check_exports.sh             # symbol hygiene: only mc* exported (-fvisibility=hidden)
```

State (2026-09-02, end of the refactor phase): **86 test cases, ~6 700 assertions, 0 failures;
100.00 % line and function coverage of `src/`** — v1 and v2 surfaces both.
Runtime ≈ 3 s (plus a one-time cached compile of the Catch2 TU), ≈ 40 s instrumented.
Project-local test utilities live in [testing.h](testing.h) (engine time helpers via
[test_helpers.h](test_helpers.h), an `InRange` matcher, printf-style `Str()` for `INFO`).

## Layers

| layer | files | oracle | purpose |
|---|---|---|---|
| Unit | `utils_tests`, `transform_tests` | math identities, published constants | pin the math layer incl. its traps (HMS ×15, azimuth conventions, +64 s GMST bias) |
| External truth | `position_tests`, `phase_tests`, `newmoon_tests`, `riseset_tests` | **USNO** golden headers in [goldens/](goldens/) | measure accuracy against almanac truth; tolerance bands = today's measured error + margin |
| Contract | `api_tests`, `moonday_zodiac_tests`, parts of `phase_tests` | the documented API contract | status codes, ranges, NaN semantics, caching, quirks D3/D4/D7/D8 |
| Characterization | `characterization_tests` | the engine itself ([goldens/engine_characterization.h](goldens/engine_characterization.h)) | exact regression lock: ANY output change fails until deliberately regenerated |
| v2 surface | `v2_tests` | v1 bit-equivalence + USNO + vector-algebra crosscheck | validation contract, window semantics, D7-immunity proof, corrected earthshine/bright-limb functions |

## Tolerance philosophy

Two kinds of assertions, explicitly marked in comments:

1. **Truth assertions** — things that must hold for any correct engine (status codes, identities,
   monotonicity, round-trips, self-consistency). Never loosen.
2. **Current-state assertions** — tolerance bands and documented-bug checks that encode today's
   measured errors (docs/accuracy.md). They exist so silent *worsening* fails CI. After the
   accuracy fix they must be revisited — see the flip list.

## The flip list (revisit when fixing)

| test | documents | after the fix |
|---|---|---|
| ~~`phase_every_usno_2020_2030_matched_within_8min`~~ | ±8 min tolerance | **done** — renamed `…_within_1min`, band ±1.5 min (swap, 2026-09-02) |
| ~~`phase_current_accuracy_documented`~~ | mean +1.6/RMS 3.0 bands | **done** — measured mean +0.058, RMS 0.293, 0/545 beyond 5 min |
| ~~`phase_seed_skip_bug_documented_D7`~~ | the seed skip | **done** — flipped to `phase_seed_skip_fixed_D7`; new truth test `phase_first_event_is_always_the_next_one` (400+ starts) |
| ~~`phase_complete_semantics_documented_D8`~~ | two indistinguishable Complete flavors | **done** — early exit removed; flipped to `phase_complete_always_carries_a_range_checkable_event_D8` |
| ~~`api_stale_planetshine_bug_D3_documented`~~ | stale cache | **done** — flipped to `api_planetshine_cache_invalidated_by_settime_D3` |
| ~~`riseset_usno_grid_within_documented_bands`~~ | +5/−7 min bias bands, presence exceptions | **done** — all four bands ±1 min (worst measured 35 s); the 3 presence exceptions deleted |
| ~~`riseset_noon_anchored_window_documented_D4`~~ | morning → previous day | **done** — flipped to `riseset_window_is_the_local_civil_day_D4` |
| ~~`transform_gmst_j2000_documents_64s_bias`~~ | +64.18 s GMST | **done** — flipped to `transform_gmst_matches_published_j2000_value`, ±0.005 s of the published 67310.548 |
| ~~`transform_time_equation_…`~~ | broken dead code | done — deleted with the function (A9, 2026-09-02) |
| ~~`newmoon_most_recent_at_or_before`~~ | ±8 min | **done** — ±1 min (measured worst 32.6 s, of which ±30 s is USNO rounding) |
| ~~`position_sun_longitude_at_usno_cardinal_instants`~~ | −15…+75″ band | **done** — band ±2.5″, measured worst 1.57″ |
| ~~`position_moon_elongation_at_usno_new_moons`~~ | ±0.07° | **done** — band ±0.006°, measured worst 0.00495° (USNO minute-rounding floor, not engine error) |
| goldens/engine_characterization.h | every current output | regenerate ONCE, review the diff |

## Goldens

- `goldens/usno_phases.h` (595 rows: 1997 + 2020–2030) and `goldens/usno_riseset.h`
  (5 locations × 8 dates, tz=0) — regenerate with `tests/gen_usno_goldens.py`
  (network; caches JSON in `tests/.usno_cache/`, gitignored). USNO publishes UT rounded
  to the minute.
- `goldens/engine_characterization.h` — regenerate with `tests/regen_characterization.sh`
  **only** when an engine output change is intended; review the diff like code.

## Conventions

- All times handled as engine seconds (consumer J2000 epoch, 2000-01-01T11:58:56Z) via
  [test_helpers.h](test_helpers.h) — no OS timezone/`timegm` involvement anywhere.
- Rise/set comparisons query at 18:00 UTC with tz=0 so the noon-anchored window (D4) equals the
  USNO UTC day.
- Tests avoid `mcGetRelativePlanetshine` on shared objects (D3) except where the bug itself is
  under test.
