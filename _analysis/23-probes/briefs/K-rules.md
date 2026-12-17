# Rules for the integration tasks (K1–K4)

The owner approved merging the J candidate into the library, with its three definition changes, and fixing the
correctness problems W1–W3 found. The merge is done: `src/` now equals `_analysis/23-probes/J/src/`. Each K task
finishes one piece of the integration.

## Where you work

- You work in a **private copy** of the repository, the folder you were started in. Change files only inside that
  copy and inside your scratch folder `$S/K/<ID>/`, where `S=$TMPDIR/p23`.
  Never touch the original checkout.
- **No git writes** in the copy: no commit, add, stash, checkout, reset or branch. The reviewer takes your change as
  `git diff` plus new untracked files, so leave nothing in the copy that isn't part of your change, apart from your
  report and build output under `tests/.build/`.
- Other K tasks run at the same time in their own copies. Stay inside your task's files, listed in your brief. If you
  find that your task needs a change outside them, stop and say so in your report instead of making it.

## Baseline

`bash tests/run_tests.sh` in the copy gives 168 cases, 146 passed, 22 failed:

- 11 characterization snapshot cases (`characterization_*`). The reviewer regenerates
  `tests/goldens/engine_characterization.h` once at the end. **Never regenerate or edit it.**
- `astro_zodiac_constellation_public_functions_agree`, `astro_true_ayanamsa_is_the_mean_plus_the_nutation_in_longitude`,
  `astro_points_api_contract`, `astro_chart_api_contract`, `position_api_equatorial_consistent_with_manual_e2q`,
  `planets_zodiac_ingress_matches_exact_de441`, `planets_stations_match_exact_de441`,
  `planets_retrograde_cycles_match_exact_de441`, `oracle_port_reproduces_the_reference_engine`,
  `oracle_position_funnels_match_the_reference_engine`: task K2.
- `astro_eclipses_match_the_nasa_canons`: task K4.

Your change must add no new failing case. The cases your brief assigns must pass.

## The three approved definition changes

1. `mdcMoonEcliptic` returns the apparent Moon: light time included, as for the Sun and the planets.
2. Every position (Sun, Moon, planets, chart angles, houses, node, ayanamsa, constellations) uses one **position
   nutation**: the 77 IAU 2000B rows with IERS polynomial arguments and the IAU 2006 adjustment, close to IAU
   2006/2000A. The public `mdcNutation`, `mdcGast` and `mdcLast` keep their documented IAU 2000B.
3. Positions use the Fukushima–Williams IAU 2006 frame throughout. Constellation starts and the ayanamsa move slightly.

## Evidence

- Trusted references only: JPL DE441 and Horizons, IERS and SOFA, USNO, IMCCE, NASA, NAOJ, IAE. R's reference chain
  (`_analysis/23-probes/R/refchain.{h,cpp}`) is DE441 + SOFA and counts as trusted.
- The vendored astronomy-engine and the old "oracle" engine are compatibility checks only, never evidence of accuracy.
- Shared inputs: DE441 slice `$TMPDIR/de441/de441_rec125225_182977.bin`
  (SHA-256 `e2db998d…316f5b`), SOFA build `$S/sofa/build/libsofa_c.a` with headers
  `$S/sofa/x/sofa/20231011/c/src`, earlier caches under `$S/<task>/`. Read-only.
- Every claim in your report states N, RMS and worst case, the era, and the reference.

## Code

- Portable C++17. Keep `-Wall -Wextra -Werror -pedantic-errors` clean. No intrinsics, no fast-math, no inline
  variables (the NDK `-shared` link rejects them). A new translation unit only if unavoidable, and then add it to the
  lists in `tests/sources.sh`.
- Surgical changes: every changed line traces to your brief.
- Comments and header docs are for outside readers: say what the code does and why. No history, no "previously",
  no audit or task IDs, no `_analysis` references, no owner notes. When you change what a public function returns,
  update its doc comment in the header in the same style.
- Budget. The owner's limit is 2× the pre-candidate library: native core (`$MDC_CORE_SRCS`, method in
  `_analysis/23-precision/J-combined.md` "Combined budget") 36 204 B → limit 72 408 B, the candidate is at
  68 592 B; WASM core 40 622 B → limit 81 244 B, candidate 65 876 B; per-call time ≤ 2× of the J baseline column.
  The K tasks share the remaining native headroom: **add at most 1 500 B each** and report the exact delta.

## Gates, all required before you finish

1. `bash tests/run_tests.sh`: no new failing case; your assigned cases pass.
2. `bash tests/check_exports.sh`.
3. `EM_CACHE=$S/K/<ID>/em_cache bash tests/check_wasm_split.sh`, with a private copy of
   `$TMPDIR/em_cache`. Then the WASM test suite if the script offers it.
4. The NDK gate from `.github/workflows/tests.yml` job `android-ndk`, both ABIs, compile and link `-shared`, plus the
   Android test-binary link. `NDKBIN=$HOME/Library/Android/sdk/ndk/28.0.13004108/toolchains/llvm/prebuilt/darwin-x86_64/bin`.
5. `clang++` lines print harmless `xcrun_db ... Operation not permitted` noise; filter it.

## Report

Write `_analysis/23-precision/<ID>-<short-name>.md` in your copy, for a careful reviewer:

- **What this means** first: what changed and what it fixes, in plain words.
- Each change: the defect or reason, a reproduction (a test that failed before and passes after), the fix, and the
  evidence against a trusted reference, before and after.
- Gates, with their output summary. Native and WASM size delta. Per-call time delta for the calls you touched.
- Anything you could not do, and every decision you think belongs to the owner, as open questions.
