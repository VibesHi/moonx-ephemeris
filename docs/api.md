# API reference — v1 `src/mcapi.h` (DEPRECATED)

> Deprecated as of 2.0.0; removed in 3.0.0. New integrations use the stateless v2 surface —
> [api-v2.md](api-v2.md). Everything below is v1's contract as it stands, including the quirks v1
> deliberately keeps until it is removed.

**Changed 2026-09-02, in the 2.0.0 line (the accuracy phase).** v1 computes through the same two
repaired position funnels as v2 and carries the same solver and validation fixes in its own copy of
the layer, so these are behavior changes for existing embedders, not doc edits. A reader diffing
against an older vendored copy should expect:

| # | change | was | is |
|---|---|---|---|
| 1 | rise/set day window (D4) | anchored on the engine's noon-based origin, so 00:00–11:59 local queries returned the **previous** day | the local **civil** day `[local midnight, +24 h)` |
| 2 | rise/set without `mcSetTime` (G52) | Success, silently computing the 2000-01-01 epoch day | **`InvalidDate` (3)** — see the Requires column |
| 3 | invalid input (D16, G34/G47) | NaN/±inf and any time accepted; NaN propagated *with Success* | `ArgumentRange` (5) for non-finite **and** out-of-domain values |
| 4 | `mcInit(nullptr)` (G49) | dereferenced the null and crashed | `InvalidObject` (2) |
| 5 | positions (D1, D2) | truncated in-repo series (Moon λ RMS 74″; Sun +29.8″, no aberration) | the vendored astronomy-engine — every position, event time and rise/set value moves |
| 6 | rise/set convention (D10) | geometric altitude 0 of the body's **centre** | apparent **upper limb**, USNO's own definition |
| 7 | sidereal time (D5) | constant +64.18 s bias on GMST/LMST and every horizontal position | UT-based; matches the published GMST exactly |

Also fixed here: D3 (stale planetshine cache), D6 (sun-horizontal cache never engaged), D7 (phase
seed skip), D8 (ambiguous `Complete`), D11 (obliquity cubic sign), D12 (uninitialized `timeZone`),
D14 (new-moon solver stopping ~50 s short of its own root). Deliberately **not** changed in v1:
the age formula, the illuminated-fraction formula and `posAngle` (D9) — see
[Pinned in v1 on purpose](#pinned-in-v1-on-purpose).

Conventions (details in [time-and-coordinates.md](time-and-coordinates.md)):

- **Time** parameters/results: seconds since the consumer J2000 epoch (Unix ms − 946727936000).
  **Accepted domain** (new): −40 … +10 Julian centuries from that epoch, i.e.
  `[−126 230 400 000, +31 557 600 000]` seconds ≈ years −2000 … +3000, **endpoints inclusive**
  (verified). It is the published coverage of the ΔT model the ephemeris uses; outside it no
  accuracy statement holds, so the value is rejected rather than answered. NaN and ±inf fail the
  same comparison and are rejected by it.
- **Angles**: radians unless stated. Azimuth from North, eastward, [0, 2π).
- **Return**: `int(mcStatus)` — `0 Success, 1 Complete, 2 InvalidObject, 3 InvalidDate,
  4 LocationRequired, 5 ArgumentRange`. Out-params are unspecified on failure (NaN outputs come
  *with* Success and mean "event does not occur").
- **Requires** column: T = `mcSetTime` first (else 3), L = `mcSetLocation` first (else 4). When
  both are missing, the code reported is whichever the function checks first — verified:
  `mcGetMoonHorizontalPosition` reports 4, `mcMoonGetRiseSet`/`mcGetSunRiseSet`/`mcGetRiseCount`
  report 3.
- Defect IDs (D#) refer to the register in
  [`_analysis/00-current-state.md`](../_analysis/00-current-state.md) §10; gap IDs (G#) to
  [`_analysis/07-calculation-audit.md`](../_analysis/07-calculation-audit.md) §2.

## Lifecycle

| function | contract |
|---|---|
| `mcGetApiBufferSize()` | bytes to allocate for an engine object (264 with clang/arm64, re-verified 2026-09-02 — compiler-dependent, always query). Returns the size, not a status. |
| `mcInit(buf)` | placement-constructs the object; Success. **`mcInit(nullptr)` returns `InvalidObject` (2) since 2026-09-02** (G49) — it used to dereference the null pointer. Buffer alignment and size stay caller preconditions (not portably checkable): malloc/`new char[]` is suitably aligned. |
| `mcDestroy(buf)` | destructs; Success, or InvalidObject if the signature is absent. All other calls also fail InvalidObject on an uninitialized/corrupt buffer (verified on a zeroed buffer). |

## Setup

| function | requires | contract |
|---|---|---|
| `mcSetLocation(lonDeg, latDeg)` | – | Longitude **degrees**, East positive, accepted range **[−180, 360)** with values > 180 wrapped by −360; latitude **[−90, +90)** — note +90 is rejected, −90 accepted (verified; quirk, and a deliberate v1/v2 difference). **Non-finite values are rejected with `ArgumentRange` since 2026-09-02** (D16); they used to pass every comparison and poison later results. Invalidates location-dependent caches. |
| `mcSetTime(secondsSinceJ2000, tzHours)` | – | Rejects non-finite and out-of-domain times with `ArgumentRange` (D16/G47 — the 2023 removal of the ±100 y clamp left *no* gate at all; verified: domain endpoints accepted, one second beyond either end rejected). `tzHours` must be finite but is otherwise unchecked (999 is accepted, verified); it only anchors the local-day window for rise/set-family calls. Invalidates **all** time-dependent caches — planetshine included since D3 was fixed. |

## Sidereal time

| function | requires | outputs |
|---|---|---|
| `mcGetGlobalStellarTime(&gst)` | T | GMST in **seconds** [0, 86400). **The +64.18 s bias (D5) is gone since 2026-09-02**: verified GMST(2000-01-01 12:00:00 UTC) = 67310.548 s, the published value exactly. This is **mean** sidereal time by owner decision — it excludes the equation of the equinoxes, measured at 0.65 s against the vendored engine's apparent sidereal time (1068 samples). |
| `mcGetLocalStellarTime(&lst)` | T, L | GMST + longitude·86400/2π (sidereal seconds) — exact by definition, same bias fix. **Not normalized**: measured over one day, it runs to −42 930 s at longitude −179° and +129 330 s at +179°; downstream use wraps via `norm`. |

## Moon position

| function | requires | outputs |
|---|---|---|
| `mcGetEclipticPosition(&lon, &lat, &dist)` | T | Moon geocentric λ [0,2π), β (signed, ~±5.3°), distance in units of 384 400 km. **Source changed 2026-09-02** (D1): the vendored astronomy-engine's unabridged Brown/ILE theory replaced the 14-term truncation (λ mean −15″, RMS 74″, extremes ±270″ against JPL DE441). True ecliptic and equinox of date; ecliptic output is arcsecond-class ([moon-position.md](moon-position.md), [accuracy.md](accuracy.md)). |
| `mcGetEquatorialPosition(&ra, &dec, &dist)` | T | α [0,2π), δ signed, same distance. Converted with **mean** obliquity, so it pairs a true-ecliptic longitude with a mean-obliquity rotation: measured against the vendored engine's own rigorous chain, α differs by 2.54″ and δ by 8.88″ (the nutation-in-obliquity term). Accepted and documented, not a series error. |
| `mcGetMoonHorizontalPosition(&alt, &az, &posAngle)` | T, L | Topocentric altitude (altitude-only, spherical-Earth parallax — measured ≤ 0.58′ of error above the horizon; the ≤ 0.21′ topocentric **azimuth** shift is not applied at all), **no refraction**; azimuth from North; and a quadrant-ambiguous "position angle" [0, π] (D9, observed range 0.165–2.983 rad over 30 days) — **pinned in v1, decorative**; the corrected quantity is v2's `mdcMoonBrightLimbAngle`. The header used to name this out-param `posAngleDeg` although the value is in **radians**; the misnomer was **fixed after the audit** — `mcapi.h` names it `posAngleRad` now and says in a comment that the value is the quadrant-ambiguous D9 formula. A parameter name is not part of the ABI, so no embedder's build changes; the *value* stays pinned. |

## Sun

| function | requires | outputs |
|---|---|---|
| `mcGetSunHorizontalPosition(&alt, &az, &dist)` | T, L | Geometric altitude (no refraction; solar parallax, 8.8″, still not applied), azimuth from North, distance in **AU**. **Now actually cached** — D6 fixed 2026-09-02: the getter set the geocentric bit instead of its own, so the cache never engaged and the value was recomputed on every call (results were correct, and ~700 recomputes were paid per `mcGetRiseCount`). |
| `mcGetSunRiseSet(&rise, &set)` | T, L | First sunrise/sunset in the **local civil day** window `[local midnight, +24 h)` — **changed 2026-09-02** (D4/G21), previously noon-anchored. **`T` is now enforced** (G52): without `mcSetTime` this returns `InvalidDate` instead of silently answering for the 2000-01-01 epoch day. NaN + Success when no event. Convention: apparent **upper limb** per USNO — the centre at −50′ (34′ refraction + 16′ mean semidiameter). Measured vs the USNO grid: rise mean +0.04 min (worst +0.58), set mean +0.08 min (worst +0.52); before the fix, rise mean +5.11 (worst +16.13) and set mean −7.01 (worst −17.76) ([rise-set.md](rise-set.md)). |

## Phase scalars (geocentric, location-free)

| function | requires | outputs |
|---|---|---|
| `mcGetElongation(&e)` | T | λ_moon − λ_sun mod 2π. The library's core scalar. |
| `mcGetElongationPrecise(&e)` | T | Great-circle Moon–Sun separation (includes β), folded to 2π−e when waning; near new moon bottoms out at ≈\|β\| instead of 0. |
| `mcGetPhaseInformation(&phase, &age, &lum)` | T | phase = e/2π ∈ [0,1). age = phase·29.53 **mean** days and lum = sin²(e/2) — **both kept on purpose**: they are v1's documented formulas, and a deprecated surface's outputs are frozen, so the corrections ship on v2 instead of redefining these. Neither is the physical quantity: measured hourly through 2026 against v2's corrected pair, this `age` is up to **22.50 h** from the time actually elapsed since the new moon, and this `lum` up to **0.211 pp** from the illuminated fraction. Use [`mdcPhaseInfo`](api-v2.md) when the physical value matters. |
| `mcGetPhaseInformationPrecise(...)` | T | Same, lum from the precise elongation (so it carries β but still not the phase angle). |
| `mcGetRelativePlanetshine(&p)` | T | = lum^1.25 (\|sin(e/2)\|^2.5). Misnamed — brightest at **full** moon; a display heuristic, not earthshine (the physical quantity is v2's `mdcEarthshine`). **Stale-cache bug D3 fixed 2026-09-02**: `mcSetTime` now invalidates it (verified: 0.000000 at the 2026-01-18 new moon, then 1.000000 after setting the 2026-01-03 full moon; it used to return the first-ever value for the life of the object). |

## Moon rise/set and lunar days

| function | requires | outputs |
|---|---|---|
| `mcMoonGetRiseSet(&rise, &set)` | T, L | First moonrise/set in the **local civil day** window (D4, as for the Sun), with **`T` now enforced** (G52). NaN + Success when absent (polar cases verified). Coarse latitude-dependent scan, then bisection to 15 s brackets. Convention: apparent upper limb — topocentric centre at −(34′ + asin(1737.4 km / distance)). Measured vs the USNO grid: rise mean −0.05 min (worst −0.50), set mean +0.11 min (worst +0.48) — it was rise mean +5.12 (worst +20.87) and set mean −7.40 (worst −23.05) — and **presence** now agrees with USNO on every row (3 disagreements before). Worst case anywhere in the grid, 70°N rows included: 35 s. |
| `mcMoonGetNextRise(dateFrom, &rise)` | L | First moonrise after `dateFrom` within a flat **30 h** horizon (G23 — it was 24 h + 2 latitude steps, i.e. 24.25 h at high latitude where the Moon can stay down longer than that); NaN when none. `dateFrom` is validated (non-finite/out-of-domain → 5). Does not need `mcSetTime` (verified); the stored tz is irrelevant here. |
| `mcGetNewMoon(&when)` | T | Most recent new moon at/before the set time. **D14 fixed 2026-09-02**: the solver exits on the **residual** (elongation driven under 0.1″) instead of on step size, which used to leave it ~50 s short of its own root, and it is now bounded at 60 iterations. Measured vs USNO new moons 2020–2030, probed at four offsets past each new moon (+1 h, +2 d, +14 d, +28 d): worst \|engine − USNO\| **35.29 s**, of which ±30 s is USNO's own minute rounding. (The older 32.6 s came from a narrower 2024–2026 sample.) Cached per time. |
| `mcGetRiseCount(&count)` | T, L | Current **lunar day number** (1-based): 1 + moonrises since the last new moon, via an hourly altitude scan ([moon-days-and-zodiac.md](moon-days-and-zodiac.md) §1). The scan now uses the same upper-limb definition as rise/set (it counted geometric centre crossings before), so "a moonrise" means one thing across the API. |
| `mcGetNextMoonDayStart(dateFrom, &t)` | L | Next lunar-day boundary: min(next new moon, next moonrise). **Can return NaN** at high latitudes (propagated from next-rise). Does not need `mcSetTime` (verified); `dateFrom` is validated. **Hang fixed after the audit**: the forward new-moon probe is bounded (at most eight passes) and now checks `SetTime`'s status — while it ignored it, a `dateFrom` near the top of the supported domain made every probe be rejected, so the cached new moon never moved and the loop spun forever on valid input. Near that edge the new-moon candidate simply drops out and the answer is the next moonrise (NaN if there is none); pinned by `api_next_moon_day_start_terminates_at_the_domain_edge`. |

## Zodiac

| function | requires | outputs |
|---|---|---|
| `mcGetNextMoonZodiacLon(dateFrom, &occurTime, &lon)` | – (self-contained apart from `dateFrom` validation) | Next tropical-zodiac ingress of the Moon after `dateFrom`: `lon` = the 30° boundary (radians, exact multiple), `occurTime` within 2.5 s of the engine's crossing (bracket tightened 60 s -> 5 s, audit G26). Ingress times now inherit the fixed ephemeris rather than the truncated series. |

## Phase-event enumeration

| function | requires | contract |
|---|---|---|
| `mcEnumeratePhases(start, end)` | – | Stores the range; `InvalidDate` when end ≤ start, `ArgumentRange` for non-finite or out-of-domain endpoints (D16/G47 — NaN endpoints used to produce a cursor no range check could stop). Resets the cursor. tz irrelevant. |
| `mcNextPhase(&when, &kind)` | after Enumerate | Next quarter event: kind 0 new / 1 first-quarter / 2 full / 3 last-quarter, cycling. Returns Success per event; `Complete` (=1) at the end. **D8 fixed 2026-09-02**: every `Complete` now carries a converged event, so the "unwritten garbage" flavor is gone — but the event may still lie **past `end`**, so range-check it. **D7 fixed 2026-09-02**: the quarter index is folded into [0, 4), so no seeding near a lunation edge skips events (measured over 2020–2030: 69 starts fell in the bad window and 23 of those skipped events — up to three, about 22 days). Accuracy, measured on this surface against USNO 2020–2030 (545 events): **515/545 (94.5 %) exact to USNO's published minute, all 545 within ±1 min**; **RAW** (engine instant − USNO's published instant) mean **+0.0580 min**, RMS **0.2925**, range −0.56…+0.61; **ROUNDED** (engine instant rounded to the nearest minute in absolute UT − the same published instant) mean **+0.0440**, RMS **0.2346**, range −1.00…+1.00. USNO publishes minute-rounded instants, so ±0.5 min of the RAW spread is the oracle's own quantisation. Note that v1 currently scores **higher** here than v2 (94.5 % against 92.8 % — [api-v2.md](api-v2.md)): the two surfaces share the core and the positions and differ only in solver seeding, so the gap is a fraction of the oracle's rounding, not a verdict on either. Before the accuracy phase, on the same goldens: mean +1.640 min, RMS 3.008, range −5…+7 min, 12.8 % minute-exact — figures that predate the RAW/ROUNDED split, with the method not recorded, so read the percentage rather than the mean. |

## Pinned in v1 on purpose

These are not oversights; they are v1's frozen contract, all corrected on the v2 surface:

| kept | why | v2 replacement |
|---|---|---|
| `age = phase·29.53` | v1's documented formula, and a deprecated surface's outputs are frozen | `mdcPhaseInfo`'s `ageDays` (real elapsed time since the new moon) |
| `lum = sin²(e/2)` | same rule | `mdcPhaseInfo`'s `illuminatedFraction` (from the true phase angle) |
| the `posAngle` **value** (D9) | the corrected quantity has a different range and sign convention, so it is a **different function**, not a repair of this one. Its *name* was a separate matter and is no longer pinned: the out-param was renamed `posAngleDeg` → `posAngleRad` after the audit, a parameter name binding nothing that an embedder links against | `mdcMoonBrightLimbAngle(…, double* angleRad)` |
| the name "planetshine" | a frozen surface does not rename its exported symbols; the right name exists on v2 | `mdcEarthshine` |

The header's own comments were corrected after the audit, so `mcapi.h` no longer contradicts this
page: the `// NaN - …does not rise or set this day` note now sits above **each** rise/set function
naming its own body (it used to be a Moon-worded copy-paste above `mcGetSunRiseSet`), and both
comments state the `mcSetTime` requirement and the local **civil**-day window.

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

Every call returns a status; the skeleton omits the checks for brevity, but with input validation
now real (rows 2–4 above), ignoring them is how a caller misses a rejected time or a missing
`mcSetTime` before a rise/set query.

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
