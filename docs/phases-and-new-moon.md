# Phase quantities, phase-event enumeration, and the new-moon solver

All phase *timing* reduces to one scalar: **elongation** e = λ_moon − λ_sun (mod 2π), computed in
`GetElongation` ([mcobject.cpp:203](../src/mcobject.cpp)) and `ElongationAt`
([core.cpp:108](../src/core.cpp)). e = 0 new moon, 90° first quarter, 180° full, 270° last quarter.
That core is unchanged by the 2026-09-02 accuracy phase — but every number it produces moved, because
both position series were replaced (see [moon-position.md](moon-position.md),
[sun-position.md](sun-position.md)). Measured at USNO's own new moons, the Moon–Sun elongation error
went from ±0.07° to a worst of **0.00495°**, which is oracle-limited: USNO publishes minute-rounded
instants and ±0.5 min is ±0.0042° at 12.19°/day.

## 1. Instantaneous quantities

The two surfaces **deliberately differ here**. v1's contract *defines* its formulas ("luminance =
sin²(e/2)", "age = phase × 29.53 mean days"), so v1 keeps them until it is removed at 3.0.0; v2 uses
the real geometry.

| API | formula | notes |
|---|---|---|
| `mcGetElongation` / `mdcElongation` | e = norm(λm − λs, 2π) | longitude-only elongation; unchanged |
| `mcGetElongationPrecise` / `mdcElongationPrecise` | acos(cos β · cos(λm−λs)), folded to 2π−e when e > π | great-circle Moon–Sun separation; unchanged. At exact longitude conjunction it reduces to acos(cos β) = \|β\| — so near new moon it bottoms out at the Moon's ecliptic latitude, not at 0 |
| `mcGetPhaseInformation` (v1) | phase = e/2π; **age = phase·29.53**; **luminance = sin²(e/2)** | pinned as documented; the two marked quantities are the known-approximate ones — see below |
| `mcGetPhaseInformationPrecise` (v1) | same, luminance from the precise elongation | phase/age still longitude-only |
| `mdcPhaseInfo` (v2) | phaseFraction = e/2π; **ageDays = t − (actual new moon)**; **illuminatedFraction = (1 + cos i)/2** | changed 2026-09-02 (G13/G12); `i` is the true phase angle, tan i = R sin ψ/(D − R cos ψ) with ψ the geocentric elongation, D the Moon's distance, R the Sun's ([core.cpp:61](../src/core.cpp)) |
| `mcGetRelativePlanetshine` (v1) | \|sin(e/2)\|^2.5 = luminance^1.25 | **misnamed**: it *increases* with the Moon's illuminated fraction (1.0 at full moon, 0 at new) — a display-brightness heuristic, not an earthshine model. Its stale-cache bug **D3 is fixed** (2026-09-02): `StatusMoonPlanetshine` is in `StatusResetTime`, so `mcSetTime` now invalidates it. Before the fix it returned the value computed at the *first* time ever queried on that object, for the object's whole life |
| `mdcEarthshine` (v2) | (1 − cos i)/2 | new: the illuminated fraction of Earth's disc seen from the Moon — the physical driver of earthshine. `earthshine + illuminatedFraction = 1.0` to the last bit, verified |

**What changed, measured.** Against the vendored engine's independent `Astronomy_Illumination`
(NOVAS-derived, a different code path entirely), the illuminated fraction's maximum deviation drops
from **0.228 pp** to **0.00513 pp** (mean 0.00317 pp) — and the residual is the formula-vs-oracle
agreement floor, not our error. The longitude-only sin²(e/2) ignored the Moon's ecliptic latitude and
the Sun's finite distance, and reported a full moon as exactly 1.000 where the truth is ≈0.9981.
`ageDays` was a rescaled elongation, which diverges from *elapsed time since the new moon* by up to
**18.46 h** across a single lunation — **22.64 h** when the divergence is sampled hourly across
2020–2030 — because the Moon's angular rate varies about 22 %; it is now the age
USNO's own definition describes, "the time counted from New Moon".

> **Cost change**: because `ageDays` is now a real elapsed time, `mdcPhaseInfo` is **no longer
> O(1)** — it runs the bounded new-moon solver of §3 on every call. `mcGetPhaseInformation` stays a
> multiply. Callers that only want the position in the cycle should read `phaseFraction`.

## 2. Phase-event enumeration — `mcEnumeratePhases` + `mcNextPhase`

`EnumeratePhases(start, end)` ([mcobject.cpp:656](../src/mcobject.cpp)) stores the range and resets
the cursor; each `NextPhase(when, kind)` call produces the next quarter-phase event. No prior
`mcSetTime` is needed.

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

v2 has no cursor to skip: `mdcNextPhaseAfter` ([core.cpp:320](../src/core.cpp)) is stateless — it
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

**The v1 enumerator scores higher.** On the same 2020–2030 goldens `mcNextPhase` is **94.5 %**
minute-exact against v2's 92.8 % (v1 RAW mean +0.0580, RMS 0.2925, range −0.56…+0.61; v1 ROUNDED
mean +0.0440, RMS 0.2346). Same core, same positions — the two differ only in solver seeding, and
the gap is a fraction of the oracle's own rounding, so neither surface is the more accurate one on
phase instants. See [accuracy.md](accuracy.md).

## 3. Most-recent new moon — `mcGetNewMoon` / `mdcMostRecentNewMoon`

A separate, **damped** solver ([mcobject.cpp:732](../src/mcobject.cpp),
[core.cpp:302](../src/core.cpp)): from the given time, iterate
`t += −e/360° · (100/180) · SM`. Since e ∈ [0, 2π), every step is negative → it always walks
**backwards** to the new moon that began the current lunation (the 100/180 damping prevents
overshoot past it).

**Changed 2026-09-02 (D14/G27 + G53).** The loop used to exit on **step size** (< 60 s), which left
it systematically ~50 s short of its own root, and it had **no iteration cap** at all. It now exits
on the **residual** — the elongation itself, folded to ±180° and driven under 0.1″ — and is bounded
at 60 iterations.

Behavioral notes (verified):

- Agreement with the phase enumerator's new moons improved from ~90 s to **8.7 s** worst case over
  37 new moons; the worst \|engine − USNO\| is **35.29 s**, measured across 2020–2030 at four probe
  offsets past each new moon (+1 h, +2 d, +14 d, +28 d), of which ±30 s is USNO's own minute
  rounding. (The 32.6 s quoted here before came from a narrower 2024–2026 sample.)
  Independently re-measured 2026-09-02 over 40 lunations from 2026-01: worst disagreement with the
  enumerator 7.31 s, and the elongation at the returned instant is at most **0.092″** — i.e. the
  loop really is exiting on its stated residual, not on the iteration cap.
- The value is cached per object time (`StatusNewMoon`); `mcSetTime` invalidates correctly. v2 has
  no cache (and no object).
- Result is the new moon **at or before** the given time; exactly *at* a new moon the residual test
  breaks on the first pass and the instant is returned unchanged.
- Non-finite and out-of-domain times are rejected (`ArgumentRange`). What makes *this* loop's
  termination provable is its own 60-iteration cap, not that rejection: the audit's hang in
  `mcGetNextMoonDayStart` showed that a rejected probe can leave a caller's loop unable to progress
  at all, so the domain gate is a precondition for a meaningful answer rather than a termination
  proof ([architecture.md](architecture.md) §4).

## 4. Where phase times feed other features

`GetNextMoonDayStart` and `GetRiseCount` consume `GetNewMoon`, and `mdcPhaseInfo`'s `ageDays` now
does too; zodiac ingresses and rise/set use the same positions. Everything time-like inherits the
same budget, whose one term that grows without any code change is the ephemeris ΔT model — the
vendored engine's Espenak/Meeus default is +5.87 s off in 2026 and drifts to +23.78 s by 2050. The
full picture is in [accuracy.md](accuracy.md).
