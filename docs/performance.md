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
| `mdcNextZodiacIngress` (bisection) | 6.28 µs | 11.14 µs |
| `mdcMoonNextRise` (scan) | 7.39 µs | 12.22 µs |
| `mdcNextPhaseAfter` (search) | 7.94 µs | 11.44 µs |
| `mdcSunRiseSet` (scan) | 11.41 µs | 11.49 µs |
| `mdcMoonRiseSet` (scan) | 12.75 µs | 20.53 µs |
| `mdcMostRecentNewMoon` (search) | 13.70 µs | 19.64 µs |
| `mdcMoonAge` (search) | 13.72 µs | 19.56 µs |
| `mdcNextLunarDayStart` (scan) | 34.70 µs | 50.89 µs |
| `mdcLunarDayNumber` (hourly walk) | 186.81 µs | 292.53 µs |

Three things worth reading off this table:

- **Two tiers, and the boundary is a search.** Everything above the divider is one or two ephemeris
  evaluations, hundreds of nanoseconds. Everything below runs a solver or a scan and costs tens of
  microseconds — a factor of 20 to 400. That is why `mdcMoonAge` is a separate entry point rather
  than a field of `mdcPhaseInfo`: at 13.72 µs against 724 ns it would have charged every caller
  19× for a quantity most do not want (design note `_analysis/08`).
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

## What the "before" column would say, and why there isn't one

The pre-2026-09-02 engine computed positions from two truncated in-house series and was much
faster: **0.08 µs** for a Moon position and **0.05 µs** for the Sun, against 0.406/0.303 µs now.
Roughly **5×** on the Moon and **6×** on the Sun.

That figure is a **historical record and cannot be re-measured**: the truncated series were deleted
when the ephemeris was replaced, so there is no code left to time. It is quoted here, not
reproduced, and it is the one number on this page that a reader cannot verify by running the
harness. What was bought with it is on [accuracy.md](accuracy.md): the old lunar series measured
mean −15″, RMS 74″ against JPL DE441, with extremes of ±4.5′; the current one measures **0.84″
RMS** over 2020–2030. About 5× the cost for about 90× the angular accuracy, and phase instants went
from 12.8 % minute-exact against USNO to 92.8 %.

Call counts per operation did **not** change across that swap, so every end-to-end ratio is just
the per-call ratio.
