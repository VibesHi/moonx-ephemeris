Your task ID is J. Read `_analysis/23-precision/README.md` first and follow its rules. Then read `PS-sun.md`, `PN-nutation.md` and `PM-moon.md` in `_analysis/23-precision/`, and the probes in `_analysis/23-probes/PS`, `PN` and `PM`. Reuse their code; don't edit their files.

**Goal:** one combined candidate for the core that gives the best end precision within the owner's budget, measured as a whole. The three probes each optimised one piece in isolation, and their choices interact.

**What to combine and decide:**
1. **The Sun:** PS's direct fit of the apparent direction in the ecliptic of date (the D, P or S family).
2. **The Moon:** PM's Q family.
3. **One nutation for the Sun and the Moon.**
   - The reference is SOFA `iauNut06a` (IAU 2006/2000A) over −2000…+3000. PM showed that linear-argument IAU 2000B, even all 77 terms, is about 0.26″ RMS from it over that range, while a few terms with polynomial fundamental arguments are much closer. PS measured against `iauNut00b`. Re-measure PS's choice against `iauNut06a`.
   - Choose the model and term count for the core. Apply it once per call, as PN showed.
   - The Sun and the Moon must use the same nutation, so that it cancels exactly in phases and elongation.
   - Keep the public `mdcNutation` unchanged: it is defined as IAU 2000B.
4. **The frame:** the core's IAU 2006 precession angles (the P06e set) and SOFA's `iauEcm06` (Fukushima–Williams) differ by up to about 8.6″ in β and 0.36″ in λ near −2000.
   - The direct fits bake in SOFA's frame. Decide one frame for every ecliptic-of-date output: core, astro and planets.
   - Measure what changes for the planets (`src/planets/apparent.cpp`), the ayanamsa and the constellation code if they follow it.
   - The planets also use linear 2000B nutation. Measure the planets' apparent λ against DE441 + SOFA (06A) with today's nutation and with the chosen one. Then decide whether planets should share the core's nutation, so that Sun–planet differences cancel it.
5. **The solvers.** PM found that the phase solver stops when its step is under 60 s, which leaves about 2.5 s RMS. PN found that `RefineCrossing` stops at a 2 s bracket, which leaves up to about 0.95 s. Tighten every event solver in the core and astro module (phases, longitude crossings, sign changes, rise and set, lunar-day starts) to well under the new position error, and measure the cost per search.
6. **Portable C++17 only.** No compiler vector extensions, no `_Float16` or `__fp16`, no intrinsics.
   - Storing coefficients compactly is fine if it's done portably, for example as scaled integers.
   - It must build cleanly with the repo's flags, emscripten (`tests/check_wasm_split.sh`; in a sandbox set `EM_CACHE` to a copy of `/opt/homebrew/Cellar/emscripten/6.0.3/libexec/cache`; the shared copy is at `$TMPDIR/em_cache`), and the Android NDK (`$ANDROID_HOME/ndk/28.0.13004108`, compile and link `-shared` for both ABIs).

**Budget, measured on the combined build against today's** (rebuild today's with the same toolchain):
- native core bytes (`__text` + `__const`, README method) ≤ 2×;
- WASM core ≤ 2×;
- `mdcSunEcliptic`, `mdcMoonEcliptic`, `mdcNextPhaseAfter`, `mdcSunRiseSet` and `mdcMoonRiseSet` each ≤ 2× in ns, native `-O2`, and also reported for WASM in Node.

**Measure the combined candidate against today's,** with DE441 + SOFA (06A) as the reference over −2000…+3000:
- Sun and Moon λ, β, distance: daily, per century, RMS and worst;
- every phase, every 30° Sun and Moon crossing including seasons, and sunrise and moonrise at 45° N, against reference roots, per era;
- also the planets' apparent λ if their nutation or frame changes.

Give one table: today, the candidate, and one smaller fallback.

**Deliverables:**
- a complete candidate copy of `src/` in your probe folder, ready to diff against `src/`;
- the generator scripts for every fitted coefficient, reproducible from the DE441 slice and SOFA;
- `_analysis/23-precision/J-combined.md`, with the decision record for points 1–6 in plain words, the budget table and the accuracy tables.

Don't change `src/`; the owner decides whether this ships.
