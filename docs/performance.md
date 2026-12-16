# Performance — measured, current state

Reproduce with [`tests/bench/`](../tests/bench/README.md). **This is the only place performance
figures live.** They used to be quoted into six documents from a harness that lived in a scratch
directory and was then deleted, leaving the numbers standing as unreproducible claims — the same
mistake the source list made in seven files (`tests/sources.sh`). One copy, one harness, in the
repo.

**Method.** Best of 7 repetitions × 20 000 calls, with the time argument **varied every call**, so
the figure includes realistic branch behaviour rather than a hot loop on one input. An untimed
warmup precedes the timed repetitions: without it the first entry point measured absorbs every
cold-cache cost for the whole run, which is exactly the flaw that first made `mdcLmst` appear
2.5× *faster* than the `mdcGmst` it calls.

**Machine.** Apple clang 17.0.0, arm64 (M4 Max), re-measured 2026-09-07 in one run when the
3.1.0 entry points joined the table. Same-machine repeatability between runs is a few percent to
~10 % **for the astronomy-scale rows** (hundreds of ns and up) — which is why the whole table is
one run rather than a mix, and why no conclusion here rests on a smaller difference. The
single-digit-ns rows (`mdcGmst`, `mdcLmst`) sit at the harness floor and swing far more between
runs (5.7 → 3.4 ns across the last two); quote them as "a few ns", never as ratios. **Absolute
numbers do not transfer to mobile or WASM; the astronomy-row ratios roughly do.**

## Per entry point

| entry point | `-O2` | `-Os` |
|---|---|---|
| `mdcGmst` | 3.4 ns | 2.9 ns |
| `mdcLmst` | 5.6 ns | 4.9 ns |
| `mdcSunSemidiameter` | 301 ns | 327 ns |
| `mdcSunEcliptic` | 305 ns | 328 ns |
| `mdcMoonEcliptic` | 361 ns | 661 ns |
| `mdcMoonSemidiameter` | 367 ns | 672 ns |
| `mdcMoonEquatorial` | 410 ns | 722 ns |
| `mdcMoonHorizontal` | 492 ns | 794 ns |
| `mdcPhaseOctant` | 689 ns | 1.023 µs |
| `mdcElongation` | 692 ns | 1.012 µs |
| `mdcPhaseInfo` | 751 ns | 1.079 µs |
| `mdcEarthshine` | 759 ns | 1.082 µs |
| `mdcMoonBrightLimbAngle` | 980 ns | 1.324 µs |
| **searches and scans** | | |
| `mdcNextZodiacIngress` (secant) | 1.59 µs | 2.79 µs |
| `mdcNextMoonLongitude` (search) | 2.39 µs | 4.25 µs |
| `mdcNextPhaseAfter` (search) | 3.30 µs | 4.86 µs |
| `mdcMostRecentNewMoon` (search) | 4.57 µs | 6.63 µs |
| `mdcMoonAge` (search) | 4.57 µs | 6.75 µs |
| `mdcMoonNextRise` (scan) | 5.57 µs | 8.91 µs |
| `mdcNextOctantAfter` (search) | 6.48 µs | 9.61 µs |
| `mdcSunRiseSet` (scan) | 7.87 µs | 8.09 µs |
| `mdcMoonRiseSet` (scan) | 9.06 µs | 14.63 µs |
| `mdcNextLunarDayStart` (scan) | 10.31 µs | 15.53 µs |
| `mdcLunarDayNumber` (hourly walk) | 122.91 µs | 195.24 µs |

### Astro module (`mdc_astro.h`, 3.2.0)

A separate run, 2026-10-20, same machine and harness (the astro rows are in `tests/bench/bench.cpp`).
In that run the core's `mdcSunEcliptic` measured 302 / 315 ns, within the few-percent repeatability
of the table above.

| entry point | `-O2` | `-Os` | budget ([_analysis/16](../_analysis/16-astrology-extension.md) §5) |
|---|---|---|---|
| `mdcNutation` | 323 ns | 397 ns | ≤ 1 µs |
| `mdcGast` | 692 ns | 792 ns | ≤ 1 µs |
| `mdcLast` | 688 ns | 826 ns | ≤ 1 µs |
| `mdcChartAngles` | 811 ns | 938 ns | ≤ 1 µs |
| `mdcHouseCusps` (Placidus, 53.9° N) | 3.43 µs | 3.50 µs | ≤ 10 µs |
| `mdcHouseCusps` (Placidus, 66° N) | 3.71 µs | 3.79 µs | ≤ 10 µs |
| `mdcHouseCusps` (Porphyry) | 826 ns | 970 ns | — |
| `mdcAyanamsa` | 331 ns | 401 ns | ≤ 1 µs |
| `mdcMoonNode` (mean) | 954 ns | 1.15 µs | — |
| `mdcMoonNode` (true) | 1.14 µs | 2.03 µs | ≤ 3 µs |
| `mdcNextSunLongitude` (search) | 2.00 µs | 2.05 µs | ≤ 10 µs |
| `mdcNextSunLongitudeSidereal` (search) | 3.77 µs | 4.29 µs | — |
| `mdcNextMoonLongitudeSidereal` (search) | 4.26 µs | 6.59 µs | — |
| `mdcAspects` (12 points, default set) | 469 ns | 548 ns | — |
| `mdcNextLunarEclipse` (search) | 34.8 µs | 50.2 µs | ≤ 100 µs |
| `mdcNextSolarEclipse` (search) | 50.3 µs | 74.0 µs | ≤ 100 µs |
| `mdcConstellation` (2026-12-16 run; not yet released) | 494 ns | 575 ns | ≤ 1 µs ([_analysis/22](../_analysis/22-constellations.md) §6) |
| `mdcZodiacConstellation` (same run) | 599 ns | 670 ns | ≤ 1 µs |
| `mdcZodiacConstellationStarts` (same run) | 598 ns | 672 ns | ≤ 1 µs |
| `mdcNextSunZodiacConstellation` (search; a later run that day) | 4.60 µs | 5.17 µs | — |
| `mdcNextMoonZodiacConstellation` (search; same run) | 4.87 µs | 7.19 µs | — |

**The core Sun's DE441 corrections** ([sun-position.md](sun-position.md) §7) add eleven cosines to every
Sun position: seven for latitude, four for longitude. Measured in one session (2026-10-20, same machine
and harness), not merged into the tables above:

| entry point | `-O2`: none → latitude → both | `-Os`: none → latitude → both |
|---|---|---|
| `mdcSunEcliptic` | 307 → 317 → 334 ns (+9 %) | 323 → 340 → 354 ns (+10 %) |
| `mdcNextSunLongitude` (search) | 2.01 → 2.07 → 2.15 µs | 2.07 → 2.17 → 2.24 µs |
| `mdcNextLunarEclipse` (search) | 34.0 → 35.3 → 35.4 µs | 51.4 → 52.2 → 53.1 µs |
| `mdcNextSolarEclipse` (search) | 50.7 → 51.7 → 52.4 µs | 74.7 → 76.8 → 77.1 µs |

**The core Moon's DE441 correction** ([moon-position.md](moon-position.md) §7) adds four Horner
polynomials and a multiply per Moon position. Measured the same way, it is within the harness's
noise:
- `mdcMoonEcliptic`: 368 → 370 ns (`-O2`), 674 → 671 ns (`-Os`);
- `mdcNextLunarEclipse`: 35.8 → 36.1 µs;
- `mdcLunarDayNumber`: 123.1 → 124.1 µs.

Every row stays inside its budget.

`mdcGast` is one 77-term nutation plus the 66-term CIO-locator series. As first written it measured
1.26 µs; three changes brought it here without moving a result beyond rounding:
- each term's cos/sin is a product of precomputed cos/sin of the Delaunay multiples, the technique
  the lunar series uses;
- only the two rows with planetary arguments sum all 14 columns;
- no `fmod` of each term's summed argument.

Details: _analysis/16 §13.4.

The last three rows are from a later run (2026-10-20, step 3), in which the -Os `mdcGast` and
`mdcChartAngles` read about 8 % slower than above (-O2 unchanged). The mean node is three nutation
evaluations (its rate includes the nutation's); the true node is three Moon positions.

`mdcChartAngles` is one GAST plus the angles' closed geometry. Placidus solves four cusps by bracketed
root search, 8.6 iterations on average; the census is in _analysis/16 §14.4.

The five 3.1.0 rows (_analysis/15) land where their construction predicts: the semidiameters are
one position evaluation plus an `asin`; `mdcPhaseOctant` is one elongation evaluation;
`mdcNextMoonLongitude` is the zodiac solver's family over a wider bracket (~5 evaluations); and
`mdcNextOctantAfter` costs one phase search plus one odd-boundary search — it *composes*
`mdcNextPhaseAfter` so that its even boundaries are that solver's instants bit-identically.

The search rows above reflect the **2026-09-03 solver-efficiency pass**
([_analysis/12](../_analysis/12-solver-efficiency.md)): the new-moon solver is seeded on the
mean-lunation grid instead of walking backward damped (~3.3× cheaper), the phase walk prunes
slots that cannot answer (~2.7×, bit-identical outputs), the zodiac search is a bracketed secant
(~4.4×, and ~400× tighter residual), and the lunar-day boundary indexes the grid directly
(~3×). The pass's own before/after µs pairs live in that note's tables — quoting them here is
what went stale last time. A second pass the same day — after the "leave the scans alone"
ruling was challenged — added the provable-sign probe skip and Illinois refinement to the scans and
the walk: outputs preserved (rise/set within the old solver's own slop, lunar-day counts
bit-identical by construction), 3.4× fewer evaluations per rise/set window averaged across a
9-site latitude grid, and the mid-latitude bench rows above improved 1.3–1.45×. What remains
protected is the grid semantics and the scan structure themselves, not their cost.

Three things worth reading off this table:

- **Two tiers, and the boundary is a search.** Everything above the divider is one or two ephemeris
  evaluations, hundreds of nanoseconds. Everything below runs a solver or a scan: single-digit
  microseconds since the solver pass, except the hourly walk at ~123 µs — still a factor of a few
  to a couple hundred over the scalar tier. That is why `mdcMoonAge` is a separate entry point rather
  than a field of `mdcPhaseInfo`: even after the solver pass it is 4.57 µs against 751 ns — ~6×,
  and 19× when the split was designed — charged to every caller for a quantity most do not want
  (design note `_analysis/08`).
- **`mdcLunarDayNumber` is the heaviest thing here by an order of magnitude**, because it counts
  moonrises on an hourly grid from the preceding new moon — up to ~708 grid points late in a
  lunation, of which the provable-sign skip now evaluates roughly 55 % (the grid itself is the
  counting convention and is untouched). Bounded and correct, not pathological, but a caller
  polling it per frame will feel it.
- **`-Os` costs 1.6–1.8× on the Moon chain and ~8 % on the Sun** (this table's rows: Moon
  ecliptic 361 → 661 ns = 1.83×, equatorial 1.76×, horizontal 1.61×; Sun 305 → 328 ns). The
  lunar series is 104 periodic terms whose loop the optimiser vectorises at `-O2`; the truncated
  51-term solar series does not benefit the same way. Consumers building `-Os` for size should
  expect the Moon-side ratio, not the Sun's.

### Planets module (`mdc_planets.h`, 3.2.0)

Same machine and harness, re-run 2026-10-21 after the review fixes of
[_analysis/16](../_analysis/16-astrology-extension.md) §24 (the planets rows are in
`tests/bench/bench.cpp`; the core's `mdcSunEcliptic` read 325 / 350 ns in that run).

| entry point | `-O2` | `-Os` | budget ([_analysis/16](../_analysis/16-astrology-extension.md) §5) |
|---|---|---|---|
| `mdcPlanetEcliptic` (Mercury) | 2.25 µs | 3.35 µs | ≤ 5 µs |
| `mdcPlanetEcliptic` (Jupiter) | 1.67 µs | 2.75 µs | ≤ 5 µs |
| `mdcPlanetLongitudeRate` (Venus) | 4.52 µs | 6.60 µs | — |
| `mdcNextPlanetStation` (Mercury, search) | 75.9 µs | 110 µs | ≤ 1 ms worst |
| `mdcNextPlanetStation` (Mars, search) | 145 µs | 212 µs | ≤ 1 ms worst |
| `mdcNextRetrogradeCycle` (Mars, search) | 321 µs | 466 µs | ≤ 3 ms worst |
| `mdcPlanetEcliptic` (Chiron) | 1.70 µs | 2.73 µs | ≤ 5 µs |
| `mdcNextPlanetStation` (Chiron, search) | 40.5 µs | 64.2 µs | ≤ 1 ms worst |
| `mdcNextPlanetZodiacIngress` (Mercury, search; 3.3.0) | 76.1 µs | 107 µs | ≤ 1 ms worst |
| `mdcNextPlanetZodiacIngress` (Pluto, search; 3.3.0) | 327 µs | 506 µs | ≤ 1 ms worst |

A position is one Earth state (the EMB series and its derivative, and the core Moon three times for
its position and velocity), three light-time lookups of the body, deflection, aberration, the IAU 2006
frame bias and the frame of date with the full 77-term nutation. Mercury's degree-16 series is the dearest. A rate is two
positions. A station search scans the rate at a per-body step (4–20 days) and refines by Illinois to
1 s. A sign-change search walks the same grid with the longitude too, splits it at each
station, and jumps ahead when the body is farther from every boundary than its fastest motion could
cover in two steps, so a slow body does not walk decades of grid: Pluto's mean is 0.2 ms, 1.4 ms
without the jump (3 000 starts, 1600–2500; worst 0.68 ms against 6.1 ms; _analysis/17 §4.6). The two
rows above were timed with other jobs running on the machine. The worst search in the census used 75 scan steps and 17 refinements, about 0.4 ms
([_analysis/16](../_analysis/16-astrology-extension.md) §22.4). The first commit of the module measured
1.53 µs per position; the frame fix of §22.7 (full nutation, the Earth's velocity) costs the rest.

## Code size

**Modules (3.2.0),** measured 2026-10-21 by the dylib method below, `-Os`, per source list:

| build | `__text` | `__const` | WASM (`-Oz`, every function of the listed headers exported) |
|---|---|---|---|
| core (`$MDC_CORE_SRCS`) | 26 872 | 9 392 | 40 622 (`mdc.h`) |
| core + astro (`+ $MDC_ASTRO_SRCS`) | 41 004 (+14 132) | 13 040 (+3 648) | 60 925 (+20 303) |
| all three (`$MDC_SRCS`) | 48 184 (+7 180) | 2 093 800 (+2 080 760) | 2 149 740 |
| all three at 3.3.0 (sign changes, tighter Saturn–Pluto data) | 50 624 (+2 440) | 2 119 352 (+25 552) | 2 177 481 (+27 741) |
| all three with constellations and their searches (2026-12-16; not yet released) | 53 392 (+2 768) | 2 125 272 (+5 920) | 2 186 562 (+9 081) |

- **Core:** at 3.1.0 it was `__text` 25 368 / `__const` 6 512. The difference is the core's DE441
  corrections of the Sun and Moon, their rows and evaluators ([sun-position.md](sun-position.md) §7,
  [moon-position.md](moon-position.md) §7), plus the full IAU 2000B table (`math/nutation2000b.cpp`).
- **The shared table:** it sits among the core's files so both other modules can use it, but no core
  function calls it. The dylib method keeps every symbol, so it counts the table; a static link or the
  WASM build drops it, and the core WASM is still 40 622 bytes (39 830 before the corrections).
- **Planets:** almost all of its size is JPL data: 2 085 328 bytes of packed coefficients from DE441
  for −2000…+3000 (_analysis/16 §22.2; 2 059 880 at 3.2.0, before Saturn–Pluto were tightened for sign
  changes, _analysis/17 §6), and Chiron's 19 968 bytes for 1600–2500 (§23).

`tests/check_wasm_split.sh` gates the split: the core-only WASM build must be
byte-identical with every module's sources linked in. It does not gate an absolute size, which
moves with every emscripten release.

`__text` **25 368 bytes** (`__TEXT` segment 49 152) at 3.1.0, re-measured 2026-09-07 as a
dead-stripped **dylib** — `clang++ -std=c++17 -Os -ffunction-sections -fdata-sections
-Wl,-dead_strip -shared $MDC_SRCS`, which keeps every public entry point by construction. The
same method on the 3.0.0 tree gives 23 516 bytes, so the five 3.1.0 entry points cost
**+1 852 bytes**. (The 21 744 figure earlier revisions carried came from an under-specified
variant of this measurement and is superseded; state the method with the number.) The
whole library, no dependencies.

## Before and after the ephemeris swap — measured, not quoted

**Both columns are measured with the same harness on the same machine.** They are a *separate run*
from the per-entry-point table above, so the same astronomy-scale quantity differs by a few
percent between the two (e.g. `mdcMoonEcliptic` 361 ns there, 387 ns here; the single-digit-ns
`mdcGmst` rows disagree by far more between runs and carry no conclusions — the Machine note).
That spread is this harness's repeatability on a shared machine, and it is the reason no
conclusion on this page rests on a difference smaller than about 10 %. The pre-swap tree is
checked out into a git worktree at `60e6137~1` (`7c0b8a8`, the last commit before the position
funnels were repointed) and built with identical flags. `mdcMoonEcliptic` and `mdcSunEcliptic` have
byte-identical signatures at both commits, so the comparison is direct. Only entry points whose
signature is unchanged are listed — `mdcPhaseInfo` took a fourth parameter then, because the age had
not yet been split out, so it is not comparable.

Reproduce:

```bash
git worktree add --detach /tmp/preswap $(git rev-parse 60e6137~1)
```

then build `tests/bench/` against each tree.

| entry point | before `-O2` | after `-O2` | ×  | before `-Os` | after `-Os` | × |
|---|---|---|---|---|---|---|
| `mdcGmst` | 7.6 ns | 16.6 ns | 2.2 | 9.8 ns | 10.6 ns | 1.1 |
| `mdcSunEcliptic` | 12.4 ns | 294.0 ns | **23.7** | 13.3 ns | 314.9 ns | **23.7** |
| `mdcMoonEcliptic` | 136.4 ns | 387.2 ns | 2.8 | 138.0 ns | 653.7 ns | 4.7 |
| `mdcMoonEquatorial` | 108.0 ns | 397.3 ns | 3.7 | 149.2 ns | 686.0 ns | 4.6 |
| `mdcElongation` | 90.9 ns | 636.9 ns | 7.0 | 105.0 ns | 949.0 ns | 9.0 |
| `mdcMoonHorizontal` | 187.7 ns | 474.0 ns | 2.5 | 200.5 ns | 760.8 ns | 3.8 |
| `mdcNextZodiacIngress` | 1.112 µs | **1.465 µs** | **1.3** | 1.111 µs | 2.642 µs | 2.4 |
| `mdcMostRecentNewMoon` | 1.252 µs | 4.302 µs | 3.4 | 1.259 µs | 6.453 µs | 5.1 |
| `mdcMoonRiseSet` | 4.570 µs | 8.314 µs | 1.8 | 4.606 µs | 13.634 µs | 3.0 |
| `mdcLunarDayNumber` | 65.225 µs | 114.132 µs | 1.8 | 65.907 µs | 184.850 µs | 2.8 |

**Re-measured 2026-09-03 after the solver-efficiency pass** (_analysis/12), both columns in the
same session — the earlier revision of this table predated that pass, so its "after" column
disagreed with the per-entry table above by up to 4×. The solver pass moved four rows here, and one
headline: `mdcNextZodiacIngress` is back to **1.3× its pre-swap cost** despite every ephemeris
evaluation inside it costing ~3× more — the bracketed secant needs 4 of them where the old
bisection spent 17 on a cheaper series. (This table also supersedes the pre-2026-09-03 quoted
figures "Moon 0.08 → 0.32 µs, Sun 0.05 → 0.28 µs", which came from a deleted harness and did not
reproduce.)

### The Sun is the headline, and `-Os` is where it hurts

- **The Sun costs ~24× more.** The old solar series was a two-term
  centre computation — about 12 ns, essentially free. It is now a 51-term VSOP87 evaluation plus the full
  precession/nutation/obliquity chain and a light-time retardation. That bought the largest single
  accuracy gain in the library: solar longitude went from −15…+75″ to 1.57″ at the USNO cardinal
  instants, and it is what made phase instants land on the published minute.
- **`-Os` inflates the Moon-chain ratios and barely touches the Sun's.** The new Moon chain loses
  its vectorised periodic-term loop at `-Os` (387 → 654 ns); the new Sun chain is essentially flat
  (294 → 315 ns), and the tiny pre-swap series is flat too, so the Sun's ~24× holds at both
  levels. Either way: **consumers building for size — WASM and mobile typically do — should budget
  from the `-Os` column.** Nothing in this repo said that before 2026-09-03.
- **The search rows are post-solver-pass** (_analysis/12): `mdcMostRecentNewMoon` at 3.4× is now in
  line with its per-evaluation cost — before that pass it sat at ~11×, because the damped walk
  spent ~20 evaluations where the grid-seeded Newton spends 6.5 — and the two scan rows carry the
  probe skip and Illinois refinement, which is why their ratios (1.8×) are *below* the ~3×
  per-evaluation cost: the new code does measurably less work than the old algorithm did.
- **Call counts per operation did not change**, so an end-to-end ratio is the per-call ratio.

### What was bought

The old lunar series measured mean −15″, RMS 74″ against JPL DE441 with extremes of ±4.5′; the
current one measures **0.84″ RMS** over 2020–2030 ([accuracy.md](accuracy.md) §1; 0.81″ since 3.2.0's
DE441 correction). Phase instants went from **12.8 % to 92.8 %** minute-exact against USNO (93.0 % at
3.2.0), and worst rise/set error from 23 min to
35 s. Roughly 2.5–4.7× the cost per Moon position and ~24× per Sun position (the table above; an
earlier revision closed with "3–7× and 14–22×" — the deleted first measurement run's ratios, the
same ghost chased out of the README the day the table was re-measured), for about 90× the angular
accuracy.
