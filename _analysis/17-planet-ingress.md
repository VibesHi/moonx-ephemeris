# Planet sign changes: `mdcNextPlanetZodiacIngress` (plan and measurements)

Status: **done (2026-10-21).** Implemented and reviewed (§8). The owner chose option B of §6, now
landed (§9).
The request against 3.2.0 was to find a planet's next sign change in direct or retrograde motion.
Rigs: [17-probes/](17-probes/) and `tools/planets/gen_ingresses.cpp`. Every number here was measured in
this session on the library at `7934fd0` plus the solver of §3.

## 1. What is asked

The first instant strictly after `from` at which a planet's apparent ecliptic longitude
(`mdcPlanetEcliptic`'s) crosses a multiple of 30°, in either direction:

```c
MDC_API int mdcNextPlanetZodiacIngress(double from, int body, double* when, int* signEntered, int* retrograde);
```

- **Outputs:** `signEntered` is 0 Aries … 11 Pisces, the sign the body is in just after `when`.
  `retrograde` is 1 when the longitude is decreasing (moving back into the previous sign).
- **Bodies and statuses:** those of `mdcPlanetEcliptic`, and the module's statuses: 0, or 5 ArgumentRange.
  The request also lists 3 InvalidDate, but the planets module has no date input, so it never returns 3.
- **Searches:** never answer past the domain or Chiron's span, like `mdcNextPlanetStation`.
- **Enumeration:** continue from `when + 60`. No crossing is skipped or returned twice.
- **Behaviour to define:** triple crossings; a station that turns back short of a boundary; crossings
  seconds apart; accuracy near and away from stations; the edges; determinism.
- **Not now:** the request marks `mdcNextPlanetLongitude` (any target longitude) as optional and not
  needed. It is left out (same solver, a one-function addition if ever asked).

## 2. Definition and trusted sources

- **No authority defines a sign change.** The Astronomical Almanac, NAOJ and the IAU publish no zodiac.
  The definition is the request's: the tropical zodiac, origin the true equinox of date, the same as
  the core's `mdcNextZodiacIngress` for the Moon. It is applied to the IAU apparent place the planets
  module already computes: IAU 2006 frame bias and precession, the full IAU 2000B nutation, light
  time, deflection and aberration by SOFA's formulas (_analysis/16 §22.3).
- **Truth for the positions: JPL DE441**, through the module's own solver on the exact file
  (`tools/planets/ephemeris_raw.cpp`). That isolates what the packed data costs (§4.2).
- **External check: JPL Horizons, quantity 31**, the apparent ecliptic longitude of date, hourly
  1990–2050 (`17-probes/fetch_horizons_ingress.sh`, 81 tables, 223 MB). The Horizons manual (fetched
  2026-10-21) says what that frame is:
  - quantity 31 is the "Observer-centered IAU76/80 ecliptic-of-date longitude and latitude";
  - it is apparent, with light time, gravitational deflection and stellar aberration;
  - its nutation is IAU 1980, corrected by Earth-orientation data that "provides data from 1962 to
    the present, with predictions about 78 days into the future". Beyond that the last predicted
    values are held constant.
- **Consequence: Horizons' instants are not ours, by convention.** A longitude offset δ moves a
  crossing by δ ÷ rate. Horizons' equinox sits 0.047″ from IAU 2006's (_analysis/16 §22.4), which is
  under a second for Mercury (median 0.7 s) but about a minute for Pluto (median 45 s). The comparison is therefore made in **longitude at
  the crossing**, with time as longitude ÷ rate. §4.4 shows the offset is fully explained.

## 3. Design

`mdc::planets::NextZodiacIngress` in `src/planets/stations.cpp`, beside the station solver it builds on.

- **Monotonic pieces.** Between two stations the longitude is monotonic. The search walks the station
  solver's own grid (4–20 days, under half the shortest retrograde arc, so no station is skipped).
  - On each step it watches the rate's sign; a sign change is solved to 1 s, as `NextStation` does.
  - On each piece the target is the next multiple of 30° in the current direction of motion. Its
    crossing is bracketed on the step and solved by Illinois to 1 s.
  - At a station the direction flips and the target is recomputed. So a station that turns back short
    of a boundary yields nothing, and the two crossings of a boundary that a station passes are in
    different pieces. They are found separately however close they are, down to the 1 s tolerance.
- **On a boundary.** A longitude exactly on a boundary is on it: the next boundary ahead is the target,
  so the search never starts at zero distance. There is no tolerance, unlike the astro module's
  1e−12 rad for client-supplied targets: the input here is a time, and the computed longitude is a
  staircase with ~1.2e−11 rad steps (measured at Mercury's 2025 crossing of 0° Aries), so a smaller
  window would mean nothing. One representable instant before a crossing, the answer is that crossing;
  one after, the next one (tested).
- **Jump when far from every boundary.** The body cannot reach a boundary sooner than its distance at
  the body's fastest motion, stations or not. The search jumps there and starts afresh.
  - The speed bound per body is the largest |rate| found sampling the whole data every 12 h, plus 5 %.
    The measured peaks are Mercury's 2.20493°/day and Pluto's 0.04081°/day; the bounds in the code
    are those plus 5 % (2.32 and 0.043).
  - The jump changes no result: the whole-domain enumeration is the same list with and without it
    (same crossings, signs and directions, every instant within the 1 s tolerance).
- **Edges.** Out of data before a crossing (domain end, Chiron's span), the call is ArgumentRange.
  A crossing in the last grid step before the data ends is reported as ArgumentRange too.
- **Enumeration from `when + 60`** skips the second of two crossings closer than 60 s. That needs a
  station turning less than ½·λ″·(30 s)² past the boundary: 4e−5″ for Mercury, whose largest
  acceleration at any station is 687″/day². **It never
  happens in the domain:** the closest same-boundary pair is 1.6 days apart over 1990–2050 and 0.32
  days over the whole domain (Mercury, 1970-01-04). No station in the domain is within 0.1″ of a
  boundary (§4.3).

## 4. Measurements

### 4.1 Self-consistency, 1990–2050 (current data)

2 276 sign changes. Every one leaves the sign the previous one entered.

| body | crossings | retrograde | triples | closest same-boundary pair |
|---|---|---|---|---|
| Mercury | 886 | 83 | 83 | 1.59 d |
| Venus | 757 | 19 | 18 | 12.7 d |
| Mars | 411 | 14 | 14 | 10.8 d |
| Jupiter | 87 | 13 | 13 | 50.1 d |
| Saturn | 48 | 12 | 12 | 23.2 d |
| Uranus | 24 | 8 | 8 | 68.6 d |
| Neptune | 12 | 4 | 4 | 96.3 d |
| Pluto | 14 | 5 | 5 | 78.9 d |
| Chiron | 37 | 10 | 10 | 90.2 d |

(Venus has 19 retrograde crossings and 18 triples: one triple straddles the window's edge.)

### 4.2 Packed data against exact DE441, the whole domain

The same solver on the packed data and on JPL's file, −1999…2999. Of 188 911 crossings, every one
matches one to one in sign and direction, and every one leaves the sign the previous one entered.
Time differences:

| body | crossings | p50 | p90 | p99 | worst | as longitude, RMS |
|---|---|---|---|---|---|---|
| Mercury | 74 251 | 0.23 s | 0.91 s | 3.5 s | 39 s | 0.028″ |
| Venus | 63 453 | 0.19 s | 0.83 s | 5.5 s | 283 s | 0.026″ |
| Mars | 34 515 | 0.30 s | 1.19 s | 5.9 s | 164 s | 0.019″ |
| Jupiter | 8 096 | 0.82 s | 4.4 s | 15 s | 111 s | 0.016″ |
| Saturn | 4 230 | 1.5 s | 12 s | 33 s | 383 s | 0.022″ |
| Uranus | 2 050 | 11 s | 39 s | 103 s | 268 s | 0.032″ |
| Neptune | 1 289 | 4.6 s | 12 s | 29 s | 142 s | 0.007″ |
| Pluto | 1 027 | 8.6 s | 24 s | 60 s | 103 s | 0.012″ |

- **The error is position error ÷ rate**, everywhere. The longitude error is the data's 0.007–0.03″
  RMS. The worst cases are crossings near a station, where the rate is a few ″/day.
- **The slow bodies miss the request's "a few seconds away from stations".** Their rate is small even
  away from stations (Uranus 153″/day mean at its crossings). §6 is the fix and its cost.

### 4.3 Tangent cases, the whole domain

| body | stations | within 1′ of a boundary | within 1″ | within 0.1″ | closest |
|---|---|---|---|---|---|
| Mercury | 31 537 | 37 | 0 | 0 | 2.67″ |
| Venus | 6 258 | 6 | 0 | 0 | 7.50″ |
| Mars | 4 686 | 5 | 0 | 0 | 14.0″ |
| Jupiter | 9 161 | 10 | 0 | 0 | 6.12″ |
| Saturn | 9 665 | 11 | 1 | 0 | 0.26″ (2905-06-09) |
| Uranus | 9 886 | 17 | 0 | 0 | 6.07″ |
| Neptune | 9 944 | 6 | 0 | 0 | 12.5″ |
| Pluto | 9 964 | 7 | 1 | 0 | 0.85″ (1823-12-15) |
| Chiron | 1 762 | 0 | 0 | 0 | 68.0″ (2028-01-10) |

- **Position error can never decide whether a pair exists.** That error is ~0.03″, and the closest
  station is 0.26″ from its boundary. This agrees with §4.2's one-to-one match.
- **Within 1′ in 1990–2050:** none. The nearest are two near misses, where nothing is returned:
  - Chiron, retrograde, turns direct 1.13′ before re-entering Aries (2028-01-10);
  - Mercury turns retrograde 2.15′ short of Cancer (2001-06-04).
- **The domain's closest cases** are the tangent pair and near miss below. With the two above they are
  the request's "station within 1′" tests:
  - Saturn passes 0° Pisces by 0.26″ and turns back: two crossings 14 h apart (2905-06-09);
  - Pluto turns back 0.85″ short of a boundary (1823-12-15).

### 4.4 Against JPL Horizons, 1990–2050

Horizons' hourly longitudes give 2 276 sign changes (`tests/gen_horizons_ingress.py`). The per-body
counts are exactly §4.1's, and every crossing agrees in sign and direction. The longitude offset at
the crossing, library minus Horizons, = (Horizons' instant − ours) × rate, by era:

| years | crossings | mean offset | RMS about the mean |
|---|---|---|---|
| 1990–2000 | 381 | +0.0491″ | 0.028″ |
| 2000–2010 | 370 | +0.0491″ | 0.022″ |
| 2010–2020 | 377 | +0.0466″ | 0.026″ |
| 2020–2026 | 266 | +0.0476″ | 0.024″ |
| 2027–2030 | 110 | +0.0418″ | 0.019″ |
| 2030–2035 | 189 | +0.0230″ | 0.027″ |
| 2035–2040 | 192 | +0.0010″ | 0.021″ |
| 2040–2045 | 199 | −0.0068″ | 0.022″ |
| 2045–2050 | 192 | −0.0156″ | 0.023″ |

- **1962–2026, Earth orientation measured:** a constant +0.047″, IAU 2006's equinox against
  Horizons' (ours − Horizons, the sign _analysis/16 §22.4 uses). It is the constant found there for
  every planet.
- **From 2027, the held values:** the offset drifts at −0.0029″/year, −0.29″/century. That is the
  IERS Conventions' correction of IAU 1976 precession to IAU 2000, −0.29965″/century in longitude.
  Horizons' frame is IAU 1976/1980 underneath, whose precession runs 0.3″/century fast. Its measured
  corrections hid that until they ran out; then its longitude runs ahead of ours.
- **And IAU 1980's nutation error returns with it.** The 18.6-year term of IAU 2000A minus IAU 1980
  (SOFA's series) is −0.0068161″ sin Ω + 0.0033386″ cos Ω in longitude. Once the correction is
  frozen it drifts from its value at the freeze. Fitted to the post-2027 residuals: −0.0065″ and
  +0.0039″ (the reviewer's fit, §8).
- **The freeze date** is the one Horizons' tables state, "PREDICTS-> 2027-JAN-15" (JD 2461420.5). The
  generator reads it from all 81 tables, which agree, and writes it into the golden.
- **With that frame model removed,** the per-body residual is the data's own:

| body | residual RMS | worst | as time: median / worst |
|---|---|---|---|
| Mercury | 0.025″ | 0.112″ | 0.2 / 8.1 s |
| Venus | 0.026″ | 0.200″ | 0.2 / 15.3 s |
| Mars | 0.020″ | 0.128″ | 0.3 / 21.1 s |
| Jupiter | 0.018″ | 0.049″ | 0.9 / 12.6 s |
| Saturn | 0.020″ | 0.056″ | 2.5 / 55.4 s |
| Uranus | 0.041″ | 0.084″ | 18.2 / 50.0 s |
| Neptune | 0.005″ | 0.011″ | 2.7 / 9.2 s |
| Pluto | 0.010″ | 0.021″ | 5.4 / 29.2 s |
| Chiron | 0.003″ | 0.008″ | 0.7 / 2.1 s |

- **For a user:** our instants are the IAU 2006 ones. A catalogue built on Horizons, or on any
  IAU 1976 frame, differs from ours by 0.047″ ÷ rate: under a second for Mercury, about a
  minute for Pluto. That is the frame convention, not an error, and it is documented.

### 4.5 Named cases (TT)

- **Mercury, 2025, a triple of 0° Aries:**
  - into Aries 2025-03-03 09:05;
  - back into Pisces 2025-03-30 02:19, retrograde;
  - into Aries again 2025-04-16 06:26.
- **Pluto, 2023–2024: five crossings of 0° Aquarius.**

  | date | sign entered | direction |
  |---|---|---|
  | 2023-03-23 | Aquarius | direct |
  | 2023-06-11 | Capricorn | retrograde |
  | 2024-01-21 | Aquarius | direct |
  | 2024-09-01 | Capricorn | retrograde |
  | 2024-11-19 | Aquarius | direct |

- **Near-tangent stations:**
  - Saturn 2905-06-09: 0.26″ past 0° Pisces, two crossings 14 h apart;
  - near misses, nothing returned: Pluto 1823-12-15 (0.85″ short), Chiron 2028-01-10 (1.13′),
    Mercury 2001-06-04 (2.15′).

### 4.6 Cost

The minimum of 3 runs per call, 3 000 starts per body over 1600–2500, `-O2`, this Mac:

| | Mercury | Venus | Mars | Jupiter | Saturn | Uranus | Neptune | Pluto | Chiron |
|---|---|---|---|---|---|---|---|---|---|
| mean, µs | 73 | 46 | 57 | 59 | 72 | 97 | 128 | 215 | 150 |
| worst, µs | 365 | 218 | 261 | 164 | 239 | 270 | 322 | 679 | 592 |

Without the jump, Pluto took 1 368 µs on average and 6 084 µs at worst. The budget for a search is
1 ms (_analysis/16 §5).

## 5. Tests (the request's list, made concrete)

| test | against | asserts |
|---|---|---|
| Horizons 1990–2050 | `goldens/horizons_ingress.h` (2 276 rows) | enumeration from 1990 returns exactly the golden list (count, sign, direction); longitude at each crossing within a per-body band of Horizons' after the frame model of §4.4 |
| exact DE441 | `goldens/de441_ingress.h`, the raw solver on the station windows plus the two tangent stations | the same list; time and longitude bands per body |
| named cases | §4.5 | the triple, the quintuple, the tangent pair and the three near misses |
| contract | — | strictly after `from`; enumeration from `when + 60` = from the previous crossing; a boundary at `from` is not "next"; bad body, null pointer, non-finite time, Chiron outside its span, the domain end: ArgumentRange |
| snapshot | characterization golden | the next two sign changes of each body from 2026-01-01 and from 1700-06-01, 108 values (solver instants with the 1 s band) |
| gates | `check_exports.sh`, the WASM build and suite, TSan | the new call is exported, deterministic under musl, race-free |

## 6. Decision for the owner: tighter data for Saturn–Pluto

**Option B was selected on 2026-10-21.** See §9 for the implementation and measurements.

**Background.** §4.2: for the slow bodies the packing's 0.01–0.03″ becomes 10–40 s of crossing time,
because they move slowly even far from a station. The request asks for "a few seconds" there.

**Option B, measured.** Tighten the tolerance and raise the degree for four bodies:

| body | now | B | bytes |
|---|---|---|---|
| Saturn | 5 120 d, degree 15, scale 0.5 | 2 560 d, degree 9, scale 0.2 | 34 512 → 47 472 |
| Uranus | degree 6, scale 1 | degree 9, scale 0.1 | 15 984 → 22 568 |
| Neptune | degree 5, scale 0.33 | degree 6, scale 0.1 | 13 976 → 16 256 |
| Pluto | degree 5, scale 1 | degree 6, scale 0.1 | 13 168 → 16 792 |

Total +25 448 bytes: the planets data goes from 2 059 880 to 2 085 328 (+1.2 %). The result:

| | Saturn | Uranus | Neptune | Pluto |
|---|---|---|---|---|
| vs exact DE441, p50 / p90 | 1.5 / 12 → **0.5 / 3.6 s** | 11 / 39 → **1.7 / 6.0 s** | 4.6 / 12 → **2.5 / 6.5 s** | 8.6 / 24 → **1.2 / 4.1 s** |
| vs exact DE441, worst | 383 → 123 s | 268 → 47 s | 142 → 40 s | 103 → 26 s |
| vs Horizons residual, RMS | 0.020 → 0.015″ | 0.041 → 0.005″ | 0.005 → 0.006″ | 0.010 → 0.007″ |

- **Matching:** all 188 911 crossings still match one to one.
- **The other bodies are unchanged:** Mercury–Jupiter are already within a few seconds at p90.
- **What it changes:**
  - 3.2.0's positions for those four bodies move toward DE441, by up to the old data error (~0.2″
    worst, Uranus);
  - their stations move by seconds;
  - the size tables and the Horizons bands are re-measured.
- **Price:** 25 KB. A slightly slower evaluation for Saturn (its segments halve).

**Recommendation: B.** It meets the request for every body for 1.2 % of the data. Without it, the
docs state the slow bodies' timing as measured in §4.2 and the request's "few seconds" is not met for
Saturn–Pluto.

## 7. Steps

1. This analysis (committed).
2. The solver and the public call, the tests of §5 and the docs, on the current data.
3. If §6 is approved: regenerate the data with B, then re-measure the goldens and bands that depend on
   it (`de441_planets.h` is raw and unchanged; the characterization planets table moves).
4. Version 3.3.0 (a new function: minor), the gates, a review pass, the owner's brief.

## 8. Review pass

Three independent reviewers, one per area (solver, tests and goldens, docs), each told to back every
finding with a build, a probe or the files. Every finding was verified before it was fixed.

**Found while implementing, before the review:**
- **The 1e−12 rad rule for the current boundary did nothing here.** The computed longitude is a
  staircase with steps of up to ~1.2e−11 rad near a boundary, and the input is a time, not a
  client-supplied longitude. It became the exact rule of §3, tested one representable instant either
  side of a crossing.
- **Seconds RMS is the wrong measure against exact DE441.** The Saturn tangent pair alone (rate
  1.7″/day) dominates it. The bands are in longitude, Δt × rate.

**Docs** (8 minor findings and 1 major, all confirmed and fixed):
- **Major: the offset's sign.** (Horizons' instant − ours) × rate is *ours − Horizons*. The docs
  called it the reverse. The numbers were right and the labels were wrong, which would have led a
  client to correct a Horizons-based catalogue the wrong way.
- **Counts:** the era table's 2020–2026 row lost four crossings at 2026.9–2027.0 (266, not 262).
- **The tangent threshold:** a pair under 60 s apart needs each crossing within 30 s of the station,
  so ½·λ″·(30 s)², which is 4e−5″ for Mercury (not 2e−4″).
- **Mercury's frame offset in time** is under a second, median 0.7 s (not 0.1 s).
- **Stale text:** the test list, the snapshot description, version headings, the status lines and
  the planets line in README's layout.

**Solver** (1 minor finding, confirmed and fixed; everything else checked and sound):
- **The defect: a `from` exactly on a rounded boundary returned ArgumentRange on arm64.**
  - The boundary choice computed `k·30° − λ`, which clang fuses into one multiply-add. The bracket
    computed `remainder(λ − k·30°)`. On a longitude equal to the double nearest k·30°, the first gave a
    few ulp, the second exactly −0, and the bracket check failed.
  - It hit 3 of ~190 000 restarts from a returned instant. It came from the change of the 1e−12 rule
    to the exact one.
  - Now both use one function (`PastBoundary`). The three instants are a regression test, and from a
    just-returned instant the call must answer.
- **Checked and sound:**
  - A brute-force crossing finder over the whole domain, sampling every 3–6 h with every extremum
    refined, matches the enumeration one to one for all nine bodies (largest time difference 0.50 s).
  - ~2.9 million further starts: random, at and ±1–2 s around every crossing, and at and around every
    station.
  - The jump's bound holds at 5-minute sampling. The finest peak is Neptune's 0.0414°/day at a
    central superior conjunction, against 0.043.
  - Illinois needs at most 17 iterations. The longest gap between two Pluto crossings is 30.3 years,
    inside the 40-year cap.
  - Chiron's first valid `from` is 1.23 h into its span.

**Tests and goldens** (3 minor findings and 2 nits; the 3 and one nit fixed, one nit needed nothing):
- **The frame model lacked IAU 1980 nutation's 18.6-year term** after Horizons' freeze (§4.4). With
  it, Neptune's residual is 0.005″ (was 0.010″) and Chiron's 0.003″ (was 0.006″). The bands are
  re-measured.
- **Mercury's worst-case band (0.13″) had no room for the solver's ±0.5 s.** Builds that stop
  elsewhere in the 1 s bracket (WASM, no FMA) move up to 22 instants by up to 0.99 s. Every worst-case
  band now adds ±0.5 s at the body's top speed.
- **Chiron's contract test** did not call the new function. It now checks the span's start, light
  time and end.
- **Nit: the freeze date.** It was estimated (2027-01-07). It is now read from the tables (2027-01-15)
  and kept in the golden.
- **Nit, no change:** the snapshot's 1 s band on instants holds by construction.
- **Checked and sound:**
  - Both generators and all three goldens reproduce byte for byte.
  - No crossing's fit window leaves the Horizons tables.
  - The generator, run on the library's own hourly longitudes, gives the same crossings.
  - The Horizons test fails on every altered input tried: no frame model, the drift's sign flipped, a
    0.03″ constant, +1 s on every instant.
  - All ingress tests pass at −O0 and without FMA, and the WASM instants pass the bands.

## 9. Option B landed

`tools/planets/gen_planets.py`: Saturn (2 560 d, degree 9, scale 0.2), Uranus (degree 9, 0.1),
Neptune and Pluto (degree 6, 0.1). The data regenerated from the same DE441 file is byte-identical to
the candidate §6 measured: 2 085 328 bytes (+25 448).

**Sign changes, the request's target:**

| | Saturn | Uranus | Neptune | Pluto |
|---|---|---|---|---|
| vs exact DE441, p50 / p90 / p99 | 0.54 / 3.6 / 15 s | 1.7 / 6.0 / 16 s | 2.5 / 6.5 / 21 s | 1.2 / 4.1 / 10 s |
| vs Horizons, residual RMS / worst | 0.015 / 0.052″ | 0.005 / 0.009″ | 0.006 / 0.011″ | 0.007 / 0.015″ |

All 188 911 crossings still match exact DE441 one to one, and all 2 276 match Horizons.

**What else moved** (all toward DE441):
- **Astrometric against Horizons, the whole domain, RMS / worst:**

  | | before | after |
  |---|---|---|
  | Saturn | 0.023 / 0.143″ | 0.008 / 0.065″ |
  | Uranus | 0.034 / 0.139″ | 0.005 / 0.019″ |
  | Neptune | 0.008 / 0.023″ | 0.004 / 0.010″ |
  | Pluto | 0.013 / 0.064″ | 0.002 / 0.011″ |

  Distance RMS fell from 177–653 km to 63–119 km.
- **Stations against exact DE441, the whole domain:** Saturn's worst went from 81 to 43 s. The worst
  shadow end is Saturn's 17 s, where it was Uranus' 71 s.
- **The characterization golden, those four bodies only:**
  - longitudes moved by 0.003–0.082″ (Uranus most);
  - stations by up to 3 s, shadow ends by up to 19 s, sign changes by up to 31 s.
- **Unchanged:** every other value. The other bodies' sign-change instants moved by microseconds,
  2–30 ulp of the time value, from §8's arithmetic fix.
- **Bands:** the tests' bands for Saturn–Pluto were tightened to the new measurements.
- **Cost:** `__const` +25 464 bytes and `__text` +88 bytes over the sign-change commit (all three
  modules: 50 624 / 2 119 352).
