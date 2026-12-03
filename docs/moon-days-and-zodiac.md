# Moon days, lunar-day boundaries, and zodiac ingresses

These are the astrology-facing features layered on the astronomy core. Conventions follow the
traditional lunar-day (лунный день) system: **day 1 begins at the new moon; every subsequent day
begins at a moonrise** (all location-dependent), so a lunation has 29–30 days and the first/last
can be minutes long.

## 1. Current lunar-day number — `mdcLunarDayNumber`

(`LunarDayNumber`, [core.cpp](../src/core.cpp)) Takes time and location.

1. `GetNewMoon` → start of the current lunation (see
   [phases-and-new-moon.md](phases-and-new-moon.md) §3).
2. Walk from there to "now" in **1-hour** steps, counting −→+ sign changes (= moonrises); count
   starts at 1, so the result is the 1-based day number.
3. A final guard handles a rise between the last full hour and "now".

**A moonrise means one thing now (changed 2026-09-02, D10).** The sign the scan tests is the
**apparent upper limb** height — the Moon's topocentric altitude plus 34′ of refraction plus its own
semidiameter `asin(1737.4 km / dist_km)` — exactly the condition the rise/set scans use, quoted
from [USNO's definition](https://aa.usno.navy.mil/faq/RST_defs) (see
[rise-set.md](rise-set.md) §4). It used to be the raw geometric altitude of the Moon's **centre**,
in this counter and in the rise/set scans alike. The correction was deliberately applied to *both*:
had it landed only on the rise/set entry points, a day boundary here and the moonrise time reported
next to it would have disagreed by the ~5 min the convention is worth. Consequence for anyone
diffing against an older vendored copy: day boundaries move by the same amount the moonrise times
moved, so a day *number* can differ from the old library within those minutes around a boundary.

Costs and risks:

- O(hours since the new moon) grid points — up to ~708 near month end, ~55 % evaluated since the provable-sign skip (_analysis/12 §4; the count is bit-identical by construction), ≈0.12 ms
  measured for the heaviest scan. `mdcLunarDayNumber` evaluates the Moon only. (The removed v1
  counter evaluated the Sun on every probe too, because its Moon horizontal path computed
  `posAngle`, and it ran a full rise/set scan at the lunation start whose result it discarded.)
- A rise+set pair inside one hour can be missed at extreme latitudes.
- Correctness at high latitude follows the rise/set caveats, and the *convention itself* thins out
  there. Measured 2026-09-02 over 2026 (daily probes at longitude 0): the day number reaches 1…30 at
  latitude 0°, 51.48° and 60.17°, but only **1…18** at 69.65°N. The Moon rises far less often there
  (591 rises in 2026–2028 at Tromsø against 1 059 at Greenwich), so the "each day begins at a
  moonrise" rule simply yields fewer boundaries; a high-latitude day number is not comparable with a
  mid-latitude one.

Verified sane at Greenwich (2026-01-20 12:00 → day 3, matching the Jan 18 19:52 new moon + two
subsequent moonrises).

## 2. Next lunar-day boundary — `mdcNextLunarDayStart`

(`NextLunarDayStart`, [core.cpp](../src/core.cpp)) Takes location and works entirely from `dateFrom`. A non-finite or out-of-domain `dateFrom` now
returns `ArgumentRange` instead of being accepted (D16/G47).

Returns `min(next new moon ≥ dateFrom, next moonrise after dateFrom)`:

- The next new moon is found by probing `GetNewMoon` at dateFrom + k·`SynodicMonth` until the result
  lands at/after `dateFrom` (this is what the 2023 commit `026ccd8` targeted, for the 29/30-day
  boundary cases). The probe step is the file's single `SynodicMonth` constant since G48 (it was a
  bare `29.53`). The step is slightly shorter than the longest real synodic month (29.83 d), so at
  most three passes are ever needed and the cap of 8 is a backstop only.

  **Two defects have lived in this probe.** The removed v1 copy had no cap *and* ignored
  `SetTime`'s status, so near the top of the supported domain it **spun forever on valid input**
  (found by the post-phase audit, 2026-09-02). This core copy was capped but did not check the
  domain at all, so it evaluated the ephemeris *past* the top and returned a boundary **2 114 s
  outside** it (found 2026-09-03 while porting v1's regression test onto this surface). Both
  branches — new moon and moonrise — are domain-checked now, and an out-of-domain answer is NaN.
  Pinned by `v2_next_lunar_day_start_terminates_at_the_domain_edge`.
- The next moonrise comes from `GetMoonNextRise(dateFrom)` — same upper-limb condition, 30 h search
  bound ([rise-set.md](rise-set.md) §3).
- Whichever is earlier is the boundary: a new moon starts day 1 even if the Moon is up; otherwise
  the next rise starts the next day.

Edge behavior: at high latitudes `GetMoonNextRise` returns NaN (no rise within the search horizon);
NaN then loses the `min` comparison and **NaN is returned** — callers must handle it. Measured at
Tromsø (69.65°N), 8 743 probe times across 2026: **45.0 %** of them have no moonrise within the
horizon. Error carried by the boundary: the moonrise branch inherits the rise/set accuracy (mean
−0.05 min, worst −0.50 min against the USNO grid), the new-moon branch the phase-time accuracy
(worst **35.29 s** against USNO — the largest \|engine − USNO\| over 2020–2030 at four probe
offsets, +1 h, +2 d, +14 d, +28 d — of which ±30 s is USNO's own minute rounding).

## 3. Next zodiac ingress — `mdcNextZodiacIngress`

(`NextZodiacIngress`, [core.cpp](../src/core.cpp)) Geocentric, so it needs no location and nothing configured
beforehand; it sets its own probe times internally.

1. λ_moon(dateFrom) → the next multiple of 30° ahead (360° folded to 0°: the Pisces→Aries wrap is
   handled via a `< 180°` test).
2. Solve the crossing inside a fixed **3.5-day** bracket with the bracketed secant described
   below (since 2026-09-03; it replaced a 5 s-bracket bisection that returned the bracket
   midpoint), and return the polished instant as `occurTime` and the boundary as `lon` (radians,
   an exact multiple of 30°, always in [0°, 330°]).

The algorithm is unchanged by the accuracy phase, but one numerical hazard under it was closed.
**G54, fixed 2026-09-02** ([utils.cpp:7](../src/math/utils.cpp)): `norm()` did not always honour its
documented `[0, range)` contract. One ulp below an exact multiple of an *inexact* range (2π is the
case that matters), `value/range` rounds up across the integer and the subtraction yields a tiny
**negative** result — measured `norm(nextbelow(17·2π), 2π) = −1.4e-14`. A Moon longitude a hair
before 0° Aries therefore came out on the wrong side of the wrap, the "next multiple of 30°"
arithmetic produced 30° instead of 0°, and the search **skipped the imminent ingress and returned
the next one, ~2.3 days late**. `norm` now clamps both ends.

Why 3.5 days is safe: measured 2026-09-02, hourly over 2020–2040, the Moon's ecliptic-longitude rate
stays within **11.76–15.39°/day**, so a 30° arc takes 1.95–2.55 days — one and only one ingress lies
in the window, and the bracket precondition (the boundary is crossed exactly once) holds.

**Solver tolerance — the bound and the sample, kept apart.** Since 2026-09-03 the search is a
**bracketed secant** (_analysis/12): the signed gap to the boundary is monotone in t (the Moon
never retrogrades), the secant slope through the last two evaluations is the local rate, a
degenerate slope falls back to the mean rate, a step that leaves the bracket becomes its midpoint —
so the worst case degrades to the old bisection — and the final sub-second step is applied as a
linear polish. Exit when the step is < 1 s, so the *bound* is ~1 s ≈ **0.00018° of longitude** at
the maximum rate above. Measured over the same 643 ingresses: residual below 1e-6° — cheaper than
the bisection it replaced (4.0 evaluations against 17.0) *and* ~400× tighter.

*History (audit G26, earlier the same day).* The bracket was 60 s and the last probe — not the midpoint —
was returned, which discarded one bisection step for free; that state measured max **36.91 s** /
**0.006354°**. Tightening cost about four more `MoonPos` evaluations per call and improved the worst
case ~16×. Both surfaces carried their own copy of this loop and **both** were changed, so v1 and v2
resolved an ingress identically until v1's removal at 3.0.0.

On top of that tolerance the ingress *time* inherits the lunar-longitude error of the position
series, measured against JPL Horizons ([accuracy.md](accuracy.md) §1): 0.81″ RMS over 2020–2030
≈ **1.5 s of ingress time** at the mean longitude rate. Since 3.2.0's DE441 correction it no longer
grows with the era (1.06″ in the 1700s, which was 14.1″ ≈ 26 s before). The phase instants remain the USNO-checked proxy:
within ±1 min across all 545 events of 2020–2030 — **ROUNDED** range −1.00…+1.00 min, **RAW**
−0.58…+0.63 min on the v2 surface since 3.2.0 (+0.64 before). The *longitude* returned is exact by
construction.

## 3a. The generic longitude crossing — `mdcNextMoonLongitude` (3.1.0)

The ingress above is the k·30° special case of a general question the surface now answers
directly: *when does the Moon's ecliptic longitude of date next reach `target`?* (The same
true-of-date, no-light-time longitude every position call publishes — G11; "apparent" is
deliberately not the word, §4.) The solver
(_analysis/15 §4) is the same safeguarded-secant family over a rate-bounded bracket
(the measured 11.76–15.39°/day envelope), with the longitude advance unwrapped against the
mid-rate line — so any target in [−π, 2π] works, including a full-revolution query (a target
equal to the current longitude answers ~27.3 d out; "next" is strict). Measured whole-domain:
residual and zodiac-solver agreement both orders of magnitude inside the suite's 1e-5° / 0.5 s
bands ([accuracy.md](accuracy.md) §4 owns the figures); ~5 ephemeris evaluations
([performance.md](performance.md)).

## 4. Which zodiac convention this is

Boundaries are multiples of 30° of **tropical ecliptic longitude of date** (no ayanamsa) — the
Western/tropical zodiac. Since the position swap the longitude is the *true* ecliptic and
equinox of date rather than a truncated series, which is why the ingress instants moved;
the convention did not.

**Sidereal zodiacs: the astro module since 3.2.0; the core encodes none.** A sidereal boundary is
a tropical longitude target — boundary + ayanamsa(t). Since 3.2.0 the astro module solves it
directly: `mdcNextMoonLongitudeSidereal` with the Lahiri ayanamsa of `mdcAyanamsa` (as the Indian
Astronomical Ephemeris defines it), the ayanamsa's own motion included in the solve. For any other
ayanamsa, `mdcNextMoonLongitude` solves boundary + ayanamsa for whichever model the caller adopts.
Ayanamsas drift at precession-class rates (~50.3″/yr, the IAU 2006 general precession in
longitude), so even across the longest search span this call supports — a full revolution,
~27.3 d — the target moves ≤ ~3.8″ ≈ 7 s of event time at the mean lunar rate; evaluating the
ayanamsa once at `from` therefore suffices at the solver's seconds scale. (An earlier revision
asserted "≈0.4″ ≈ 3 s", which fails both its own factors — a review-pass correction.) The core
deliberately encodes no ayanamsa: ayanamsas are a family of published conventions, not one
authority, and choosing one is product policy ([conventions.md](conventions.md) §2). What the
engine guarantees is that the *instant* for any chosen target is solved correctly — labelling a
tropical crossing time with a sidereal sign name is off by
ayanamsa/rate ≈ **1.8 days**.
