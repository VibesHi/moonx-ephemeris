# Accuracy — measured, current state

> Applies to **both** API surfaces: v1 (`mc*`) and v2 (`mdc*`) compute through the same core
> and series, verified bit-equal where quirk-free (`tests/v2_tests.cpp`) — except for the three
> quantities [§6](#6-where-v1-and-v2-deliberately-differ) lists as deliberate differences, and for
> **phase-event instants**, which agree only within the shared 60 s solver tolerance because the two
> surfaces seed that solver differently. Where a statistic differs by surface this page prints both,
> and §2 says plainly which one currently scores higher.
>
> **Every mean, RMS and range of a time comparison against USNO on this page is labelled RAW or
> ROUNDED** — the two methods defined at the top of §2. Both are legitimate; mixing them unlabelled
> is what the 2026-09-02 audit caught this page doing.

Everything here was **measured on this repo's code** against external truth. The numbers marked
*after* were measured on 2026-09-02 (native clang build, macOS/arm64) on the state committed that
day; the numbers marked *before* are the baseline recorded in the previous revision of this page
and in the 2026-09-01 investigation handoff
([`_analysis/01-handoff-phase-accuracy-fix.md`](../_analysis/01-handoff-phase-accuracy-fix.md)).
The test suite (`tests/`) pins the *after* column: every band in it is a measured value plus a
small margin and may only ever tighten.

## 0. What changed, and when

Until **2026-09-02** the library computed positions from two truncated in-house series (14 of ~60
lunar longitude terms; a 2-term solar centre with no aberration), fed the raw engine time scale
into sidereal time, and defined a rise/set event as the *geometric centre* crossing altitude zero.
All three were wrong by amounts the product could not absorb.

Since 2026-09-02 both position funnels — `MoonPos`/`SunPos`, the library's only astronomy entry
points — call **astronomy-engine v2.1.19** (MIT, Don Cross), vendored verbatim under
[`src/astronomy/`](../src/astronomy/README.md) apart from one recorded patch that removes a
non-atomic global counter (a real data race under v2's thread-safety contract, confirmed by
ThreadSanitizer and now guarded by `tests/run_tsan.sh`). Sidereal time is fed UT, and rise/set uses
USNO's own published upper-limb definition. Nothing else about the algorithms changed: the solvers,
scans and window logic are the same code, now standing on correct positions. The funnels themselves
are described in [moon-position.md](moon-position.md) and [sun-position.md](sun-position.md); the
epoch, the UT bridge and the transform chain in
[time-and-coordinates.md](time-and-coordinates.md).

| headline | before | after |
|---|---|---|
| phase instants minute-exact vs USNO, 2020–2030 | 12.8 % (70/545) | **92.8 %** (506/545) on v2, **94.5 %** (515/545) on v1 — 100 % within ±1 min on both (§2) |
| worst rise/set error vs USNO grid | 23 min (70°N) | **35 s** |
| GMST at J2000 | +64.18 s constant bias | published value **exactly** |
| illuminated fraction vs an independent oracle | max 0.228 pp | **0.00513 pp** |

Cost of the swap, measured: Moon position 0.08 → 0.32 µs/call, Sun 0.05 → 0.28 µs/call; the
heaviest scan in the library (lunar-day counting, ~700 probes) stays ~0.4 ms. The vendored object
code is ~196 KB at `-O2`.

## 1. Positions

| quantity | before | after | oracle |
|---|---|---|---|
| Sun ecliptic λ | −15…+75″ (missing aberration + truncated centre) | worst **1.57″** | USNO 2026 equinox/solstice instants |
| Moon−Sun elongation | ±0.07° | worst **0.00495°** — *oracle-limited* | USNO new-moon instants |
| Moon ecliptic λ | mean −15″, RMS 74″, extremes ±270″ (±4.5′) | **not measured** — see [§7](#7-what-is-not-measured) | before: JPL DE441, 7 309 samples 2024–2029 (handoff §3) |
| Moon distance | ~540 km RMS | **not measured** — see [§7](#7-what-is-not-measured) | before: earlier goldens (handoff §5) |
| GMST | +64.18 s constant (= +0.267° of hour angle on every horizontal position and rise/set scan) | GMST(2000-01-01 12:00:00 UTC) = **67310.548 s**, the published value to the millisecond | published GMST at J2000 |

Two things to read carefully:

- The elongation residual is **the oracle's, not ours**. USNO publishes minute-rounded instants,
  and ±0.5 min is ±0.0042° at the mean elongation rate of 12.19°/day — i.e. 0.00495° is what a
  perfect engine would measure against this oracle.
- The Moon rows are honestly blank. Before the swap they were measured against JPL DE441 in the
  handoff investigation; **after** the swap no equivalent measurement has been made (§7). What the
  two measured rows do give is a bound by subtraction, and only that: elongation is Moon λ minus
  Sun λ, so at the sampled new-moon instants |Δλ_Moon| ≤ 0.00495° + 1.57″ ≈ 19″, most of which is
  the oracle's rounding. That bound says nothing about the Moon's **latitude** or **distance**, and
  nothing about instants away from new moon.

`mdcGmst` remains **mean** sidereal time by owner decision (2026-09-02); see the frame note in
§5.2.

## 2. Phase instants (`mcEnumeratePhases`/`mcNextPhase`, `mdcNextPhaseAfter`/`mdcPhasesInRange`)

**Two statistics, and every number below says which.** They differ because the oracle publishes
rounded minutes:

- **RAW** — engine instant minus USNO's published instant. USNO publishes minute-rounded times, so
  ±0.5 min of any RAW spread is the oracle's own quantisation, not our error.
- **ROUNDED** — engine instant rounded to the nearest minute in absolute UT, minus the same
  published instant. This is the "does a reader see the same printed minute?" statistic, and it is
  what the minute-exact percentages count.

Vs **USNO, 545 phases 2020–2030**, re-measured 2026-09-02 on both surfaces:

| metric | before | after, v2 (`mdc*`) | after, v1 (`mc*`) |
|---|---|---|---|
| mean (engine − USNO), **RAW** | +1.640 min (late) | **+0.0793 min** | **+0.0580 min** |
| RMS, **RAW** | 3.008 min | **0.2987 min** | **0.2925 min** |
| range, **RAW** | −5 … +7 min | **−0.58 … +0.64 min** | **−0.56 … +0.61 min** |
| mean, **ROUNDED** | — | **+0.0642 min** | **+0.0440 min** |
| RMS, **ROUNDED** | — | **0.2675 min** | **0.2346 min** |
| range, **ROUNDED** | — | **−1.00 … +1.00 min** (100 % of events) | **−1.00 … +1.00 min** |
| minute-exact (a **ROUNDED** statistic by definition) | 12.8 % (70/545) | **92.8 %** (506/545) | **94.5 %** (515/545) |
| beyond ±5 min | 59/545 | **0/545** | **0/545** |

(The *before* column is carried over from the previous revision of this page, which did not record
which method it used; at ±3 min the RAW/ROUNDED difference is smaller than the numbers themselves.)

**Say it plainly: v1 currently scores *higher* than v2 on minute-exactness — 94.5 % against
92.8 %.** Same core, same positions, same expressions; the two differ only in how they seed the
phase solver (v1 walks a cursor from its mean-grid seed, v2 seeds two quarter slots before `from`
and refines statelessly). The gap is nine events, and it is a fraction of the oracle's own ±0.5 min
rounding. Nothing on this page should be read as "v2 is more accurate than v1 on phase instants";
they are the same measurement inside the oracle's noise.

Per kind, after, on v2 (mean, minutes) — **RAW**: new +0.0919, first quarter +0.0995, full +0.0512,
last quarter +0.0744; **ROUNDED**: new +0.0441, first quarter +0.1168, full +0.0588, last quarter
+0.0368. The old bias was both larger and kind-dependent, which is exactly what a truncated lunar
series produces.

Outside the tuned decade the result holds. **RAW**, per surface (the *before* figures for these two
sets are 12.0 % and 12.8 % minute-exact respectively):

| set | v2 (`mdc*`) | v1 (`mc*`) |
|---|---|---|
| 1997, n = 50 | mean −0.0808 min, RMS 0.3204, **90.0 %** minute-exact | mean −0.1082 min, RMS 0.3426, **84.0 %** |
| all 595 goldens (1997 + 2020–2030) | mean +0.0658 min, RMS 0.3006, **92.6 %** minute-exact | mean +0.0441 min, RMS 0.2970, **93.6 %** |

Acceptance criterion 1 of [`_analysis/02-fix-plan.md`](../_analysis/02-fix-plan.md) §4.1 (≥90 %
exact, worst ≤±1 min, |bias| ≤0.2 min) is **met on both surfaces**, and by either method: the
largest bias anywhere in the tables above is +0.0793 min (v2, RAW).

Two enumerator defects that used to corrupt this surface independently of accuracy were fixed the
same day: the `n == 4` seed skip that silently dropped up to three events (D7 — 69 starts in
2020–2030 fell in the bad window, 23 of them skipped), and `Complete` returning an unwritten
`when`/`kind` (D8). Both are now pinned by truth assertions rather than characterization tests.

## 3. Rise/set

Vs USNO one-day data, 5 locations (51°N…70°N, equator, 34°S) × 8 dates 2024–2027, minutes, **RAW**
(every per-event worst below is a fraction of a minute, which a rounded comparison cannot produce):

| event | before mean | before worst | after mean | after worst |
|---|---|---|---|---|
| Sun rise | +5.11 | +16.13 | **+0.04** | **+0.58** |
| Sun set | −7.01 | −17.76 | **+0.08** | **+0.52** |
| Moon rise | +5.12 | +20.87 | **−0.05** | **−0.50** |
| Moon set | −7.40 | −23.05 | **+0.11** | **+0.48** |
| presence disagreements with USNO | 3 | | **0** | |

Worst case overall, including the 70°N rows that used to run to 23 min: **35 s** — that is the
+0.58 min sun-rise row of this table, a different quantity from the 35.29 s most-recent-new-moon
figure in §4, which happens to land on the same round number. Acceptance criterion 3 (§4.3: within
±2 min at mid-latitudes) is met with about 4× margin.

The old error decomposed exactly as the pre-fix audit predicted, and the fixes landed in that
order. Correcting the sidereal-time feed alone (D5) made the error **symmetric** — sun
+6.14/−5.99, moon +6.23/−6.37 min — proving the old rise-late/set-early asymmetry *was* the 64 s
bias; what remained was purely the missing 50′ convention, which the next commit removed.

The convention now implemented is USNO's own published definition
(`aa.usno.navy.mil/faq/RST_defs`, fetched 2026-09-02): the event is the **apparent upper limb**
touching the horizon.

- Sun: geometric centre at −50′ = 34′ mean horizontal refraction + 16′ mean solar semidiameter.
- Moon: topocentric centre at −(34′ + asin(1737.4 km / distance)) — its semidiameter varies
  14.7′–16.8′ with distance, and 1737.4 km is the IAU mean lunar radius (also the engine's
  `MOON_MEAN_RADIUS_KM`).

The same definition is used by the lunar-day counters, because "a moonrise" must mean one thing
everywhere in the library. Scan structure and the window rules: [rise-set.md](rise-set.md).

Two further breaking changes on this surface, both 2026-09-02:

- The day window is now the **local civil day** containing the queried time. It used to be
  anchored on local *noon* (the engine's `t = 0` is 2000-01-01T11:58:56Z), so any query between
  local 00:00 and 11:59 returned the **previous** day's events — an app asking for "today" at
  9 a.m. showed yesterday's sunrise (D4). v2 was always immune; it takes explicit windows.
- v1's rise/set getters now return `InvalidDate` without `mcSetTime` instead of silently scanning
  the day window around the zero-initialized epoch and reporting `Success` (audit G52).

The "next moonrise" horizon is a flat **30 h** in both surfaces. It used to be 24 h plus two
latitude-dependent steps — 24.25 h above 62°, 27 h at mid-latitude — i.e. shortest exactly where
the Moon can stay below the horizon longest (G23).

## 4. Derived quantities

| quantity | before | after |
|---|---|---|
| illuminated fraction (v2/core) | `sin²(e/2)` on the ecliptic-**longitude** difference: max **0.228 pp** deviation from an independent oracle, and it reported a full moon as exactly 1.000 where the truth is ~0.9981 | true phase angle *i*: `(1 + cos i)/2` with `tan i = R sin ψ / (D − R cos ψ)`. Max deviation **0.00513 pp**, mean 0.00317 pp |
| earthshine (`mdcEarthshine`) | `cos²(e/2)`, up to **0.232 pp** off | `(1 − cos i)/2`. `earthshine + illuminated == 1.0` **exactly**, verified at bit level |
| age (`mdcMoonAge`, split out of `mdcPhaseInfo` 2026-09-03) | `phaseFraction × 29.53` mean days — a rescaled elongation, diverging from elapsed time by up to **18.46 h** within a single lunation, and by **22.64 h** when the divergence is sampled hourly across 2020–2030 (the two scopes are different measurements — §6) | elapsed time since the **actual** new moon (USNO's own definition). Carries the new-moon solver's accuracy: worst **35.29 s** vs USNO, of which ±30 s is USNO's rounding |
| phase fraction | elongation / 360° | unchanged — exact by definition; carries only the position residual |
| most-recent new moon (`mcGetNewMoon`, `mdcMostRecentNewMoon`) | exited on **step size** (<60 s), stopping systematically ~50 s short of its own root (D14); worst disagreement with the enumerator ~90 s | exits on the **residual** (elongation < 0.1″) and is bounded: worst disagreement with the enumerator **8.7 s** over 37 new moons, worst deviation from USNO **35.29 s** — measured over 2020–2030 at four probe offsets (+1 h, +2 d, +14 d, +28 d), 544 probes |
| lunar day number (`mcGetRiseCount`, `mdcLunarDayNumber`) | boundary events carried ±3–7 min of error | boundaries are now new-moon-class (≤35.29 s) or moonrise-class (≤0.58 min); the day *number* is wrong only within those seconds around a boundary. Still an hourly probe scan |
| lunar-day boundary (`mcGetNextMoonDayStart`, `mdcNextLunarDayStart`) | inherited new-moon (±4 min-class) or moonrise (+5 min bias) error | inherits the two rows above. Still NaN when no moonrise falls in the 30 h horizon (polar day/night). v1's copy also **hung** on valid input near the top of the supported domain until the post-audit fix — §5.4 |
| zodiac ingress (`mcGetNextMoonZodiacLon`, `mdcNextZodiacIngress`) | series error at lunar rates: ±minutes, worst ~±9 min, plus the solver tolerance | the series error is gone; what remains is dominated by the **≤60 s** bisection bracket (read from `core.cpp`). The returned longitude is exact by construction. Not separately measured against an external oracle |
| bright-limb angle | v1's `posAngle` is quadrant-ambiguous with an unidentified formula (D9) | **unchanged in v1** — still not trustworthy. v2's `mdcMoonBrightLimbAngle` is the corrected replacement: full-quadrant `atan2`, zenith-referenced, documented convention |
| planetshine (v1 `mcGetRelativePlanetshine`) | display heuristic `luminance^1.25` **plus** stale-cache defect D3 — it returned the value computed at the first time ever queried on an object, for that object's whole life | the heuristic is unchanged and still has no astronomical referent; D3 is fixed, so it now tracks `mcSetTime`. The physical quantity is v2's `mdcEarthshine` |

Formulas and call contracts for this table: [phases-and-new-moon.md](phases-and-new-moon.md),
[moon-days-and-zodiac.md](moon-days-and-zodiac.md), [api-v2.md](api-v2.md), [api.md](api.md).

The illuminated-fraction and earthshine figures are agreement with the vendored engine's
independent, NOVAS-derived `Astronomy_Illumination` over 3 946 samples — an oracle that shares no
code with our formula. 0.00513 pp is the formula-vs-oracle agreement floor itself, not a residual
we could reduce.

**Two claims on this page were previously false and are corrected here:**

1. The old "illuminated fraction is good: ~0.03 pp" line was a statement about *position* error
   only. It said nothing about the formula, and the formula was measured up to **0.213 pp** away
   from the standard phase-angle relation. Both the position and the formula are now right, and
   the honest number is 0.00513 pp against an independent oracle.
2. The old "age differs from time since the actual new moon by up to ~±14 h (by design)" line
   understated the divergence, and the design changed: v2's `ageDays` *is* the elapsed time now.
   State the divergence with its scope, because three different ones are in circulation and they
   are not interchangeable: **18.46 h** across a single lunation, **22.50 h** sampled hourly through
   2026, **22.64 h** sampled hourly across 2020–2030. "22.63 h across a lunation", which earlier
   revisions of this page printed, mixes a multi-year magnitude with a one-lunation scope.

**Cost, and why the API is shaped the way it is**: because the age is a real age, obtaining it
means searching for the preceding new moon — measured 13.6 µs against 0.71 µs for the two
instantaneous scalars. It is therefore its own entry point, `mdcMoonAge`, so that callers wanting
only phase and illumination are not charged ~19× for a number they did not ask for (design note
[_analysis/08](../_analysis/08-v2-phase-scalars-split.md), implemented 2026-09-03). v1's
`mcGetPhaseInformation` is unchanged and keeps its mean-age multiply.

## 5. Residual error sources, largest first

Everything below is what remains *after* the 2026-09-02 fixes. Each is measured, accepted and
documented rather than silently carried.

### 5.1 The ΔT model — the dominant long-term term

The vendored ephemeris applies the **Espenak/Meeus** ΔT model internally. That model extrapolates
a rotation slowdown that stalled after about 2005, so it now runs high against reality, and the
gap grows:

| year (sampled at (year − 2000) × 365.25 days from the epoch) | model ΔT, measured from the vendored engine | model − 69.184 s (TT−UTC in force today) |
|---|---|---|
| 2000 | 63.85 s | −5.34 s |
| 2010 | 66.68 s | −2.50 s |
| 2017 | 69.99 s | +0.81 s |
| 2020 | 71.58 s | +2.39 s |
| 2026 | 75.05 s | **+5.87 s** |
| 2030 | 77.59 s | +8.41 s |
| 2040 | 84.72 s | +15.54 s |
| 2050 | 92.97 s | +23.78 s |

Two decimals, because the third and fourth digits move with the sampling instant and earlier
revisions of this page printed them from different samplings; the row above states the one used.
The model tracked reality when it was fitted — 63.85 s in 2000 against the 64.184 s then in force —
and has run high since the mid-2000s, crossing today's TT−UTC in the mid-2010s. The right-hand
column holds today's leap-second count constant; true ΔT is TT − UT1, so it also carries
|DUT1| ≤ 0.9 s of definitional slack.

Measured consequence, not derived: replacing the model with a constant 69.184 s moves the computed
new-moon instants of a year by

| year | mean shift | worst |
|---|---|---|
| 2026 | −6.17 s | −6.45 s |
| 2030 | −8.73 s | −9.06 s |
| 2040 | −15.91 s | −16.25 s |
| 2050 | −24.77 s | −25.68 s |

Six seconds sits comfortably inside the ±1 min agreement §2 reports, so this is **not** a present
defect. It is the one error term in this library that gets worse with nothing but the passage of
time, and by the 2040s it is the largest one. Fixing it means upgrading the ΔT model at the next
release, not changing anything here.

Related and deliberate: the engine time → UT bridge is `ut = (t − 64)/86400`, settled by
measurement over 545 phases (0 s → 2.4 % exact; **64 s → 92.8 %**; 64.184 s →
92.5 %; 69.184 s, pre-applying today's ΔT → 85.9 %). **ΔT must not be pre-applied** — the engine
applies it internally, and doing it twice measurably makes the result worse. Read that row as a
comparison *between bridge offsets*: the sweep that produced it did not record which surface it
enumerated on, and the two surfaces do not score identically (§2).

### 5.2 The frame pairing — arcseconds on equatorial outputs

The ephemeris returns true-equinox-of-date positions; our `e2q` uses **mean** obliquity and
`mdcGmst` is **mean** sidereal time. Measured against the vendored engine's own rigorous chain over
1 068 samples (2026, latitudes 0/45/53.9/66.5):

| pairing residual | measured |
|---|---|
| right ascension α | 2.54″ |
| declination δ | 8.88″ (= the nutation-in-obliquity term, since `e2q` uses mean obliquity) |
| geometric altitude | 42.5″ (0.71′) ≈ 7 s of rise/set time |
| our GMST − its GAST | 0.65 s (= the equation of the equinoxes, i.e. exactly the mean-vs-apparent difference that *should* remain) |

The decision to keep this pairing was made **by that measurement**, not by preference: the same
probe showed the altitude error collapsing from 983.97″ (16.4′) to 42.48″ when the sidereal feed
was fixed, which is small enough that upgrading the chain to true obliquity + GAST is not
justified. Read the honesty per output: **ecliptic** positions are arcsecond-class; **equatorial
and horizontal** outputs carry up to ~9″ of pure frame difference on top of whatever position
error exists.

### 5.3 Topocentric approximations

Measured against the same rigorous chain (which uses a flattened Earth):

- Moon parallax is applied to **altitude only**, on a **spherical** Earth. Error ≤ **0.58′** above
  the horizon, i.e. ≤ ~4 s of rise/set time — against a rigorous parallax that itself reaches
  **60.7′** (matching USNO's published 54′–61′ range). The approximation removes ~99 % of a very
  large effect.
- The topocentric **azimuth** shift is not applied at all: ≤ **0.21′** on-sky.
- Both bounds were re-measured 2026-09-03 on a dense grid — 98 910 samples, 35 latitudes from
  −85° to +85° every 5°, a full year at 3.1 h — against the oracle's rigorous topocentric chain:
  worst 0.5720′ above the horizon (0.7576′ including below-horizon geometry) and 0.2059′ on-sky.
  The figures previously carried here (0.54′ / 0.20′) came from a four-latitude sample and were
  maxima of that sample, not bounds — a post-review correction.
- **Solar parallax (8.8″) is not applied at all.**
- The Earth radius used is 6378.0 km where the engine's own constant is 6378.1366 km.

All four are accepted-and-documented limitations, not oversights.

### 5.4 Solver and scan tolerances

Read from [`src/core.cpp`](../src/core.cpp); v1 keeps its own copies, and the last row is exactly
where they were *not* in step until the post-sweep audit:

| solver | stopping rule | resulting tolerance |
|---|---|---|
| rise/set bisection | bracket narrowed to 15 s, midpoint returned | ≤ 7.5 s |
| zodiac ingress bisection | bracket narrowed to 60 s, endpoint returned | ≤ 60 s |
| phase Newton refinement | step below 60 s | `phase_solver_converges_on_engine_elongation` pins the converged elongation within 0.01° of the target |
| most-recent new moon | residual elongation below 0.1″, capped at 60 iterations | measured 8.7 s worst disagreement with the enumerator (§4) |
| v1 `GetNextMoonDayStart`'s new-moon probe | probes forward one synodic month at a time until the result lands at/after `dateFrom`, **checking `SetTime`'s status**, capped at 8 passes | at most three passes are ever needed (the step is shorter than the longest real synodic month, 29.83 d), so the cap is a backstop |

Every one of these loops is **bounded now** — but read that in the right tense. The claim as it was
written before the post-refactor audit was **false**: v1's `mcGetNextMoonDayStart` probed forward a
synodic month at a time and ignored `SetTime`'s status, so near the top of the supported domain the
probe is rejected, the object keeps its old time, its cached new moon never changes, and the loop
**spun forever on valid input**. The audit found it after the coverage sweep; the fix bounds the
loop and checks the status, and `api_next_moon_day_start_terminates_at_the_domain_edge` is the
regression test that keeps it terminating. Earlier than that, before 2026-09-02, three of the
solvers above were unbounded, and `MostRecentNewMoon` could not converge at all for `t` ≳ 6e17 s,
where its own correction step fell below one ulp (audit G53).

### 5.5 The oracle's own rounding

USNO publishes phase and rise/set times **rounded to the minute**, so ±30 s of every comparison
above is the oracle, not the library. At the 12.19°/day mean elongation rate that is ±0.0042° —
which is most of the 0.00495° elongation residual in §1. Where a measured number is
oracle-limited, this page says so.

## 6. Where v1 and v2 deliberately differ

v1 and v2 share one core and are verified bit-equal on positions and every derived quantity except
these three — and except phase-event instants, which are not a deliberate difference at all (see
the note under the table). The differences below are deliberate: v1's own documented contract *defines* those
formulas, v1 is deprecated and removed at 3.0.0, and changing a documented formula under existing
embedders buys nothing.

| quantity | v1 (`mc*`, deprecated) | v2 (`mdc*`) |
|---|---|---|
| illuminated fraction / luminance | `sin²(e/2)` — its documented formula, kept | true phase angle, `(1 + cos i)/2` |
| age | `phaseFraction × 29.53` mean days — its documented formula, kept | elapsed time since the actual new moon. Measured divergence between the two, by scope: **18.46 h** across a single lunation, **22.50 h** sampled hourly through 2026, **22.64 h** sampled hourly across 2020–2030 |
| bright-limb angle | `posAngle` out of `mcGetMoonHorizontalPosition`, defect D9, still pinned | `mdcMoonBrightLimbAngle`, the corrected replacement — a separate entry point, not a renamed one |

`tests/v2_tests.cpp`'s `v2_positions_bit_equal_v1` asserts the first two as **deliberate
differences** (`age1 != age2`, luminance within 0.003) rather than equalities, so nobody can
quietly re-converge them. The third is not an equivalence at all: v1's `posAngle` has no v2
counterpart, and `mdcMoonBrightLimbAngle` is checked on its own terms
(`v2_bright_limb_angle_vector_crosscheck`, `v2_bright_limb_angle_geometry_sanity`).

One difference is **not** deliberate and is not a quality gap either: **phase-event instants**. The
two surfaces seed the same solver differently, so they agree only within its 60 s tolerance rather
than bit-for-bit — and on the USNO goldens v1 lands on the published minute slightly more often than
v2 (94.5 % against 92.8 %, §2). Neither surface is the more accurate one; the difference is inside
the oracle's own ±0.5 min rounding.

## 7. What is *not* measured

Against **USNO** (checked-in goldens, `tests/goldens/`): phase instants, rise/set times and
presence, and the Sun/elongation spot checks in §1. Those are the numbers on this page.

Against **JPL Horizons**: **nothing, yet.** Acceptance criterion 2 of
[`_analysis/02-fix-plan.md`](../_analysis/02-fix-plan.md) §4.2 is "measure at the swap and record",
and that measurement is **outstanding** — the queries are blocked by TLS egress in the environment
this phase ran in. The fetch rig is built and needs a run with sandboxing disabled. Until it
happens, this page states no post-swap figure for Moon ecliptic longitude, latitude or distance.
Do not infer one from the before column, and do not substitute upstream's own accuracy claims:
this repo has not reproduced them.

Also unmeasured, and listed here so nobody mistakes silence for a result: post-swap horizontal
(alt/az) error against an external oracle — §5.2's arcseconds are a *frame* difference measured
against the vendored engine's internal chain, not an error against truth.

## 8. Supported time domain

Since 2026-09-02 the library declares and enforces a validity range: **years ≈ −1999…+3000**,
implemented as −40…+10 Julian centuries from the epoch (`TimeSupported` in
[`src/math/utils.h`](../src/math/utils.h)). The bound is sourced, not invented: it is the published
coverage of the Espenak/Meeus ΔT model the ephemeris uses ("Five Millennium Canon of Solar
Eclipses"). Outside it the model extrapolates and no accuracy statement on this page holds.

Outside the domain — and for **non-finite** input — every entry point returns `ArgumentRange` (5).
Both rules are the same test, because NaN and ±inf fail the comparison by construction. This is a
breaking change: non-finite input used to be **accepted** with `Success` (every comparison with NaN
is false, so it slipped past the range checks), and after the position swap it stopped even
producing NaN and started returning plausible-looking zeros — strictly worse.

The ephemeris will **not** self-report its limits — verified: it returns success with plausible
values from year −3000 to +10000, and finite garbage at `t = 1e30` — so the check has to be ours.
The wide range consumers actually rely on is preserved (1600 and 2500 verified working).

## 9. What went unnoticed, and why

Worth keeping as a lesson: illumination percentages looked right — they were wrong by at most
0.228 pp, which nothing displays — while every *clock time* was minutes off. That asymmetry let the
truncated series survive from the code's writing until 2026-09-01, when the product-facing symptom
(phase minutes disagreeing with published almanacs) finally triggered the investigation. The
formula error underneath the illumination number, 0.213 pp, was invisible for the same reason: no
one compares a percentage to an almanac.

## 10. Reproduction

- **Suite state** (2026-09-02, after the coverage sweep and the audit follow-up): **104 test cases,
  10 578 assertions, 0 failures** — the sweep added 15 cases and the audit follow-up one regression
  test. Coverage of `src/` measured after the sweep: `core.cpp` 97.90 % regions / 100.00 % functions
  / 98.88 % lines, `mdc.cpp` 100 % on all four measures, `math/transform.cpp` 100 % — **every
  function in `src/` is executed**. Details in [`tests/README.md`](../tests/README.md).
- **Phases and rise/set**: run `tests/run_tests.sh`. It measures against the checked-in USNO
  goldens and prints the current statistics (`phase_current_accuracy_documented` WARNs mean, RMS
  and the beyond-5-min count). That test measures **RAW** error through v1's `mcEnumeratePhases`
  and reads mean +0.0580 min / RMS 0.2925 min; the same RAW comparison on the v2 surface is
  +0.0793 / 0.2987 (§2). The **ROUNDED** pairs — +0.0440 / 0.2346 on v1 and +0.0642 / 0.2675 on v2
  — are a different statistic, not the same one re-run: earlier revisions of this page quoted the
  v2 ROUNDED pair where the sentence said raw.
- **Regenerating the goldens**: `tests/gen_usno_goldens.py` fetches
  `aa.usno.navy.mil/api/moon/phases/year` and `aa.usno.navy.mil/api/rstt/oneday` (tz=0) for the
  years, locations and dates listed at the top of that script. Keep the generated headers checked
  in; the cache is disposable.
- **ΔT model (§5.1)**: compile `src/astronomy/astronomy.c` standalone, take the sample instant as
  `(year − 2000) × 365.25` days from the epoch — the sampling §5.1's table states — and read
  `(t.tt − t.ut) × 86400`. Sampling at Jan 1 12:00 UT instead moves the third and fourth digits,
  which is how this page once carried inconsistent ones. For the shift table,
  install a constant ΔT with `Astronomy_SetDeltaTFunction` and diff the `Astronomy_SearchMoonPhase(0.0, …)`
  results year by year.
- **Frame pairing (§5.2) and topocentric approximations (§5.3)**: compile the vendored engine as an
  independent oracle and compare our `e2q`/`q2h`/`GlobalStellarTime` chain against
  `Astronomy_Equator`/`Astronomy_Horizon`/`Astronomy_SiderealTime`. The probe recipes are in the
  appendix of [`_analysis/07-calculation-audit.md`](../_analysis/07-calculation-audit.md).
- **Illumination (§4)**: compare `mdcPhaseInfo`'s illuminated fraction against
  `Astronomy_Illumination` from the same vendored source — no shared code between the two.
- **Positions vs JPL Horizons (§7)**: queries per handoff §8; the run needs network egress this
  sandbox denies.
