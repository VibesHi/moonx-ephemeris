# Phase quantities, phase-event enumeration, and the new-moon solver

All phase *timing* reduces to one scalar: **elongation** e = λ_moon − λ_sun (mod 2π), computed in
`ElongationAt` ([core.cpp](../src/core.cpp)). e = 0 new moon, 90° first quarter, 180° full, 270° last quarter.
That core is unchanged by the 2026-09-02 accuracy phase — but every number it produces moved, because
both position series were replaced (see [moon-position.md](moon-position.md),
[sun-position.md](sun-position.md)). Measured at USNO's own new moons, the Moon–Sun elongation error
went from ±0.07° to a worst of **0.00492°** (0.00495° before 3.2.0), which is oracle-limited: USNO publishes minute-rounded
instants and ±0.5 min is ±0.0042° at 12.19°/day.

## 1. Instantaneous quantities

The two surfaces **deliberately differ here**. v1's contract *defines* its formulas ("luminance =
sin²(e/2)", "age = phase × 29.53 mean days"), so v1 kept them until it was removed at 3.0.0; v2 uses
the real geometry.

| API | formula | notes |
|---|---|---|
| `mdcElongation` | e = norm(λm − λs, 2π) | longitude-only elongation |
| `mdcElongationPrecise` | acos(cos β · cos(λm−λs)), folded to 2π−e when e > π | great-circle Moon–Sun separation |
| `mdcPhaseInfo` | phaseFraction = e/2π; **illuminatedFraction = (1 + cos i)/2** | `i` is the true phase angle; ONE ephemeris evaluation, no search |
| `mdcMoonAge` | **ageDays = t − (actual preceding new moon)** | a bounded SEARCH, ~6× dearer than the scalars above — its own entry point so callers pay only when they want it |
| `mdcEarthshine` | (1 − cos i)/2 | the illuminated fraction of Earth's disc seen from the Moon — the physical driver of earthshine, and the exact complement of `illuminatedFraction` |

The deprecated `mc*` surface published four of these with different formulas — `age = phase·29.53`,
`luminance = sin²(e/2)`, and a "planetshine" display curve `|sin(e/2)|^2.5` that *increased* with
the Moon's own illumination rather than the Earth's. It was removed on 2026-09-03; only the forms
above remain.

**What changed, measured.** Against an independent computation of the same quantity
(astronomy-engine's `Astronomy_Illumination`), the illuminated fraction's worst deviation dropped
from **0.228 pp** to **0.00513 pp** with the fix. Against **JPL Horizons** it is RMS **0.0017 pp**,
worst **0.0031 pp** over 1700–2300 ([accuracy.md](accuracy.md) §4). The longitude-only sin²(e/2) ignored the Moon's ecliptic latitude and
the Sun's finite distance, and reported a full moon as exactly 1.000 where the truth is ≈0.9981.
`ageDays` was a rescaled elongation, which diverges from *elapsed time since the new moon* by up to
**18.46 h** across a single lunation — **22.64 h** when the divergence is sampled hourly across
2020–2030 — because the Moon's angular rate varies about 22 %; it is now the age
USNO's own definition describes, "the time counted from New Moon".

> **Cost**: the age is a real elapsed time, so computing it means running the bounded new-moon
> solver of §3. That is why it is `mdcMoonAge`, a separate entry point, and not a field of
> `mdcPhaseInfo` — which stays one ephemeris evaluation for callers who only want the position in
> the cycle and the illuminated fraction (design note `_analysis/08`).

## 2. Phase-event enumeration — `mdcPhasesInRange` / `mdcNextPhaseAfter`

`mdcPhasesInRange(t0, t1, out, capacity, &count)` fills the caller's buffer with the quarter-phase
events in the range; `mdcNextPhaseAfter(from, &when, &kind)` returns the single next one. Both are
stateless — there is nothing to configure first. (The removed v1 surface did this with a stored
range and a cursor, `EnumeratePhases` + `NextPhase`, whose two indistinguishable `Complete` statuses
were defect D8.)

**Input contract (new 2026-09-02, D16/G47).** Both endpoints must be finite and inside the supported
time domain — years ≈ −1999…+3000, the published coverage of the ΔT model the ephemeris uses;
anything else returns `ArgumentRange` (5). `end ≤ start` returns `InvalidDate` (3). Before this, NaN
endpoints passed every comparison and produced a cursor whose range check never terminated.

1. **Seeding** (first call): the mean-cycle grid is anchored at `FirstNewMoon = 454416`
   engine-seconds (= 2000-01-06 18:12:32 UTC under the consumer epoch; the actual new moon was
   18:14 UT) with `SynodicMonth = 29.53058812 d`. It computes m = (start − FirstNewMoon)/SM, derives
   a quarter index `n = abs(lround(4m) % 8) % 4`, and seeds cursor time and kind from it.

   **The seed skip (D7) is fixed — 2026-09-02.** The fold used to be conditional (`if (n > 4)
   n %= 4`), leaving `n == 4` unfolded; that case seeded the cursor at `(floor(m) + 0.75)·SM` —
   three quarters of a month **past** the requested start whenever the new moon sat at or after its
   mean-grid slot — so the first reported event was the *following last quarter* and up to three
   events (~22 days) were silently skipped. It hit starts within ±SM/8 ≈ ±3.69 days of a new moon
   whose lunation number was odd: over 2020–2030, **69 starts fell in that window and 23 skipped**
   (the other 46 were rescued by the catch-up recursion). The fold is unconditional now, which
   changes exactly the `n == 4` case and makes the seed land at or before `start` in every case.

   **The invariant this buys, stated once**: *the first reported event is always the next one* — from
   any start, `NextPhase` returns the engine's own next quarter-phase event. Pinned by
   `phase_first_event_is_always_the_next_one` (400+ starts at four offsets before every third event)
   and, for v2, `v2_next_phase_has_no_seed_skip`.
2. **Stepping** (subsequent calls): cursor += SM/4, kind = (kind+1) % 4.
3. **Refinement**: Newton iteration on the engine's elongation with the *mean* rate as slope:
   `correction = (kind·90° − e)/360° · SM`, wrapped up by +SM if < −SM/2, up to 10 iterations, stop
   when |correction| < 60 s. Re-measured on the current series (2026-09-02, all 545 events of
   2020–2030, each root re-refined independently to 1 ms): the reported instants land within
   **8.67 s** of the engine's own elongation root, mean **1.67 s**, and within 0.0015° (5.2″) of the
   target elongation. That is a seventh of the ±1 min band the instants are measured to, so **the
   error in the published instants is the position series, not this solver** — but it is not zero,
   and it is the reason `mdcPhasesInRange` continues from `when + 60`.
4. **Reporting**: events before `start` are skipped (recursion); events after `end` return
   `Complete`. **The D8 ambiguity is fixed — 2026-09-02**: there used to be an early
   `if (phase.current > phase.end) return Complete;` that returned with `when`/`kind` **unwritten**,
   while the post-refinement check returned a *valid event past `end`* — and callers could not tell
   the two apart. The early exit is gone, so **every `Complete` now carries a converged,
   range-checkable event**, the documented caller idiom (range-check `when`) always works, and once
   `Complete` the enumerator stays `Complete`. The cost is one extra refinement per enumeration.

Kinds: 0 = new, 1 = first quarter, 2 = full, 3 = last quarter, cycling in order (re-measured
2026-09-02 across the 545 events of 2020–2030: zero kind-cycle breaks, spacing 6.59–8.23 d).

v2 has no cursor to skip: `mdcNextPhaseAfter` (`NextPhaseAfter`, [core.cpp](../src/core.cpp)) is stateless — it
seeds two mean-grid quarter slots *before* `from`, refines each in turn and returns the first
converged event after `from`, under a 16-iteration guard that exists only so a pathological input
cannot spin. `mdcPhasesInRange` fills a caller-sized array and, when it returns `*count == capacity`,
is continued from `out[*count-1].when + 60` (past the 60 s solver tolerance).

**Measured accuracy vs USNO** (this repo, 2026-09-02), before and after the position swap. The
"after" figures are the **v2** surface's, and two comparison methods run through them — label them
wherever they are quoted, because mixing them silently is what the post-refactor audit found in
these docs. **RAW** = engine instant − USNO's published instant; USNO publishes rounded minutes, so
±0.5 min of any RAW spread is the oracle's own quantisation. **ROUNDED** = engine instant rounded to
the nearest minute in absolute UT − the same published instant, which is what the minute-exact
percentages count. The **"before" column predates that split** and its method was never recorded, so
it is quoted as it was measured and is not comparable term-by-term with either column beside it —
only the collapse from 12.8 % to 92.8 % minute-exact is.

| set | before | after (v2) |
|---|---|---|
| 2020–2030, n = 545 | mean +1.640 min, RMS 3.008, range −5…+7, **12.8 % minute-exact** | **92.8 % (506/545) minute-exact**, **100 % within ±1 min**; RAW mean **+0.0793 min**, RMS **0.2987**, range −0.58…+0.64; ROUNDED mean **+0.0642**, RMS **0.2675**, range −1.00…+1.00 |
| 1997, n = 50 | 12.0 % exact | **90.0 % exact**, RAW mean **−0.0808 min**, RMS 0.3204 |
| full goldens, n = 595 | 12.8 % exact | **92.6 % exact**, RAW mean **+0.0658**, RMS 0.3006 |

Per kind after (2020–2030, ROUNDED): new +0.044, first quarter +0.117, full +0.059, last quarter
+0.037 min.

Re-measured 2026-10-20 with 3.2.0's DE441 corrections of the Sun and Moon (v2, same method):

| set | minute-exact | RAW mean / RMS | ROUNDED mean / RMS |
|---|---|---|---|
| 2020–2030 | 93.0 % (507/545) | +0.0749 / 0.2975 min, range −0.58…+0.63 | +0.0624 / 0.2641 |
| 1997 | 90.0 % | −0.0800 / 0.3201 min | |
| full goldens | 92.8 % (552/595) | +0.0619 / 0.2995 min | |

Per kind (ROUNDED, 2020–2030): +0.044, +0.117, +0.059, +0.029 min.

**Historical: the removed v1 enumerator scored higher.** On the same 2020–2030 goldens it was **94.5 %**
minute-exact against v2's 92.8 % (v1 RAW mean +0.0580, RMS 0.2925, range −0.56…+0.61; v1 ROUNDED
mean +0.0440, RMS 0.2346). Same core, same positions — the two differ only in solver seeding, and
the gap is a fraction of the oracle's own rounding, so neither surface is the more accurate one on
phase instants. See [accuracy.md](accuracy.md).

## 3. Most-recent new moon — `mdcMostRecentNewMoon`

Index, then refine ([core.cpp](../src/core.cpp), `MostRecentNewMoon`): `floor()` on the engine's
mean-lunation grid names the lunation at/before `t` (the grid anchor is Meeus ch. 49's 2000-01-06
new moon in engine seconds), then a full-step Newton on the elongation converges to the true event.
True events sit within ~0.74 d of the grid (measured; Meeus bounds the correction terms at ~0.6 d),
so at most one neighbouring lunation needs checking on either side, inside a 1.5 d guard.

**Solver history, exit criterion unchanged since 2026-09-02.** The original loop exited on **step
size** (< 60 s), which left it ~50 s short of its own root, with **no iteration cap** (D14/G27 +
G53). The 2026-09-02 fix made it exit on the **residual** — the elongation folded to ±180° and
driven under 0.1″ — bounded at 60 iterations, but kept v1's damped backward walk (each step removed
only 100/180 of the remaining elongation: ~20 evaluations per call). On 2026-09-03 the walk was
replaced by grid seeding (_analysis/12): **6.5 evaluations**, same exit, same root — the A/B worst
difference was 0.42 s over 21 000 probes, inside the exit tolerance.

Behavioral notes (verified):

- Agreement with the phase enumerator's new moons improved from ~90 s to **8.7 s** worst case over
  37 new moons; the worst \|engine − USNO\| is **34.88 s** (35.29 s before 3.2.0), measured across 2020–2030 at four probe
  offsets past each new moon (+1 h, +2 d, +14 d, +28 d), of which ±30 s is USNO's own minute
  rounding. (The 32.6 s quoted here before came from a narrower 2024–2026 sample.)
  Independently re-measured 2026-09-02 over 40 lunations from 2026-01: worst disagreement with the
  enumerator 7.31 s, and the elongation at the returned instant is at most **0.092″** — i.e. the
  loop really is exiting on its stated residual, not on the iteration cap.
- (v1 cached this value per object time and invalidated it on `mcSetTime`; there is no cache now.) v2 has
  no cache (and no object).
- Result is the new moon **at or before** the given time; exactly *at* a new moon the residual test
  breaks on the first pass and the instant is returned unchanged.
- Non-finite and out-of-domain times are rejected (`ArgumentRange`). What makes *this* loop's
  termination provable is its own 60-iteration cap, not that rejection: the audit's hang in
  `mcGetNextMoonDayStart` showed that a rejected probe can leave a caller's loop unable to progress
  at all, so the domain gate is a precondition for a meaningful answer rather than a termination
  proof ([architecture.md](architecture.md) §3).

## 4. The 8-phase octant — `mdcPhaseOctant` / `mdcNextOctantAfter` (3.1.0)

The octant partitions the lunation into eight half-open 45°-sectors of elongation **starting at
the quarter events**: octant(t) = floor(elongation/45°) — 0 new, 1 waxing crescent, 2 first
quarter, 3 waxing gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent. No
astronomical authority publishes octant boundaries: USNO names the same eight phases but times and
defines by angle only the four quarters, describing the other four by how much of the disc is lit.
The eight 45° sectors are Dane Rudhyar's eight lunation types (1951). The convention is fixed normatively in
[conventions.md](conventions.md) §2, event-anchored
so that **a quarter event of kind k begins octant 2k** and the identity is exact:
`mdcNextOctantAfter` *composes* `mdcNextPhaseAfter` for the even boundaries — the same instants,
bit-identical — and finds the odd boundaries (45° + 90°k) with the same mean-grid-seeded Newton
at the same 60 s tolerance, on the half-slot-offset grid.

Measured (2026-09-07, `_analysis/15`): boundary spacing 3.18–4.16 d over 2020–2030 — that is
−14 %/+13 % around one-eighth of a synodic month (3.69 d), the elongation rate's variation
seen through a 45° arc; an independent fine-scan
first-boundary check agreed with the solver on every whole-domain probe
([accuracy.md](accuracy.md) §4 owns the census figures); the odd events drift up to 1.348 d from their mean grid domain-wide (quarters:
1.352 d), inside the shared 1.5 d seeding guard everywhere — see the guard comment in
[core.cpp](../src/core.cpp) for why that margin is thinner at the −2000 edge than the modern-era
figure suggests. Cost: the scalar is one elongation evaluation (~0.7 µs); the search is one
phase search plus one odd search (~6.5 µs) — [performance.md](performance.md).

For comparison, deriving intermediate phases as *temporal midpoints* of the quarter pairs — a
common downstream shortcut — misses these boundaries by 165 min on average (326 min worst,
measured over 296 pairs 2024–2030, `_analysis/14`), because the elongation rate varies across
the quarter.

## 5. Where phase times feed other features

The lunar-day functions (`mdcLunarDayNumber`, `mdcNextLunarDayStart`) and `mdcMoonAge` consume the
most-recent-new-moon solver; zodiac ingresses and rise/set use the same positions. Everything
time-like inherits the same budget, whose one term that grows without any code change is the
ephemeris ΔT model — Espenak/Meeus, +5.87 s off in 2026 and drifting to +23.78 s by 2050. The
full picture is in [accuracy.md](accuracy.md).
