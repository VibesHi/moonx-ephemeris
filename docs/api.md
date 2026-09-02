# API reference — v1 `src/mcapi.h` (DEPRECATED)

> Deprecated as of 2.0.0; removed in 3.0.0. New integrations use the stateless v2 surface —
> [api-v2.md](api-v2.md). Everything below stays true for v1 while it exists, quirks included.

Conventions (details in [time-and-coordinates.md](time-and-coordinates.md)):

- **Time** parameters/results: seconds since the consumer J2000 epoch (Unix ms − 946727936000).
- **Angles**: radians unless stated. Azimuth from North, eastward, [0, 2π).
- **Return**: `int(mcStatus)` — `0 Success, 1 Complete, 2 InvalidObject, 3 InvalidDate,
  4 LocationRequired, 5 ArgumentRange`. Out-params are unspecified on failure (NaN outputs come
  *with* Success and mean "event does not occur").
- **Requires** column: T = `mcSetTime` first (else 3), L = `mcSetLocation` first (else 4).
- Defect IDs (D#) refer to the register in
  [`_analysis/00-current-state.md`](../_analysis/00-current-state.md) §10.

## Lifecycle

| function | contract |
|---|---|
| `mcGetApiBufferSize()` | bytes to allocate for an engine object (264 with clang/arm64 — compiler-dependent, always query). Returns the size, not a status. |
| `mcInit(buf)` | placement-constructs the object; always Success. Buffer must be suitably aligned (malloc/new char[] is). |
| `mcDestroy(buf)` | destructs; Success, or InvalidObject if the signature is absent. All other calls also fail InvalidObject on an uninitialized/corrupt buffer (verified on a zeroed buffer). |

## Setup

| function | requires | contract |
|---|---|---|
| `mcSetLocation(lonDeg, latDeg)` | – | Longitude **degrees**, East positive, accepted range **[−180, 360)** with values > 180 wrapped by −360; latitude **[−90, +90)** — note +90 is rejected, −90 accepted (verified; quirk). Invalidates location-dependent caches. |
| `mcSetTime(secondsSinceJ2000, tzHours)` | – | Any double time accepted (the ±100 y clamp was removed in `09e3e75`) — **including NaN/±inf (quirk D16): non-finite values are not rejected and silently yield NaN results with Success**; callers must pass finite values. `tzHours` (e.g. +3) only anchors the local-day window for rise/set-family calls. Invalidates time-dependent caches — **except planetshine (D3)**. |

## Sidereal time

| function | requires | outputs |
|---|---|---|
| `mcGetGlobalStellarTime(&gst)` | T | GMST in **seconds** [0, 86400). Carries a constant **+64.18 s** bias (D5). |
| `mcGetLocalStellarTime(&lst)` | T, L | GMST + longitude·86400/2π (sidereal seconds). Same bias. **Not normalized** — can exceed 86400 for eastern longitudes; downstream use wraps via `norm`. |

## Moon position

| function | requires | outputs |
|---|---|---|
| `mcGetEclipticPosition(&lon, &lat, &dist)` | T | Moon geocentric λ [0,2π), β (signed, ~±5.3°), distance in units of 384 400 km. Equinox of date, no nutation/aberration. Accuracy: λ RMS 74″, extremes ±4.5′ ([moon-position.md](moon-position.md)). |
| `mcGetEquatorialPosition(&ra, &dec, &dist)` | T | α [0,2π), δ signed, same distance. Via mean obliquity (no nutation). |
| `mcGetMoonHorizontalPosition(&alt, &az, &posAngle)` | T, L | Topocentric-ish altitude (parallax subtracted, **no refraction**), azimuth from North, and a quadrant-ambiguous "position angle" [0,π] of unidentified provenance (D9) — treat as decorative. |

## Sun

| function | requires | outputs |
|---|---|---|
| `mcGetSunHorizontalPosition(&alt, &az, &dist)` | T, L | Geometric altitude (no refraction, no parallax), azimuth from North, distance in **AU**. Never cached (D6) — cheap but recomputed per call. |
| `mcGetSunRiseSet(&rise, &set)` | T, L | First sunrise/sunset in the **noon-anchored local day window** (D4 — morning queries return the previous day, [rise-set.md](rise-set.md) §2). NaN + Success when no event. Measured vs USNO: rise +5.1 min late, set −7.0 min early on average (geometric-center convention; [rise-set.md](rise-set.md) §4). |

## Phase scalars (geocentric, location-free)

| function | requires | outputs |
|---|---|---|
| `mcGetElongation(&e)` | T | λ_moon − λ_sun mod 2π. The library's core scalar. |
| `mcGetElongationPrecise(&e)` | T | Great-circle Moon–Sun separation (includes β), folded to 2π−e when waning; near new moon bottoms out at ≈\|β\| instead of 0. |
| `mcGetPhaseInformation(&phase, &age, &lum)` | T | phase = e/2π ∈ [0,1); age = phase·29.53 **mean** days (not time since the actual new moon); lum = sin²(e/2) = illuminated fraction (trustworthy to ~0.03 pp). |
| `mcGetPhaseInformationPrecise(...)` | T | Same, lum from precise elongation. |
| `mcGetRelativePlanetshine(&p)` | T | = lum^1.25 (\|sin(e/2)\|^2.5). Misnamed — brightest at **full** moon; a display heuristic, not earthshine. **Stale-cache bug D3**: no `SetTime`/`SetLocation` path ever invalidates it, so per object it is computed exactly once, at the first queried time (verified). Workaround until fixed: query it on a fresh/re-`mcInit`-ed object. |

## Moon rise/set and lunar days

| function | requires | outputs |
|---|---|---|
| `mcMoonGetRiseSet(&rise, &set)` | T, L | First moonrise/set in the noon-anchored day window (D4). NaN + Success when absent (polar cases verified). Bisection to 15 s brackets; measured vs USNO: rise +5.1 min, set −7.4 min average bias, up to ±23 min at 70° latitude. |
| `mcMoonGetNextRise(dateFrom, &rise)` | L (tz from last `mcSetTime`, else 0) | First moonrise after `dateFrom` within a ~25–27 h horizon; NaN when none (high-latitude). |
| `mcGetNewMoon(&when)` | T | Most recent new moon at/before the set time. Engine's own root + ~50 s solver slop (D14); ±4 min-class vs USNO. Cached per time. |
| `mcGetRiseCount(&count)` | T, L | Current **lunar day number** (1-based): 1 + moonrises since the last new moon, via an hourly altitude scan ([moon-days-and-zodiac.md](moon-days-and-zodiac.md) §1). |
| `mcGetNextMoonDayStart(dateFrom, &t)` | L | Next lunar-day boundary: min(next new moon, next moonrise). **Can return NaN** at high latitudes (propagated from next-rise). Does not need `mcSetTime`. |

## Zodiac

| function | requires | outputs |
|---|---|---|
| `mcGetNextMoonZodiacLon(dateFrom, &occurTime, &lon)` | – (fully self-contained) | Next tropical-zodiac ingress of the Moon after `dateFrom`: `lon` = the 30° boundary (radians, exact multiple), `occurTime` within 60 s of the engine's crossing (±0.005° verified). Ingress times inherit the series error (±minutes). |

## Phase-event enumeration

| function | requires | contract |
|---|---|---|
| `mcEnumeratePhases(start, end)` | – | Stores the range; `InvalidDate` when end ≤ start. Resets the cursor. tz irrelevant. |
| `mcNextPhase(&when, &kind)` | after Enumerate | Next quarter event: kind 0 new / 1 first-quarter / 2 full / 3 last-quarter, cycling. Returns Success per event; `Complete` (=1) at the end — on Complete, `when`/`kind` may be a valid event **past `end`** or **unwritten garbage** (D8): always range-check. Seeding near lunation edges is historically buggy (D7). Accuracy: **mean +1.61 min, RMS 2.98, range −5.1…+7.5 min vs USNO** (545 phases 2020–2030). |

## Usage skeleton

```c
void* api = malloc(mcGetApiBufferSize());
mcInit(api);
mcSetLocation(api, 27.559, 53.901);            /* lon, lat in degrees */
mcSetTime(api, unixMs/1000.0 - 946727936.0, 3.0);
double phase, age, lum;
mcGetPhaseInformation(api, &phase, &age, &lum); /* C++: references */
mcDestroy(api); free(api);
```

Positions, elongations, GMST, horizontal coordinates, matched-window rise/set, most-recent new
moon, zodiac ingress and lunar-day values are **bit-equal** to v1 for identical inputs — the same
expressions over the same funnels. Phase events agree within the shared 60 s solver tolerance, and `mdcPhaseInfo`'s
`phase` fraction is bit-equal too. The deliberate differences:

| difference | v1 | v2 |
|---|---|---|
| `age` | `phase·29.53` mean days | elapsed time since the actual new moon (up to 22.50 h apart, measured hourly through 2026) |
| illuminated fraction | `sin²(e/2)` | `(1 + cos i)/2` from the true phase angle (up to 0.211 pp apart, same measurement) |
| earthshine / bright-limb angle | `pow(illum, 1.25)` display curve; quadrant-ambiguous `posAngle` (D9) | `mdcEarthshine`, `mdcMoonBrightLimbAngle` |
| day window | local civil day from `mcSetTime`'s tz | explicit `[dayStart, dayStart+86400)`, no timezone |
| poles | +90° rejected | both poles accepted (azimuth degenerate, see Conventions) |
| phase seeding | fixed in v1 too (D7), but v2 is immune by construction | clean stateless seed |
| validation | fixed in v1 too (D16/G47) | correct from day one |
