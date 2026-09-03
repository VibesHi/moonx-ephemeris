# API reference — v2 (`src/mdc.h`, the primary surface since 2.0.0)

Stateless, C-valid, thread-safe by construction. Design record: [_analysis/05-v2-api-design.md](../_analysis/05-v2-api-design.md);
the v1 `mc*` surface ([api.md](api.md)) is deprecated and removed in 3.0.0.

## Conventions

- **Pure functions**: no objects, no lifecycle, no hidden state, no caching. Any thread, any time.
  The thread-safety claim is **proved, not asserted**: `tests/run_tsan.sh` runs this surface on
  four concurrent threads under ThreadSanitizer and fails on any race, ours or a vendored
  dependency's ([architecture.md](architecture.md) §7).
- **Units, uniformly** (owner decision V3 — one lossless native unit per dimension):
  **radians** for every angle in and out; **kilometers** for every distance; **engine-seconds**
  for time (seconds since the consumer J2000 epoch 2000-01-01T11:58:56Z —
  [time-and-coordinates.md](time-and-coordinates.md) §1); fractions and days dimensionless.
- **Accepted time domain**: −40 … +10 Julian centuries from the epoch, i.e.
  `[−126 230 400 000, +31 557 600 000]` engine-seconds ≈ years −2000 … +3000, **endpoints
  inclusive** (verified). It is the published coverage of the ΔT model the ephemeris uses; the
  ephemeris itself does not self-report limits (it returns plausible-looking values from year
  −3000 to +10000 and finite garbage at t = 1e30), so the surface enforces the domain.
- Longitude east-positive, accepted `[−π, 2π]` inclusive (the radian mirror of v1's historical
  range; values are used as-is, not wrapped); latitude north-positive `[−π/2, +π/2]` — **both
  poles valid** (a deliberate v1 difference: v1 rejects +90°). Azimuth from North, eastward,
  `[0, 2π)`.
- **At a pole the azimuth is degenerate and must not be read.** Verified: `±π/2` returns Success,
  and the altitude stays exact (at +π/2 it is the body's declination, at −π/2 its negation, less
  the Moon's topocentric parallax term). Azimuth is the formula's limit — measured across four
  instants, `(H − π) mod 2π` at the north pole and `(−H) mod 2π` at the south, `H` being the local
  hour angle, agreeing to ≤ 9·10⁻¹⁶ rad. No NaN, no error: the caller is responsible for not
  treating it as a compass bearing.
- Output ranges: longitudes/RA `[0, 2π)`; latitudes/declinations/altitudes signed; azimuth
  `[0, 2π)`; bright-limb χ `(−π, π]`; GMST `[0, 86400)`; fractions `[0, 1]`.
- **Returns**: `0` Success · `3` InvalidDate (empty range) · `5` ArgumentRange. `5` covers a
  **non-finite time, a time outside the domain above, a null output pointer, and an out-of-range
  location** — verified for each. Unlike v1's original behavior, nothing invalid is answered with
  Success. Absent rise/set events are **NaN with Success**.
- Validation applies to the **arguments**, not to the interior of a search window: a rise/set day
  or a next-rise horizon that starts inside the domain may extend past its end. Measured, one hour
  below the domain maximum, `mdcMoonRiseSet` reports events computed beyond it. Keep windows a day
  clear of the endpoints if that matters.
- Accuracy: see [Accuracy](#accuracy) below and [accuracy.md](accuracy.md). Both surfaces compute
  through the same two position funnels and the same expressions (v1 keeps its own copy of the
  layer, held in step until its removal), so positions and events are the same numbers on both —
  the phase scalars are the deliberate exception, tabulated in *Equivalence to v1* at the end.

## Functions

| function | notes |
|---|---|
| `mdcVersion(&maj, &min, &pat)` | compiled-library version; assert against `MDC_VERSION_*` header macros to catch a header/binary mismatch (sqlite idiom) |
| `mdcMoonEcliptic(t, &lon, &lat, &distKm)` | geocentric, **true ecliptic and equinox of date**, from the vendored astronomy-engine's unabridged Brown/ILE theory; distance = ratio × 384 400 km. Arcsecond-class |
| `mdcMoonEquatorial(t, &ra, &dec, &distKm)` | converted with **mean** obliquity, so it pairs a true-ecliptic longitude with a mean-obliquity rotation: α 2.54″ and δ 8.88″ from the vendored engine's own rigorous chain (the nutation-in-obliquity term). Accepted and documented, not series error |
| `mdcSunEcliptic(t, &lon, &distKm)` | **apparent** geocentric longitude (light-time, precession and nutation applied inside the engine); distance = AU × 149 597 870.7 km. No latitude out-param: the model treats solar β ≡ 0 (≤1.2″ physically) |
| `mdcElongation(t, &e)` | λ_moon − λ_sun mod 2π |
| `mdcElongationPrecise(t, &e)` | great-circle separation, folded to the waning half |
| `mdcPhaseInfo(t, &phase, &illum)` | The two instantaneous phase scalars, from ONE ephemeris evaluation. phase = e/2π (position in the cycle, exact by definition). **`illum` is `(1 + cos i)/2` from the true phase angle `i`** (`tan i = R sin ψ / (D − R cos ψ)`), not `sin²(e/2)`: agreement with the engine's independent `Astronomy_Illumination` is 0.00513 pp worst, 0.00317 pp mean (was 0.228 pp; changed 2026-09-02). Measured **0.71 µs/call** (clang −O2, arm64, best-of-7) |
| `mdcMoonAge(t, &ageDays)` | Days since the **actual** preceding new moon — USNO's own definition — not `phase·29.53`, which drifts from it by up to 18.46 h across a single lunation (22.64 h sampled hourly over 2020–2030). Carries the new-moon solver's accuracy: worst 35.29 s vs USNO, of which ±30 s is USNO's rounding. **This is a search, not a getter**: measured 13.6 µs/call, about 19× `mdcPhaseInfo`. Split out of `mdcPhaseInfo` on 2026-09-03 (design note [_analysis/08](../_analysis/08-v2-phase-scalars-split.md)) precisely so callers who want only phase and illumination do not pay for it |
| `mdcEarthshine(t, &frac)` | **corrected v1 "planetshine"**: illuminated fraction of Earth seen from the Moon = `(1 − cos i)/2`, maximal at new moon. Exact complement — `earthshine + illum == 1.0` bit-for-bit (verified). The v1 display curve is `pow(illum, 1.25)` if a caller wants it |
| `mdcMoonHorizontal(t, lon, lat, &alt, &az)` | topocentric altitude, no refraction (same convention as v1). The parallax correction is altitude-only on a spherical Earth: ≤ 0.54′ of error above the horizon, and the ≤ 0.20′ topocentric **azimuth** shift is not applied at all |
| `mdcSunHorizontal(t, lon, lat, &alt, &az)` | geometric, no refraction; solar parallax (8.8″) not applied |
| `mdcMoonBrightLimbAngle(t, lon, lat, &χ)` | **corrected v1 "posAngle"**: zenith-referenced bright-limb position angle, full-quadrant atan2, (−π, π], positive toward increasing azimuth; verified against an independent vector derivation |
| `mdcMoonRiseSet(dayStart, lon, lat, &rise, &set)` | events in the **explicit** window `[dayStart, dayStart+86400)` — the caller defines the day; no timezone anywhere in v2. Convention (**changed 2026-09-02**): apparent **upper limb** per USNO — Moon topocentric centre at −(34′ + asin(1737.4 km / distance)) |
| `mdcSunRiseSet(dayStart, lon, lat, &rise, &set)` | same window semantics; Sun centre at −50′ (34′ refraction + 16′ mean semidiameter) |
| `mdcMoonNextRise(from, lon, lat, &rise)` | first rise within a flat **30 h** horizon; NaN when none. (The header comment used to say "~25 h" against a 30 h code horizon; it was corrected after the audit and now states the flat 30 h, widened because the Moon can stay down longer than 24 h at high latitude) |
| `mdcNextPhaseAfter(from, &when, &kind)` | next quarter event strictly after `from`; kinds 0 new / 1 FQ / 2 full / 3 LQ. **No v1 seed skip** (D7-immune by design, proven in tests) |
| `mdcPhasesInRange(t0, t1, out[], cap, &n)` | batch form; `InvalidDate` when t1 ≤ t0. **If n == cap the range may hold more** — continue from `out[n-1].when + 60` (documented idiom; truncation is not an error) |
| `mdcMostRecentNewMoon(t, &when)` | new moon at/before t. The solver now exits on the **residual** (elongation under 0.1″) instead of on step size, which used to stop ~50 s short of its own root (D14), and is bounded at 60 iterations. Measured on the bit-equal v1 path: worst \|engine − USNO\| **35.29 s** over 2020–2030, probed at four offsets past each new moon (+1 h, +2 d, +14 d, +28 d), of which ±30 s is USNO's minute rounding |
| `mdcNextZodiacIngress(from, &when, &boundary)` | next tropical 30°-multiple crossing; boundary is the exact multiple in radians |
| `mdcLunarDayNumber(t, lon, lat, &day)` | traditional lunar day: 1 at the new moon, +1 per moonrise, counted on the same upper-limb definition as rise/set. The heaviest call in the library — ~700 probes, ≈0.4 ms |
| `mdcNextLunarDayStart(from, lon, lat, &when)` | earlier of next new moon / next moonrise; NaN propagates in polar night |
| `mdcGmst(t, &seconds)` | GMST seconds in [0, 86400). The +64.18 s bias (D5) is gone: verified GMST(2000-01-01 12:00:00 UTC) = 67310.548 s, the published value exactly. It stays **mean** sidereal time by owner decision — the equation of the equinoxes, measured at 0.65 s against the vendored engine's apparent sidereal time (1068 samples), is not applied |

## Accuracy

Measured 2026-09-02 on this surface; the full budget is in [accuracy.md](accuracy.md).

| quantity | measured |
|---|---|
| phase instants vs USNO 2020–2030 (n=545) | **92.8 % (506/545) exact to USNO's published minute**, 100 % within ±1 min. **RAW** mean +0.0793 min, RMS 0.2987, range −0.58…+0.64; **ROUNDED** mean +0.0642, RMS 0.2675, range −1.00…+1.00. Per kind (ROUNDED): new +0.044, first quarter +0.117, full +0.059, last quarter +0.037 |
| phase instants, 1997 (n=50) / all goldens (n=595) | 90.0 % exact, RAW mean −0.0808 min, RMS 0.3204 / 92.6 % exact, RAW mean +0.0658, RMS 0.3006 |
| Sun longitude at USNO 2026 equinox/solstice instants | worst 1.57″ — about 1″ of that is USNO's own minute rounding (the Sun moves ≈2.5″/min) |
| Moon–Sun elongation at USNO new moons | worst 0.00495°, which is **oracle-limited**: ±0.5 min of USNO rounding is ±0.0042° at 12.19°/day |
| rise/set vs the USNO grid (5 locations × 8 dates 2024–2027, incl. 70°N) | sun rise mean +0.04 (worst +0.58) min, sun set +0.08 (+0.52), moon rise −0.05 (−0.50), moon set +0.11 (+0.48); worst case anywhere 35 s; **presence disagreements with USNO: 0** |
| illuminated fraction vs the engine's independent `Astronomy_Illumination` | 0.00513 pp worst, 0.00317 pp mean |

**Two comparison methods, always labelled.** **RAW** is the engine instant minus USNO's published
instant; USNO publishes rounded minutes, so ±0.5 min of any RAW spread is the oracle's own
quantisation. **ROUNDED** rounds the engine instant to the nearest minute in absolute UT first and
subtracts the same published instant — the "does a reader see the same printed minute?" statistic,
and the one the minute-exact percentages count. Both are legitimate; mixing them unlabelled is what
the post-refactor audit found in these docs, so every phase-instant mean and RMS now names its
method. (The distinction is specific to the phase-instant oracle; the rise/set row above is a
different comparison and carries no such label.)

**v1 scores higher than v2 on phase instants.** Over the same 2020–2030 goldens the v1 enumerator is
**94.5 %** minute-exact against v2's 92.8 % (v1 RAW mean +0.0580, RMS 0.2925, range −0.56…+0.61;
v1 ROUNDED mean +0.0440, RMS 0.2346). Same core, same positions — the two differ only in solver
seeding, and the gap is a fraction of the oracle's own rounding. v2 is the better *surface*; it is
not the more accurate one here.

Per-output honesty — different outputs sit in different accuracy classes, and the gap is frame
difference, not series error:

- **Ecliptic** positions (`mdcMoonEcliptic`, `mdcSunEcliptic`) are arcsecond-class.
- **Equatorial** outputs carry up to ~9″ of pure frame difference (α 2.54″, δ 8.88″), because
  `e2q` rotates by the **mean** obliquity while the ephemeris returns true-of-date coordinates.
- **Horizontal** altitude carries 42.5″ (0.71′) of the same, worth about 7 s of rise/set time; our
  GMST minus the engine's apparent sidereal time is 0.65 s. Keeping the mean-obliquity +
  mean-sidereal pairing is a decision taken **by measurement**, not by inheritance.
- **ΔT is the dominant long-term error term and it grows.** The engine's default Espenak/Meeus
  model returns 75.05 s for 2026 where the actual TT−UTC is 69.184 s: +5.87 s, and +8.41 s by
  2030, +15.54 s by 2040, +23.78 s by 2050 (it was −5.34 s in 2000 and crossed zero around 2017,
  where it is +0.81 s). The
  model extrapolates a rotation slowdown that stalled after ~2005. Inside today's accuracy, but it
  degrades every year.
- **Not yet measured against JPL Horizons.** The comparison rig exists but the fetch is
  TLS-blocked in this sandbox, so that acceptance criterion is **outstanding**, not met. Every
  number above is against USNO or against the vendored engine's own rigorous chain.

## Usage (C or C++)

```c
#include "src/mdc.h"

double phase, age, illum;
if (mdcPhaseInfo(unixSeconds - 946727936.0, &phase, &illum) == 0) {
    /* ... */
}
```

## Equivalence to v1 (tested, `tests/v2_tests.cpp`)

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
