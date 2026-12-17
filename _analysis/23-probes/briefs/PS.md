Your task ID is PS. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** find the best end precision for the Sun's apparent longitude at a small cost in size and speed. The Sun is where users can see an error: 1″ of longitude moves equinoxes, solstices and the Sun's sign changes by about 24 s.

**Today:**
- The code is `src/sun/solar_series.cpp`: VSOP87 with 51 terms, plus corrections fitted to DE441.
- The fit's background is in `_analysis/16-astrology-extension.md` §19–20 and `_analysis/21-nasa-sources.md`.
- Measured: λ RMS per century 0.58–1.14″ (`docs/accuracy.md` §1).

**Steps:**
1. **Rebuild today's error budget against DE441 over −2000…+3000.** Separate the geometric part, measured against DE441's Earth–Sun vector, from the apparent-place steps: light time, aberration and nutation. Say which part dominates in each era.
2. **Try every reasonable option, alone and combined.** For example:
   - more VSOP87 terms;
   - more DE441 correction terms, or refitted ones, periodic and secular;
   - a different form for the fit;
   - handling the Earth–Moon barycentre properly;
   - better aberration.

   Task PN covers nutation, so don't duplicate it; use the full IAU 2000B only as the upper bound.
3. **For each option, measure:**
   - λ and β RMS and worst case, per century, over −2000…+3000;
   - the effect on event times, in seconds;
   - code size, by the README's method;
   - the speed of `mdcSunEcliptic`, by the `docs/performance.md` method.

   Give one table and show the Pareto front.
4. **Recommend** the option with the best end precision within about 2× total size and speed, and say what it would change for users.

Work on copies in your probe folder; don't edit `src/`.

Write `_analysis/23-precision/PS-sun.md`.
