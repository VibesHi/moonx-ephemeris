# Moon days, lunar-day boundaries, and zodiac ingresses

These are the astrology-facing features layered on the astronomy core. Conventions follow the
traditional lunar-day (лунный день) system: **day 1 begins at the new moon; every subsequent day
begins at a moonrise** (all location-dependent), so a lunation has 29–30 days and the first/last
can be minutes long.

## 1. Current lunar-day number — `mcGetRiseCount` / `mdcLunarDayNumber`

([mcobject.cpp:758](../src/mcobject.cpp), [core.cpp:382](../src/core.cpp)) Requires time +
location.

1. `GetNewMoon` → start of the current lunation (see
   [phases-and-new-moon.md](phases-and-new-moon.md) §3).
2. Walk from there to "now" in **1-hour** steps, counting −→+ sign changes (= moonrises); count
   starts at 1, so the result is the 1-based day number.
3. A final guard handles a rise between the last full hour and "now".

**A moonrise means one thing now (changed 2026-09-02, D10).** The sign the scan tests is the
**apparent upper limb** height — the Moon's topocentric altitude plus 34′ of refraction plus its own
semidiameter `asin(1737.4 km / dist_km)` — exactly the condition `mcMoonGetRiseSet` uses, quoted
from [USNO's definition](https://aa.usno.navy.mil/faq/RST_defs) (see
[rise-set.md](rise-set.md) §4). It used to be the raw geometric altitude of the Moon's **centre**,
in this counter and in the rise/set scans alike. The correction was deliberately applied to *both*:
had it landed only on the rise/set entry points, a day boundary here and the moonrise time reported
next to it would have disagreed by the ~5 min the convention is worth. Consequence for anyone
diffing against an older vendored copy: day boundaries move by the same amount the moonrise times
moved, so a day *number* can differ from the old library within those minutes around a boundary.

Costs and risks:

- O(hours since the new moon) horizontal-position evaluations — up to ~708 near month end, ≈0.4 ms
  measured for the heaviest scan. In v1 each probe evaluates the **Moon and the Sun**, because v1's
  Moon horizontal path computes `posAngle`, which needs the Sun; that coupling is v1's own and
  survives the D6 cache fix (which removed repeat computation at the *same* time, not the one
  evaluation per probe time). `mdcLunarDayNumber` evaluates the Moon only. v1 additionally runs one
  full rise/set scan at the lunation start whose result it discards — wasted work, no effect on the
  answer.
- A rise+set pair inside one hour can be missed at extreme latitudes.
- Correctness at high latitude follows the rise/set caveats, and the *convention itself* thins out
  there. Measured 2026-09-02 over 2026 (daily probes at longitude 0): the day number reaches 1…30 at
  latitude 0°, 51.48° and 60.17°, but only **1…18** at 69.65°N. The Moon rises far less often there
  (591 rises in 2026–2028 at Tromsø against 1 059 at Greenwich), so the "each day begins at a
  moonrise" rule simply yields fewer boundaries; a high-latitude day number is not comparable with a
  mid-latitude one.

Verified sane at Greenwich (2026-01-20 12:00 → day 3, matching the Jan 18 19:52 new moon + two
subsequent moonrises).

## 2. Next lunar-day boundary — `mcGetNextMoonDayStart` / `mdcNextLunarDayStart`

([mcobject.cpp:466](../src/mcobject.cpp), [core.cpp:401](../src/core.cpp)) Requires location (time
not required — it works entirely from `dateFrom`). A non-finite or out-of-domain `dateFrom` now
returns `ArgumentRange` instead of being accepted (D16/G47).

Returns `min(next new moon ≥ dateFrom, next moonrise after dateFrom)`:

- The next new moon is found by probing `GetNewMoon` at dateFrom + k·`SynodicMonth` until the result
  lands at/after `dateFrom` (this is what the 2023 commit `026ccd8` targeted, for the 29/30-day
  boundary cases). The probe step is the file's single `SynodicMonth` constant since G48 (it was a
  bare `29.53`). The step is slightly shorter than the longest real synodic month (29.83 d), so at
  most three passes are ever needed and the cap of 8 is a backstop only — **but read that as a
  statement about today's code, not about the v1 path as first shipped.** The cap of 8 was the
  **v2 core** copy's; v1's `mcGetNextMoonDayStart` had no cap *and* ignored `SetTime`'s status, so
  near the top of the supported time domain the probe steps outside it, `SetTime` rejects, the
  cached new moon never changes and the loop **spun forever on perfectly valid input**. Found by
  the post-phase audit and fixed there: the v1 loop is now bounded and status-checking like the
  core one, pinned by `api_next_moon_day_start_terminates_at_the_domain_edge`
  ([mcobject.cpp:466](../src/mcobject.cpp)).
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

## 3. Next zodiac ingress — `mcGetNextMoonZodiacLon` / `mdcNextZodiacIngress`

([mcobject.cpp:496](../src/mcobject.cpp), [core.cpp:355](../src/core.cpp)) Needs neither prior
`mcSetTime` nor `mcSetLocation` (geocentric; it sets its own probe times internally).

1. λ_moon(dateFrom) → the next multiple of 30° ahead (360° folded to 0°: the Pisces→Aries wrap is
   handled via a `< 180°` test).
2. Bisect over a fixed **3.5-day** window until the bracket is ≤ 5 s; return the **midpoint of that
   final bracket** as `occurTime`, and the boundary as `lon` (radians, an exact multiple of 30°,
   always in [0°, 330°]).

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
in the window, and the bisection precondition (the boundary is crossed exactly once) holds.

**Solver tolerance — the bound and the sample, kept apart.** The bisection stops when the bracket is
≤ 5 s and returns the **midpoint** of it, so the *worst case* is 2.5 s from the series' own
crossing, which at the maximum rate above is **≈0.00045° of longitude**. What was actually measured
over 643 consecutive ingresses from 2026-01-01 (four years; the longitude residual read directly at
the returned instant, converted to time with the Moon's rate by central difference) is smaller and
must not be quoted as the guarantee: time residual max **2.30 s**, mean 1.17 s; longitude residual
max **0.000397°**, mean 0.000180°.

*Superseded 2026-09-03 (audit G26).* The bracket was 60 s and the last probe — not the midpoint —
was returned, which discarded one bisection step for free; that state measured max **36.91 s** /
**0.006354°**. Tightening cost about four more `MoonPos` evaluations per call and improved the worst
case ~16×. Both surfaces carried their own copy of this loop and **both** were changed, so v1 and v2
resolve an ingress identically.

On top of that tolerance the ingress *time* inherits the lunar-longitude error of the position
series, which improved with everything else on 2026-09-02 but has **not** been measured directly
since: the JPL Horizons comparison is TLS-blocked in the current sandbox and remains outstanding
(see [accuracy.md](accuracy.md)). The closest measured proxy is the phase instants, which agree with
USNO to within ±1 min across all 545 events of 2020–2030 — **ROUNDED** range −1.00…+1.00 min, and
**RAW** (unrounded, against USNO's published minute) −0.58…+0.64 min on the v2 surface. The
*longitude* returned is exact by construction.

## 4. Which zodiac convention this is

Boundaries are multiples of 30° of **tropical ecliptic longitude of date** (no ayanamsa) — the
Western/tropical zodiac. Since the position swap the longitude is the vendored engine's *true*
ecliptic and equinox of date rather than a truncated series, which is why the ingress instants moved;
the convention did not. A sidereal variant would subtract an ayanamsa before the 30° split; none
exists here.
