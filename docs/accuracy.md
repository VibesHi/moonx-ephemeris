# Accuracy — measured, current state

> Applies to **both** API surfaces: v1 (`mc*`) and v2 (`mdc*`) compute through the same core
> and series, verified bit-equal where quirk-free (`tests/v2_tests.cpp`).

Everything here was **measured on this repo's code** (2026-09-02, native clang build, macOS/arm64)
against external truth, or carried over from the instrumented 2026-09-01 investigation
([`_analysis/01-handoff-phase-accuracy-fix.md`](../_analysis/01-handoff-phase-accuracy-fix.md))
— the baseline the planned fix must beat; the test
suite (`tests/`) enforces that none of it silently regresses further.

## 1. Positions (the root cause of everything below)

| quantity | error vs reference | reference |
|---|---|---|
| Moon ecliptic λ | mean −15″, RMS 74″, extremes **±270″ (±4.5′)** | JPL DE441, 7 309 samples 2024–2029 (handoff §3) |
| Sun ecliptic λ | **+29.8″ bias** + 12.8″ annual, RMS 33″, range −4…+64″ | JPL DE441 (handoff §3); spot-checked here: +2.8…+48.8″ at USNO 2026 equinox/solstice instants |
| Elongation | mean −45″, RMS 85″ | difference of the above |
| Moon distance | ~540 km RMS | earlier goldens (handoff §5) |
| GMST | **+64.18 s constant** (= +0.267° hour angle) | published GMST at J2000 (verified here) |

Causes: truncated series (14/60 lunar longitude terms; 2-term solar centre, no aberration) — see
[moon-position.md](moon-position.md), [sun-position.md](sun-position.md); TT-as-UT feed for
sidereal time — see [time-and-coordinates.md](time-and-coordinates.md).

## 2. Phase instants (`mcEnumeratePhases`/`mcNextPhase`)

Vs **USNO, 545 phases 2020–2030** (this repo):

| metric | current value |
|---|---|
| mean (engine − USNO) | **+1.61 min** (late) |
| RMS | **2.98 min** |
| range | **−5.1 … +7.5 min** |
| minute-exact (rounded) | **12.8 %** |
| within ±1 min / ±5 min | 33.6 % / 92.7 % |
| per kind (mean) | NM +1.90, FQ +1.32, FM +1.38, LQ +2.12 min |

The solvers converge to the engine's own elongation roots to ≪1 s — the error is entirely the
positions. `mcGetNewMoon` adds its own ~+50 s of convergence slop on top (D14).


## 3. Rise/set

Vs USNO one-day data, 5 locations (51°N…70°N, equator, 34°S) × 8 dates 2024–2027:

| event | mean | RMS | range |
|---|---|---|---|
| Sun rise | +5.1 min | 5.9 | +2.0 … +16.2 |
| Sun set | −7.0 min | 7.6 | −17.9 … −4.0 |
| Moon rise | +5.1 min | 6.1 | +1.8 … +21.0 |
| Moon set | −7.4 min | 8.2 | −23.0 … −4.3 |

Dominated by the missing refraction+semidiameter convention (~±6 min, worse at high latitude), with
the −64 s sidereal bias creating the rise/set asymmetry. Additionally, the **day-window anchor is
noon-based (D4)**: queries before local noon return the *previous* day's events entirely.
Details: [rise-set.md](rise-set.md) §4.

## 4. Derived astrology features

| quantity | accuracy statement |
|---|---|
| Illuminated fraction / luminance | good: ~0.03 pp — elongation errors are invisible in sin²(e/2) |
| phase/age | phase fraction fine; **age is elongation-proportional** (mean-month scaled), not time since actual new moon — differs from it by up to ~±14 h through the anomalistic cycle (by design) |
| Lunar day number (`mcGetRiseCount`) | boundary events carry ±3–7 min errors; the day *number* is wrong only within those minutes around a boundary |
| Lunar-day boundary (`mcGetNextMoonDayStart`) | inherits new-moon (±4 min-class) or moonrise (+5 min bias) error; NaN at high latitude |
| Zodiac ingress time | series error at lunar rates: ±minutes (worst ~±9 min), plus ≤60 s solver tolerance; the returned longitude is exact by construction |
| Moon posAngle | not trustworthy (D9): quadrant-ambiguous, unidentified formula |
| planetshine | heuristic (= luminance^1.25) **plus stale-cache bug D3** — see [api.md](api.md) |

## 5. What went unnoticed and why

Illumination percentages look right (they are), while every *clock time* is minutes off — the
asymmetry that let the truncation survive since the code was written. The product-facing symptom
that triggered the investigation was phase minutes differing from published almanacs (handoff §1).

## 6. Reproduction

- Phases: build any native harness over `mcEnumeratePhases` and diff against
  `aa.usno.navy.mil/api/moon/phases/year` — or run `tests/run_tests.sh`, which does exactly this
  against checked-in USNO goldens and prints the current stats.
- Positions: JPL Horizons queries per handoff §8 (note its sandbox/TLS gotchas).
- Rise/set: `aa.usno.navy.mil/api/rstt/oneday` per location/date, tz=0.
