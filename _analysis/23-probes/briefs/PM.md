Your task ID is PM. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** find the best end precision for the Moon's apparent position at a small cost in size and speed.

**Today:**
- The code is `src/moon/lunar_series.cpp`: the Improved Lunar Ephemeris (1954), plus corrections fitted to DE441.
- See the comments in `lunar_series.h`, including G11. The series sits about 0.85″ behind DE441's geometric position, and light time (0.70″, not applied) largely cancels that.
- Measured against DE441:
  - λ RMS at most 1.3″ in every century 1700–2300;
  - over the whole range, λ RMS at most 2.3″ and β at most 4.0″ per 500 years;
  - distance RMS 10.6 km.

  See `docs/accuracy.md` §1 and `_analysis/21-nasa-sources.md`.

**Steps:**
1. **Rebuild the error budget against DE441 over −2000…+3000:** λ, β and distance, per era. Split it into the series itself, the fit, light time, the constant offset and nutation.
2. **Try every reasonable option, alone and combined.** For example:
   - apply light time and refit the offset;
   - more fitted correction terms, periodic and secular, including long-period terms for the ancient and future eras;
   - more ILE terms;
   - anything else the error spectrum suggests.
3. **For each option, measure:**
   - λ, β and distance: RMS and worst case per era;
   - the effect on events: phases, the Moon's sign changes and moonrise (1″ ≈ 2 s);
   - size, and the speed of `mdcMoonEcliptic`.

   Give one table and show the Pareto front.
4. **Recommend** the best option within about 2× total size and speed.

Work on copies; don't edit `src/`.

Write `_analysis/23-precision/PM-moon.md`.
