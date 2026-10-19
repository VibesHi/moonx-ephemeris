# Astrology extension: planets, stations, eclipses, chart math (plan)

Status: **PLAN, revision 2 (2026-10-20). Awaiting the owner's approvals in §4. Nothing in `src/`
has changed.** Branch `feat/astrology-extension`, from `master` `efae30d` (3.1.0).

Every number below was **measured in this session**, or is quoted from a source fetched in this
session and cited where it appears. The rigs are committed in [16-probes/](16-probes/README.md).
Section 8 lists what was not measured. Section 4 lists the decisions that are the owner's;
each has a recommendation, and none is taken here.

---

## 0. Phase 0 record

### 0.1 Read

The library's contract and docs at `efae30d` (3.1.0), this branch's base.

### 0.2 Time scale

The library converts Unix time (UTC) to engine seconds via `t = unix − 946727936`,
i.e. UT = (t − 64)/86400.

### 0.3 Initial scope

| area | quantity |
|---|---|
| A, planets | Mercury–Pluto apparent ecliptic longitude of date |
| B, stations and shadows | changes of sign of the longitude rate and crossings of the station longitudes |
| C, eclipses | kind and instant of greatest eclipse |
| D, chart math | obliquity, nutation, sidereal time, Ascendant and MC, Placidus, Porphyry and Whole Sign houses, polar fallback, Lahiri ayanamsa and mean lunar node |
| F, crossings | Sun sign ingresses and the Moon crossings already served by `mdcNextMoonLongitude` |

### 0.4 Frame check (required by the brief) — measured

Rig: `frame_probe.cpp`, 9 872 instants over 2020–2030, our internals against AE v2.1.19 compiled
here. Arcseconds.

| quantity | mean | RMS | worst | reading |
|---|---|---|---|---|
| `mdcSunEcliptic` λ − AE apparent (`GeoVector`, aberration → ECT) | −0.004 | **0.242** | −0.356 | **same frame: apparent, of date** |
| `mdcMoonEcliptic` λ, β − AE `GeoVector(Moon)` → ECT | 0 | **0** | 0 | **bit-identical** — AE applies no light-time to the Moon either |
| `mdcLmst` (mean) as RAMC − AE GAST | +0.30 | **11.44** | **+17.15** | the equation of the equinoxes; **mean, not apparent** |
| RAMC (LMST + IAU 1980 lead Δψ cos ε) − AE GAST | +0.053 | 0.110 | +0.195 | |
| library-native RAMC (LMST + 2000B Δψ cos ε_true) − AE GAST | +0.055 | **0.055** | +0.069 | the constant is GMST-1982 vs AE's ERA-based GMST |
| true obliquity: IAU 1980 + lead Δε − library (IAU 2006 + 2000B) | +0.044 | 0.044 | +0.062 | |
| Δψ: IAU 1980 (4 terms) − library (IAU 2000B, 5 terms) | −0.002 | 0.104 | −0.163 | |
| mean node: Meeus 47.7 − IERS 2010 eq. 5.43 Ω (already in `nutation.cpp`) | +0.588 | 0.598 | +0.789 | |

What a frame mismatch costs on the chart angles (vs AE's apparent chain, same latitudes):

| Ascendant at latitude | mean ST + mean ε (no nutation) | IAU 1980 terms | library-native |
|---|---|---|---|
| 0° | RMS 11.5″, worst 18.7″ | 0.11″ / 0.21″ | 0.055″ / 0.075″ |
| 35° | 12.4″ / 26.8″ | 0.12″ / 0.32″ | 0.057″ / 0.107″ |
| 65° | 38.1″ / **264.5″** | 0.31″ / 3.08″ | 0.117″ / 1.054″ |

The Midheaven behaves like the 0° row: 11.5″ RMS uncorrected, 0.11″ with IAU 1980 terms, 0.055″ native.

**Findings.**

1. The engine Sun and AE's planets are in the same frame.
2. The engine Moon is **true-of-date with no light-time**, as `mdc.h` says. AE's Moon is
   identical, so AE-based charts already mix an apparent Sun and planets with a light-time-free
   Moon. The cost is G11's omitted ≈0.7″, measured end to end against JPL apparent positions in
   _analysis/11 (Moon λ RMS 0.84″ over 2020–2030). Applying light-time alone makes that worse,
   0.84″ → 1.27″ (_analysis/11 §4). **Recommendation: no change.** The Moon stays as published
   and the residual is documented for chart use.
3. `mdcLmst` is mean. Charts need apparent sidereal time: 17″ of RAMC becomes up to 45″ of
   Ascendant at 54°N and 265″ at 65°N.
4. Swapping IAU 1980 terms for the library's IAU 2000B/2006 moves the angles by
   ≤ 0.5″ at mid-latitudes and ≤ 3″ at 65°N, and the node by 0.6″.

### 0.5 The pinned example chart, recomputed on the library-native chain

Rig: `charts_probe.cpp`. Planets from AE, Sun/Moon from the engine, angles and node
library-native.

**Example chart** (1992-11-20 08:00 UT, London) against a **fresh** Horizons fetch, apparent
ecliptic of date (q31). The pinned JPL values match the fresh planet-centre values
(199…999) to every printed digit, so they are genuine. Δλ, ours − JPL: Sun +0.25″, Moon −1.09″,
Mercury **+7.04″**, Venus +2.18″, Mars −1.83″, Jupiter −1.69″, Saturn −0.13″, Uranus −6.55″,
Neptune +1.23″, Pluto +2.00″. All under 10″.


**A correction to the brief.** It says stations are pinned "vs published almanacs to the minute".

§1.2 shows the minute is not attainable with this ephemeris class for the outer planets.


---

## 1. Measurements that drive the decisions

### 1.1 astronomy-engine's planets against JPL DE441

Rig: `compare_planets.py`. Barycentres 1…9 (DE441 has its full span for them; Pluto barycentre vs
centre is 0.07″ at 30 au).

**Narrow, 2020–2030 daily (n = 3 654):** apparent ecliptic of date (q31). Horizons' q31 is
"IAU76/80 ecliptic-of-date", which over this span differs from the library's IAU 2006/2000B frame
by less than the Sun's 0.24″ above. Arcseconds.

| body | mean λ | RMS λ | worst λ | RMS β |
|---|---|---|---|---|
| Mercury | −0.14 | 2.54 | +9.45 | 1.38 |
| Venus | −0.20 | 2.98 | −20.49 | 1.74 |
| Mars | +0.11 | 1.78 | +11.79 | 1.83 |
| Jupiter | −1.58 | 3.16 | −6.63 | 1.79 |
| Saturn | −4.54 | 6.00 | −10.68 | 8.63 |
| Uranus | +0.82 | 2.11 | +4.33 | 5.14 |
| Neptune | **+12.05** | **12.19** | +15.64 | 9.39 |
| Pluto | −1.28 | 1.33 | −2.18 | 0.48 |

**Wide, the whole domain every 100 d (n = 18 263 per body).** Astrometric ICRF RA/Dec (q1)
against AE's light-time-corrected EQJ vector, as a great-circle separation. **No precession model
enters this comparison.** That matters: q31's IAU 1976/1980 frame would itself drift from
IAU 2006 over millennia. Values are RMS per 500-year bin, arcseconds.

| body | −2000 | −1500 | −1000 | −500 | 0 | 500 | 1000 | 1500 | 2000 | 2500 | worst anywhere |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Mercury | 268 | 218 | 149 | 116 | 67 | 46 | 20 | 7.6 | 7.7 | 17 | 689″ |
| Venus | 530 | 400 | 287 | 194 | 118 | 63 | 25 | 6.3 | 6.0 | 24 | 2 282″ |
| Mars | 395 | 293 | 207 | 137 | 84 | 44 | 18 | 4.8 | 5.3 | 20 | 1 778″ |
| Jupiter | 573 | 393 | 229 | 125 | 65 | 31 | 18 | 6.8 | 7.0 | 16 | 1 395″ |
| Saturn | 1 403 | 1 000 | 565 | 324 | 165 | 76 | 40 | 13 | 14 | 34 | 2 863″ (0.80°) |
| Uranus | 82 | 78 | 74 | 60 | 61 | 28 | 9.5 | 8.8 | 10 | 22 | 149″ |
| Neptune | 66 | 50 | 56 | 55 | 33 | 24 | 20 | 11 | 12 | 14 | 93″ |
| Pluto | 2 231 | 1 782 | 1 248 | 626 | 177 | 131 | 83 | 32 | 36 | 89 | 4 251″ (1.18°) |

So AE's planets have the same signature as this library's Moon (_analysis/11): arcseconds near
the present, arc-minutes before ~1000 AD, up to 0.8° (Saturn) and 1.2° (Pluto) at −2000.

### 1.2 Retrograde stations inherit the position error

Rig: `stations.py`. Stations over 2020–2030 from JPL's and AE's daily apparent longitudes, both
refined with the same degree-4 fit, so the difference isolates the ephemeris. AE − JPL, minutes.

| | Mercury | Venus | Mars | Jupiter | Saturn | Uranus | Neptune | Pluto |
|---|---|---|---|---|---|---|---|---|
| n | 63 | 13 | 10 | 18 | 19 | 20 | 20 | 20 |
| RMS | 3.2 | 2.8 | 2.3 | 3.1 | 6.0 | 11.2 | 15.6 | 21.4 |
| worst | +9.5 | −6.5 | +4.5 | +7.6 | −13.3 | −27.7 | +33.0 | −41.4 |

A station is a zero of a slowly varying rate, so arcseconds of position become minutes of time.
**Published almanacs cannot be the oracle for these.** IMCCE and NAOJ, the two national services
reached (via research), define a station as the **right-ascension** rate going to zero. IMCCE `config/README`:
"The rate of change of the apparent right ascension of the planet is equal to zero." NAOJ: "the
time derivative of the right ascension of the planet becomes 0". Astrology means ecliptic
longitude. Horizons publishes no ecliptic-longitude rate (q31 has none; q3 is the RA/Dec rate).
**The oracle has to be Horizons-derived**: dense q31, numerically differentiated (decision D11).

### 1.3 Cost (astronomy-engine proxy, `-O2`, the docs/performance.md method)

Rig: `bench_ae.cpp`, `bench_ecl.cpp`.

- Apparent planet positions: Mercury 1 134 ns, Venus 1 054, Mars 1 547, Jupiter 1 368,
  Saturn 1 540, Uranus 1 446, Neptune 1 142. For scale: AE's apparent Sun is 752 ns; ours, on
  the same series, is 305 ns.
- **Pluto: 6.5 µs with AE's cache warm, 849 µs per call without it, and 13.7 / 25.0 / 41.6 ms per
  call at years −500 / −1000 / −2000.** AE builds an 80-year integration segment (2 × 199
  gravity steps) on first touch and caches it in a heap-allocated global (`calloc`,
  `pluto_cache`). Outside 0000–4000 it integrates one way from the table's end on every call.
  **That design cannot be transcribed under this library's contract** (no heap, no global
  mutable state). Stateless, it costs 0.85–42 ms per position, and a station search needs
  hundreds of positions.
- Eclipse searches: lunar 60.2 µs, global solar 35.0 µs.

### 1.4 WASM size

Rig: `size_proxy.cpp`. Flags: `em++ -std=c++17 -Oz -fno-exceptions -fno-rtti`, a fixed export
list. The library at 3.1.0 builds to **39 620 B** with these flags, which
is what makes the proxies comparable. The proxies compile AE, starting from the part this library
already ported (AE Moon + `SunPosition`, Earth VSOP only).

| build | `.wasm` | gzip −9 | brotli −q 11 |
|---|---|---|---|
| library 3.1.0 | 39 620 | 20 515 | 18 572 |
| AE: Moon + Sun only | 40 662 | 24 905 | 23 191 |
| + all planets (VSOP Mercury–Neptune, Pluto integrator, light-time, aberration) | 52 983 (**+12 321**) | 31 977 (+7 072) | 29 464 (**+6 273**) |
| + lunar & global solar eclipse searches | 63 980 (**+10 997**) | 36 043 (+4 066) | 33 113 (**+3 649**) |

AE's coefficient tables, counted in `astronomy.c`, hold 460 VSOP terms outside Earth (24 B each,
≈ 11 KB) and a 51-state Pluto table (≈ 2.9 KB). Chart math and the searches are arithmetic:
estimated **< 4 KB** together [judgment — §5 sets the gate that measures it].

### 1.5 Spike: a Chebyshev representation of DE441 for the slow planets

Rig: `cheb_spike*.py`. DE441 vectors every 10 days over the domain (182 701 samples per body).
Per-segment Chebyshev fits on the even samples, tested on the odd ones. The angular bound is the
worst |Δr| over the minimum geocentric distance: conservative, and without the geocentric
conversion a real implementation adds (§8).

- **Heliocentric** vectors are expensive. Jupiter 187 KB, Saturn 114 KB and Pluto 64 KB (as
  doubles) for ≤ 1″, because they carry the Sun's 12- and 29-year reflex wobble.
- **Barycentric** vectors are compact:

| body | ≤ 1″ | ≤ 0.1″ |
|---|---|---|
| Uranus | 40.2 KB (seg 12 800 d, deg 11; bound 0.89″) | 80.4 KB |
| Neptune | 11.8 KB (51 200 d, deg 13; 0.72″) | 28.7 KB |
| **Pluto** | **21.9 KB (25 600 d, deg 12; 0.38″)** | 28.7 KB (0.061″) |

Sizes are for doubles. float32 coefficients halve them; their precision (≈ 6e-8 relative ≈ 0.02″
at 30 au) has to be measured. Barycentric fits need the Sun's barycentric offset (~0.01 au) from
the giant planets' positions and masses, as AE's `MajorBodyBary` does.

---

## 2. Proposed API (additive, `mdc.h` style)

All of it follows the existing surface rules: status codes; out-params unspecified on failure;
`ArgumentRange` for non-finite or out-of-domain time, null pointers, bad location or body code;
radians, km, engine-seconds; no heap, no state. Version **3.1.0 → 3.2.0**.

```c
/* ---- A. planets ---------------------------------------------------------------------------
 * body: the NAIF integer ID of the planetary system barycentre — 1 Mercury, 2 Venus, 4 Mars,
 * 5 Jupiter, 6 Saturn, 7 Uranus, 8 Neptune, 9 Pluto. 3 (Earth) and anything else: ArgumentRange.
 * Apparent geocentric position, true ecliptic and equinox of date — light-time, aberration,
 * precession, nutation: the frame mdcSunEcliptic publishes. distKm: the light-time range. */
MDC_API int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm);
/* d(lon)/dt of that apparent longitude, radians per day; < 0 means retrograde. Definition:
 * symmetric difference of the apparent longitude over +-1 h (Phase 2 fixes h by measurement). */
MDC_API int mdcPlanetLongitudeRate(double t, int body, double* radPerDay);

/* ---- B. stations and retrograde cycles ---------------------------------------------------- */
/* Next station strictly after `from`: the instant mdcPlanetLongitudeRate changes sign.
 * kind 0 = station retrograde (rate turns negative), 1 = station direct. lonRad: the
 * apparent longitude there. */
MDC_API int mdcNextPlanetStation(double from, int body, double* when, int* kind, double* lonRad);
typedef struct MdcRetrogradeCycle /* NOLINT(modernize-use-using) -- must stay valid C */
{
    double preShadowStart;    /* last instant before stationRetro at which lon == lonDirect */
    double stationRetro;      /* station retrograde */
    double lonRetro;
    double stationDirect;     /* station direct */
    double lonDirect;
    double postShadowEnd;     /* first instant after stationDirect at which lon == lonRetro */
} MdcRetrogradeCycle;
/* The first cycle whose station retrograde is strictly after `from`. Enumerate a range by
 * continuing from cycle.stationRetro + 60 (the mdcPhasesInRange idiom); a cycle running at t
 * is the first one returned from t minus the planet's longest cycle (a documented constant). */
MDC_API int mdcNextRetrogradeCycle(double from, int body, MdcRetrogradeCycle* cycle);

/* ---- C. eclipses ---------------------------------------------------------------------------
 * kind: 1 penumbral, 2 partial, 3 annular, 4 total, 5 hybrid (5 only if decision D10 adopts it).
 * `peak` is greatest eclipse in engine time: for a lunar eclipse the instant the Moon's centre is
 * closest to the shadow axis; for a solar eclipse the instant the shadow axis passes closest to
 * the Earth's centre — NASA's definitions. */
MDC_API int mdcNextLunarEclipse(double from, double* peak, int* kind);
MDC_API int mdcNextSolarEclipse(double from, double* peak, int* kind);

/* ---- D. chart math ------------------------------------------------------------------------- */
/* Nutation (IAU 2000B, the 5-term truncation already in src/math/nutation.cpp) and the IAU 2006
 * mean / true obliquity of date, all radians. */
MDC_API int mdcNutation(double t, double* dpsiRad, double* depsRad, double* meanOblRad, double* trueOblRad);
/* Apparent sidereal time = mdcGmst + the equation of the equinoxes (dpsi cos eps_true), seconds
 * [0, 86400). The IERS complementary terms (<= 2.7 mas, IERS 2010 / USNO Circ. 179) omitted. */
MDC_API int mdcGast(double t, double* seconds);
MDC_API int mdcLast(double t, double lonRad, double* seconds);
/* RAMC (= LAST as an angle), Ascendant and Midheaven — ecliptic longitudes of date, true
 * obliquity, apparent sidereal time. Polar behaviour per decision D9. */
MDC_API int mdcChartAngles(double t, double lonRad, double latRad, double* ramcRad, double* ascRad, double* mcRad);
/* House cusps, cusps[0] = 1st house. system: 0 Placidus, 1 Porphyry, 2 Whole Sign.
 * signOriginRad: where sign 0 starts on the tropical circle (0 = tropical; the ayanamsa for a
 * sidereal chart) — Whole Sign's only extra input. *systemUsed reports the Porphyry fallback
 * (Placidus undefined: |lat| >= 90 deg - eps, or a circumpolar cusp). */
MDC_API int mdcHouseCusps(double t, double lonRad, double latRad, int system, double signOriginRad,
                          double cusps[12], int* systemUsed);
/* Ayanamsa, radians. model 0 = Lahiri (definition per decision D7); true (nutation included),
 * consistent with every other "of date" output. */
MDC_API int mdcAyanamsa(double t, int model, double* rad);
/* Lunar ascending node, referred to the true equinox of date. kind 0 = mean (IERS 2010 eq. 5.43
 * Omega + dpsi), 1 = true (osculating, from the lunar series' position and velocity).
 * rateRadPerDay: its motion, which gives the hub's retrograde flag. */
MDC_API int mdcMoonNode(double t, int kind, double* lonRad, double* rateRadPerDay);

/* ---- F. Sun crossings ---------------------------------------------------------------------- */
/* Next instant the Sun's apparent longitude (mdcSunEcliptic's) reaches targetLonRad — the Sun's
 * mirror of mdcNextMoonLongitude. Sign ingress = k*30 deg; equinoxes/solstices = k*90 deg. */
MDC_API int mdcNextSunLongitude(double from, double targetLonRad, double* when);
/* Only if D7 puts the ayanamsa in the engine: crossings of a SIDEREAL longitude, solving
 * lon(t) - ayanamsa(t) = target, so the ayanamsa's 50.3"/yr drift during the search is inside
 * the solve rather than an error. */
MDC_API int mdcNextSunLongitudeSidereal(double from, int model, double siderealLonRad, double* when);
MDC_API int mdcNextMoonLongitudeSidereal(double from, int model, double siderealLonRad, double* when);
```

**What is deliberately not here.**

- House lookup, sign naming, the 13-sign table (D8), aspects (E2), event assembly and rounding to the
  minute stay outside the library: presentation rules with no astronomical referent.
- A Moon ingress search: `mdcNextMoonLongitude` (3.1.0) already serves Moon sign segments
  exactly for any fixed boundary. The ayanamsa's drift over a sign transit is ~0.14″/day. The
  sidereal variant above matters only for far targets.
- Planet sign ingresses.
- Mean Lilith.

---

## 3. Per item: source, method, oracle, tolerance

Tolerance policy, as for every existing band: a new band is **measured value + small margin**,
recorded in accuracy.md, and only tightens from then on.

**A — planets.** Source per D1/D2. If AE's VSOP87 truncation is transcribed, the _analysis/09
pattern applies in full:
- a **bit-identity oracle test** against `tests/third_party/astronomy/` at pinned TT, over the
  whole domain, with negative controls (a one-digit coefficient mutation must fail);
- external accuracy against Horizons: q31 narrow and q1 wide, as §1.1, committed under
  `tests/horizons/` with per-era bands;
- anchors (example chart ≤ 10″) as regression tests.

The light-time/aberration chain follows AE's `BackdatePosition`, which the Sun already shares.

**B — stations and cycles.** Station = sign change of the A rate, refined by an Illinois search
to ≤ 1 s on the rate.
- Scan steps per planet bounded below its shortest run; Phase 2 measures the steps and the
  worst-case cost with a census (as in _analysis/12).
- Shadows: a bracketed secant on λ − target, with a window bound per planet, measured.
- Oracle: stations from **dense** Horizons q31 (hourly within ±3 d of each station), every
  planet, 1900–2100, tolerance per planet = measured.
- Almanac anchors: Venus 2026-10-03 07:15 / 2026-11-14 00:27 UT ±15 min, the six
  Mercury dates, Saturn 2027, Jupiter/Uranus 2025.
- Truth assertions: rate sign flips across each station; shadow-instant longitude = station
  longitude to ≤ 1e-6°; ordering preShadow < R < D < postShadow.

**C — eclipses.** Transcribe AE's shadow geometry (`CalcShadow`, the Earth/Moon shadow
functions, the peak search). It needs only the Sun and Moon this library already has, and it
reuses our new/full-moon solver instead of AE's phase search. Convention per D10.
- Oracle: **NASA's Five Millennium Canons**, 11 898 solar and 12 064 lunar eclipses over
  −1999…+3000 (`eclipse.gsfc.nasa.gov/SEcat5`, `LEcat5`; a solar CSV with Besselian elements
  exists). That is exactly this library's domain.
- Compare greatest eclipse in **TD against our TT**, so ΔT stays out of the residual (both use
  Espenak/Meeus anyway).
- Kind agreement is reported as a confusion matrix.
- The Danjon-vs-other edge cases NASA lists (type flips 1988-03-03 and 2042-09-29; no eclipse
  2016-08-18 and 2042-10-28) become named tests.
- Nine 2026–2027 eclipses at ±3 min UT stay as anchors.

**D — chart math.**
- `mdcGast`: against AE GAST (0.055″ now, §0.4) and USNO's sidereal-time data service
  (`aa.usno.navy.mil`, to be confirmed in Phase 2).
- Angles and houses:
  - truth assertions: Placidus semi-arc residual < 1e-9 at every cusp; opposite
    cusps 180° apart; cusp 1 = ASC and cusp 10 = MC in the quadrant systems; the
    fallback-boundary sweep 60°–75°;
  - parity vectors: seven house cases and Kim/Tromsø; 11 golden charts
    if D12 allows them.
  - No external oracle exists for a house system itself; it is a convention, like the octant.
    Its inputs (RAMC, ε) are oracle-checked.
- Ayanamsa: the Indian Astronomical Ephemeris tables if D7 allows fetching them; two
  anchors (1956-03-21: 23.245525° mean; J2000: 23.85709°).
- Mean node: identity with IERS 2010 eq. 5.43; Meeus 47.7 difference recorded (0.6″).
- True node: Horizons osculating elements of the Moon (target 301, centre 500@399,
  `EPHEM_TYPE=ELEMENTS`, ecliptic of J2000, TDB per the Horizons manual). The orbit normal is
  rotated to the ecliptic of date; tolerance measured. (Research reported a live query returning
  OM = 123.98° at 2000-01-01 0h TDB. Not re-run here, §8.)

**F — Sun crossings.** Oracle: USNO's equinox/solstice data (1700–2100, minutes) and
five cardinal anchors (2026-03-20 14:46 UT etc., ±10 min). Tolerance measured; the
expectation is ±1 min, the Sun's 1.57″ worst being ≈ 38 s of time. Sidereal variants: truth
assertion λ − ayanamsa = target at the returned instant; the drift error of the naïve fixed-target
form measured and recorded.

---

## 4. Decisions for the owner

Each has a recommendation; none is taken.

**D1 — planet theory, Mercury–Neptune.**
- **(a) Transcribe AE's VSOP87 truncation** (_analysis/09 pattern).
  - Bit-identity oracle test; +~12 KB raw;
    ~1.1–1.5 µs per call.
  - Accuracy §1.1: 1.8–12.2″ RMS in 2020–2030 (Neptune +12″ biased); arc-minutes before
    ~1000 AD; up to 0.8° at −2000.
  - Same provenance class as the Earth terms `src/sun/` already ships: AE's MIT licence.
- **(b) VSOP87 at a truncation chosen by measurement.** IMCCE's notice (read 2026-10-19):
  "a precision of 1″ for 4000 years before and after J2000" for Mercury, Venus, EMB and Mars;
  "The same precision … for Jupiter and Saturn over 2000 years and for Uranus and Neptune over
  6000 years". Size and accuracy curve not measured (a Phase-2 spike). IMCCE states no terms of
  use; CDS says commercial use "is subject to rules depending of the origin" (via research).
- **(c)** (a) for Mercury–Saturn, plus DE441 Chebyshev for Uranus/Neptune (§1.5): fixes
  Neptune's +12″.
- **Recommendation: (a) now**, documented per era. (b)/(c) become a later, measured accuracy
  upgrade, with its own reviewed golden regeneration.

**D2 — Pluto.** AE's integrator is out (§1.3).
- **(P1) Chebyshev fit of DE441**, barycentric: ≤ 0.38″ over the whole domain in 21.9 KB (≈11 KB
  float32).
  - **JPL's data terms.** Its FAQ says "No permissions are needed"
    (`ssd.jpl.nasa.gov/faq.html#a05`).
  - A new provenance class: data fitted here by a committed generator, so README's third-party
    rule applies.
- **(P2) Chebyshev fit of AE's own Pluto**, generated from the test-only oracle. MIT-clean;
  AE's accuracy: 1.3″ RMS 2020–2030, 32–36″ RMS in 1500–2500, 0.6–1.2°
  before year 0.
- **(P3) TOP2013's Pluto** (all via research).
  - Its README claims 10.83 mas over 1890–2000, and the theory is "valid up to the time span from
    0 to 4000".
  - 113 950 Pluto terms; truncation unmeasured; terms of use not found.
- **(P4) Goffin, Meeus & Steyaert 1986** (Meeus ch. 37; via research): "should not be used … outside the
  interval A.D. 1885–2099". It would need a per-function domain.
- **Recommendation: P2 now, then P1** (which would also unlock (c) and E1).

**D3 — accuracy domain for planets.** Inherit −2000…+3000 and document per era, as the owner
decided for the Moon on 2026-09-03? Or reject outside a narrower "accuracy domain"?
**Recommendation: inherit and document**, for consistency with that decision.

**E1 — Chiron.**
- No permissive source with published accuracy was found.
- JPL integrates small bodies only over "A.D. 1600 to A.D. 2500" (Horizons manual). A live query
  for year 1000 returned "No ephemeris for target "2060 Chiron (1977 UB)" prior to A.D.
  1599-DEC-10 23:58:09.4470 UT".
- The current orbit sits "in a highly chaotic region" (Wood et al. 2018, AJ 155, 2; via research).
- The options:
  - (i) keep Chiron out;
  - (ii) a Chebyshev fit of Horizons over 1600–2500, `ArgumentRange` outside; size unmeasured;
  - (iii) two-body propagation of osculating elements: accuracy unmeasured and expected to
    degrade quickly [judgment];
  - (iv) a perturbed integration: the Pluto cost problem again.
- **Recommendation: (i) now, (ii) if JPL agrees.**

**E2 — aspects.** Two different rule sets:
- 5 Ptolemaic aspects, orbs 8/7/5° plus 2° for the luminaries, closest match
  wins;
- 6 aspects incl. the quintile, orbs 10/6/1/5/8/10°, first match on the
  **truncated** degree, a 1° orb for aspects to the angles.

Both are presentation policy with no astronomical definition and no oracle; the astronomy in
them is one subtraction. **Recommendation: not in the library.**

**D6 — module split for WASM.** Measured: the library is 39 620 B (18.6 KB brotli); planets and
eclipses add ≈ 23 KB raw / ≈ 10 KB brotli, plus Pluto per D2 (≈ 11–22 KB).
- **(S1)** One module: every caller pays the astrology bytes.
- **(S2)** One source tree, astrology code in its own translation units, two builds by export
  list: `mcapi` (unchanged, 39.6 KB) and a full one that astrology callers load *instead*, since it
  contains the core.
- **(S3)** emscripten dynamic linking: rejected, more runtime and ABI surface for a smaller
  module.
- **Recommendation: S2.** This repo guarantees the split with a new gate: a core-export build at
  the §1.4 flags must stay **39 620 B**, which proves dead-stripping. Android ships one native
  library either way.

**D7 — the Lahiri definition.**
- The primary source, the 1955 Calendar Reform Committee report: "The value of this ayanamsa
  would amount to 23° 15' 0" on 21st March, 1956". No time, no time scale, mean/true not stated
  (archive.org OCR, via research).
- The value 23°15′00.658″ **true** at 0h TT is Swiss Ephemeris's `SE_SIDM_LAHIRI`. SE attributes
  the .658″ to an IAE 1985 revision, a secondary source.
- The official yearly oracle exists: PAC Kolkata publishes the Indian Astronomical Ephemeris as
  `IAE2026.zip` (4 173 212 B, `packolkata.imd.gov.in`; via research). Downloading it needs the
  owner's OK.
- **Recommendation: put the ayanamsa in the engine** (the sidereal searches need it inside the
  solve), defined as **IAE-1985 Lahiri, true**, and verified against the IAE
  tables once their download is approved.

**D8 — the 13-sign table.**
- The IAU boundaries are fixed to the stars (Delporte 1930, B1875; VizieR VI/49). Their ecliptic
  crossings therefore drift with precession, ≈ 1.4°/century from p_A = 5028.796195″/cy.
- A table of 13 starts is **fixed tropical** (Ophiuchus 247.98°, the value published for 2015
  according to research). Applied to a 1900 birth it is ≈ 1.6° off [derived from that rate; not
  measured].
- **Recommendation: keep the table out of the library** (presentation).
  If wanted later, the library could publish star-fixed boundaries, which would need VI/49's
  terms checked first.

**D9 — the Ascendant inside the polar circles.** One convention flips the Ascendant to the Descendant
when Porphyry finds it west of the MC. Only Swiss Ephemeris documents this ("We make sure that
the ascendant is always in the eastern hemisphere"; via research). **Recommendation:** fix a geometric
definition here, "the ecliptic point on the eastern horizon", as a convention like the octant.
Phase 2 first measures where the atan2 form departs from it (a census over 66°–90°) and checks
it against the Tromsø vectors.

**D10 — eclipse convention.** NASA's canons use **Danjon's** enlargement. shadow.html:
"Earth's penumbral and umbral shadow sizes have been calculated by using Danjon's enlargement
method", with "Rp = 1.01 * Pm + Ss + Ps". AE uses a 6371 km radius plus an 88 km atmosphere, while
citing that same page, which says 75 km. AE has no hybrid kind; NASA lists 569 hybrids.
**Recommendation:** reproduce NASA's Danjon convention, the published authority as with USNO for
phases, and measure both conventions against the canon. Add `hybrid` only if its measured
agreement with NASA's types justifies the extra path-end geometry.

**D11 — station definition.** **Recommendation:** ecliptic-longitude stations, with the Horizons-derived oracle (§1.2), documented as differing from the almanacs'
right-ascension stations.

**D12 — Swiss-Ephemeris-produced numbers as test vectors.** The swetest goldens are
SE output, not SE code. **Recommendation:** allow them in `tests/` only, labelled as parity
vectors for conventions, never as accuracy evidence (conventions.md §5 rule 4). Or exclude them,
if the owner reads "never copy … tables" to cover outputs.

---

## 5. Budgets (the gates Phase 2 must meet, measured with the docs/performance.md harness)

| item | cost at `-O2` (target) | basis |
|---|---|---|
| `mdcPlanetEcliptic` | ≤ 2 µs (Pluto per D2 ≤ 2 µs) | AE proxy 1.05–1.55 µs |
| `mdcPlanetLongitudeRate` | ≤ 2× a position | symmetric difference |
| `mdcNextPlanetStation` | ≤ 1 ms worst (Mars: up to ~2 years between stations) | bounded scan; census |
| `mdcNextRetrogradeCycle` | ≤ 3 ms worst | 2 stations + 2 crossings |
| `mdcNextLunarEclipse` / `mdcNextSolarEclipse` | ≤ 100 µs | AE proxy 60 / 35 µs |
| `mdcGast`, `mdcNutation`, `mdcChartAngles` | ≤ 1 µs | closed form |
| `mdcHouseCusps` (Placidus) | ≤ 10 µs | ≤ 60 iterations × 4 cusps |
| `mdcAyanamsa`, `mdcMoonNode` (true) | ≤ 1 µs / ≤ 3 µs | closed form / 2 lunar evaluations |
| `mdcNextSunLongitude` | ≤ 10 µs | the 3.1.0 secant family |

Size gates:
- the core-export WASM build stays at **39 620 B** (S2's proof);
- the full build's size is recorded in performance.md, with planets ≤ +13 KB raw and eclipses
  ≤ +11 KB raw (the proxies' figures, which over-count);
- native dead-stripped `__text` re-measured by the existing method.

Every search is bounded with a documented cap, and its never-taken guard sides are censused before
landing (_analysis/13's rule).

---

## 6. Phase-2 order (proposed) and what each step must touch

1. **D, chart math.** No new ephemeris; it replaces IAU 1980 terms and mean-ST
   Ascendant.
2. **F, Sun crossings** (and the sidereal variants if D7).
3. **C, eclipses.** Sun and Moon only.
4. **A, planets** (D1, D2, D3).
5. **B, stations and cycles** (needs A).
6. **E1, Chiron**, if chosen.

Every step touches:
- `src/` in new translation units (`src/astro/`, `src/planets/`) and `tests/sources.sh`;
- `mdc.h`/`mdc.cpp` with validation, and the version macros (3.2.0 from the first new export);
- `tests/check_exports.sh`;
- `thread_safety_check.cpp` arms;
- oracle tests, Horizons/NASA/USNO goldens, the API-contract arms in the validation tests;
- new characterization cases, **with every existing column regenerated byte-identical,
  mechanically verified**;
- tidy 0, TSan 0, the coverage census;
- the emscripten and android-ndk CI jobs, plus the new WASM size gate;
- bench rows;
- docs/api.md, accuracy.md (measured), performance.md, references.md, conventions.md (new
  conventions: station, shadow, polar Ascendant, node frame, ayanamsa) and the README contract
  if D2 brings in fitted data.

Commits on this branch with explicit staging. Never pushed, merged or tagged here.

## 7. Not in scope

- Any change to an existing number (D3b is its own decision).
- Time zones, presentation rules, Mean Lilith and solar returns.

## 8. What was not measured, said plainly

- AE's eclipse accuracy against NASA's canon (Phase 2, C). Nine anchors are the only
  check so far.
- The Chebyshev spike measures vector fits only, not an end-to-end geocentric apparent position
  (Sun barycentric offset, light-time, aberration). float32 precision was not measured.
- VSOP87 untruncated or at other truncations; TOP2013.
- The Lahiri constant against an official IAE table (download not approved).
- The true node against Horizons elements: reported by research, not re-run.
- USNO's sidereal-time service as an oracle: not yet checked.
- House systems against any golden set.
- The polar Ascendant census (D9).
- The size proxies compile AE, not our code. The < 4 KB for chart math and searches is an
  estimate.
- Station differences use daily sampling on both sides (method error common to both, absolute
  instants not claimed).
- Quotes marked "via research" come from pages fetched by this session's research agents and
  were not re-fetched. Re-fetched and confirmed here:
  - JPL's FAQ on its data terms (D2);
  - IMCCE's VSOP87 precision statement (D1);
  - Horizons' q31 frame definition and its "A.D. 1600 to A.D. 2500" small-body interval;
  - the Chiron limit (E1; research had the date one day off);
  - NASA's Danjon text and formula, the 11 898-eclipse count and the 569 hybrids (D10).
  The brief's own sample and owner-chart values were recomputed, not quoted (§0.5).
