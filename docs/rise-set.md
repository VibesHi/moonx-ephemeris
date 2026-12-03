# Horizontal positions and rise/set

## 1. Horizontal position

`mdcSunHorizontal` / `mdcMoonHorizontal` (`SunHorizontalAt` / `MoonHorizontalAt`,
[core.cpp](../src/core.cpp)):

1. hour angle τ = LMST·(2π/86400) − α. **D5 fixed 2026-09-02**: sidereal time is now computed from
   UT — the engine epoch sits 64 s before 2000-01-01 12:00 UT, and that shift is subtracted before
   the IAU-1982 polynomial ([transform.cpp:27](../src/math/transform.cpp)). It removes a constant
   **+64.18 s** sidereal bias, i.e. +0.267° of hour angle on every horizontal position and every
   rise/set scan. Verified after the fix: GMST(2000-01-01 12:00:00 UTC) = 67310.548 s, the
   published value exactly.
2. `q2h(τ, δ, φ)` → azimuth (from North, [0, 2π)) and geometric altitude. The wrap goes through
   `norm`, which since G54 guarantees the documented half-open range at the boundary
   ([utils.cpp:7](../src/math/utils.cpp)), and the `asin` arguments are clamped so a near-exact
   zenith passage cannot return NaN with `Success` (G55).
3. **Moon only**: altitude −= asin(6378/(384400·distance))·cos(alt) — an approximate topocentric
   parallax correction. The Sun gets none (its parallax is 8.8″).
4. **Moon only, v1 only (v1 removed at 3.0.0)**: a "position angle"
   `posAngle = acos(cos(sunAlt)·cos(moonAlt)·sin(sunAz−moonAz))`, computed *before* the parallax
   step. Provenance unidentified; quadrant-ambiguous ([0, π] only) and not the Meeus ch. 48
   bright-limb angle. **D9 was deliberately left pinned in v1** — the deprecated surface kept its
   documented output until v1 was removed at 3.0.0. The current surface does not carry it: `mdcMoonBrightLimbAngle`
   (`MoonBrightLimbAngleAt`, [core.cpp](../src/core.cpp)) is the corrected replacement — the zenith-referenced bright-limb
   position angle from the full-quadrant `atan2` form, range (−π, π].

No refraction is applied to the reported altitudes; the rise/set search applies its own event
threshold instead (§4). Sun altitude refers to disc centre, geometric.

**Caching — D6 fixed 2026-09-02 (v1, removed at 3.0.0).** `GetSunHorizontalPosition` used to set
`StatusSunPosition` (the *geocentric* bit, already set by `RequireSunPosition`) instead of
`StatusSunHorizontal`, so its cache never engaged and it recomputed on every call. Values were
always correct; it was pure waste, and the waste was concentrated in the scans that called it
hundreds of times. From the fix until v1's removal it set its own bit. The v1 Moon path pulled the
Sun's horizontal position first, because `posAngle` needed it — that coupling was v1's, not the
cache's; v2 has no cache, and `mdcMoonHorizontal` computes the Moon only.

**Accepted approximations, with their measured sizes** (all measured 2026-09-02 against
astronomy-engine's rigorous chain — the test-only copy in `tests/third_party/astronomy` — which
computes the same quantities without these shortcuts):

| approximation | measured size |
|---|---|
| Moon parallax applied to altitude only, spherical Earth | ≤ **0.58′** above the horizon (the rigorous parallax itself reaches 60.7′, matching USNO's published 54–61′) |
| topocentric azimuth shift not applied at all | ≤ **0.21′** on-sky |
| solar parallax not applied | 8.8″ by definition (not applied, not measured further) |
| frame: true-of-date λ/β through `e2q(`**mean**` ε)` and **mean** sidereal time | vs the engine's rigorous equator-of-date + GAST, 1068 samples: α 2.54″, δ **8.88″** (= the nutation-in-obliquity term), geometric altitude **42.5″ (0.71′)**, our GMST − its GAST 0.65 s (= the equation of the equinoxes) |

The frame pairing was **kept by measurement, not preference**: 42.5″ of altitude is worth ≈7 s of
rise/set time, far inside the ±2 min acceptance target, so upgrading to true obliquity + GAST buys
nothing here. The honest per-output statement is that ecliptic positions are arcsecond-class while
the equatorial and horizontal outputs carry up to ~10″ of pure frame difference on top of the
position error. Against JPL Horizons' apparent declination (2026-12-03), the Moon's δ reads RMS
4.3″, worst 9.8″, position error included ([accuracy.md](accuracy.md) §5.2).

## 2. The day window — the local civil day (D4 fixed)

v1's `GetMoonRiseSet` / `GetSunRiseSet` (removed at 3.0.0) computed events for "the current local
day". **Changed 2026-09-02 (D4), a documented breaking change**: `GetLocalMidnight()` from then on
floored local time on the preceding **UTC midnight** (the engine epoch sits 43 136 s after one), so
the window became the local **civil** day containing the set time.

History, for anyone diffing against an older vendored copy: the engine's t = 0 is
2000-01-01T11:58:56Z — nearly local *noon* at Greenwich — and this function used to floor local time
on that origin, putting its boundaries at local noon. Any query between local 00:00 and 11:59
therefore returned the **previous** calendar day's rise/set: an app asking for "today" at 9 a.m.
showed yesterday's sunrise. The pinned example, Minsk (tz +3) 2026-03-10, used to return the Mar 9
window at 09:00 local and the Mar 10 window at 15:00; after the fix both returned Mar 10,
bit-identically. `riseset_window_is_the_local_civil_day_D4` still pins the same case on the v2
surface, with the civil-day start computed by the test.

v2 was never affected: `mdcMoonRiseSet` / `mdcSunRiseSet` take an **explicit** window
`[dayStart, dayStart + 86400)` and leave the calendar to the caller — see
[api.md](api.md).

## 3. The scan — sign-change search + Illinois refinement

For the 24 h window `[dayStart, dayStart + 86400)` (`RiseSetScan`, [core.cpp](../src/core.cpp);
v1's copy in `mcobject.cpp` was removed at 3.0.0):

1. Sample the **upper-limb height** (§4) on a coarse grid. Step by latitude — Moon: 3 h below 58°,
   1 h to 62°, 15 min above; Sun: 3 h below 63°, 1 h to 66°, 15 min above (the Moon's thresholds are
   tighter because it moves ~13°/day against the stars). Since 2026-09-03 probes whose sign is
   *provable* are skipped: sin(limb height) cannot travel faster than a measured per-latitude bound
   (0.2625·cos φ + 0.008 per hour, verified over four years of 5-minute windows at 7 latitudes), so
   while the body is far from the horizon no crossing can exist and those probes carry no
   information. Events sit where |sin h| is small, and there the grid keeps full resolution —
   double-event handling is untouched (_analysis/12 §4).
2. On each sign change, refine with **Illinois** (modified regula falsi — the same safeguarded
   superlinear class as the reference engine's QuadInterp) to a 2 s bracket and return the secant
   estimate inside it: the reported instant carries ≲1 s of solver slop, where the old 15 s
   bisection's midpoint carried ≤7.5 s. Measured across 2 635 events at 9 sites: max old-vs-new
   difference 7.03 s, presence identical everywhere, ~4 refinement evaluations against ~9.5.
3. First rise and first set found are kept; the scan stops once both exist. Events that don't occur
   in the window stay **NaN** (status is still `Success`). Polar day/night verified: Tromsø
   2026-01-01 → all four NaN.

Risks accepted by the design, and what is known about them:

- **A rise+set pair entirely inside one coarse step is missed.** Not quantified: the only evidence
  is that the engine now agrees with USNO on the *presence* of every event in the 5 locations ×
  8 dates grid (it disagreed on three before the D10 fix). Outside that grid the risk is unmeasured.
- **Only the *first* rise and the *first* set per window are reported**, by contract. A second rise
  in the same civil day is not returned by these entry points; `mdcMoonNextRise` is the way to
  walk moonrises forward.

`mdcMoonNextRise(from)` (`MoonNextRise`, [core.cpp](../src/core.cpp)) is the same machinery scanning forward from an arbitrary time,
keeping only −→+ crossings and returning NaN when it finds none.

**The search horizon is now a flat 30 h (G23, changed 2026-09-02).** It used to be
`24 h + 2 × step`, which — because probes land on the coarse step grid — put the last probe at
24.25 h above 62°, 25 h in the 58–62° band and 27 h below 58°: step-dependent, and *shortest exactly
where the Moon can stay down longest*. The bound is one constant now; the same grid quantization
puts the last probe at 29.75 h, 29 h and 27 h respectively. Measured 2026-09-02 by calling the
entry point at 8 743 times across 2026 (every 3 607 s, deliberately off the probe grid) per
location:

| location | longest reported (rise − from) | NaN rate |
|---|---|---|
| Greenwich 51.48°N (3 h step) | 25.50 h | 0 % |
| Helsinki 60.17°N (1 h step) | **25.79 h** | 0 % |
| Tromsø 69.65°N (15 min step) | **29.73 h** | 45.0 % |

Helsinki is the case the fix bought: 25.79 h of lead exceeds the 25 h the old bound gave that band,
so a real next moonrise could be reported as NaN. Tromsø's 45 % NaN rate is not a defect — moonrises
there are genuinely days apart in winter (measured max interval between successive moonrises
2026–2028: ≈200 h at Tromsø, ≈125 h at Reykjavík, against ≈25.7 h at Greenwich) — but it does mean
callers **must** handle NaN at high latitude.

`mdcLunarDayNumber`'s hourly scan reuses the same altitude machinery, and since 2026-09-02 the same
upper-limb definition (see [moon-days-and-zodiac.md](moon-days-and-zodiac.md)).

## 4. What the times mean physically — and their measured error

**Changed 2026-09-02 (D10).** The event condition is now the almanac convention, quoted from USNO's
own definition page ([aa.usno.navy.mil/faq/RST_defs](https://aa.usno.navy.mil/faq/RST_defs),
fetched 2026-09-02): rise and set are when the body's **apparent upper limb** touches the horizon.
As implemented (`SunLimbHeightAt`, `MoonLimbHeightAt`, [core.cpp](../src/core.cpp)):

- **Sun** — geometric zenith distance of the centre 90.8333°, i.e. the centre 50′ below the horizon
  = 34′ mean horizontal refraction + 16′ mean solar semidiameter.
- **Moon** — the same 34′ refraction plus its own semidiameter `asin(1737.4 km / dist_km)`, which
  varies 14.7′–16.8′ with distance, applied to the **topocentric** altitude (parallax already
  removed). 1737.4 km is the IAU mean lunar radius, also astronomy-engine's
  `MOON_MEAN_RADIUS_KM`.

Before this the engine's event was "geometric altitude of the body's **centre** crosses 0", i.e. it
ignored ~50′ of convention, rose late and set early.

Measured against the checked-in USNO one-day grid, 5 locations × 8 dates in 2024–2027 (the same
rows before and after; "now" re-measured 2026-12-03, with the Illinois refinement of 2026-09-03 —
3.2.0's position corrections moved no rise/set minute):

| event | before (geometric centre) | after (upper limb, 2026-09-02) | now (2026-12-03) |
|---|---|---|---|
| Sun rise | mean **+5.11 min**, worst +16.13 | mean +0.04 min, worst +0.58 | mean **+0.05 min**, worst **+0.49** |
| Sun set | mean **−7.01 min**, worst −17.76 | mean +0.08 min, worst +0.52 | mean **+0.09 min**, worst **+0.53** |
| Moon rise | mean **+5.12 min**, worst +20.87 | mean −0.05 min, worst −0.50 | mean **−0.05 min**, worst **−0.50** |
| Moon set | mean **−7.40 min**, worst −23.05 | mean +0.11 min, worst +0.48 | mean **+0.10 min**, worst **+0.49** |
| presence disagreements with USNO | **3** | **0** | **0** |

Worst case over the whole grid is now **32 seconds** (Tromsø sunset; 35 s when first measured),
including the 70°N rows that previously ran to 23 min — and USNO's own published times are rounded
to the minute, so ±30 s of that residual is the oracle's. A wider USNO sample taken 2026-12-03 and
not committed (1 049 events, 11 places from 54.8°S to 78.2°N, 1850–2090) reads RMS 17 s, worst 38 s
(a moonrise at 78.2°N), with no presence disagreement. The three pinned presence exceptions (Minsk 2026-03-10, Tromsø 2025-08-15 ×2) were
**deleted** from the test suite rather than adjusted: the engine now agrees with USNO on whether
every event in the grid happens at all.

What is left in the budget, all of it inside the measured 32 s today: ≈7 s from the mean-frame
pairing (§1); ≲1 s from the Illinois refinement (was ≤7.5 s from the 15 s bisection); the ≤0.58′ parallax approximation; and the
time scale itself — the ephemeris's ΔT model (Espenak/Meeus) returns 75.05 s for
2026 where the actual TT−UTC is 69.184 s, i.e. **+5.87 s and growing** (+8.41 s by 2030, +15.54 s
by 2040, +23.78 s by 2050, because the model extrapolates a rotation slowdown that stalled after
~2005). That last term is the one that degrades on its own with no code change, and it is the
reason this page's numbers carry a date. The positional side has been measured against JPL
Horizons since 2026-09-03 — including topocentric altitude at 0.45′–1.45′ RMS, worth ≈8–9 s of
event time at mid-latitudes (1.45′ against the vertical rate 15′/min·cos φ ≈ 9–11′/min there;
0.25°/min is the equatorial ceiling, and an earlier revision derived ≈5.8 s from it while
saying "mid-latitude"), comfortably inside the 32 s above. The full picture is in
[accuracy.md](accuracy.md).




