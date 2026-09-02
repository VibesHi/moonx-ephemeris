# API reference — v2 (`src/mdc.h`, the primary surface since 2.0.0)

Stateless, C-valid, thread-safe by construction. Design record: [_analysis/05-v2-api-design.md](../_analysis/05-v2-api-design.md);
the v1 `mc*` surface ([api.md](api.md)) is deprecated and removed in 3.0.0.

## Conventions

- **Pure functions**: no objects, no lifecycle, no hidden state, no caching. Any thread, any time.
- **Units, uniformly** (owner decision V3 — one lossless native unit per dimension):
  **radians** for every angle in and out; **kilometers** for every distance; **engine-seconds**
  for time (seconds since the consumer J2000 epoch 2000-01-01T11:58:56Z —
  [time-and-coordinates.md](time-and-coordinates.md) §1); fractions and days dimensionless.
- Longitude east-positive, accepted `[−π, 2π]` (the radian mirror of v1's historical range;
  values are used as-is, not wrapped); latitude north-positive `[−π/2, +π/2]` — **both poles
  valid** (a deliberate v1 difference: v1 rejected +90°). Azimuth from North, eastward, `[0, 2π)`.
- Output ranges: longitudes/RA `[0, 2π)`; latitudes/declinations/altitudes signed; azimuth
  `[0, 2π)`; bright-limb χ `(−π, π]`; GMST `[0, 86400)`; fractions `[0, 1]`.
- **Returns**: `0` Success · `3` InvalidDate (empty range) · `5` ArgumentRange (non-finite input,
  null output pointer, out-of-range location). Unlike v1, non-finite inputs are **rejected**, not
  silently propagated. Absent rise/set events are **NaN with Success**.
- Accuracy: identical to v1 today — the same truncated series drives both surfaces
  ([accuracy.md](accuracy.md)); the accuracy phase upgrades both at once through the core.

## Functions

| function | notes |
|---|---|
| `mdcVersion(&maj, &min, &pat)` | compiled-library version; assert against `MDC_VERSION_*` header macros to catch a header/binary mismatch (sqlite idiom) |
| `mdcMoonEcliptic(t, &lon, &lat, &distKm)` | geocentric, equinox of date; distance = ratio × 384 400 km |
| `mdcMoonEquatorial(t, &ra, &dec, &distKm)` | via mean obliquity (no nutation) |
| `mdcSunEcliptic(t, &lon, &distKm)` | geometric longitude; distance = AU × 149 597 870.7 km. No latitude out-param: the model treats solar β ≡ 0 (≤1.2″ physically) |
| `mdcElongation(t, &e)` | λ_moon − λ_sun mod 2π |
| `mdcElongationPrecise(t, &e)` | great-circle separation, folded to the waning half |
| `mdcPhaseInfo(t, &phase, &age, &illum)` | phase = e/2π; age = phase·29.53 mean days; illum = sin²(e/2) |
| `mdcEarthshine(t, &frac)` | **corrected v1 "planetshine"**: illuminated fraction of Earth seen from the Moon = cos²(e/2) (max at new moon). The v1 display curve is `pow(illum, 1.25)` if a caller wants it |
| `mdcMoonHorizontal(t, lon, lat, &alt, &az)` | parallax-corrected altitude, no refraction (same convention as v1) |
| `mdcSunHorizontal(t, lon, lat, &alt, &az)` | geometric, no refraction |
| `mdcMoonBrightLimbAngle(t, lon, lat, &χ)` | **corrected v1 "posAngle"**: zenith-referenced bright-limb position angle, full-quadrant atan2, (−π, π], positive toward increasing azimuth; verified against an independent vector derivation |
| `mdcMoonRiseSet(dayStart, lon, lat, &rise, &set)` | events in the **explicit** window `[dayStart, dayStart+86400)` — the caller defines the day; no timezone anywhere in v2 |
| `mdcSunRiseSet(dayStart, lon, lat, &rise, &set)` | same window semantics |
| `mdcMoonNextRise(from, lon, lat, &rise)` | first rise within ~25 h; NaN when none |
| `mdcNextPhaseAfter(from, &when, &kind)` | next quarter event strictly after `from`; kinds 0 new / 1 FQ / 2 full / 3 LQ. **No v1 seed skip** (D7-immune by design, proven in tests) |
| `mdcPhasesInRange(t0, t1, out[], cap, &n)` | batch form; `InvalidDate` when t1 ≤ t0. **If n == cap the range may hold more** — continue from `out[n-1].when + 60` (documented idiom; truncation is not an error) |
| `mdcMostRecentNewMoon(t, &when)` | new moon at/before t (v1-equivalent solver semantics for now) |
| `mdcNextZodiacIngress(from, &when, &boundary)` | next tropical 30°-multiple crossing; boundary is the exact multiple in radians |
| `mdcLunarDayNumber(t, lon, lat, &day)` | traditional lunar day: 1 at the new moon, +1 per moonrise |
| `mdcNextLunarDayStart(from, lon, lat, &when)` | earlier of next new moon / next moonrise; NaN propagates in polar night |
| `mdcGmst(t, &seconds)` | GMST seconds in [0, 86400); carries the same +64.18 s bias as v1 until the accuracy phase (D5) |

## Usage (C or C++)

```c
#include "src/mdc.h"

double phase, age, illum;
if (mdcPhaseInfo(unixSeconds - 946727936.0, &phase, &age, &illum) == 0) {
    /* ... */
}
```

## Equivalence to v1 (tested, `tests/v2_tests.cpp`)

Positions, elongations, phase info, GMST, horizontal coordinates, matched-window rise/set,
most-recent new moon, zodiac ingress and lunar-day values are **bit-equal** to v1 for identical
inputs. Phase events agree within the shared 60 s solver tolerance. The deliberate differences:
input validation (D16 fixed here), explicit day windows (no D4 anchor), no D7 seed skip, both
poles accepted, and the two corrected functions above.
