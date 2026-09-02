# Horizontal positions and rise/set

## 1. Horizontal position

`mcGetSunHorizontalPosition` / `mcGetMoonHorizontalPosition`
([mcobject.cpp:480](../src/mcobject.cpp), [mcobject.cpp:221](../src/mcobject.cpp)):

1. hour angle τ = LMST·(2π/86400) − α (LMST carries the +64.18 s bias, D5 — a constant +0.267°
   in τ);
2. `q2h(τ, δ, φ)` → azimuth (from North, [0, 2π)) and geometric altitude;
3. **Moon only**: altitude −= asin(6378/(384400·distance))·cos(alt) — an approximate topocentric
   parallax correction (up to ~1°). The Sun gets none (its parallax is 8.8″).
4. **Moon only**: a "position angle" `posAngle = acos(cos(sunAlt)·cos(moonAlt)·sin(sunAz−moonAz))`,
   computed *before* the parallax step. Provenance unidentified; the result is quadrant-ambiguous
   ([0, π] only) and is not the Meeus ch. 48 bright-limb angle (D9). Treat as decorative.

No refraction anywhere. Sun altitude refers to disc center, geometric.

Caching quirk D6: `GetSunHorizontalPosition` sets the wrong status bit (`StatusSunPosition` instead
of `StatusSunHorizontal`), so its cache never engages and it recomputes on every call — results stay
correct, it's pure waste. The Moon path caches properly, and (defensively) also pulls the Sun's
horizontal position first because `posAngle` needs it.

## 2. The day window — noon-anchored (D4)

`GetMoonRiseSet` / `GetSunRiseSet` compute events for "the current local day", where
`GetLocalMidnight()` ([mcobject.cpp:129](../src/mcobject.cpp)) derives the window start by flooring
**local time at noon boundaries** (a consequence of the noon-based epoch): the window is the local
calendar day containing the most recent local **noon**.

Verified consequence: querying between local 00:00 and 11:59 returns the **previous** day's
rise/set. Minsk (tz +3), 2026-03-10 09:00 local → the Mar 9 window (sunrise 04:44 UTC Mar 9);
15:00 local → Mar 10. Consumers that always query "now" show yesterday's times all morning.
Whether this is a bug or a convention must be settled
during the fix phase; the test suite pins the current behavior either way.

## 3. The scan — sign-change search + bisection

For the 24 h window starting at that local midnight ([mcobject.cpp:254](../src/mcobject.cpp)):

1. Sample altitude on a coarse grid. Step by latitude — Moon: 3 h below 58°, 1 h to 62°, 15 min
   above; Sun: 3 h below 63°, 1 h to 66°, 15 min above (the Moon's thresholds are tighter because
   it moves ~13°/day against the stars).
2. On each sign change, bisect down to a **15 s** bracket; the event is the bracket midpoint.
3. First rise and first set found are kept; the scan stops once both exist. Events that don't occur
   in the window stay **NaN** (status is still `Success`). Polar day/night verified: Tromsø
   2026-01-01 → all four NaN.

Risks accepted by the design: a rise+set pair entirely inside one coarse step is missed (possible
at mid-latitudes only for grazing geometry); only the *first* rise/set per window is reported.

`mcMoonGetNextRise(from)` is the same machinery scanning forward from an arbitrary time over
~24 h + 2 steps, keeping only −→+ crossings; NaN when the Moon doesn't rise within the horizon
(~25–27 h). `mcGetRiseCount`'s hourly scan reuses the altitude machinery too
(see [moon-days-and-zodiac.md](moon-days-and-zodiac.md)).

## 4. What the times mean physically — and their measured error

The engine's event is "geometric altitude of the body's **center** crosses 0, with lunar parallax
applied". The almanac convention (USNO) is apparent **upper limb**: refraction −34′ plus
semidiameter (Sun 16′, Moon ~15′) — i.e. USNO events happen when the center is ~50′ *below* the
geometric horizon. The engine therefore rises **late** and sets **early**; the −64 s sidereal bias
(D5) shifts both slightly early, giving the asymmetry below.

Measured against USNO one-day data, 5 locations × 8 dates in 2024–2027 (34–37 events per class):

| event | mean | RMS | range | worst case |
|---|---|---|---|---|
| Sun rise | **+5.1 min** | 5.9 | +2.0 … +16.2 | Tromsø 2027-02-01 |
| Sun set | **−7.0 min** | 7.6 | −17.9 … −4.0 | Tromsø 2027-02-01 |
| Moon rise | **+5.1 min** | 6.1 | +1.8 … +21.0 | Tromsø 2026-01-05 |
| Moon set | **−7.4 min** | 8.2 | −23.0 … −4.3 | Tromsø 2026-01-05 |

Mid-latitude cases sit near ±4–6 min; high latitude blows up because the altitude curve crosses the
horizon at a shallow angle, amplifying the 50′ convention gap. Three USNO/engine presence
disagreements in the sample are the same bias pushing an event across a midnight boundary.

| event | before (geometric centre) | after (upper limb) |
|---|---|---|
| Sun rise | mean **+5.11 min**, worst +16.13 | mean **+0.04 min**, worst **+0.58** |
| Sun set | mean **−7.01 min**, worst −17.76 | mean **+0.08 min**, worst **+0.52** |
| Moon rise | mean **+5.12 min**, worst +20.87 | mean **−0.05 min**, worst **−0.50** |
| Moon set | mean **−7.40 min**, worst −23.05 | mean **+0.11 min**, worst **+0.48** |
| presence disagreements with USNO | **3** | **0** |

Worst case over the whole grid is now **35 seconds**, including the 70°N rows that previously ran to
23 min — and USNO's own published times are rounded to the minute, so ±30 s of that residual is the
oracle's. The three pinned presence exceptions (Minsk 2026-03-10, Tromsø 2025-08-15 ×2) were
**deleted** from the test suite rather than adjusted: the engine now agrees with USNO on whether
every event in the grid happens at all.

What is left in the budget, all of it inside the measured 35 s today: ≈7 s from the mean-frame
pairing (§1); ≤7.5 s from the 15 s bisection bracket; the ≤0.54′ parallax approximation; and the
time scale itself — the vendored engine's default ΔT model (Espenak/Meeus) returns 75.05 s for
2026 where the actual TT−UTC is 69.184 s, i.e. **+5.87 s and growing** (+8.41 s by 2030, +15.54 s
by 2040, +23.78 s by 2050, because the model extrapolates a rotation slowdown that stalled after
~2005). That last term is the one that degrades on its own with no code change, and it is the
reason this page's numbers carry a date. The library has also **not** been measured against JPL
Horizons — that comparison is TLS-blocked in the current sandbox and remains outstanding. The full
picture is in [accuracy.md](accuracy.md).




