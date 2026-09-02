# Moon days, lunar-day boundaries, and zodiac ingresses

These are the astrology-facing features layered on the astronomy core. Conventions follow the
traditional lunar-day (лунный день) system: **day 1 begins at the new moon; every subsequent day
begins at a moonrise** (all location-dependent), so a lunation has 29–30 days and the first/last
can be minutes long.

## 1. Current lunar-day number — `mcGetRiseCount`

([mcobject.cpp:678](../src/mcobject.cpp)) Requires time + location.

1. `GetNewMoon` → start of the current lunation (see
   [phases-and-new-moon.md](phases-and-new-moon.md) §3).
2. Walk from there to "now" in **1-hour** steps, computing the Moon's topocentric altitude, counting
   −→+ sign changes (= moonrises); count starts at 1, so the result is the 1-based day number.
3. A final guard handles a rise between the last full hour and "now".

Costs and risks: O(hours since new moon) horizontal-position evaluations (~700 near month end, each
recomputing the Sun's horizontal position too because of cache bug D6); an event pair inside one
hour can be missed at extreme latitudes (rise and set < 1 h apart); correctness at high latitude
follows the rise/set caveats. Verified sane at Greenwich (2026-01-20 12:00 → day 3, matching the
Jan 18 19:52 new moon + two subsequent moonrises).

## 2. Next lunar-day boundary — `mcGetNextMoonDayStart`

([mcobject.cpp:408](../src/mcobject.cpp)) Requires location (time not required — it works entirely
from `dateFrom`).

Returns `min(next new moon ≥ dateFrom, next moonrise after dateFrom)`:

- The next new moon is found by probing `GetNewMoon` at dateFrom + k·29.53 d until the result lands
  at/after `dateFrom` (handles the 29/30-day boundary cases the 2023 commit `026ccd8` targeted).
- The next moonrise comes from `GetMoonNextRise(dateFrom)`.
- Whichever is earlier is the boundary: a new moon starts day 1 even if the Moon is up; otherwise
  the next rise starts the next day.

Edge behavior: at high latitudes `GetMoonNextRise` can be NaN (no rise within its ~25 h horizon);
NaN then loses the `min` comparison and **NaN is returned** — callers must handle it. The rise
carries the +5 min bias (see [rise-set.md](rise-set.md) §4); the new moon carries the phase-time
error.

## 3. Next zodiac ingress — `mcGetNextMoonZodiacLon`

([mcobject.cpp:436](../src/mcobject.cpp)) Needs neither prior `mcSetTime` nor `mcSetLocation`
(geocentric; it sets its own probe times internally).

1. λ_moon(dateFrom) → the next multiple of 30° ahead (360° folded to 0°: Pisces→Aries wrap handled
   via a `< 180°` test).
2. Bisect over a fixed **3.5-day** window until the bracket is < 60 s; return the last midpoint as
   `occurTime` and the boundary as `lon` (radians, exact multiple of 30°).

Why 3.5 days is safe: the Moon's longitude rate stays within ~11.8–14.9°/day, so a 30° arc takes
2.0–2.6 days — one and only one ingress lies in the window, and the bisection precondition
(boundary crossed exactly once) holds. Verified over 14 consecutive ingresses from 2026-01-01:
every result lands within ±0.005° of the boundary (the 60 s tolerance × ~0.55°/h), spacing
2.0–2.6 d, wrap correct, monotone.

Accuracy: the ingress *time* inherits the lunar-longitude series error (±4.5′ worst → ±9 min of
ingress time at typical rates) plus the ≤60 s solver tolerance. The *longitude* returned is exact
by construction.

## 4. Which zodiac convention this is

Boundaries are multiples of 30° of **tropical ecliptic longitude of date** (equinox of date, no
ayanamsa) — the Western/tropical zodiac. A sidereal variant would subtract an ayanamsa before the
30° split; none exists here.
