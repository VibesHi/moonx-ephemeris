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

**Machine.** Apple clang 17.0.0, arm64 (M4 Max), 2026-09-03. **Absolute numbers do not transfer to
mobile or WASM; the ratios roughly do.**

## Per entry point

| entry point | `-O2` | `-Os` |
|---|---|---|
| `mdcGmst` | 5.7 ns | 11.5 ns |
| `mdcLmst` | 9.4 ns | 13.9 ns |
| `mdcSunEcliptic` | 303 ns | 309 ns |
| `mdcMoonEquatorial` | 404 ns | 665 ns |
| `mdcMoonEcliptic` | 406 ns | 648 ns |
| `mdcMoonHorizontal` | 477 ns | 757 ns |
| `mdcElongation` | 627 ns | 945 ns |
| `mdcPhaseInfo` | 724 ns | 1.031 µs |
| `mdcEarthshine` | 731 ns | 999 ns |
| `mdcMoonBrightLimbAngle` | 949 ns | 1.212 µs |
| **searches and scans** | | |
| `mdcNextZodiacIngress` (secant) | 1.43 µs | 2.60 µs |
| `mdcMoonNextRise` (scan) | 7.39 µs | 12.22 µs |
| `mdcNextPhaseAfter` (search) | 2.98 µs | 4.43 µs |
| `mdcSunRiseSet` (scan) | 11.41 µs | 11.49 µs |
| `mdcMoonRiseSet` (scan) | 12.75 µs | 20.53 µs |
| `mdcMostRecentNewMoon` (search) | 4.17 µs | 6.23 µs |
| `mdcMoonAge` (search) | 4.24 µs | 6.21 µs |
| `mdcNextLunarDayStart` (scan) | 11.39 µs | 18.25 µs |
| `mdcLunarDayNumber` (hourly walk) | 169.22 µs | 277.64 µs |

The search rows above reflect the **2026-09-03 solver-efficiency pass**
([_analysis/12](../_analysis/12-solver-efficiency.md)): the new-moon solver is seeded on the
mean-lunation grid instead of walking backward damped (13.70 → 4.17 µs), the phase walk prunes
slots that cannot answer (7.94 → 2.98 µs, bit-identical outputs), the zodiac search is a bracketed
secant (6.28 → 1.43 µs, and ~400× tighter residual), and the lunar-day boundary indexes the grid
directly (34.70 → 11.39 µs). Rise/set scans and the hourly walk were audited and deliberately left
alone — the note records why.

Three things worth reading off this table:

- **Two tiers, and the boundary is a search.** Everything above the divider is one or two ephemeris
  evaluations, hundreds of nanoseconds. Everything below runs a solver or a scan and costs tens of
  microseconds — a factor of 6 to 250. That is why `mdcMoonAge` is a separate entry point rather
  than a field of `mdcPhaseInfo`: even after the solver pass it is 4.24 µs against 724 ns — ~6×,
  and 19× when the split was designed — charged to every caller for a quantity most do not want
  (design note `_analysis/08`).
- **`mdcLunarDayNumber` is the heaviest thing here by an order of magnitude**, because it walks
  hourly from the preceding new moon — up to ~708 Moon positions late in a lunation. It is bounded
  and correct, not pathological, but a caller polling it per frame will feel it.
- **`-Os` costs 1.5–1.6× on the Moon chain and almost nothing on the Sun** (303 → 309 ns). The
  lunar series is 104 periodic terms whose loop the optimiser vectorises at `-O2`; the truncated
  51-term solar series does not benefit the same way. Consumers building `-Os` for size should
  expect the Moon-side ratio, not the Sun's.

## Code size

`__text` **21 744 bytes** (`__TEXT` segment 32 768) at `-Os`, dead-stripped, with **every** public
entry point referenced — `clang++ -Os -ffunction-sections -fdata-sections -Wl,-dead_strip`. The
whole library, no dependencies.

## Before and after the ephemeris swap — measured, not quoted

**Both columns are measured with the same harness on the same machine.** They are a *separate run*
from the per-entry-point table above, so the same quantity differs by a few percent between the two
(e.g. `mdcMoonEcliptic` 406 ns there, 387 ns here). That spread is this harness's repeatability on a
shared machine, and it is the reason no conclusion on this page rests on a difference smaller than
about 10 %. The pre-swap tree is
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
| `mdcGmst` | 11.7 ns | 15.2 ns | 1.3 | 3.3 ns | 2.7 ns | 0.8 |
| `mdcSunEcliptic` | 21.4 ns | 296.5 ns | **13.9** | 14.4 ns | 312.9 ns | **21.7** |
| `mdcMoonEcliptic` | 135.6 ns | 387.3 ns | 2.9 | 94.7 ns | 646.7 ns | **6.8** |
| `mdcMoonEquatorial` | 152.2 ns | 382.8 ns | 2.5 | 122.3 ns | 698.9 ns | 5.7 |
| `mdcElongation` | 105.2 ns | 648.4 ns | 6.2 | 92.7 ns | 965.6 ns | 10.4 |
| `mdcMoonHorizontal` | 197.0 ns | 471.7 ns | 2.4 | 195.3 ns | 767.4 ns | 3.9 |
| `mdcNextZodiacIngress` | 1.133 µs | 6.069 µs | 5.4 | 1.139 µs | 11.496 µs | 10.1 |
| `mdcMostRecentNewMoon` | 1.266 µs | 13.519 µs | **10.7** | 1.305 µs | 20.489 µs | **15.7** |
| `mdcMoonRiseSet` | 4.635 µs | 12.380 µs | 2.7 | 4.750 µs | 20.886 µs | 4.4 |
| `mdcLunarDayNumber` | 66.640 µs | 183.127 µs | 2.7 | 68.613 µs | 301.732 µs | 4.4 |

**This supersedes the figures this repository carried until 2026-09-03** ("Moon position
0.08 → 0.32 µs, Sun 0.05 → 0.28 µs"). Those came from a harness that no longer exists and did not
match this one — measured here the pre-swap Sun is 21.4 ns, not 50 ns. They also stated a single
ratio where there are two, and the second one is the one that matters.

### The Sun is the headline, and `-Os` is where it hurts

- **The Sun costs 13.9× more at `-O2` and 21.7× at `-Os`.** The old solar series was a two-term
  centre computation — 21 ns, essentially free. It is now a 51-term VSOP87 evaluation plus the full
  precession/nutation/obliquity chain and a light-time retardation. That bought the largest single
  accuracy gain in the library: solar longitude went from −15…+75″ to 1.57″ at the USNO cardinal
  instants, and it is what made phase instants land on the published minute.
- **`-Os` inflates every ratio, but not for one reason** — read the columns before attributing it:
  - *Moon*: both sides move. The new chain is genuinely slower at `-Os` (387 → 647 ns, 1.67×,
    the vectorised periodic-term loop is lost) **and** the old two-term series was *faster* at
    `-Os` (136 → 95 ns). Both push the ratio 2.9× → 6.8×.
  - *Sun*: the new chain is **flat** across `-O2`/`-Os` (296 → 313 ns). The ratio grows 13.9× →
    21.7× entirely because the old two-term series sped up at `-Os` (21.4 → 14.4 ns). Nothing got
    slower; the baseline got cheaper.
  Either way: **consumers building for size — WASM and mobile typically do — should budget from the
  `-Os` column.** Nothing in this repo previously said that.
- **`mdcMostRecentNewMoon` is 10.7×/15.7×**, more than the per-position ratio, because the solver
  got dearer twice over: each evaluation costs more *and* the D14 fix changed its exit from step
  size to residual, so it iterates further.
- **Call counts per operation did not change**, so an end-to-end ratio is the per-call ratio.

### What was bought

The old lunar series measured mean −15″, RMS 74″ against JPL DE441 with extremes of ±4.5′; the
current one measures **0.84″ RMS** over 2020–2030 ([accuracy.md](accuracy.md) §1). Phase instants
went from **12.8 % to 92.8 %** minute-exact against USNO, and worst rise/set error from 23 min to
35 s. Roughly 3–7× the cost on the Moon and 14–22× on the Sun, for about 90× the angular accuracy.
