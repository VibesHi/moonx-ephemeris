# 23 — Precision recheck of every calculation (internal)

**Goal.** Recheck every public calculation against a trusted reference over the widest range that
reference publishes, and find the changes that raise end precision the most for little size and
speed. The results feed `docs/sources.md` (the trust page) and `docs/accuracy.md`.

**Owner's rules (2026-12-17).**
- Each figure covers the widest range its reference allows. Where the range is narrower, a few
  words say why. Where only a sample was measured, extend the measurement.
- Improvements are judged on end quality and precision, not on our effort. Size and speed may grow,
  but not by more than about 2× in total.
- Every calculation is rechecked one by one and tracked here.

## Rules for every task

1. **Trusted references only:** JPL (DE441, Horizons), IERS and IAU SOFA, USNO, IMCCE, NASA Goddard,
   the Indian Astronomical Ephemeris, NAOJ, IAU and CDS. Other software (astronomy-engine in
   `tests/third_party`, Swiss Ephemeris) is never evidence of accuracy. It may only check our own
   arithmetic, and must be labelled that way.
2. **Compare at the same time scale.** Where the reference allows it, compare at TT, so that ΔT stays
   out of the residual. Report ΔT effects separately.
3. **Don't touch the library.** Leave `src/`, `tests/`, `docs/`, `tools/` and the top-level files
   alone. To try a variant, copy the sources into your probe folder. Don't run any git command that
   writes (commit, add, stash, checkout, reset, restore).
4. **Write only to your own places.** Set `TMPDIR` to the scratch directory of your choice.
   - `_analysis/23-precision/<ID>.md`: the result;
   - `_analysis/23-probes/<ID>/`: scripts and small inputs, reproducible;
   - `$TMPDIR/p23/<ID>/`: downloads and raw output.

   Several tasks run at the same time. Never edit another task's files, or this README.
5. **Be polite to servers:** at most one request per second to USNO, NAOJ and Horizons. Cache every
   response, and never fetch the same thing twice.
6. **Each result file states:**
   - the method;
   - the data's provenance (URL, date fetched, size, SHA-256 for files);
   - N, mean, RMS and worst case, with the worst case's date, broken down by era;
   - the range covered and the reference's full range, saying why they differ if they do;
   - a short "What this means" section in plain words.

   Never quote a figure from a narrow sample as if it held for the whole range.

## Shared inputs

- **DE441 slice:** `$TMPDIR/de441/de441_rec125225_182977.bin`
  (470 340 432 B). These are records 125225–182977 of JPL's `linux_m13000p17000.441`, and cover
  −2000…+3000. The Moon and Sun study used the DE441 reader in
  `tools/planets/de441.py`.
- **IAU SOFA, C release 2023-10-11:** `sofa_c-20231011.zip` from https://www.iausofa.org/2023-10-11c
  (3 686 708 B, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`, fetched
  2026-12-17). The site no longer serves the `.tar.gz` that `tests/gen_sofa_goldens.sh` pins. The
  build is in `$TMPDIR/p23/sofa/build/libsofa_c.a`. SOFA's own validation program `t_sofa_c`
  must pass before it is used.
- **Build:** `bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -Isrc $MDC_SRCS probe.cpp -o probe'`.
  The public headers are `src/mdc.h`, `src/mdc_astro.h` and `src/mdc_planets.h`. In the sandbox,
  clang's "xcrun_db" warnings are harmless.
- **Definitions:** `docs/conventions.md` (frames, time scales, what each output means).
  **Current figures:** `docs/accuracy.md`. **Where things come from:** `docs/sources.md`.
- **Horizons:** query at `TIME_TYPE='TT'`. Quantity 31 uses an IAU 1976/1980 ecliptic of date that
  drifts from our IAU 2006 frame over millennia. Over long spans, use quantity 1 (astrometric ICRF)
  or vectors. For dates BC, use the `JD…` form. Use barycentres 1–9 for the full DE441 span. See
  `tests/horizons/README.md`.
- **Code size method:** `clang++ -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared`,
  then `size -m`. Baseline core: `__text` 26 872 B, `__const` 9 392 B; WASM core 40 622 B.
- **Speed baseline:** `mdcSunEcliptic` 305 ns, `mdcMoonEcliptic` 361 ns, `mdcNutation` 323 ns.
  See `docs/performance.md` for the method.

## Tasks

| ID | What | Reference | Status | Result |
|---|---|---|---|---|
| T0 | Inventory: one row per public function, with its reference and gap | all | **done, reviewed** | [T0-inventory.md](T0-inventory.md) |
| B | Phases, seasons, rise and set against USNO over 1700–2100 | USNO | **done, reviewed** | [B-usno.md](B-usno.md) |
| D | Sun–planet conjunctions, oppositions and quadratures, plus Moon phases, against NAOJ | NAOJ | **done, reviewed** (D2 too) | [D-naoj.md](D-naoj.md) |
| E | Houses against a printed table of houses; original definitions | printed tables, primary texts | **done, reviewed** | [E-houses.md](E-houses.md) |
| PS | Probe: the Sun's precision | DE441 | **done, reviewed** | [PS-sun.md](PS-sun.md) |
| PN | Probe: how many nutation terms the core needs | IAU 2000A/B | **done, reviewed** | [PN-nutation.md](PN-nutation.md) |
| PM | Probe: the Moon's precision | DE441 | **done, reviewed** | [PM-moon.md](PM-moon.md) |
| G | Research: who uses Globa's lunar-day rule | astrology literature | **done, reviewed** | [G-lunar-days.md](G-lunar-days.md) |
| R | A reference chain from DE441 and SOFA, checked against Horizons; planets' apparent place over the whole range | DE441, SOFA, Horizons | **done, reviewed** | [R-chain.md](R-chain.md) |
| A | Event instants to the second, over the whole range | R's chain | **done, reviewed** | [A-events.md](A-events.md) |
| W1 | Local events exist and fall on the right day: rise, set, lunar days, polar cases | Horizons, IMCCE, USNO | **done, reviewed** | [W1-local-events.md](W1-local-events.md) |
| W2 | Where to look and what the Moon looks like: alt/az, RA/Dec, bright limb, illumination, elongation, age | Horizons, NASA, IMCCE, R | **done, reviewed** | [W2-sky-and-display.md](W2-sky-and-display.md) |
| W3 | Eclipses: missed, extra and wrong-kind events | NASA canons, NAOJ, R | **done, reviewed** | [W3-eclipses.md](W3-eclipses.md) |
| W4 | Sidereal time, obliquity, the IAE's sidereal tables, NAOJ's solar terms, chart angles | USNO, SOFA, IAE, NAOJ | **done, reviewed** | [W4-clock-and-almanacs.md](W4-clock-and-almanacs.md) |
| W5 | Rates, stations and retrograde cycles; constellation frame away from J2000 | R, Horizons, SOFA, CDS | **done, reviewed** | [W5-rates-cycles-constellations.md](W5-rates-cycles-constellations.md) |
| J | Combined candidate: Sun fit, Moon fit, one shared nutation, one frame, tighter solvers; portable; measured against the 2× budget | DE441, SOFA 06A | **done, reviewed** | [J-combined.md](J-combined.md) |

## Review notes

- **E (2026-12-17):** reran the reproduction; the figures match. Checked the worst entry (printed p. 42, 56° N, house 2, ♒27.6) against the scan (PDF p. 90): transcribed correctly, and the table's own sequence is smooth, so the 15.6′ gap is in the printed table. The library matches the definition to 0.000001″ by an independent reverse calculation. Trimmed one long quote from a copyrighted paper.
- **T0 (2026-12-17):** sound inventory; its nine unassigned gaps became wave 3 (W1–W5). New phase references found: NASA Goddard (−1999…4000) and IMCCE (−4700…2100).
- **D (2026-12-17):** Moon phases against NAOJ at TT, 296 years −2000…2950: N 14 649, RMS 17.7 s against the 17.3 s that minute rounding alone gives, worst 43 s. That is the strongest wide-range phase figure so far. Planets: RMS 30 s (1900–2100), worst +634 s. The two largest outliers have the planet ≤ 0.011° from the ecliptic at conjunction, behind the Sun's disc, where the light-deflection model decides the instant. Follow-up D2 tests that. The ancient-era planetary RMS of 70–120 s waits for R to say which ephemeris is right.
- **G (2026-12-17):** the moonrise rule is a Russian-astrology convention. The earliest verified printing is P. and T. Globa, «О чем молчит Луна» (1991, p. 7); the clearest statement is P. Globa, «Лунная астрология» (Мир Урании, 2006, 2nd ed., ISBN 5-900191-81-8). Some authors credit Globa explicitly; many Russian calendar sites give the rule without a source. International platforms use other definitions (tithi = 12°, Tibetan, 24-hour steps) or none. No observatory publishes this count. **For public docs, cite the books bibliographically; don't link the unofficial PDF copies G used for reading.**
- **PN (2026-12-17):** recommends the full 77-term IAU 2000B in the core, with the tilt evaluated once per call. Today the core evaluates it twice, so the fix alone is about 10 % faster. Cost: Sun 1.71×, Moon 1.67×, WASM core +2 874 B (7.1 %); seasons move by up to 6.5 s (RMS 2.0 s). The fallback is 30 terms (1.28×, worst 0.30 s on solar events). Side finding: `RefineCrossing` stops at a 2 s bracket, so returned rise/set times can sit up to about 0.95 s from the refined crossing, a cheap fix to consider.
- **B (2026-12-17):** USNO's full 1700–2100.
  - **Phases:** 19 839; RMS 25.3 s against the printed UT1 minute; 83.4 % in the same minute.
  - **Seasons:** 1 604; RMS 28.1 s; 74.3 % in the same minute.
  - **Rise and set:** 2 118 sampled at seven sites; RMS 17.6 s, which is the rounding floor (17.32 s).
  - **The data show nearest-minute rounding,** not truncation.
  - **The independent TT check** (DE441 + SOFA, no ΔT): phases RMS 3.0 s, worst 17 s; seasons RMS 14.6 s, worst 51 s. Seasons show the Sun's error (PS).
  - **After 2055** the UT gap is entirely ΔT: our NASA (Espenak–Meeus) formula and USNO's effective clock differ by −44 s on average in 2056–2100, and −88 s in 2100.
  - **For the trust page:** quote phases as "within N s of JPL at the same TT", with the USNO minute figures and the ΔT split beside them, rather than "93 % in the same minute".
- **PS (2026-12-17):** the largest gain found so far.
  - **The method:** fit the Sun's apparent direction (after light time and aberration, before nutation) directly in the ecliptic of date, to DE441 + SOFA over −2000…+3000, with frequencies shared across λ, β and R.
  - **Validation:** trained every 10 days (offset 0.371 d); tested on all 1 826 578 daily dates and an exhaustive set of 60 012 independently solved 30° crossings. It tests interpolation inside the range only.
  - **Today:** λ RMS 1.56″; crossings 38.0 s RMS, worst 178 s. Measured in the matched SOFA frame, so this is larger than accuracy.md's Horizons q31 figure.
  - **D128:** λ 0.084″; crossings 2.04 s RMS, worst 8.2 s; core 48 856 B (1.35×); 178 ns (0.52×, faster than today).
  - **With PN's full nutation:** U256 gives λ 0.009″; crossings 0.22 s RMS, worst 1.17 s; 54 232 B (1.50×); 521 ns (1.53×).
  - **Portability:** the C, D and Y builds use clang vector extensions or half-precision storage. Only the S and P builds are plain C++17. A shipped version must be portable C++17 (WASM, NDK) and be remeasured.
  - **Side findings:**
    - The core's IAU 2006 precession angles (P06e set) and SOFA's `iauEcm06` (Fukushima–Williams) differ by up to 8.6″ in β near −2000.
    - The planets' Earth is DE441's barycentre minus the Moon's share, so it isn't affected.
    - The pinned SOFA tarball is still served at `https://www.iausofa.org/s/sofa_c-20231011tar.gz`, with the matching SHA-256.
  - **Product point:** this would make the Sun computed from a compact fit of JPL DE441 over the whole range, with no edges, at about 15–20 KB. That is the "from NASA JPL data" claim the 315 KB table could not deliver within budget.
- **PM (2026-12-17):** Q608 takes the Moon from λ 1.52″ to 0.082″, β from 0.42″ to 0.039″ and distance from 10.6 km to 84 m, hourly over −2000…+3000. Moon sign changes go from 2.76 s to 0.15 s RMS (worst 15.7 s → 1.0 s). Cost: 1.56× bytes, 1.93× ns. Phases improve only from 4.33 s to 4.01 s: the rest is the Sun (3.1 s, which PS fixes) and the phase solver stopping at a 60 s step (2.5 s). **Conflict with PS and PN:** PS and PN measured nutation against `iauNut00b`, PM against `iauNut06a`. Over −2000…+3000 even the full linear-argument 2000B is 0.26″ RMS from 06A, while 5–12 terms with polynomial arguments are about 0.076″. The Sun and the Moon must share one nutation to cancel in phases. The core's P06e precession angles and SOFA's Fukushima–Williams `iauEcm06` differ by about 4″ RMS in β near −2000, so the fits must not bake in a frame the rest of the library doesn't use. **→ Combined task J** decides these together, in portable C++17 (PS's and PM's fastest builds rely on clang vector extensions and binary16).
- **D2 (2026-12-17):** my deflection hypothesis was **wrong**. At both large outliers the bending is almost all in latitude (Venus 2016: 0.154″ total, 0.0015″ in λ). Switching deflection off, or using SOFA's limiters, moves them by ≤ 0.65 s, and none of the 541 differences over a minute changes by a full second. The Venus 2016 gap is a real ~7″ longitude difference from NAOJ, against our ≤ 0.04″ from DE441 in that era (R). NAOJ's long-term edition doesn't name its ephemeris. **A** now computes the JPL instant for every NAOJ event over 60 s, to say which side JPL supports.
- **R (2026-12-17):** the reference chain (DE441 + SOFA `iauPn06a`, iterated light time, finite-distance `iauLd`, `iauAb`) agrees with Horizons Q1/Q45/Q20 to ≤ 0.204 mas and ≤ 8.4 m across 191 140 comparisons of ten bodies, 1900–2100 and the full slice. Horizons suppresses bending for rays hidden by the solar disc; the chain models both conventions. Library against chain, over the full domain:
  - **Moon:** apparent λ 1.522″ RMS; geometric 1.489″.
  - **Sun:** 1.584″.
  - **Planets:** λ 0.28″ RMS, which is 2000B against 2006/2000A nutation (0.261″) plus frame; β 1.5″ RMS, peak 8.5″, from the core's P03 classical angles against SOFA's FW. With SOFA's classical angles and 2000B as a control, planets come to ≤ 0.039″ λ and ≤ 0.008″ β RMS, so the packed ephemeris itself is excellent. Modern (1900–2099): planets 0.002–0.038″.
  - **Cheap fix found:** `mdcMoonEquatorial` uses the IAU 1980 *mean* obliquity with a true equinox. Using the true obliquity cuts Dec RMS from 4.82″ to 0.58″. J must include it, or it goes on the fix list.
- **W1 (2026-12-17):** correctness rather than precision, concentrated at |φ| ≥ 60°. Horizons RTS (17 latitudes, six eras), B's USNO cache, and full years at common TT/UT1 from R's chain: 844 186 site-days, 2 802 660 crossings.
  1. **Daily rise/set misses 4 085 crossings** (34 extra, 38 on the wrong date). 3 575 are second events that the first-only interface can't return; 410 are opposite crossings inside one scan step, for example 66° N on 2000-06-30, sunset 00:00:16 and sunrise 00:07:08.
  2. **`mdcMoonNextRise` stops sampling before its 30 h window ends.** The last samples fall at 27 h, 29 h or 29 h 45 min depending on latitude, so a rise just inside the window returns NaN (23 850 of 23 854 edge tests; 234 at plain noon queries).
  3. **`mdcNextLunarDayStart` returns NaN when no moonrise is in range,** even with a new moon in range (12 145 of 12 148). That is documented behaviour, so changing it is a contract decision.
  4. **`mdcLunarDayNumber`'s hourly walk misses short intervals:** 32 092 of 2 269 262 probes wrong (1.4 %), almost all at high latitude. Example: 68° N, 2000-10-20, day 19 against 22, staying three low for a week.
  5. **Continuing from a returned time can repeat the same rise** (770 of 1 708 double moonrises).
  6. **Calls one second before the upper bound return events past it.**

  **Proposed fix (not made):** one shared crossing iterator that checks extrema and samples the window's real end, and a continuation that steps past the returned root. Keep the first-event calls; a list API could expose second events. Point 3 and any list API need the owner's contract decision.
- **W5 (2026-12-17):**
  - **Cycles:** the independent search and the API agree on the order and kind of all 92 818 stations, and all 46 401 cycles pair the right turns and shadow crossings, Chiron included.
  - **Station timing:** 7.0 s RMS, worst 54 s in 1900–2100. Over the full range the worst is +1 007 s (Pluto, −1886), of which 967 s comes from the nutation reference alone (2000B against 06A).
  - **Rates:** the largest difference is 47.5″/day (Mercury near the Sun: one-hour differencing across the change in bending, plus slope jumps at fitted-segment joins). The true-node rate is 1.99″/day RMS from DE441's orbit plane, with opposite sign at 0.53 % of samples. The mean node matches SOFA given the same nutation.
  - **Constellations:** the B1875 FK4 question is small (boundaries ≤ 0.683″, Sun crossings ≤ 16 s, 14 of 3.7 M directions change). The precession formulation is not: P03 classical angles against SOFA FW move the Scorpius start by up to 34.5″, and a solar crossing by 812 s in the ancient eras. Keep the fixed catalogue mapping; take the frame decision in J, for constellations too.
  - Every result here points to one consistent precession and nutation model across positions, rates and searches.
- **W3 (2026-12-17):** every reachable eclipse over NASA's −1999…3000, plus an independent DE441 search with the canon's conventions (R's chain), plus NAOJ.
  - **Against NASA:** solar 11 890 / 11 898 paired, 7 missed, 7 different kinds (kinds agree 99.94 %); lunar 12 062 / 12 064, 0 missed, 2 extra, 5 different kinds (99.96 %).
  - **Against DE441 with the canon's thresholds:** 7 solar partials missed, 3 lunar penumbrals missed, no extras. The 2 "extra" lunar eclipses against NASA are real.
  - **The solar misses** come from the library's sphere-stretch contact test, for example 1935-01-05 (NASA magnitude 0.0013, library 4.2 km clear). A true ellipsoid contact test (F) on the library's own positions cuts occurrence-or-kind errors from 12 to 8. A size and speed trial is still needed.
  - **Peak times against DE441 at TT:** RMS 3.70 s solar, 3.72 s lunar, worst +15.0 s and −17.4 s. The ancient offsets from NASA are NASA's (VSOP87/ELP), not ours.
  - **NAOJ** uses larger lunar shadow and disc conventions, which explain its extra and differing events.
  - **Fix list:** ellipsoid contact test for solar occurrence; lunar k = 0.2725076 against the canon's 0.2724880 is a stated convention, so keep it.
- **A (2026-12-17):** 2 043 437 crossings, continuous over the whole API domain, against R's chain at TT. Library − reference, RMS / worst:
  - **Phases:** 3.02 s / −16.9 s (1700–2100); 4.33 s / −25.6 s (full).
  - **Seasons:** 14.60 / 51.3 s (1700–2100); 38.5 / 172 s (full).
  - **Sun 30° signs:** 14.48 / 56.3 s; 38.6 / 189 s.
  - **Moon 30° signs:** 1.41 / 6.8 s; 2.76 / 15.7 s.
  - **13-sign:** Sun 14.5 / 61 s and Moon 1.41 / 7.4 s (1700–2100); full range Sun 68.8 / 775 s and Moon 5.2 / 74 s, worst at ancient Scorpius (frame formulation, see W5/J).
  - **Rise and set,** when returned, at three low and mid latitudes: under 1 s RMS.
  - **D's planetary outliers decided:** for clear-sky outliers NAOJ is closer to JPL in 481 of 482. Our planets are within 0.04″ of DE441 (R), so the cause is **our Sun** (1.5″, minutes at slow relative rates): PS/J fixes Sun–planet events and aspects too. For hidden-behind-Sun conjunctions JPL sides with us in 22 of 26 in 1900–2100 (Venus 2016: us −0.17 s, NAOJ −634 s).
  - **For the trust page:** these are today's figures; J gives the candidate's.
- **W2 (2026-12-17):**
  - **Display quantities are excellent:** illuminated fraction 0.0017 pp RMS against Horizons Q10; elongation 1.88″; semidiameters 0.070″ (Moon) and 0.026″ (Sun); the Earthshine complement is an approximation, 0.08 pp.
  - **Pointing** (alt/az against Horizons Q4, same TT and UT1, five sites, whole range): Moon 25.8″ RMS, Sun 14.0″. Cheap fixes, all approximations in the local-sky path: exact lunar parallax vector (→ 14.3″), WGS84 station (→ 12.0″), solar parallax (Sun → 12.3″). The rest is mean sidereal time and mean obliquity in the horizontal path (GMST − GAST reaches 82″ in ancient eras).
  - **`mdcMoonEquatorial`:** true tilt takes Dec from 4.82″ to 0.59″ (confirms R).
  - **Bright limb:** matches its geometric definition to 0.013° RMS. A local, parallax-corrected view differs by 3.2° RMS, more near alignment. That is a convention to state in the docs.
  - **Phase sectors and age** change within 19.8 s of R's boundaries (RMS 3.7 s).
  - **Bug:** `mdcMostRecentNewMoon(s)` at a returned new moon s picks the previous lunation in 125 of 61 843 cases (34 in 1900–2100), from seed rounding in the backward search (`core.cpp` ~L443). Focused fix: form neighbouring seeds from the integer lunation index.
  - **Published phase lists:** IMCCE (prints seconds) agrees with us to 2.02 s RMS in 1900–2100, but is 597 s from DE441 at −2000. NASA GSFC's Meeus-based list is up to 2 311 s from DE441 in ancient eras. Neither works as a check far from the present; DE441 does.
- **J (2026-12-17):** a complete candidate in `_analysis/23-probes/J/src/` (734 changed lines in 25 files plus 4 generated includes). Public headers change only in doc comments; no signature changes. Portable C++17 (`-Wall -Wextra -Werror -pedantic-errors`); passes the WASM split gate and NDK compile-and-link for both ABIs.
  - **Accuracy,** −2000…+3000, RMS / worst:
    - Sun λ 1.58″/8.0″ → 0.011″/0.056″;
    - Moon λ 1.52″/9.8″ → 0.145″/1.06″; Moon distance 10.6 km → 0.19 km;
    - phases 4.32/25.6 s → 0.28/1.85 s;
    - Sun 30° and seasons 38.6/189 s → 0.27/1.30 s;
    - Moon 30° 2.76/15.7 s → 0.26/1.63 s;
    - sunrise and moonrise at 45° N, against reference thresholds: 1.2 s → 0.001 s and 0.012 s;
    - planets λ 0.28″ → ≤ 0.039″, and Jupiter β 1.5″ → 0.0015″.
  - **Budget:** native core 36 204 → 68 592 B (1.895×; I rebuilt both and the sizes match exactly); WASM 1.62×. Native calls: Sun 1.57×, Moon 1.91×, phase 1.31×, rise/set 1.18×/1.40×. Node at most 1.87×. Fallback (144 solar frequencies, Q176): 1.76× bytes, Moon 1.63×.
  - **Decisions it encodes:**
    - FW frame everywhere (matches `iauEcm06` to 7e−16);
    - one position nutation: 77 IAU 2000B rows with IERS polynomial arguments and the IAU 2006 adjustment, ≈ 06A at 0.0006″ RMS. The public `mdcNutation`, `mdcGast` and `mdcLast` stay 2000B;
    - fitted GAST − ERA for the horizon;
    - solvers to 0.01 s, rise/set to 0.0001 s.
  - **Contract changes for the owner:**
    1. `mdcMoonEcliptic` from geometric (no light time) to apparent, about 0.70″.
    2. Position nutation decoupled from `mdcNutation`/`mdcLast`: the chart RAMC differs from `mdcLast` by up to about 1″.
    3. Constellation starts, ayanamsa and mean-node values shift by up to about 35″ (ancient Scorpius).
  - **Tests:** 22 of 168 cases fail on the unchanged suite. Most encode old-model values: constellation starts against linear 2000B, chart/clock identity, node and ayanamsa offsets, lunar RA/Dec, characterization, planet goldens. One needs review: NASA lunar eclipses 1000–1020, peak 14.17 s against a 13 s limit.
  - **Not yet in J:**
    - W1's event-completeness fixes (polar second events, next-rise window end, lunar-day hourly walk);
    - W2's topocentric fixes (exact parallax, WGS84, solar parallax) and the `mdcMostRecentNewMoon` seed bug;
    - W3's ellipsoid contact test.
- **W4 (2026-12-17):**
  - **USNO sidereal time,** 1800–2050, all 91 676 days, 235 936 rows: GAST/LAST within 0.27 ms. GMST/LMST within 36.4 ms (the IAU 1982 formula; SOFA GMST06 matches USNO to 0.03 ms). That is a definition choice; moving `mdcGmst` to IAU 2006 is optional.
  - **Obliquity outputs** match `iauObl06`/`iauNut00b` to 2.3e−11″.
  - **Chart angles:** the Ascendant matches the same-model reference within 0.010″ over 21.9 M charts. Using UT1 from IERS C04 instead of UTC moves local sidereal time by up to 0.81 s; that is a convention.
  - **IAE 2024–2027:** true Lahiri 0.03″ RMS against a 0.1″ print. The IAE 2026 table's last 25 rows are off by +4.3…5.4″, a printing error confirmed by the 2027 issue. Sidereal Sun entries: 60 within 31 s (RMS 15.7 s, the Sun's error). Moon: 789 readable entries within 14 s (RMS 5.2 s). 11 IAE printing or layout errors of hours, confirmed by DE441.
  - **NAOJ's 24 solar terms,** −2001…2999: all 120 002 matched. Library RMS 42.3 s (22.6 s in 1900–2100). DE441 sits within NAOJ's rounding on all 120 002 (17.32 s, the floor), so the candidate's Sun would close this gap.
- **Status (2026-12-17):** all 16 tasks done and reviewed. J includes the `mdcMoonEquatorial` true-tilt fix and GAST/true obliquity for the horizon. Still open after J:
  - W1's completeness fixes;
  - W2's exact lunar parallax, WGS84 station and solar parallax, plus the `mdcMostRecentNewMoon` seed bug;
  - W3's ellipsoid contact test;
  - the optional IAU 2006 GMST.

## Integration (K tasks, 2026-12-17)

The owner approved the full J candidate, its three definition changes, and the W1–W3 correctness fixes in the same pass, including "`mdcNextLunarDayStart` returns the new moon when no moonrise precedes it". `src/` was set to J's candidate. Rules for the K tasks: `../23-probes/briefs/K-rules.md`; each ran in a private repository copy and returned a patch.

- **K4 (eclipses), reviewed and applied:** the solar contact test now uses the Earth's ellipsoid in physical space. Against DE441 with the canon's conventions, −1999…3000: solar 11 897 of 11 897 paired, 0 missed, 0 extra, 1 kind (985-07-20, a metre-scale hybrid/total start depending on the lunar range convention); lunar 12 067, 0/0/1. Against NASA: solar 1 missed, 1 extra, 5 kinds, each explained by the canon's own geometry (B elements against D). Peak times against DE441 at TT: 0.306 s RMS solar, 0.295 s lunar. The 1000-04-21 lunar case is NASA's canon 13.79 s late against DE441, ours 0.38 s early; the window bound is now the canon's measured distance plus 1 s, and a direct DE441 check (< 1 s, kind exact) covers seven grazing solar events. Cost +612 B native, +670 B WASM.
- **K2 (definition tests, planet goldens), reviewed and applied:** the five definition tests now assert the new identities exactly (position nutation for ayanamsa, node, constellation starts; RAMC − LAST = EO(clock) − EO(position); Moon RA/Dec by IAU 2006 mean obliquity + position Δε), with no tolerance widened. Planet goldens regenerated in the new frame: against DE441 + SOFA over −1999…2999, stations 81.7/757 s → 6.1/55 s, sign changes 94.6/2 461 s → 0.21/6.3 s (RMS/worst); the 2019–2026 Horizons regressions are unchanged within 0.01 s. The old-engine (astronomy-engine) checks now test only what is still shared (time bridge, rotations, units) and supply no accuracy evidence. Reviewer follow-ups done: the stale "no light time" phrase in `mdc_astro.h` (sidereal return), and the NAOJ RA-station test now rotates with the position nutation. Suite: 169 cases, only the 11 characterization snapshots fail.
- **K1 (generator), reviewed and applied:** `tools/sunmoon/` rebuilds `solar_fit.inc`, `lunar_fit.inc`, `terms.inc` and `origins.inc` from three public inputs (DE441 slice, SOFA 2023-10-11 zip, VSOP87B.ear), checksum-verified, with no dependency on `_analysis/`. Each include now carries a "generated, do not edit" header naming its inputs; nothing else in `src/` changed. Reviewer rerun from the cached inputs: 21 s, all four files byte-identical; spot check at 1 001 off-grid dates: Sun λ 0.012″ RMS, Moon λ 0.137″, Moon range 0.16 km, GAST − ERA 0.0015″.

- **K5 (public docs), reviewed and applied 2026-12-18:** re-measured every figure the public docs publish, on the final code, and rewrote README and `docs/` for outside readers (about 3 500 → 1 400 lines); report and claim-by-claim fate in `K5-docs.md`, probes in `../23-probes/K5/`. `docs/sources.md` (trust page) and `docs/conventions.md` (developer page) were rewritten by Claude. An independent Opus review found 11 issues (mixed populations in the accuracy headline, lost `-ffast-math` warning, lost paging guarantee, barycentre bound, scope list, eclipse constants, citations, a reproduction pointer, stale header pointers); all fixed. Committed with the owner's approval before the owner's page review, as the baseline for 24.

## The Sun in the planets' light deflection (L, 2026-12-17)

The owner approved measuring, then replacing, the last use of the old VSOP87 Earth series (51 terms plus 11 DE441 correction rows): it gave the planets' light deflection its Sun. The probe `../23-probes/L/probe.cpp` (output `probe_step2.txt`, every 2 days over −2000…+3000) compared it with the core's DE441 Sun fit taken back to a geometric ICRF vector, aberration removed:

| Sun for the deflection | Direction vs DE441, RMS / worst per millennium | Distance, RMS / worst | Worst effect on a planet |
|---|---|---|---|
| VSOP87 Earth series | 0.72–2.48″ / 7.60″ | 945–8 111 km / 17 824 km | 0.058″ (Mercury, near the Sun) |
| DE441 Sun fit | 0.013–0.014″ / 0.071″ | 6.5–6.7 km / 31 km | 0.00029″ |

- **Not built:** a DE441 table of the Sun's barycentric position. It would add data; the fit adds none.
- **Code:** `apparent.cpp` uses `SunFromEarthIcrf`. The Earth series, its correction rows, `EarthHeliocentricEqj` and the unused `GeometricSunEcliptic` are gone.
- **Tests:** `sun_jpl_tests.cpp` checks the new vector against `de441_earth.h` (direction 0.012–0.014″ RMS, 0.045″ worst; distance 6.2–7.2 km RMS, 27.3 km worst). The oracle no longer compares the Earth series; `gen_de441_earth.py` only regenerates the golden. The characterization snapshot was regenerated: 112 of 144 planet values and 34 of 108 planet sign-change instants moved, by at most 1e−11 rad in angles and 0.84 s in instants (near stations).
- **Sizes:** native core 67 340 → 64 620 B, core + astro 95 916 → 93 196 B, all modules 2 212 332 → 2 210 228 B. WASM core 64 419 B and core + astro 93 359 B unchanged, all modules 2 212 223 → 2 210 556 B.
- **Speed:** planet calls 7–19 % slower in two interleaved `-O2` runs (e.g. `mdcPlanetEcliptic` Mercury 2.13 → 2.30 µs); core calls unchanged.
- **Gates:** 177/177 native tests, exports, WASM split, Android NDK both ABIs and the Android test link.
- **Published figures re-measured** with K5's sweeps on the new code (outputs in `p23/K/L`): positions — Sun, Moon, Mercury–Mars and all RMS unchanged at printed precision; outer-planet worsts improved (Jupiter lat 0.0162 → 0.0074″, Saturn lat 0.0170 → 0.0075″, Uranus 0.0246/0.0171 → 0.0201/0.0034″, Neptune 0.0188/0.0117 → 0.0124/0.0039″, Pluto 0.0162/0.0139 → 0.0127/0.0055″). Rates near the Sun moved both ways (e.g. Mars worst 2.14 → 1.82, Jupiter 9.17 → 9.32″/day); stations Mercury/Venus/Mars worst 67.79/59.18/86.98 → 67.78/59.20/86.92 s; Mars sign-change worst 164.35 → 164.36 s; retrograde-station-in-cycle worst 86.93 → 86.99 s; Chiron positions unchanged, rate 0.00040/0.064 → 0.00041/0.070. `docs/accuracy.md` updated (uncommitted, with the docs rewrite).
