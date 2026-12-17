Your task ID is PN. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** decide how many nutation terms the core should use. The core covers the Moon, the Sun, phases, and rise and set.

**Today:**
- The core uses its own 5-term nutation; find where.
- `mdcNutation` in the astro module implements the full IAU 2000B, 77 luni-solar terms.
- Measured: the 5-term model differs from the full one by RMS 0.08″, worst 0.27″.

**Steps:**
1. **Accuracy per number of terms.** For N = 5, 8, 10, 13, 16, 20, 30, 40 and 77 terms of IAU 2000B, taken in order of amplitude, measure Δψ and Δε against the full IAU 2000B over −2000…+3000: RMS and worst case.
   - The IAU 2000B series itself differs from IAU 2000A by about 1 mas near the present. State that from the IAU or IERS literature, and cite it.
2. **The effect of each N on:**
   - the Sun's apparent longitude and its event times (1″ ≈ 24 s);
   - phases (nutation in longitude should cancel there: confirm it);
   - rise and set, and sidereal time through the equation of the equinoxes.
3. **Cost for each N:** ns per call and bytes. Say whether the core could share the astro module's table instead of keeping its own copy, and what that would do to the core-only build.
4. **Recommend N.**

Work on copies; don't edit `src/`.

Write `_analysis/23-precision/PN-nutation.md`.
