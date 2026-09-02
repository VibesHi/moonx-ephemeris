# Phase quantities, phase-event enumeration, and the new-moon solver

All phase logic reduces to one scalar: **elongation** e = λ_moon − λ_sun (mod 2π), computed in
`GetElongation` ([mcobject.cpp:156](../src/mcobject.cpp)). e = 0 new moon, 90° first quarter,
180° full, 270° last quarter.

## 1. Instantaneous quantities

| API | formula | notes |
|---|---|---|
| `mcGetElongation` | e = norm(λm − λs, 2π) | longitude-only elongation |
| `mcGetElongationPrecise` | acos(cos β · cos(λm−λs)), folded to 2π−e when e > π | great-circle Moon–Sun separation; near new moon it bottoms out at ≈ \|β\| (verified: 1.64° when β = −1.64°) instead of 0 |
| `mcGetPhaseInformation` | phase = e/2π; age = phase·29.53 d; luminance = sin²(e/2) | luminance = illuminated fraction of the disc (standard, exact for point-Sun); age assumes a *mean* month — it is not the time since the actual new moon |
| `mcGetPhaseInformationPrecise` | same, but luminance uses precise elongation | phase/age still longitude-only |
| `mcGetRelativePlanetshine` | \|sin(e/2)\|^2.5 = luminance^1.25 | **misnamed**: it *increases* with the Moon's illuminated fraction (1.0 at full moon, 0 at new) — it is a display-brightness heuristic, not an earthshine model. Also carries the stale-cache bug D3: its cache bit is missing from `StatusResetTime`, so calling it after `mcSetTime` on the same object returns the previous time's value (verified) |

Illuminated-fraction values are trustworthy (~0.03 pp): a minutes-level elongation error is
invisible in sin²(e/2). The *times* below are where the error shows.

## 2. Phase-event enumeration — `mcEnumeratePhases` + `mcNextPhase`

`EnumeratePhases(start, end)` just stores the range (rejects end ≤ start with `InvalidDate`) and
resets the cursor. Each `NextPhase(when, kind)` call produces the next quarter-phase event:

1. **Seeding** (first call): the mean-cycle grid is anchored at
   `FirstNewMoon = 454416` engine-seconds (= 2000-01-06 18:12:32 UTC under the consumer epoch; the
   actual new moon was 18:14 UT) with `SynodicMonth = 29.53058812 d`. It computes
   m = (start − FirstNewMoon)/SM, derives a quarter index `n = abs(lround(4m) % 8)` (folded to
   n%4 when > 4), and seeds cursor time and kind from it.

   **The seed skip (D7) — fully characterized by a 7 000-start sweep over 2020–2030:** the bad
   case is `lround(4m) % 8 == 4` — a start within ±SM/8 ≈ ±3.69 days of a new moon whose
   lunation number m is **odd**. There the `n == 4` branch seeds the cursor at
   `(floor(m) + 0.75)·SM`, and two sub-cases follow:
   - the new moon sits **at/after** its mean-grid slot (`floor(m) == lround(m)`): the seed lands
     ~0.75 month *past* the start → the first reported event is the *following last quarter*,
     silently skipping up to new moon + first quarter + full moon (~22 days of events);
   - it drifted **before** the slot (`floor(m) == lround(m) − 1`): the seed lands ~0.25 month
     before the start and the skip-back recursion rescues it — output is correct.
   Starts near even-m new moons always seed backwards and are always rescued. Measured over
   2020–2030: 69 new moons carry the bad window; **23 skip, 46 are rescued**; overall
   125/4 977 near-event starts and 130/2 024 uniformly-spaced starts return a wrong first event.
   This is the bug a 40-day look-back pad papers over (handoff
   §4.4); the pad exceeds 0.75·SM + SM/8 ≈ 25.8 d, so padded enumeration recovers every event
   (verified: 545/545 USNO phases matched with a padded start). The eventual fix is to fold
   n = 4 → 0 so the seed always lands at-or-before `start` — deferred to the fix phase; the test
   suite pins today's skip behavior exactly (`phase_seed_skip_bug_documented_D7`).
2. **Stepping** (subsequent calls): cursor += SM/4, kind = (kind+1) % 4.
3. **Refinement**: Newton iteration on the engine's elongation with the *mean* rate as slope:
   `correction = (kind·90° − e)/360° · SM`, wrapped up by +SM if < −SM/2, up to 10 iterations,
   stop when |correction| < 60 s. Converges to the engine's own root to ≪ 1 s in practice
   (verified ≤ 0.001°); tightening the tolerance moves answers ≤ 4 s (handoff §4.2). **The error
   in the published instants is the elongation series, not this solver.**
4. **Reporting**: events before `start` are skipped (recursion); events after `end` return
   `Complete`. Two `Complete` flavors exist (D8): the pre-check returns with `when`/`kind`
   **unwritten**, while the post-Newton check returns a **valid event past `end`**. Callers cannot
   distinguish them — always range-check `when` on a `Complete` return.

Kinds: 0 = new, 1 = first quarter, 2 = full, 3 = last quarter, cycling in order (verified across
553 events 2020–2031: order and kind cycle never break; spacing 6.59–8.24 d).

**Measured accuracy vs USNO, 545 phases 2020–2030 (this repo, 2026-09-02):
mean +1.61 min, RMS 2.98 min, range −5.1…+7.5 min, 12.8 % minute-exact.** Per-kind bias:
NM +1.90, FQ +1.32, FM +1.38, LQ +2.12 min. See [accuracy.md](accuracy.md).

## 3. Most-recent new moon — `mcGetNewMoon`

A separate, **damped** solver ([mcobject.cpp:652](../src/mcobject.cpp)): from the current object
time, iterate `t += −e/360° · (100/180) · SM` until the step is < 60 s. Since e ∈ [0, 2π), every
step is negative → it always walks **backwards** to the new moon that began the current lunation
(the 100/180 factor prevents overshoot past it).

Behavioral notes (verified):
- Result ≈ the engine's `NextPhase` new-moon instant **+ ~50 s**: the loop exits on step size, not
  residual, so it systematically stops short (1997-10-01: 16:55:05 vs 16:54:16; the +60 s-class
  slop D14). Combined with the series error the result is within ~±4 min of USNO.
- The value is cached per object time (`StatusNewMoon`); `mcSetTime` invalidates correctly.
- **No iteration cap** — termination relies on the damping staying convergent. It has held in all
  probing, but a cap is a cheap hardening for the fix phase.
- Result is the new moon **at or before** the set time; exactly *at* a new moon the backward walk
  keeps it at the current one.

## 4. Where phase times feed other features

`GetNextMoonDayStart` and `GetRiseCount` consume `GetNewMoon`; zodiac ingresses and rise/set use
the same positions. Everything time-like inherits the series error budget — the full picture is in
[accuracy.md](accuracy.md).
