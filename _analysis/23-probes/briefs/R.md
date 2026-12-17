Your task ID is R. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** build an independent reference for apparent geocentric positions, made only from authority sources. Then use it to measure the library's positions over the whole range −2000…+3000. Task A will reuse your reference to time events, so make it a small reusable piece of code.

**Inputs:**
- **JPL DE441:** the local slice named in the README. A reader is in `tools/planets/de441.py`; `tests/gen_de441_moon.cpp` reads DE441 in C++.
- **IAU SOFA**, from the official release of 2023-10-11:
  - headers: the folder containing `sofa.h` under `$TMPDIR/p23/sofa/x/`;
  - library: `$TMPDIR/p23/sofa/build/libsofa_c.a`.

  SOFA's own validation program passed on this build.

**Steps:**
1. **Definitions.** From `docs/conventions.md` and the code, state exactly what `mdcMoonEcliptic`, `mdcSunEcliptic`, `mdcPlanetEcliptic` and `mdcMoonEquatorial` return:
   - frame and equinox;
   - apparent or geometric;
   - light time, aberration, deflection;
   - which nutation;
   - the system barycentres for Mars–Pluto.
2. **The reference chain.** Implement the same definitions from DE441 plus SOFA, with no shortcuts:
   - iterated light time;
   - aberration using the Earth's barycentric velocity;
   - light deflection where Horizons applies it;
   - precession and nutation by IAU 2006/2000A;
   - the ecliptic of date as the library defines it.

   Put it in `_analysis/23-probes/R/refchain.h` and `refchain.cpp`. Its main function returns the apparent λ, β and distance for a body at a given TT.
3. **Check the chain against JPL Horizons,** at `TIME_TYPE='TT'`.
   - Read Horizons' documentation for each quantity you use, and quote what it applies.
   - Compare at least: the Moon, the Sun, Mars and Jupiter; 1900–2100, every 10 days; and a sparse sample over the whole DE441 span you can reach.
   - Explain every difference larger than a few mas, such as Horizons' IAU 1976/1980 frame, or EOP corrections.
4. **Measure the library against the chain.** Over −2000…+3000, sampled densely enough for honest per-century statistics, cover:
   - the Moon, the Sun, and Mercury through Pluto as the library defines them: λ, β, distance;
   - equatorial coordinates, where the library provides them.

   Chiron isn't in DE441: compare it with Horizons over Horizons' own Chiron span, and state that span.

   Report RMS and worst case per century, with the worst cases' dates.

Write `_analysis/23-precision/R-chain.md`. Include the chain's check against Horizons and the per-century tables. Keep its "What this means" in plain words.
