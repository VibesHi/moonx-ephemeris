# MoonDataCalculator 3.6.0 · Integration plan

**Approved implementation plan.** Target the complete client integration at 3.6.0. The implementation notes below distinguish the changes verified so far from those still proposed.

The first work protects the exact time at which one interval ends and the next begins. The calendar can then show every interval that touches a chosen day, including short ones around midnight. The sky and chart calls add the coordinates, angles and classifications that clients currently have to derive. The last review compares what users see with both the prior release and the independent reference data.

**Fagan–Bradley remains in scope.** Two readings of the supplied Table III agree on all 216 entries. The authors specify 201 annual mean positions for 1800–2000. The remaining 15 entries need separate treatment. Step 12 records the evidence, the proposed tests and the publication checks still required. Model 1 remains unavailable in the starting build.

## 1. Baseline and release decisions

- Continue on master from `670c6e5`. The two existing local commits `b90f76c` and `670c6e5` form the first part of this release. Keep their [measurements and decisions](26-release-3.6.0.md). Compare each increment with its parent and the finished release with the immutable `v3.5.0` baseline, `1d07f04`.
- Keep `MDC_VERSION_MAJOR/MINOR/PATCH` at 3/6/0. The first commit already raised the minor version. New functions and enabling previously unsupported model 1 fit the [version rule](../CONTRIBUTING.md#versions). Preserve every existing signature, public structure layout, unit, frame, time range and meaning of every status code.
- A candidate is identified by its **commit hash** and header set. Multiple intermediate builds report 3.6.0. An integration build must prove the headers and linked binary contain the intended symbols.
- Keep the existing ΔT polynomials, earlier-time rule at repeated TT aspect crossings, 12° tithi definition, the element-sum apogee, local solar maximum rule and earlier [table decisions](25-release-3.5.0-plan.md#1-decisions). Preserve all existing tests and limits.
- Keep client code read-only during library work. A client report identifies a use case or a possible failure. The evidence for a computation comes from its defining publication, the authority's data or an explicitly identified test of a library convention.
- Every numbered change must stand on its own and pass §6 before a local commit. **No tag follows automatically.** Only a separate, explicit owner approval for the final candidate authorizes a local annotated tag. No remote operations.

### What a person using the calendar would see

| Situation | Proposed behavior | Why it matters |
|---|---|---|
| A day starts in one Moon sign, passes through a second and ends in a third | Show every stay, with its own start and end. The same calls answer “when does the Sun leave this sign?” | Looking only at the two midnights loses the middle sign. |
| A chart asks where Mercury is now | Classify its longitude in any of the three zodiacs. Retain the existing tropical planet ingress call. | A historical calendar of every planet's entry, reversal and re-entry is a separate feature. No such dependency was identified for the requested Moon calendar. |
| The Moon makes no selected exact aspect during its stay in one sign | Offer the whole stay, flagged as having no in-sign aspect. A client can hide it. | Borrowing an earlier aspect would start the interval before the Moon entered that sign. |
| A person selected Fagan–Bradley | Keep the selection. Report the setting as unavailable until the verified table is implemented and tested. | Silently substituting a different offset can show the wrong sign. |
| A person opens a sky view or a chart | Use the projected apogee on the sky and retain the established element longitude in the chart. | These are distinct directions on an inclined orbit. |

The owner approved the expanded scope, including the Moon and Sun interval searches, the flagged whole-sign convention when no aspect occurs, the day/night reversal for Pars Fortunae and the B1800–B2000 mean table. Track any remaining product decisions separately from reference verification.

### Requirements and change order

| Change | Request covered | Module | Depends on |
|---|---|---|---|
| 1 | Tithi reuse, exact phases, opposition continuation and precision at the client boundary | Core and planets tests, documentation | Current fixes |
| 2 | Complete local lunar-day bounds through gaps in moonrise | Core | 1 |
| 3 | Next lunar transit and all passages in a civil window | Core | 1 |
| 4 | Local parallactic angle and geographic points of the Sun and Moon | Core | Existing horizon geometry |
| 5 | Physical lunar phase angle | Core | Independent quantity-43 evidence |
| 6 | Mean and osculating apogee directions and projected rates | Astro | Mean-plane definition, geometric-state checks |
| 7 | Backward Sun longitude searches and common boundary refinement | Astro | 1 |
| 8 | Sign lookup, offsets, complete intervals and multiple ingresses | Astro | 7 |
| 9 | Configurable void-of-course intervals | Planets, composed with astro | 1 and 8 |
| 10 | Longitude-to-house assignment | Astro | Existing cusps |
| 11 | Pars Fortunae with explicit day and night determination | Astro | Existing chart and horizon frames |
| 12 | Fagan–Bradley and all model-dependent paths | Astro | Publication checks, verified rows and 7–9 |
| 13 | Cumulative compatibility, independent review, measurements and client handoff | All | Scope and evidence complete |

Start source acquisition and reference feasibility immediately, especially for 5 and 6. Keep the publication checks for 12 independent of the other implementations. A missing input blocks the dependent work. Do not silently drop it, invent a value, or mark the corresponding capability complete.

## 2. Definition and evidence policy

For every step, first read the named primary source or its actual output. Record edition, locator, frame, epoch, units, coverage and reuse terms. Then put the exact contract in the public header and [conventions](../docs/conventions.md) **before implementing the calculation**. Put the user-facing call description in [the API guide](../docs/api.md). When definitions differ, compare like with like at common inputs and record the choice and its consequences in [sources](../docs/sources.md). Clearly distinguish these three kinds of evidence.

| Kind | What establishes it | What to publish |
|---|---|---|
| Astronomical observable | Independent DE441 states and SOFA transformations, direct Horizons or USNO output at matched clocks and frames | Source, era, sample design, N, RMS and worst, signed bias where informative, reference precision, missed and extra events |
| Adopted convention | Defining text when one exists, otherwise explicitly the library's choice. Independently construct examples from verified inputs | Formula, equality and wrap rules, examples, disagreements and why alternatives differ |
| Software behavior | Exact interval membership, ordering, composition, ABI and cross-platform checks | Counts and worst counterexample, or exact invariants. Keep client display changes separate from scientific accuracy |

Use the widest supported overlap for each comparison. Extend each preliminary sample across the reference's available era and document exclusions. Test proposed causes across the authority's full coverage. Distinguish a full event census from a sampled grid. State USNO RAW differences against printed minutes separately from minute-rounded agreement. Unwrap angular residuals, compare direction vectors near coordinate singularities and report absent cases separately. Compare the order and identity of events before measuring their time differences. Never discard an inconvenient outlier from the primary result.

Do not turn feasibility measurements into tolerances. Derive initial bounds from the completed independent sweep and platform runs, rounded up at stated precision. Preserve old limits. If no external catalogue defines an answer, use independent input references plus exact rule tests. Characterization captures compatibility and cannot validate the science.

## 3. Common contract for the proposed additions

- Keep the [three existing targets](../docs/architecture.md#linking-and-ownership). Core links alone. Astro and planets each depend only on core. No required client framework, shared mutable cache, process-global settings or new runtime data files.
- Keep a C-valid, stateless interface with required caller-owned outputs. The sketches below omit pointer syntax. Use engine seconds, east-positive geographic longitude, WGS84 geodetic latitude, radians and signed radians per TT day. Use the existing input limits of −40 through +10 Julian centuries from the engine epoch, inclusive. Respect the smaller TDB integration and emission-time coverage of each small body.
- Validate times, finite angles, geographic ranges, selectors, every list entry, counts and pointers before returning success. Keep status 5 for invalid arguments and unavailable required planetary coverage. Keep the existing status 3 exception confined to its present function. Define every absent result and empty range explicitly. A missing event, undefined direction, unbracketed numerical solve and absent data are different cases.
- A new interval owns its left endpoint. An event at B belongs to the next interval in `[A,B)`. New strict searches exclude the query instant. Reusing an exact finite end must advance. Store the original engine double as the continuation token. Round only for display. Preserve each older function's documented continuation policy, including the 60-second step where specified.
- For a complete interval at the supported limits, return the known side and an explicit missing bound where a true endpoint cannot be supplied in range. Do not invent a boundary at the limit. No routine may silently turn a failed solve into an empty sign or a successful no-event claim. Specify the failure channel in the header before coding, respecting the existing module's status semantics.
- Classify a boundary once from a common bracket and a deterministic rule for the first representable instant on the new side. Keep the exact side on forward and backward searches. Check both neighbors with `nextafter`, ties, engine zero, longitude wrap and the model clock joins. A time-independent longitude lookup has no way to recover a rounded event time. The interval's returned sign is authoritative for that interval.
- Civil dates, time zones, display units, minute rounding, localization and application preferences stay with the caller. Supply actual consecutive midnight instants. Never assume a fixed length for a civil day.

## 4. Commit specifications

The names below are proposed public symbols. Outputs follow the arrow. All changes inherit §§2–3 and the per-commit checklist in §6. The test file lists below identify the focused work in addition to that checklist.

### 1 · Protect exact continuation across the client boundary

**Outcome.** An event can be displayed as a date and reused without changing the event. No new public symbol is needed. Retain the fixes in [the boundary record](26-release-3.6.0.md). A sidereal lunar day uses the tithi. Its meaning is independent of place and ayanamsa.

**Work.** Explain continuation in `docs/api.md`, `docs/phases-and-new-moon.md` and `docs/moon-days-and-zodiac.md`. Cover these operations separately.

- Convert an external instant once. Unix time minus 946727936 gives engine seconds on the ordinary UTC bridge. Preserve the underlying UT1 distinction in `docs/time-and-coordinates.md`.
- Retain the exact binary64 engine value for a cursor, a lossless serialized equivalent for persistence, and a separate value for presentation. Reuse an in-range tithi end or exact aspect result directly. Converting to a different epoch and back can move the input by one representable step.
- For existing phase, octant and legacy longitude searches follow their individual header instructions. A new/full time returned by the phase API can be used directly for tithi membership. That is different from asking the phase search for a subsequent event.

**Evidence.** Extend `tests/phase_tests.cpp` and `tests/planets_tests.cpp` only where coverage is missing. Test the previous double, exact time and next double at new/full moons, all tithi transitions, conjunction and opposition, custom angles near zero time, close distinct aspects, both domain edges and the eight backward clock joins. Compare forward and backward walks. Reproduce the client conversion separately, including the 2000–2049 and 2024–2030 walks. Do not prescribe a floating-point tolerance to force two legitimately different queries to agree. If a failure survives exact reuse, reduce it to a failing native regression before any algorithm change.

### 2 · Complete local lunar days

**Proposed** `mdcLunarDayInterval(t, lon, lat) → number, start, end`. Preserve the existing `mdcLunarDayBounds` and `mdcNextLunarDayStart` with their 30-hour horizon. The new result uses the same reset and rise definition, with the actual next boundary even when there is no moonrise for days. Keep this separate from tithis.

**Method.** Reuse the current number and start. Search strictly after t through the next new moon or domain end, stopping at an earlier qualifying rise. Continue from the exact end of an empty scan window. Reconcile a simultaneous rise and reset as one start of day 1. Return NaN only for a genuine unavailable side at the supported boundary. Guard progress and iteration bounds even on a grazing rise. Do not change the spherical rise definition to the airless horizontal-position model.

**Evidence.** Extend `tests/moonday_zodiac_tests.cpp` and the continuous and selected-site checks in `tools/accuracy/src/calendar.cpp`, `local_events.cpp` and `site_45n.cpp`. Independently merge DE441 rise roots and geocentric new moons using the stated rise threshold. Compare counts, exact adjacency, start and end times, with false positive and missed event totals. Cover both poles, transitions into and out of polar gaps, windows ending at a reset and the short-day examples near 2011-11-25 at 53.90° N, 27.56° E. Check that the old and new calls agree whenever both old bounds exist.

### 3 · Lunar meridian passages

**Proposed** `mdcNextMoonTransit(from, lon, lat, kind) → when` and `mdcMoonTransitsWindow(from, to, lon, lat, out, capacity) → count`. An event holds engine seconds and kind, proposed 0 upper and 1 lower. Use a distinct structure. Preserve the old day-start call and its left-inclusive window.

**Definition.** Solve apparent lunar hour angle 0 or π, including below-horizon passages. Longitude defines the meridian at a pole. Latitude is validated for consistency with local functions. Upper transit can differ from maximum altitude. [USNO defines meridian transit](https://aa.usno.navy.mil/faq/RST_defs). The lower-passage convention and the enumeration contract belong to the library.

**Search and output.** A next search excludes its input and may cross midnight. It returns NaN on success when the supported end cuts off the next event. Prove a search bound from the whole-domain rate sweep. The window uses the existing civil-window span rule, 0 < to − from ≤ 172800 seconds, and enumerates both kinds in chronological order. Require valid output storage even at zero capacity. A proposed count contract reports the total required and writes the earliest events that fit, permitting retry without guessing. Document this explicitly because the older phase buffer reports the number written. Zero events is a successful count of zero. Reversed, empty or oversized windows and negative capacity return 5.

**Evidence.** Extend `tests/riseset_tests.cpp`, the existing USNO transit fixtures and `tools/accuracy/src/calendar.cpp`. Independently solve the meridian equation from DE441 and SOFA with a separate root finder. Use actual USNO upper transits at printed precision. Test exact endpoints, adjacency, no transit, both kinds, multiple passages, buffer guards and agreement with the old call on matched days. Include the Paris civil date 2012-10-28 with two upper passages, and a short day where a fixed window would include tomorrow's event. In native tests use explicit UTC instants and coordinates, with no operating-system time-zone dependency.

### 4 · Local Moon orientation and world-map points

**Proposed** `mdcMoonParallacticAngle(t, lon, lat) → q` and `mdcSunMoonSubpoints(t) → sunLon, sunLat, moonLon, moonLat`. Use the core's position and horizon frame in `src/core.cpp` and the public wrappers in `src/mdc.cpp`. A paired geographic call shares the frame and avoids forcing map users to link astro.

**Parallactic angle.** Use the airless topocentric direction at a sea-level WGS84 site. Measure the signed angle from celestial north toward the zenith in the sense of [IAU SOFA](https://www.iausofa.org/2023-10-11c) `iauHd2pa`. Propose (−π, π] with a documented undefined result, status 0 and NaN, when the tangent reference direction vanishes. Define the precise test and the pole convention before coding. Measure conditioning near zenith and nadir separately. Do not mix apparent RA with mean sidereal time or alter the existing pre-parallax bright-limb angle.

**Subpoints.** Return east longitude in [−π, π) and geodetic latitude in [−π/2, π/2]. Find the sea-level WGS84 site where the airless topocentric centre is at zenith. Longitude comes from apparent RA and the matching Earth rotation. Solve latitude using the range and the ellipsoid normal. [NASA NAIF distinguishes the nearest point from a radial intercept](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/cspice/subslr_c.html). Document the choice of apparent inputs, clock and omitted polar motion. Keep shading, projection and cache policy outside the library.

**Evidence.** Extend `tests/position_tests.cpp`, `tests/transform_tests.cpp` and `tools/accuracy/src/local_sky.cpp`. Use independent DE441/SOFA vectors with `iauGd2gc`, `iauAe2hd` and `iauHd2pa`. Check additional Horizons airless observer directions. For subpoints solve the nearest point independently in Cartesian coordinates. Also back-project through each horizontal call and report the angular distance from zenith as a consistency check. Test longitude wrap, equatorial crossings, high latitude, both hemispheres, below-horizon cases and degeneracies. Record wrapped errors, vector separation and singular counts.

### 5 · Physical Moon phase angle

**Proposed** `mdcMoonPhaseAngle(t) → angle`, unsigned [0, π], geocentric at reception. Use [JPL Horizons quantity 43, φ](https://ssd.jpl.nasa.gov/horizons/manual.html), with the Sun direction at reflection and the astrometric observer leg. Zero is full illumination and π is the dark limit. An event defined by a longitude difference need not have either limiting value. Preserve `mdcPhaseInfo`, `mdcEarthshine`, cycle fraction, phase names and event times.

**Feasibility before the public symbol.** Request Moon 301 relative to Earth centre 500@399 in TT, quantities 10, 24 and 43 together. Verify the header, units, labels, frame, rows and precision. Compare the existing illumination inversion, a full apparent triangle, the independent light-time solution and a candidate using the shipped series. Compare each against the correct column. Quantity 24 includes a different aberration treatment. A result equivalent to the old lit fraction is insufficient evidence for quantity 43.

**Evidence.** Use a dedicated pinned input manifest and generator under `tests/` for the direct sample. Extend the independent DE441 calculation under `tools/accuracy/src/` and the existing phase suite. Iterate the two light-time legs on barycentric states. Validate against φ before using that calculation as a wider reference. Extend beyond the 2024–2030 pilot across the available eras and include close alignments, eclipses, quadratures, lunar distance extrema and supported-date limits. Quantify proxy errors, derivative step sensitivity and cost. If the fit cannot support the chosen observable, report the discrepancy before changing the definition. Do not silently substitute quantity 24, change the lit fraction, or add a new ephemeris payload.

### 6 · Mean and osculating apogee directions

**Proposed** `mdcMoonApogeeEcliptic(t, kind) → longitude, latitude, longitudeRate` in astro. Retain `mdcMoonApogee` as the element longitude and its own rate for chart calculations. Return a geometric direction on the true ecliptic and equinox of date. Longitude is [0, 2π), latitude [−π/2, π/2], rate signed radians per TT day. Specify invalid kind and undefined plane or apsis handling.

**Mean, kind 0.** Use the existing Simon et al. mean perigee and consistent mean ascending node. Verify the plane convention separately. A fixed mean inclination of 5.145° is a candidate library convention based on [NASA's description of the lunar orbit, §4.4](https://eclipse.gsfc.nasa.gov/SEhelp/moonorbit.html). Identify it as such. Check the original mean-element treatment before choosing a secular alternative. Rotate the in-plane apogee about the node into the ecliptic. Adding latitude to the element longitude would point in a different direction.

**Osculating, kind 1.** Reuse the simultaneous geometric state estimate in `src/astro/lunar_node.cpp`. Derive the direction opposite the eccentricity vector. Use one frame and apply position nutation once. Evaluate the signed derivative of the **projected** longitude, checking the existing ±0.01 TT day difference against smaller steps across wrap and rate reversals.

**Evidence.** Extend `tests/gen_apogee.py`, `tests/gen_apogee.c`, `tests/goldens/apogee.h`, `tests/astro_points_tests.cpp` and `tools/accuracy/src/apogee.cpp`. Keep old element columns unchanged. Derive independent direction rows from [Horizons geometric elements](https://ssd.jpl.nasa.gov/horizons/manual.html), including inclination, node and argument of periapsis, and rotate with SOFA. Independently compare direct DE441 states across the full span. For the mean result verify the selected model by an independent vector rotation and original element checks. Separate reference agreement from differences between the two definitions. Report longitude, latitude, angular separation, rate, sign changes and rate-sign disagreements near stations.

### 7 · Backward Sun searches and reusable boundary solving

**Proposed** `mdcMostRecentSunLongitude(before, target)`, `mdcMostRecentSunLongitudeSidereal(before, model, target)` and `mdcMostRecentSunZodiacConstellation(before)`. Mirror the existing Moon outputs, including the sign entered in forward time for the last call. Keep these functions in astro alongside the forward Sun searches. Reuse existing core positions.

**Method.** Generalize the Moon-specific backward helper in `src/astro/mdc_astro.cpp` to take the correct body's speed limits and moving target. Do not copy the lunar rate bounds for a Sun search. Respect the existing angular equality convention for the matching legacy family, including the astro 10⁻¹² rad rule. Return NaN and, where applicable, −1 when no previous in-range crossing exists. Keep this strict event query separate from finding the interval containing t. A strict previous query at a boundary can legitimately return the previous cycle.

**Evidence.** Extend `tests/astro_crossings_tests.cpp`, `tests/astro_constellations_tests.cpp`, `tests/api_tests.cpp`, `tools/accuracy/src/crossings.cpp` and `sidereal_signs.cpp`. Independently locate DE441/SOFA solar crossings using a continuous unwrapped difference from the chosen reference. Check both directions around zero, 2π, every sign boundary, annual model joins, just inside and outside the equality threshold, and range cutoffs. For the astronomical system, check the actual B1875 boundary at the event.

### 8 · One sign definition for lookup and complete intervals

**Proposed** `mdcZodiacPosition(t, longitude, system, model) → sign, offset, width`, `mdcMoonSignBounds(t, system, model)` and `mdcSunSignBounds(t, system, model)` returning sign, entry and exit. Accept apparent geocentric longitude of date from any body for lookup. Publish distinct named selectors for zodiac and ayanamsa. Propose systems 0 tropical, 1 sidereal, 2 astronomical. Require model 0 when no sidereal offset applies. For sidereal use the existing ayanamsa codes. Reject unsupported combinations with 5.

| Zodiac | Definition and units | Reference |
|---|---|---|
| Tropical | Twelve equal intervals from the true equinox of date, Aries index 0. Begin at kπ/6. | Original definition in [the references](../docs/references.md#charts-constellations-and-counting-conventions), independent arithmetic on DE441 apparent places |
| Sidereal | Subtract true ayanamsa at the evaluation instant, wrap, then use twelve equal intervals. At each root evaluate the moving offset. Common nutation cancels when comparing on mean axes. | Original tables and examples, Indian Astronomical Ephemeris for Lahiri, IAU 2006 precession and SOFA rotation checks |
| Astronomical | Use the thirteen unequal intervals of the ecliptic itself. Ignore body latitude in this lookup. Return actual angular distance from entry and actual width. Ophiuchus is index 8. | Delporte boundaries and Roman's independent constellation lookup in B1875, CDS VI/42 and VI/49, [existing boundary work](22-constellations.md) |

Use the same [constellation definition](../src/mdc_astro.h) as `mdcZodiacConstellation`. Keep that separate from the sky constellation of a direction including latitude. Return offset in [0, width) radians. A sign wider than 30° may have a displayed offset greater than 30°. Converting radians to degrees is a display operation.

**Interval algorithm.** Locate the two adjacent moving boundaries by sign and revolution. Refine them using a shared event identity and the time-side rule in §3. Choose the containing interval by comparing t with the refined endpoints, correcting an initial angular guess at an edge. Handle repeated TT intervals at model joins consistently with the owner's earlier-time rule where applicable. Do not infer the immediately preceding entry by simply calling a strict previous search at t. Do not use a fixed sign table, day-cached offset or the legacy +60 step to decide membership.

**Enumeration.** To cover a civil window, request the interval containing its first instant. While entry precedes the requested end, return its intersection for display and retain the full endpoints for event calculations. Continue at the exact exit. Stop at an unavailable side or the requested end. Assert strictly increasing exits. This permits any number of changes without an assumed two-sign limit. Use a typed mapping between astronomical indices and client identifiers.

**Evidence.** Extend `tests/moonday_zodiac_tests.cpp`, `tests/astro_crossings_tests.cpp` and `tests/astro_constellations_tests.cpp`. Use the [independent apparent-place chain](../tools/accuracy/src/reference.h) and an independent membership scan, including the moving sidereal model and the Roman bands rather than a copy of the shipping edge solver. Walk all boundary types in both directions. Check exact adjacency, the doubles on either side, all degree wraps, sign widths, equality at each reported start, polar and date-line civil windows and the two astronomical entries on 2000-01-30. Include continents and centuries beyond the modern example. Keep the existing tropical planet ingress call and station behavior. Complete planetary timelines, if requested, need separate monotone segments around reversals, tangency tests, multiple re-entries and shorter ephemeris coverage.

### 9 · A bounded void-of-course interval

**Proposed** `mdcMoonVoidOfCourseInSign(entry, exit, bodies, bodyCount, angles, angleCount) → start, end, hasAspect, bodyIndex, angleIndex`. Two calls give the full feature. First obtain uncut Moon sign bounds from astro for the requested zodiac. Then pass them to planets. All astronomy and interval selection stays in the library. The caller chooses its zodiac, bodies and angles. This avoids a dependency from planets to astro. Document the two-call sequence and supply a usage test linking both.

**Rule.** The library's proposed convention takes the last exact selected aspect X in [entry, exit). If it exists, the void interval is [X, exit). If none occurred, return the whole sign with `hasAspect = 0` and both indices −1. A contact exactly at entry qualifies and has `hasAspect = 1`. A contact at exit belongs to the next sign. A client can hide empty-sign intervals without looking back into the previous sign. The convention is configurable and carries no claim of a unique historical definition.

**Implementation.** Share the strict aspect solver, signed angular targets and original index tie-breaking with `mdcMostRecentMoonAspect`. Search only inside the supplied window and check every requested body's coverage, including emission time. Require finite, increasing, supported bounds and nonempty lists. Reject missing coverage with 5. Treat a failed solve as a failure. Never infer “no aspect” from an unbounded query returning 5 or require data earlier than entry. A complete sign is needed at domain limits.

**Evidence.** Add a bounded reference enumeration from an independent fine-grid DE441/SOFA search plus the existing [Horizons comparison](../tests/goldens/horizons_aspects.h). Verify all relevant roots, including both signs of each angle, against the independently derived sign boundaries. Separate body/angle identity, aspect absent, ordering, duration and endpoint residuals. Use `tests/planets_tests.cpp` and `tools/accuracy/src/moon_aspects.cpp`. Cover the tropical empty sign beginning 2002-08-05, the astronomical one beginning 2001-07-02, the 2026-04-26 square after Virgo entry, the subsecond case on 2032-06-27, ties, custom sparse lists, small-body cutoffs and signs with two changes in one civil date. Test adjacent windows and the union of their results. Do not inherit a six-day pad or minute-rounded ordering.

### 10 · House membership from supplied cusps

**Proposed** `mdcHouseOfLongitude(longitude, cusps) → house` in astro. Use twelve cusps in the same angular frame as the supplied longitude. Return house 1–12. A cusp belongs to the house beginning there. Normalize once and test cyclic half-open arcs. Require one ordered turn including the last-to-first edge. Reject non-finite, duplicate, reversed or ambiguous arrays with 5. Test exact and near-degenerate polar cusps before promising every successful house calculation yields assignable cusps. A zero-width house needs an explicit rule if encountered.

**Scope.** No planet code or second chart calculation is necessary. For a transit in natal houses, calculate the natal cusps once. Express the body and cusps in the same selected convention at their respective dates. Respect `systemUsed` and the existing Placidus fallback. Whole Sign origin sets the sector starts. Avoid subtracting the offset twice. This is a longitude assignment convention and makes no claim about three-dimensional house placement.

**Evidence.** Use a separately unwrapped and sorted interval check in `tests/astro_chart_tests.cpp` and `tools/accuracy/src/houses.cpp`. Test every cusp, both neighboring representable longitudes, rotations, wrap, malformed inputs, all three systems and fallback. Use the existing Dalton print comparison for the upstream cusps. For the assignment itself publish exact partition and ownership counts. Another program's chart is not a golden for the rule.

### 11 · Pars Fortunae and day versus night

**Proposed** `mdcParsFortunae(t, lon, lat) → longitude, isDay` in astro. Use one chart instant and observer, the existing eastern Ascendant and apparent geocentric Sun and Moon longitudes, in the same frame. Return longitude in [0, 2π) and day flag 0 or 1. Convert to a sidereal sign once downstream if requested.

**Rule proposed for review.** [Paulus Alexandrinus, Introduction, chapter 23](https://zodiac.stream/library/paulus/23-23-on-the-seven-lots-in-the-panaretos/) describes the directional reversal. Use Ascendant + Moon − Sun by day and Ascendant + Sun − Moon by night. State the selected tradition explicitly. Other traditions use a single arc. Compare the alternatives on a common sample and record the angular and sign differences. Matching an application cannot establish a historical definition. This plan proposes one named convention.

For this library, define day by the topocentric airless solar centre at altitude ≥ 0. That exact threshold and its equality rule are the library's choice. Distinguish it from standard upper-limb sunrise, twilight and a half-circle test based on the Ascendant. Preserve the chart's polar convention. An unknown birth time is a client data issue.

**Evidence.** Verify the defining text and any worked examples, then test independently calculated arcs, wrap, conjunction and opposition. Build reference day/night cases from direct DE441/SOFA horizon vectors, independent chart axes and exact synthetic inputs at zero altitude. Cover both sides of crossings, polar day and night, and the change of eastern horizon intersection. Report classification disagreements separately from longitude errors on matching classifications. Use `tests/astro_chart_tests.cpp` and the chart sweep.

### 12 · Fagan–Bradley, model 1

> **2026-12-22.** Table III is now test data. The library carries the printed 1950.0 value with IAU 2006
> precession. See [note 28](28-release-3.6.0-review.md#faganbradley).

**Source verified against the supplied pages.** Cyril Fagan and R. C. Firebrace, *Primer of Sidereal Astrology*, ISBN 978-0-86690-427-8 on the back cover. The copy has prefaces to the third edition and the first US edition. Identify it by its digest pending confirmation of the printing. The 1950.0 anchor is on printed p. 13 in this copy, followed immediately by p. 15. Use p. 16 for the conversion, pp. 137–138 for the epoch and worked example, pp. 142–143 for Table III and pp. 144–145 for the corrections. Preserve the [owner's table decision](25-release-3.5.0-plan.md#commit-6-krishnamurti-and-raman). Keep page images outside the repository. Confirm the bibliographic locator, reproducible public inputs and reuse terms before committing numerical data.

| Item | SHA-256 |
|---|---|
| Supplied 149-page PDF | `c12c84a2fdd2ddcba06be06d8647ad5783948bb707869004f5a29914cd58e543` |
| Printed p. 142, PDF p. 144, 300 dpi PNG | `86636bd6881ab42c3f213b8360637452399758feace8bf3a53f418e2b3338f77` |
| Printed p. 143, PDF p. 145, 300 dpi PNG | `87ff5abf230c513bf99a80c5ecd0895904bafbbfcdd66e229002d8eb4942e46f` |
| Study table sorted by year, all 216 rows with locators and differences | `57c8cec3d0e2fc0491b3708108275b2d94c6911364af2367ff9b2022cb778a31` |

**Two readings.** One reader entered full page images by column, then separately rendered rows in shuffled order. Both entries agreed by page, column, row, year and all angle fields for 216 distinct years, 1800–2015. The text layer supplied no digits. The final row of p. 142 contains 1902, 1940 and 1978. The 2001 row prints `5 15.01.0`, read as 5°15′01.0″. The offset increases strictly. The 1868 row reads 7°06′10.8″ in Pisces. The steps into 1868 and 1869 are 49.3″ and 50.2″, resolving the earlier OCR discrepancy.

**What to implement.** The text on p. 137 and the heading on p. 142 both specify 1800 through 2000 inclusive at the start of the Besselian year. Use the 201 printed mean positions. Subtract the angle within Pisces from 30° for the mean offset. Interpolate linearly in Besselian epoch on TT. The Gregorian year starts for models 2 and 3 remain unchanged. SOFA `iauEpb2jd` followed by `iauEpb` round-tripped all 216 integer epochs exactly in the probe. Test both directions of the angle conversion separately.

**Unusual steps.** Of 200 steps in the stated span, 86 are 50.2″ and 109 are 50.3″. The exceptions, keyed by ending year, are 1859 (49.2″), 1860 (51.3″), 1868 (49.3″), 1870 (51.3″) and 2000 (49.4″). Eight of 199 second differences exceed 0.1″ in absolute value. Keep the printed values. The pattern alone cannot establish replacement digits. Identify suspect entries and confirmed misprints separately in the source notes and generated golden header. Any numerical correction needs evidence and owner approval.

**Why keep 2001–2015 separate.** A further 15 rows on p. 143 fall outside both stated limits. Extrapolating from the B2000 row with SOFA `iauP06e` and comparing at these 15 Besselian starts gave 12.940″ RMS and 18.731″ worst absolute difference. Adding `iauNut06a` longitude nutation once gave 0.820″ RMS and 1.273″ worst. Comparing the 14 annual differences wholly inside the extra span gave 3.871″ and 0.404″ RMS respectively. For the 200 steps inside the heading the same comparison gave 0.165″ and 4.116″ RMS. The extra rows appear to include nutation already. The source does not specify their convention. Retain them as a separate diagnostic.

**Checks on the examples.** The B1950 row gives 24°02′31.4″, 0.04″ above the p. 13 anchor. Using only that anchor with SOFA general precession across the 201 printed means gave 0.644″ RMS and 1.328″ worst at B2000. The p. 16 subtraction for 1963-01-01 at 0 h UT gives 24°13′10.38″ exactly. Separately, interpolation and position nutation using the clock at `670c6e5` gave 24°13′10.497945″. Measure and report this difference separately from agreement at the printed mean epochs.

The p. 138 example for 1874-11-30 gives the correct Table III starting row. Its Table IV result rounds to −45.05″. Table V gives +6.85″ at 24° and +7.12″ at 25°, so the stated 24°21′ interpolates to +6.9445″. The example uses +9.45″, the entry for 34°. Its final vernal point of 7°00′32.7″ in Pisces exceeds the result from the example's own inputs by 2.5055″. Preserve both results and explain the inconsistency. Do not tune a model or a test limit to match that arithmetic.

**Calendar sensitivity, planning only.** At `670c6e5` scan apparent Moon and Sun longitudes over 2001–2015 UT at six-hour and three-hour steps, bisecting every sign change to within 0.00001 s. Both grids agreed in order and time to that resolution. Compare each alternative with extending the printed B2000 mean by IAU 2006 precession. Apply the same position nutation once in all cases. These are differences between conventions.

| Alternative | Moon, 2,407 crossings, RMS / worst | Sun, 180 crossings, RMS / worst |
|---|---:|---:|
| Append the extra rows as means and continue from B2015 | 22.981 / 37.843 s | 306.370 / 456.133 s |
| Advance the p. 13 anchor alone | 2.426 / 2.709 s | 32.347 / 33.422 s |

The [existing generator](../tools/ayanamsa/gen_tables.py) packs whole arcseconds in unsigned shorts. Add a dedicated tenths-of-an-arcsecond representation with an explicit range check, for example signed 32-bit integer tenths of the entire offset. Preserve the existing arrays unchanged. Retain the approved interpolation and extension by the change in IAU 2006 precession from the nearest endpoint unless the primary text establishes a different rule requiring review. Apply position nutation once for the true offset. Use the corresponding means for moving sidereal roots.

**Code and evidence.** Change `tools/ayanamsa/gen_tables.py`, its README, the new numerical TSV with pin, the generated include and golden, the selector and calculation in `src/astro/ayanamsa.*` and `src/astro/mdc_astro.cpp`. The current two-table branch routes any non-2 selector to Raman. Replace it with explicit validated dispatch before admitting model 1. Update all affected comments and accepted-model lists. In `tests/api_tests.cpp` and `tests/astro_points_tests.cpp` replace the model-1 rejection cases with positive tests and retain rejection tests for genuinely unsupported selectors. Check the original models unchanged.

Verify all 201 printed mean epochs to half the printed unit, every midpoint, both extensions, true versus mean conversion, worked examples and the two boundaries of each table. Pin the proposed numerical input separately from the study table. Extend the annual sweep, both directions for both luminaries, sign lookup, sign intervals and void composition to model 1. Check each event against independent positions and independently evaluated offsets. Do not present extrapolated dates as printed evidence.

### 13 · Final review and integration candidate

Rebuild from the exact candidate, without a version bump. Re-run the complete chain in §6. Independently compare every previously published signature, structure layout, legacy status and unchanged characterization field against `v3.5.0` and the pre-expansion `670c6e5`. Classify every intentional change. Recheck the [earlier graze and continuation results](26-release-3.6.0.md), USNO inputs, full eclipse comparison and observed-clock note.

Run a second review by feature rather than by commit. Include mixed-module workflows, a client-language C bridge smoke test, time conversion, day-boundary enumeration, Ophiuchus mapping, empty signs, repeated TT, altitude equality and hidden or unsupported selections. Verify core-only, core with each optional target separately, and all modules. Confirm that including public types from the new APIs does not force the other optional target into either partial build.

Run both existing read-only client parity scripts against this checkout. Give the exact-rise script the directory emitted by the first script. Add independent diagnostics for new functionality outside their coverage. Compare user-visible labels, dates, minute rounding, sign or house membership and retrograde flags on declared grids. Report the client baseline and candidate hashes. Update the external handoff note with every new function, replaced workflow, known limit and measured effect. Do not copy client code, machine paths or product-specific instructions into public documentation.

Prepare a local candidate manifest with the final commit hash, all new symbols, expected version, source digests, build selections, gates and unresolved exclusions. Tell the owner exactly what can be integrated. Keep the candidate untagged. Approval of this plan, a successful integration test and a green gate report are each separate from explicit authorization to tag.

## 5. Evidence and release risks to resolve first

These are test designs. Preliminary results from exploratory probes must be rerun and archived with the production comparisons before supporting any release claim.

| Risk | Independent check | Stop condition |
|---|---|---|
| A time survives display but changes which interval owns it | Pass exact, epoch-converted and minute-rounded cursors separately. Compare the selected event and raw bit pattern. | Exact input fails, or a proposed adapter discards the raw cursor. |
| A location has no rise for many days | Independently enumerate local rises and new moons to the next reset. Split the enumeration across empty windows. | The loop stalls, loses the reset or mislabels an empty horizon as a missing day. |
| A strict search and interval membership disagree | Test each boundary, adjacent doubles, full adjacent walks, model joins, and the same range split many ways. | Duplicated, skipped or overlapping intervals, or a genuine distinct close event suppressed by padding. |
| A sign contains no selected aspect | Inspect a separate list of all exact roots in the complete sign, with verified body coverage. | A prior-sign event is borrowed, an exit event is included or a reference gap is mistaken for no event. |
| An approximation appears to match the wrong observable | Compare both definitions in the same frame and time scale on the same inputs. | The closest match is to a different quantity, or the claimed accuracy rests only on agreement with a client. |
| One source is missing or ambiguous | Confirm the original, record the alternatives and obtain a decision on unresolved print or definition issues. | The dependent capability stays open until the evidence or an explicit change of scope is recorded. |

### Which sources establish which facts

- **Astronomical positions and motion.** Use the [existing DE441 slice and SOFA release](../tools/sunmoon/README.md#inputs), direct [Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html) observer or element output and the independent [reference chain](../tools/accuracy/src/reference.h). Use consistent TT, TDB and UT1 conversions. Check direct rows before trusting a derived reference.
- **Calendar and transit.** USNO supplies the meridian and upper-limb definitions and published comparisons. The library owns its counting rules and search horizons. The Indian Astronomical Ephemeris supplies printed tithi ends. IERS C04 supplies the observed-clock diagnostic only. Retain the clock and printed discrepancies already documented.
- **Zodiac and chart.** Use the [original references](../docs/references.md) for the constellation boundaries, precession, charts and numbered tables. Derive convention tests independently of production code. Label the chosen tradition or library rule whenever no single official answer exists.
- **Generated evidence.** Every new input must have a public acquisition recipe, exact query and column interpretation. Pin fixed files with SHA-256. For live responses record request identity and response digests in the generated header. Explain any stable-row hash needed for time-varying banners. Keep the original file digest and any row-only digest distinct. Never commit book images or a copied third-party implementation.

## 6. Required work in every implementation commit

This is a routing checklist for [CONTRIBUTING](../CONTRIBUTING.md) and [AGENTS](../AGENTS.md). Read them again when implementation begins. Each increment contains its own code, tests, evidence, documentation and measurements. Do not postpone those items to change 13.

### Before touching production code

1. Confirm master, local history and intended files. Preserve unrelated work. Record the parent hash and baseline measurements. Keep all intermediate products in ignored build directories or outside the checkout.
2. Check the original publication and actual inputs. Write the contract and edge-case table. List the expected old and new results. For a defect, reproduce it on the parent with a failing test. For an addition, construct the independent reference before trusting the new result.
3. Record the applicable checklist rows and planned dependencies. Do not introduce a new module or relax a gate to accommodate a feature.

### Files to account for

| Change | Update in the same commit, or state the reason for no change |
|---|---|
| Each public addition | Appropriate `src/mdc.h`, `src/mdc_astro.h` or `src/mdc_planets.h` and implementation. `CHANGELOG.md` under 3.6.0 Added. `docs/api.md`, `docs/conventions.md`, `docs/sources.md`, `docs/accuracy.md`, `docs/performance.md`. `README.md` module table and exclusions when affected. Retain the current version macros. |
| Each new option | As above for the existing header and applicable functions. Update accepted selectors, invalid cases, option-specific test, snapshot and timing scenarios, comparisons and exclusions. In particular update both occurrences of the ayanamsa list in `README.md`. |
| Existing behavior | Preserve unrelated fields. If a change is necessary, record its definition and measured size in `CHANGELOG.md` under Changed or Fixed as appropriate. Recheck references, snapshots, affected topic pages and every repeated figure. Stop for a breaking change. |
| Snapshot and concurrency | `tests/characterization_common.h`, `tests/gen_characterization.cpp`, `tests/characterization_tests.cpp`, `tests/regen_characterization.sh`, `tests/goldens/engine_characterization.h` and `tests/thread_safety_check.cpp`. Exercise every new function, mode and output field, including absence, indices, counts and flags. |
| Source or test file added, split or renamed | `tests/sources.sh`, `CMakeLists.txt`, `tests/README.md`, `tools/sunmoon/generate.py`, `tools/planets/README.md`, `LICENSE` and `README.md`. Verify CMake's folder selection and every named compilation list, including direct client builds. Prefer existing files where coherent. |
| Source data, golden or generator | Appropriate `tests/gen_*` or `tools/` generator, fetcher, pinned inputs and generated outputs. Update its README recipe, `tests/fingerprints.py`, generator-written `tests/fingerprints.tsv`, `tests/README.md`, `LICENSE`, `docs/references.md` and `docs/sources.md`. Check source-specific reuse terms. |
| Accuracy measurement | Affected `tools/accuracy/src/` or Python sweep, `tools/accuracy/build.sh`, `tools/accuracy/run.sh`, `tools/accuracy/tables.py`, `tools/accuracy/fetch.py`, input manifests, `tools/accuracy/README.md`, `docs/accuracy.md`, `docs/sources.md` and `README.md`. Confirm actual output rows, not just repeated digits. |
| Timing and size | `tests/bench/bench.cpp`, `tests/measure_sizes.sh`, `docs/performance.md`, `CHANGELOG.md`. Include all new functions and materially different options. Keep harness output labels uniquely mappable to public rows. |
| Explanation | Update the relevant `docs/moon-days-and-zodiac.md`, `docs/phases-and-new-moon.md`, `docs/rise-set.md`, `docs/moon-position.md`, `docs/sun-position.md`, `docs/time-and-coordinates.md` or `docs/architecture.md`. Index any new page in `docs/README.md`. No public links into the working record. |
| New module, vendored code or new gate | None planned. If necessary, stop and apply the additional rows in the contribution table, including public header registries, third-party notices, CI and gate documentation. No removals or renames of public calls are planned. |

### Regeneration and measurement order

1. Run `tests/measure_sizes.sh` on the parent and save the timing baseline. Use the documented toolchains with a fresh writable Emscripten cache. Check the external helper paths and fail-fast behavior before use. A wrapper finishing does not prove its individual commands succeeded.
2. Build the intended feature and focused tests. Re-run any changed generator or importer. Register its source dependencies, including files consumed indirectly and code blocks in the recipe. A declared partial file must be unambiguous in its fingerprint group.
3. Check `tests/fingerprints.py` against the actual changed source set. Core edits can invalidate `tests/goldens/de441_moon.h` as well as the planetary event tools. Use `tests/gen_de441_moon.sh` with the pinned Moon tables. For core or planets edits use the [planet regeneration recipe](../tools/planets/README.md#regenerate) including `tests/goldens/de441_stations.h` and `de441_ingress.h`. Changes under math, moon or sun can also invalidate the [four fitted includes](../tools/sunmoon/README.md#regenerate-and-compare) and their published checks. Rebuild and compare the affected products. Record identical results explicitly.
4. For intended new fields and options, run `tests/regen_characterization.sh`. Compare each scenario and field with the parent. Identify all changed existing values, their era, N, RMS and worst, plus discrete changes. Do not regenerate to quiet a failure or record any output without reproducing it. If inputs are missing, preserve the failed check and report the command and output.
5. Build fresh accuracy tools against verified inputs. All five groups currently share a source snapshot. When it changes, run **reference, houses, eclipses, tests and almanacs**, respecting the dependencies of tests on eclipses and almanacs on reference. Use the [complete recipe](../tools/accuracy/README.md#run). Compare each group with `tools/accuracy/tables.py GROUP OUT/GROUP --compare docs/accuracy.md`. Update every affected public figure and its repeats from the reviewed output. Never reuse an incomplete build or compare outputs from another source snapshot.
6. Measure linked sizes again, update the three documented selections and rerun until the size check verifies the rows. Run optimized timing workloads separately, after the sweeps, following [the timing method](../docs/performance.md#native-calls). Record flags, dates, sites, batch sizes, measurement units and size changes from parent and baseline. Keep raw measurements with the corresponding working record. Do not promote preliminary timings from a busy machine.
7. Run the entire verification chain below on the final content. If any gate fails, retain its output, fix the cause and repeat every affected check. Never loosen a limit. Review only the intended staged files. Commit locally after success. Report the hash, measured results, remaining work and checklist Review.

### Verification chain

- `tests/run_tests.sh` including public links, documentation, generated sets, offline tool regressions, side builds and the native suite. Check the expected symbols and structures from a plain C caller.
- `tests/check_exports.sh` against the unchanged baseline tag and `tests/check_wasm_split.sh` for the WebAssembly split. Verify both optional modules also build without one another.
- Android NDK library builds for the two documented targets and the Android test link. State separately whether a device ran any test.
- `tests/run_tidy.sh`, `tests/run_tsan.sh`, AddressSanitizer plus UndefinedBehaviorSanitizer, the Node/WebAssembly suite, and the CMake release build and demo. Follow [the test recipes](../tests/README.md) and [CI](../.github/workflows/tests.yml). Keep the existing stricter full chain for each implementation commit.
- Before a feature report, inspect the diff, compare the emitted and expected public symbol lists, rerun `tests/check_docs.py`, `tests/check_public_links.sh` and `tests/fingerprints.py check`, and verify generated files against the actual regenerated output. Documentation checks cannot establish the truth of a definition. Read the affected text.

## 7. Implementation notes

Append one entry for each actual commit. Include the parent hash, resolved decisions, original source locators, input digests, measurement era, method, N, RMS and worst or exact counts, sizes and timing changes, snapshot differences, gate output summary, deviations and their reasons. Give the resulting commit hash in the report after committing. Record remaining work plainly. Keep machine locations and client names out of this record.

End each commit report with **Review**. For every applicable row in the contribution table, list each named file individually and say what changed or why the file needed no change. Record unpushed work and the separate release authorization state.

### 1 · Exact continuation, parent `670c6e5`

**Reason for changing the search.** The planned native regression failed even with exact engine seconds. Starting on 2024-01-01, the first Moon–Sun conjunction occurred at 758246303.8083821535 engine seconds. Searching back from the following opposition gave 758246303.8083823919. At the first time and the next two doubles the Moon minus Sun longitude had signs +, −, +. Depending on the initial bracket, either upward crossing could win. The fix locates a common whole second and refines it in increasing time, also when searching backward. Coverage can clip the bracket. Targets in the query second are tested individually, so a separate aspect a fraction of a second later survives. No clock or position model changed.

**Event identity.** Compile [the walk](27-probes/aspect_walk.cpp) with C++17, `-O2 -I.` and the shipping sources at each revision. Pass the two outputs in revision order to [the comparison](27-probes/compare_walk.py). The 2000–2049 walk used the Sun and Mercury through Pluto excluding Earth, with 0°, 60°, 90°, 120° and 180°. Each direction found the same 46,656 body and angle pairs inside the interval. The extra call beyond each cutoff is excluded. Repeating the new walk at `-Os` reproduced every time and index.

| Comparison | Changed / total | RMS across all pairs, µs | Worst absolute, µs |
|---|---:|---:|---:|
| Forward versus backward at parent | 456 / 46,656 | 0.361575 | 7.271767 |
| Forward versus backward after change | 0 / 46,656 | 0 | 0 |
| Forward versus parent | 432 / 46,656 | 0.354771 | 7.629395 |
| Backward versus parent | 409 / 46,656 | 0.332807 | 7.629395 |

Both searches gave identical engine times at all 2,516 [Horizons comparisons](../docs/accuracy.md#exact-moon-aspects) from 2026–2027 and January of 1900, 1950, 2000, 2050 and 2100. The [fixture](../tests/goldens/horizons_aspects.h) SHA-256 is `e9119e84ab5bb88c1add1cd7e407c228516887c29efca5f699b7705fdb69dc8e`. The [clock check](26-probes/clock_steps.cpp) agreed on 714 pairs across eight joins, with 21 preceding events outside the small-body range. The native tests also check two distinct angles within one second and both partially covered seconds for each of five small bodies.

**Conversion.** The [date round trip](27-probes/roundtrip.swift) counts previous-tithi selections at returned ends and at new or full moons, and repeated Moon–Sun oppositions within one minute of the returned time. The minute identifies a duplicate in this diagnostic. The searches resume at the exact or converted instant. Both walks begin on January 1 and stop before the following January 1 after the final year. The original doubles gave zero in all four columns in each walk.

| Years | Through Unix seconds, tithi ends | New and full moons | Next opposition | Previous opposition |
|---|---:|---:|---:|---:|
| 2000–2049 | 5,315 / 18,554 | 330 / 1,237 | 197 / 618 | 173 / 618 |
| 2024–2030 | 682 / 2,598 | 40 / 173 | 19 / 86 | 22 / 86 |

The parent gave 196 instead of 197 next-opposition repeats after conversion in the longer walk. Exact reuse was unaffected. The unchanged tithi calculation gave zero repeats, wrong starts or nonjoining bounds in [1,854,871 steps](26-probes/continuation.cpp) over −1999 through 2999. The original 30-hour lunar-day horizon remains in place.

**Cost.** The two Moon aspect cases from the [benchmark](../tests/bench/bench.cpp), nine bodies and five angles, used the [documented time grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the fastest of seven batches of 20,000. Only these cases were timed. In µs per call, previous and next were 73.528 and 71.598 before, 89.319 and 89.123 after at `-O2`. At `-Os` the same pairs were 99.350 and 100.209 before, 122.230 and 124.857 after. The [size check](../tests/measure_sizes.sh) gave unchanged core and core plus astro subtotals. All three modules went from 2,491,272 to 2,491,960 native bytes and 2,491,892 to 2,492,718 WebAssembly bytes. The parent is also the pre-expansion baseline.

**Regeneration.** The characterization header was byte-identical (SHA-256 `91b88421ec99f40a99d47b9c8c1ae5936e5727a65a66cb37976efba068a6d953`). The [planet recipe](../tools/planets/README.md#regenerate) reproduced the packed series, positions, stations and ingresses exactly. The five rebuilt accuracy groups matched 216 rows, 136 quoted figures and 25 pinned test values. The code change is confined to planets. Core and fitted inputs did not change.

**Verification.** All ten checks passed. Native and WebAssembly runs passed 222 cases each. Export and module-split checks, static analysis, thread and memory sanitizers, the release build and demo, two Android cross-builds and the Android test link passed. No device run. A C11 caller linked each module selection. Header and emitted lists agreed at 37, 61, 44 and 68 symbols for core, core plus astro, core plus planets and all three. Documentation, public links and all 33 generated sets passed.

### 2 · Complete local lunar days, parent `d733e4e`

**Owner decision.** Count a rise by its one refined instant. Preserve the spherical [upper-limb definition](../docs/rise-set.md#the-crossing-condition), the short-appearance subdivision and the old 30-hour limit. The earlier scanner measured two different rises at engine seconds 26455987.251534358 and 26455987.251534369 at 68° N, 0° longitude on 2000-11-02. They are two numerical solutions for the same crossing. The day jumped from 5 to 6, back to 5 and then to 6. The native regression failed four checks on the parent. This justified extending the planned addition to a correction of the shared scanner.

**Rule and evidence.** Anchor lunar grid cells at whole multiples of the site's step in engine seconds. Finish subdivision before applying the time cuts. A wholly contained rising bracket proves membership. Refine cut brackets and the last rise counted, using the same ordered bracket for every call. The complete search continues at each empty window's right endpoint. Its iteration guard uses the synodic period plus the phase drift guard at each end. In the 17-latitude comparison in 1900, 2000, 2024, 2026 and 2100, the parent had one disagreement in 23,997 available ends. The new walk matches every available end exactly, supplies all 1,110 missing ends, and joins exactly at all 25,107 boundaries. No new input limit applies to the older functions.

**Change from the parent and 3.5.0.** Compile [the comparison driver](27-probes/lunar_results.cpp) with C++17 and `-O2 -I.` against each revision. On the parent save the default run and the `offset` run. Feed each TSV to the other two builds with `replay`. The tag and parent produced byte-identical results on every input. Concatenate the two files per revision in the same order and pass the parent and new files to [the comparison](27-probes/compare_lunar.py).

The regular grid samples the midpoint of a moving week in each of 5,000 Julian years from the lower input limit, and a second instant shifted by 0.125 to 3,599.125 seconds, at 21 latitudes including both poles. The boundary grid takes each available next rise in the first sample every 25th year, the two adjacent doubles and three window starts 30, 24 and 23 hours earlier. Add two queries and their corresponding six-point sets at the 2000 short appearance. Count each call once if any field changed. The [changelog](../CHANGELOG.md) gives the counts and maxima. For matched finite results, the following are RMS / worst absolute differences in seconds, including changes in selected event.

| Output | Regular N | Regular RMS / worst | Boundary N | Boundary RMS / worst |
|---|---:|---:|---:|---:|
| Day start | 209,998 | 0.000000682 / 0.000198365 | 17,648 | 1,923.123 / 180,650.769 |
| Day end or next day start | 149,574 | 0.000000197 / 0.000076294 | 17,364 | 900.924 / 83,945.586 |
| Next rise | 147,368 | 0.000000199 / 0.000076294 | 17,354 | 901.183 / 83,945.586 |
| Daily rise | 140,619 | 0 / 0 | 12,461 | 1,063.497 / 83,945.586 |
| Daily set | 140,666 | 0.000000163 / 0.000061036 | 16,934 | 0 / 0 |
| 23 h rise | 135,150 | 0 / 0 | 9,187 | 0.000000000117 / 0.000000011176 |
| 23 h set | 135,149 | 0.000000166 / 0.000061036 | 16,799 | 0 / 0 |

The 210,000 regular day numbers all matched. Two of 17,648 boundary numbers moved by one day (RMS 0.010646 day). Both are in the 11 ns neighborhood at 68° N. Only queries in that neighborhood changed which day or rise was selected. No published comparison limit changed.

**Inputs and regeneration.** The [independent chain](../tools/accuracy/src/reference.h) used the DE441 slice with SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b` and SOFA 2023-10-11 with SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. The lunar and planetary recipes reproduced all their files byte for byte. The intended snapshot change adds just nine fields, the number, start and complete end for 68° N on 2000-11-02 and both poles on 2026-01-01. The numbers are 5, 2 and 1. Removing that block recovered the parent snapshot byte for byte. New snapshot SHA-256 `7c0a2c0a458e052fcd5dbe4ed54c3820e30e2d09a2fd28cf9691899e21ecc687`.

**Independent comparison.** At the midpoint of 5,000 weeks at each of 21 latitudes across the supported era, independently merge geocentric new moons and local rises. There was one count disagreement in 105,000, the previously documented reversal of a rise and a reset. Starts gave 0.13487 / 3.16733 s RMS / worst on 104,999 pairs and ends 0.13704 / 4.05782 s on 105,000. One start was outside the range in both calculations. The continuous walk at 45° N and zero longitude matched 1,826,212 boundaries from the first shared reset to the end of coverage (0.05675 / 1.847 s in TT). There were no missing or extra events, nonjoining intervals or differing day numbers. The 80,130 high-latitude moonsets changed from 0.0770363671 / 5.61150172 s to 0.0770363635 / 5.61149409 s, changing the last printed decimal. The [accuracy page](../docs/accuracy.md#local-events-and-lunar-days) retains the separate short-window and stress results.

**Cost and checks.** Measured all affected [benchmark](../tests/bench/bench.cpp) cases from 2025-12-31 with the [native timing grid](../docs/performance.md#native-calls) and the fastest of seven batches of 20,000 after 2,000 warm-up calls. Times in µs per call at Greenwich unless specified.

| Function | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMoonRiseSet` | 15.146 | 20.413 | 16.079 | 21.925 |
| `mdcMoonRiseSetWindow` (23 h) | 14.631 | 20.119 | 16.014 | 21.719 |
| `mdcLunarDayBounds` | 120.510 | 164.582 | 121.469 | 164.148 |
| `mdcLunarDayInterval` | — | — | 121.591 | 164.419 |
| `mdcLunarDayInterval` at the North Pole | — | — | 80.644 | 107.351 |
| `mdcMoonNextRise` | 9.169 | 12.475 | 9.719 | 13.305 |
| `mdcNextLunarDayStart` | 12.992 | 17.754 | 13.548 | 18.169 |
| `mdcLunarDayNumber` | 101.361 | 139.299 | 101.519 | 138.381 |

The linked native totals for core, core plus astro and all modules rose by 1,152 bytes each relative to the parent. WebAssembly increased by 743, 751 and 751 bytes. Relative to the pre-expansion build the increases were 1,152, 1,152 and 1,840 native bytes and 743, 751 and 1,577 WebAssembly bytes. The five rebuilt accuracy groups matched 221 rows, 139 quoted figures and 25 pinned test values. All ten gates passed, including 227 cases each natively, with sanitizers and in WebAssembly. Both Android library targets and the test link were cross-builds. The four C linkage checks found 38, 62, 45 and 69 symbols for core, core plus astro, core plus planets and all three. No release tag.

### 3 · Lunar meridian passages, parent `99d57a0`

**Definition.** Retain the daily call's apparent meridian and daily window. The [USNO definition](https://aa.usno.navy.mil/faq/RST_defs) concerns passage of the centre through the meridian. The opposite passage, strict resumption and total count on short buffers are library conventions. The new searches use complete six-hour cells anchored on engine zero, then clip refined instants to the requested limits. Both kinds include passages below the horizon. No additional client decision was needed.

**Search bound.** Subtract the apparent right ascension from the local meridian, then take wrapped differences one hour apart. The [range sweep](../tools/accuracy/src/ranges.cpp) measured 14.31202938–14.61102978° over 43,830,000 consecutive hours across the supported era. Even rounding the lower rate down to 14° gives 378° in 27 hours, with more than 360° in the 26 whole grid hours within any such window. Six whole hours at 15° give 90°, half the separation of successive kinds. These are sample bounds. Targeted tests at all polynomial joins and engine zero check that an exact passage is counted once.

**Independent check.** The [calendar sweep](../tools/accuracy/src/calendar.cpp) uses the same pinned DE441 slice and SOFA release as step 2. At 5,000 rotating dates and longitudes over the full era, bracket the sine of the apparent hour angle every four hours for two days, then bisect to under 0.0001 s. The 9,656 upper passages gave +0.000188 s mean and 0.010118 / 0.055527 s RMS / worst. The 9,666 lower passages gave +0.000204 s mean and 0.010089 / 0.055923 s. No extra or missing events. Strict continuation, both halves of each window and the full window agreed. The two directions of passage were tested separately.

**Compatibility.** The [civil-date probe](27-probes/transits.py) takes the parent and candidate shared objects in that order. The daily call preserved all 20,000 fields across the two-day sample. On the 250 short and 250 long days in 2000–2049 in New York, London, Sydney, Los Angeles and Paris, all 971 returned events matched the ordered concatenation of the two parts of each window. A fixed 24-hour query included tomorrow's upper transit on 12 short days. Two long Paris dates had two upper passages. The snapshot adds 11 fields. On 2012-10-28 in Paris the first upper and lower match the first two of the three window records, upper, lower, upper. Both strict searches at the upper time limit return NaN. Removing only this array recovers the parent byte for byte. The lunar and planetary generators reproduced the previous data exactly.

**Published checks and regeneration.** The next and windowed calls agreed on 549 listed USNO upper passages at seven sites on 81 dates from 1700–2100. Raw differences from the published minutes gave −0.316 s mean and 17.23 / 31.86 s RMS / worst. Rounding first matched 545 minutes. The original [40 site-day fixture](../tests/goldens/usno_riseset.h) records the source digest `ecb6d65c2c84fc5f82454154e6e652376560f22986fdda1e7b67ae64e13f8d56`. The two below-horizon cases remain in the search results. The legacy, next and windowed calls all use the same physical meridian. The one-day call keeps its original window-dependent brackets.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMoonTransit` | 11.692 µs | 15.968 µs | 12.373 µs | 16.839 µs |
| `mdcNextMoonTransit (upper)` | — | — | 7.711 µs | 10.678 µs |
| `mdcNextMoonTransit (lower)` | — | — | 7.735 µs | 10.593 µs |
| `mdcMoonTransitsWindow (25 h)` | — | — | 26.733 µs | 36.630 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 1072 | 1072 | 1072 | 907 | 907 | 907 |
| Pre-expansion | 2224 | 2224 | 2912 | 1650 | 1658 | 2484 |
| 3.5.0 | 2432 | -372 | 948 | 1719 | 2404 | 3671 |

**Build review.** The first lint run flagged a transitive include for the supported time limit. After including its defining header directly, the repeat of all five comparisons printed identical reports. Both linked sizes and the snapshot were unchanged by the include. A C11 caller read the four passages in the 48 hours from engine zero and matched each one to the strict search. The native event record was 16 bytes with time and kind at offsets 0 and 8.

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 232, 232 and 232 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 40, 64, 47 and 71 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 225 rows, 142 quoted figures and 25 test pins. No tag.

### 4 · Local orientation and geographic points, parent `d1c52ce`

**Definitions.** The angle is the position angle of the zenith, as in [SOFA 2023-10-11](https://www.iausofa.org/2023-10-11c) `iauHd2pa`. Use the airless topocentric Moon and keep the original bright limb unchanged. The two map points are nearest points on a sea-level WGS84 ellipsoid at observation time. [NAIF's description](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/cspice/subslr_c.html) distinguishes the two surface constructions. Our apparent directions, ranges and local frame remain those of the horizontal calls. The reference uses the pinned DE441 slice and SOFA release of step 2. Direct samples use the existing two grids of Horizons quantity 4 in [the reference manifest](../tools/accuracy/fetch.py).

**Geometry and reuse.** The [orientation probe](27-probes/orientation.py) samples 50,001 times at 0.001 Julian century spacing from −40 through +10 centuries with rotating sites. It found no change to 250,005 binary64 fields of the two horizontal calls and the bright limb. Using declination for latitude instead of the ellipsoid normal would move the sublunar point by 2.987684073×10⁻⁵ / 5.036530995×10⁻⁵ rad RMS / worst and the subsolar point by 7.589502515×10⁻⁸ / 1.067250642×10⁻⁷ rad. Rotating the same local ray back to hour angle and declination independently gave 1.95662881×10⁻¹⁶ / 1.776356839×10⁻¹⁴ rad in the angle at 49,999 non-polar sites. At the two geographic poles the result follows directly from the pole and zenith directions.

**Numerical limits.** In a preflight on that time grid, direct latitude iteration and the independent Cartesian solution agreed within 2.23×10⁻¹⁶ rad. Pointing back at the lunar centre missed the zenith by at most 1.851×10⁻¹² rad. The 4×10⁻¹² cosine threshold covers rounding in the local rotation, including the extremes of the era. Tests exercise vertical and displaced sight lines at both zenith and nadir. The snapshot adds 18 fields for 1700-06-01, 2000-01-01 and 2026-01-01. In each group the four coordinates and the Greenwich angle are finite. The angle at the returned sublunar point is NaN. Removing just these groups recovers the parent snapshot byte for byte. The lunar and planetary generators also reproduced their existing outputs.

**Independent results.** Over the [daily full-interval grid](../docs/accuracy.md#parallactic-angle-and-geographic-subpoints), SOFA recovered each hour angle and declination independently from the reference topocentric direction. Parallactic angles gave 0.4809 / 434.4011″ RMS / worst on 1,826,251 DE441 site-times and 25.212 / 4,655.834″ on 151,887 Horizons site-times. The worst altitudes were −89.9544° and −89.5784°, respectively. The DE441 sublunar and subsolar normals gave 0.1606 / 1.1094″ and 0.0117 / 0.0562″ respectively, against separate Cartesian minimization. Back-projection missed the zenith by at most 3.82×10⁻⁷″ for the Moon and 3.75×10⁻⁷″ for the Sun. All 1,826,251 sublunar angles were undefined. No singular direction occurred on the observer grids. No change of scope or reference inputs.

**Latitude iteration.** The hourly [range sweep](../tools/accuracy/src/ranges.cpp) measured a minimum of 356,353.172 km over 43,830,001 samples. For distance r at least that large, set u = a e² / (r √(1 − e²)) with WGS84 equatorial radius a. Differentiating the latitude update and bounding |sin φ cos φ| by 1/2 gives an absolute slope at most u (1 + e² / (4 (1 − e²))) / √(1 − u² / 4), below 0.000121.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. Local workloads use Greenwich, 51.48° N, 0° E.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMoonHorizontal` | 804.048 ns | 1.035 µs | 778.625 ns | 1.060 µs |
| `mdcSunHorizontal` | 593.294 ns | 542.694 ns | 592.794 ns | 538.319 ns |
| `mdcMoonParallacticAngle` | — | — | 787.252 ns | 1.075 µs |
| `mdcSunMoonSubpoints` | — | — | 1.253 µs | 1.499 µs |
| `mdcMoonBrightLimbAngle` | 1.204 µs | 1.435 µs | 1.202 µs | 1.434 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 1064 | 1048 | 1048 | 770 | 745 | 745 |
| Pre-expansion | 3288 | 3272 | 3960 | 2420 | 2403 | 3229 |
| 3.5.0 | 3496 | 676 | 1996 | 2489 | 3149 | 4416 |

**Cross-build investigation.** The first WebAssembly snapshot run failed on the 1700-06-01 sublunar longitude and Greenwich parallactic angle. With the same `-O2` builds, native minus WebAssembly was +2.41051623107×10⁻¹² and −1.63041802281×10⁻¹² rad, respectively. The lunar series longitude already differed by 2.85815815460×10⁻¹² rad before applying the residual fit. A diagnostic native build with fused multiply-add contraction disabled reproduced the two WebAssembly values exactly. Comparing wrapped differences for 50,001 times, every 0.001 Julian century from −40 through +10, with the Moon observed from Greenwich at 51.48° N, gave the following results in radians. These measure arithmetic differences between builds.

| Field | RMS | Worst |
|---|---:|---:|
| Subsolar longitude | 3.07710×10⁻¹² | 1.88516×10⁻¹¹ |
| Subsolar latitude | 8.01979×10⁻¹³ | 4.73768×10⁻¹² |
| Sublunar longitude | 1.33175×10⁻¹¹ | 6.09344×10⁻¹¹ |
| Sublunar latitude | 3.77178×10⁻¹² | 2.18128×10⁻¹¹ |
| Parallactic angle | 7.34441×10⁻¹² | 8.77650×10⁻¹¹ |

**Snapshot rule approved by the owner.** The maximum native versus WebAssembly difference for the five fitted fields on that 50,001-date grid was 8.78e-11 rad, in the Greenwich angle. The four map coordinates and the ordinary-site angle use the same `fitTol` as `CMP` for the fitted Sun and Moon. The sixth field still requires NaN at the sublunar point. The 4e-12 rad zenith check, ranges and argument checks remain unchanged. The snapshot before and after the assertion change was byte-identical (SHA-256 `4d61547528e433e413319db0ac41b7b064455066a19ad37c408a5dfe4702e3c0`).

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 237, 237 and 237 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 42, 66, 49 and 73 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 238 rows, 144 quoted figures and 25 test pins. No tag.

### 5 · Physical lunar phase angle, parent `b30c364`

**Reference.** [Horizons observer quantities 10, 24 and 43](https://ssd.jpl.nasa.gov/horizons/manual.html#specific-quantities) supply the lit percentage and two angles in degrees. The observer is Earth's centre and the target the Moon. The [four requests](../tools/accuracy/inputs/phase.tsv) are in TT. SHA-256 covers the data rows with a newline after each one.

- `phase-wide.txt` — `c19d504637b99cdfdea80e4b3d67fa2729af5d4c07c1e6ed8571af5f04828c94`
- `phase-daily.txt` — `51b1a84311f7dbba6ba3489af3ae70504835a8f3588271d3821cdec3aed39da4`
- `phase-solar.txt` — `48e6145bff1b6ff0c88ca07a74237463ccf268c23c1b58e6e16e7f7fd840a614`
- `phase-lunar.txt` — `f38d5dc52854e460604f5b682edc13adf5c40e1b546fde13657e20abf0244803`

**Fixture.** The [generator](../tests/gen_phase_angle.py) selected 236 rows across TT JD 990546.5–2816794.5, the daily 2024–2030 grid and two eclipse days. In the native build the differences from φ were 0.1940709994 / 0.6673140936″ RMS / worst, and in WebAssembly 0.1940709652 / 0.6673142736″. Rounding both bounds up to the next thousandth gives 0.195 and 0.668″. The native RMS against S–T–O on those same rows was 14.57959388″.

**Compatibility.** On the [50,000-date grid](27-probes/phase-angle.py) from −40 centuries in steps of 0.001 century, ending one step before +10, all 300,000 previous fields matched the parent bit for bit. These were cycle fraction, lit fraction, Earthshine, octant, next quarter time and kind. At the first new and full events after engine zero, φ was 178.370111° and 0.300277° respectively. The four new snapshot values are 1.0588938494 rad on 1700-01-01, 2.1409400910 rad at engine zero, 3.1348800137 rad near the 2024-04-08 solar eclipse and 0.0055110754 rad near the 2025-03-14 lunar eclipse. Removing those fields recovers every byte of the parent. Lunar and planetary regeneration reproduced the previous reference files.

**Reference and choice.** The [independent calculation](../tools/accuracy/src/phase_angle.cpp) iterates backward along both light paths with DE441 states, applies SOFA aberration at reflection and retains an astrometric observer leg. On 5,136 Horizons rows it differed from quantity 43 by −0.00122″ mean and 0.10458 / 0.18000″ RMS / worst, consistent with printing to 0.36″. Against those same rows the fitted first-order calculation gave −0.00399″ and 0.18357 / 0.68647″. Inverting the old lit fraction gave 13.93435 / 20.18021″. Including solar latitude in the old triangle gave 13.93373 / 20.18188″. The two Horizons columns differed by 14.44356 / 20.88000″. The old triangle and labels retain their definitions.

**Full interval.** On 1,826,251 daily engine dates including the limits, the physical angle differed from the independent solution by +0.00334″ mean and 0.15501 / 1.17083″ RMS / worst. The [breakdown](../docs/accuracy.md#physical-lunar-phase-angle) includes 2,008 near alignments and 20,914 near quadratures plus the two range tails. At 50,001 evenly spaced TT epochs, halving the 0.01-day velocity step changed φ by 7.63×10⁻⁶ / 1.28×10⁻³″ RMS / worst. The largest change was at the lower time limit, where the difference is one-sided. No extra ephemeris data ship with the library. No scope changes.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcPhaseInfo` | 927.352 ns | 1.158 µs | 930.094 ns | 1.149 µs |
| `mdcMoonPhaseAngle` | — | — | 2.607 µs | 3.325 µs |
| `mdcEarthshine` | 930.340 ns | 1.182 µs | 922.765 ns | 1.157 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 812 | 812 | 812 | 813 | 756 | 756 |
| Pre-expansion | 4100 | 4084 | 4772 | 3233 | 3159 | 3985 |
| 3.5.0 | 4308 | 1488 | 2808 | 3302 | 3905 | 5172 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 240, 240 and 240 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 67, 50 and 74 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 258 rows, 147 quoted figures and 25 test pins. No tag.

### 6 · Projected lunar apogee, parent `0403915`

> **2026-12-22.** The mean elements are now those of §3.4(b.3), which share the IERS node without an added
> term. See [note 28](28-release-3.6.0-review.md#mean-lunar-apogee).

**Mean orbit.** The owner selected the inclination, node and perigee from [Simon et al. (1994), p. 670, §3.4(b.2)](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=8). The inclination is 5.15668983° − 0.00008″ t and the linear coefficient of the ascending node is −6962890.2665″ per century. Add 0.2766″ per century to the existing IERS node polynomial to recover this node. Use TT centuries as the library does for the mean perigee. Rotate the apsis around that node into the ecliptic of date. The [plane comparison](27-probes/apogee-planes.py) keeps the node fixed and substitutes [the general description's 5.145° inclination](https://eclipse.gsfc.nasa.gov/SEhelp/moonorbit.html) over 50,001 epochs at 0.001 century spacing from −40 through +10. The direction difference was 29.75597532 / 42.08655725″ RMS / worst. The 42.09″ maximum measures only the difference between definitions.

**Geometric state.** Both osculating calls share the original simultaneous state. The new direction is opposite the eccentricity vector. The [Horizons fixture](../tests/goldens/apogee.h) retains the original 1,001 element rows byte for byte. The added SOFA rotations use the same three Horizons tables, DE441 geocentric elements 1600–2500 TDB at the central and ±0.01-day epochs. Their SHA-256 values and the SOFA release checksum are in the generated header. Precession and nutation use TT in place of TDB on these rows. The [compatibility check](27-probes/apogee-compatibility.py) evaluated 50,001 epochs at the same century spacing. All 400,008 previous node and element fields matched the parent bit for bit.

**Instant of reversal.** At JD 2437263.819, one of the 1,001 element epochs, the osculating rate was +5.16338601″/day against −11.5458545″/day from Horizons and −11.5459247″/day from the direct state. The [rate-zero probe](27-probes/apogee-stations.cpp) links like the apogee sweep, takes its DE441 slice and bisects a ±0.2 day bracket to under 0.01 s. The library crossed zero 77.08 s before the epoch and the independent reference 172.44 s after it, a difference of −249.52 s for this case. It remains in the sample and in the sign count.

**Measured direction.** On 365,250 dates spaced five days apart over the full interval, the [independent rotation](../tools/accuracy/src/apogee.cpp) gave 0.0006065 / 0.0032949″ RMS / worst in mean separation. The DE441 state gave 7.9900 / 51.3061″ in osculating separation. The projected longitude differed from the chart element by up to 418.262497″ for kind 0 and 441.702299″ for kind 1. The mean rate was always positive. The osculating and reference rates each changed sign in 114,815 of 365,249 successive pairs, with 50 disagreements at sample instants. All occurred among the 1,197 reference speeds below 60″/day. A 0.001-day half-step changed the osculating rate by 2.941544 / 33.899050″/day and reversed 21 sampled signs relative to 0.01 day. Retain the established 0.01-day rate step.

**Reference rows and builds.** On the 1,001 epochs in 1600–2500 the osculating direction differed by 7.2237 / 30.4182″. The sweep's rate differences were 7.9884 / 38.9296″/day. On that same input, changing only the clock inversion to the native fixture's Julian date round trip gave 7.9883 / 38.8579″/day. With the fixture clock WebAssembly gave 7.9878 / 38.8429″/day. Each initial limit rounds up the larger native and WebAssembly sample result. Over 4,000 daily samples from engine zero the largest absolute daily longitude steps were 0.00195666 and 0.109293 rad. The 18 snapshot fields cover 1700-01-01, engine zero and 2026-01-01 in groups of six. All three mean rates are positive. The osculating rates are negative, positive and negative respectively. Removing those fields recovers every byte of the parent. There are no new ephemeris data or module dependencies.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMoonNode (mean)` | 521.785 ns | 457.831 ns | 502.885 ns | 456.802 ns |
| `mdcMoonNode (true)` | 2.141 µs | 2.952 µs | 2.204 µs | 2.979 µs |
| `mdcMoonApogee (mean)` | 510.142 ns | 461.354 ns | 499.804 ns | 466.158 ns |
| `mdcMoonApogee (osculating)` | 16.202 µs | 24.690 µs | 16.313 µs | 24.722 µs |
| `mdcMoonApogeeEcliptic (mean)` | — | — | 548.077 ns | 513.775 ns |
| `mdcMoonApogeeEcliptic (osculating)` | — | — | 16.178 µs | 24.720 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 1132 | 1132 | 0 | 1005 | 992 |
| Pre-expansion | 4100 | 5216 | 5904 | 3233 | 4164 | 4977 |
| 3.5.0 | 4308 | 2620 | 3940 | 3302 | 4910 | 6164 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 244, 244 and 244 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 68, 50 and 75 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 264 rows, 150 quoted figures and 25 test pins. No tag.

### 7 · Previous Sun crossings, parent `eb9bf0e`

**Method.** Reverse both the clock and the moving difference in the existing angular solver. Supply solar rate bounds, keep the 10⁻¹² rad gap test, and reject results outside supported times. For the constellation search, identify the sign in forward time and evaluate its moving start at each trial instant. Both Sun and Moon continue to use their existing rates, with the Moon's previous sidereal helper delegating to the general reverse solver. These are legacy-style angular searches, with the existing 60-second continuation step.

**Reference inputs.** Check the same pinned DE441 slice, SOFA release and CDS VI/42 and VI/49 inputs used for the previous forward sweeps. The [annual comparison](../tools/accuracy/src/offset_reference.h) uses Gregorian year starts from SOFA and the original [Krishnamurti and Raman rows](../tests/goldens/annual_ayanamsa.h), including the documented 1932 resolution, separately from the shipping tables. The [season probe](27-probes/previous-seasons.py) uses the [USNO fixture](../tests/goldens/usno_seasons.h), 401 responses with SHA-256 `285c9a8010428c9c832dcce37d1e16ea3d3257e6482f467927be7af93f64ad58`. At each of the 1,604 printed equinoxes and solstices from 1700–2100 the backward search started ten days later. RAW mean was −3.73627 s and RMS / worst 25.14613 / 110.31249 s. Rounding first recovered 1,342 printed minutes.

**Compatibility.** The [paired searches](27-probes/previous-sun.py) rotate the target by 37° and step by 0.001 Julian century over the full domain. No change in 150,003 earlier lunar fields at 50,001 times. Starting 11 steps inside the domain gives 49,990 usable queries per solar family. A forward search from 60 s before each previous answer recovered the same sign and times within 0.00007630 s tropical and 0.00009156 s for both sidereal and constellation searches. These are comparisons between search directions. The snapshot adds 18 fields and preserves every old byte. At engine zero and 2026-01-01 all five times precede the query and both constellation indices are 9. At the lower limit the five times are NaN and the sign is −1. No core, fitted or planet generator input changed.

**Independent results.** Over the full era, use DE441 and SOFA with each moving origin and the B1875 boundary segments. The [full table](../docs/accuracy.md#previous-sun-crossings) records TT time errors and comparisons with the forward searches. There were 60,001 tropical crossings (0.2659 / 1.3046 s RMS / worst), 64,999 astronomical crossings (0.2682 / 1.3096 s) and 59,999 per sidereal model. Lahiri gave 0.2658 / 1.2994 s, Krishnamurti 0.2658 / 1.2979 s and Raman 0.2659 / 1.2679 s. The previous and forward times differed by at most 0.0000805 s at TT. No crossing was lost. On one rotating annual target per year over −1999 through 2998, the 4,998 round trips per table gave 0.00001211 / 0.00006104 s in engine time for Krishnamurti and 0.00001180 / 0.00006104 s for Raman. The independent offset interpolation went into a shared accuracy header for reuse in interval checks. No change to a fitting input, selector or prior search definition.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. KP and Raman target the tabulated years one Julian century before the other inputs.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMostRecentSunLongitude` | — | — | 3.336 µs | 3.130 µs |
| `mdcMostRecentSunLongitudeSidereal (Lahiri)` | — | — | 2.290 µs | 2.129 µs |
| `mdcMostRecentSunLongitudeSidereal (KP)` | — | — | 2.387 µs | 2.222 µs |
| `mdcMostRecentSunLongitudeSidereal (Raman)` | — | — | 2.378 µs | 2.218 µs |
| `mdcMostRecentSunZodiacConstellation` | — | — | 3.333 µs | 3.246 µs |
| `mdcMostRecentMoonLongitudeSidereal` | 3.603 µs | 5.428 µs | 3.646 µs | 5.560 µs |
| `mdcMostRecentMoonZodiacConstellation` | 4.407 µs | 6.268 µs | 4.494 µs | 6.481 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 2024 | 2024 | 0 | 1999 | 1999 |
| Pre-expansion | 4100 | 7240 | 7928 | 3233 | 6163 | 6976 |
| 3.5.0 | 4308 | 4644 | 5964 | 3302 | 6909 | 8163 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 248, 248 and 248 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 71, 50 and 78 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 269 rows, 154 quoted figures and 25 test pins. No tag.

### 8 · Zodiac position and complete stays, parent `7d70c5f`

**Definitions and evidence.** The equinox-based origin follows [Ptolemy, Book I, chapter 22](../docs/references.md#charts-constellations-and-counting-conventions), the moving offsets use the previous step's independent SOFA and annual origins, and the 13 unequal signs use the VI/42 Roman bands and B1875 rotations from the [constellation study](22-constellations.md). A scan at 50,001 times from −40 through +10 centuries in 0.001-century steps gave 650,013 widths, 6.01657479° through 44.10696171°. With the measured rates in the [range sweep](../tools/accuracy/src/ranges.cpp), six-hour Moon and four-day Sun cells are both narrower than the shortest stay. The closest of the current boundaries to either luminary at the eight backward clock joins was 0.05249519° away. The interval solver holds the pre-step location until TT catches up and always refines an entire cell in time order. Reuse the resulting exit exactly.

**Owner-approved correction.** On the parent, the regression at the lower time limit gave sign 2 at the previous representable longitude below 0.60633529906107564 rad, where sign 1 was required. The old wrap could turn a small negative difference into zero. Compare directly against the same true starts, retain the previous offset arithmetic inside the sign and protect its half-open range at the edges. This is the only intended change to a previous function. The [paired-library probe](27-probes/zodiac-edges.cpp) accepts parent and candidate shared objects in that order. On the width grid all 650,013 published starts were bit-identical. All exact starts now give offset zero. On 14,861,862 queries the [detailed count](28-release-3.6.0-review.md#8-figures-moved-from-the-accuracy-page) was 1,441,346 sign and 2,100,722 offset changes. At one step below the start 403,311 signs changed. At the exact start only 23 offsets changed. All changed inputs lay within 8.8817842×10⁻¹⁶ rad of the boundary. Near zero that could span 524,288 steps. The largest offset change was 0.769811705 rad and the largest with sign retained was 8.8817842×10⁻¹⁶ rad. No change on the 650,013 half-degree controls.

**Civil days.** The [partition check](27-probes/sign-days.py) used consecutive local midnights in UTC, Oslo, Longyearbyen, Lord Howe Island, Kiritimati, Pago Pago and Apia for 2000–2049. There was one skipped date. The 127,840 nonempty days, including 161 short and 161 long days, contained one, two or three astronomical Moon stays on 69,348, 56,149 and 2,343 days respectively. Splitting each window at its midpoint and merging a shared stay recovered all original sequences exactly. On 2000-01-30 UTC the signs were 6, 7 and 8. The middle stay lasted 47,967.430486 s.

**Snapshot.** The 57 added fields include the supplied-longitude lookup at −2 rad and stays for both bodies at noon on 2000-01-30 for all five combinations. The Moon signs were 8, 7, 7, 7, 7 and Sun signs 10, 9, 9, 9, 10. Only the unknown side was NaN at the two limits. Every previous snapshot field stayed byte-identical. No fitted, core or planetary generator input changed.

**Independent scan.** The [comparison tool](../tools/accuracy/src/sign_intervals.cpp) matched all 5,001 supplied DE441 longitudes per system at one-Julian-year spacing over the full interval. In a separate year in each century and continuously over 2000–2049, independent membership scans recovered 81,555 Moon exits and 6,100 Sun exits across the five systems. The [RMS and worst figures](../docs/accuracy.md#complete-sign-intervals) include all matches. The worst errors were 1.2308 s for the Moon and 1.0963 s for the Sun. Every exact exit was the next entry and the adjacent doubles belonged to opposite stays. Starting 60 s before each astronomical exit, the older crossing searches returned times still classified in the preceding sign for 8,654 of 17,381 Moon and 636 of 1,300 Sun estimates. Keep the existing warning in the conventions. No change to a previous search.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. The longitude lookup used 4 radians. Every sign workload used the same date grid.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcZodiacPosition (tropical)` | — | — | 25.363 ns | 30.154 ns |
| `mdcMoonSignBounds (tropical)` | — | — | 33.333 µs | 45.653 µs |
| `mdcSunSignBounds (tropical)` | — | — | 30.675 µs | 28.064 µs |
| `mdcZodiacPosition (Lahiri)` | — | — | 195.523 ns | 190.229 ns |
| `mdcMoonSignBounds (Lahiri)` | — | — | 40.664 µs | 50.735 µs |
| `mdcSunSignBounds (Lahiri)` | — | — | 27.492 µs | 26.358 µs |
| `mdcZodiacPosition (KP)` | — | — | 209.996 ns | 200.506 ns |
| `mdcMoonSignBounds (KP)` | — | — | 40.745 µs | 51.785 µs |
| `mdcSunSignBounds (KP)` | — | — | 27.948 µs | 26.996 µs |
| `mdcZodiacPosition (Raman)` | — | — | 200.069 ns | 202.235 ns |
| `mdcMoonSignBounds (Raman)` | — | — | 43.183 µs | 54.802 µs |
| `mdcSunSignBounds (Raman)` | — | — | 41.402 µs | 39.190 µs |
| `mdcZodiacPosition (astronomical)` | — | — | 521.656 ns | 520.623 ns |
| `mdcMoonSignBounds (astronomical)` | — | — | 48.301 µs | 59.590 µs |
| `mdcSunSignBounds (astronomical)` | — | — | 37.421 µs | 36.961 µs |
| `mdcZodiacConstellation` | 517.096 ns | 512.021 ns | 527.933 ns | 516.013 ns |
| `mdcZodiacConstellationStarts` | 509.885 ns | 502.192 ns | 513.842 ns | 511.277 ns |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 2960 | 2960 | 0 | 2989 | 2989 |
| Pre-expansion | 4100 | 10200 | 10888 | 3233 | 9152 | 9965 |
| 3.5.0 | 4308 | 7604 | 8924 | 3302 | 9898 | 11152 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 255, 255 and 255 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 74, 50 and 81 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 279 rows, 162 quoted figures and 25 test pins. No tag.

### 9 · Bounded void-of-course intervals, parent `09ab373`

**Rule and coverage.** The owner chose the whole sign, flagged with no contact and both indices −1, when the selected lists have no exact contact inside the stay. The caller supplies the original complete bounds. Entry qualifies and exit is excluded. The bounded search shares the existing relative longitude and whole-second refinement. It inspects at most eight days per bracket, less than half a turn at the measured upper relative rate, from the end back toward entry. The first and last touching seconds can be clipped to the actual small-body ephemeris. No event outside the window qualifies and no earlier ephemeris coverage is required. Planets stays independent of astro. A C11 build ran the two-call [example](../docs/moon-days-and-zodiac.md#void-of-course-within-a-sign) on the empty tropical stay.

**Compatibility.** The [partition probe](27-probes/void-windows.cpp) compares 5,000 calls per direction using the nine bodies and five angles of the example, 150 days into each Julian year over the supported interval. The 10,000 strict answers and indices were identical. Splitting windows of 0.01 s, 1 h, 2 days and 10 days in half and composing the results recovered all 20,000 answers exactly. There were 9,517 empty windows.

**Inputs and examples.** The 2,516 [Horizons roots](../tests/goldens/horizons_aspects.h) carry their request and response digests and cover January 1900, 1950, 2000, 2050, 2100 and all of 2026–2027 TT. The ±1 h bounded results were identical to the existing strict searches. The 20 new snapshot fields cover the tropical empty stay starting 2002-08-05, the astronomical empty stay starting 2001-07-02, the 2026-04-26 tropical entry and the astronomical stay ending 2032-06-27. The two empty results have flags 0 and indices −1. The other results have flags 1 and index pairs (4, 1) and (6, 3). The 2026 square comes 3.20530 s after entry, with a later contact in the complete stay. The final 2032 interval is 0.360404 s long. All previous snapshot bytes were retained. Planet regeneration was byte-identical. No fitted or core inputs changed.

**Independent comparison.** The [DE441 and SOFA scan](../tools/accuracy/src/moon_aspects.cpp) enumerated 50,745 signed contacts on a six-hour grid from 2000 to 2050 TT and on 32-day samples 70 years into each of the 50 Julian centuries. Bisection reduced the brackets below 0.001 s. Single-body, single-angle searches on ±600 s windows gave 0.247 / 2.728 s RMS / worst in TT. On 44,087 complete stays using all five zodiac choices, every contact identity and absence flag agreed with the independent reference, including 210 empty stays. All starts, ends and durations are in the [comparison table](../docs/accuracy.md#void-of-course-intervals). The largest start residual was 2.502 s and the largest duration residual was 2.341 s. The independent classification went into a shared accuracy header. There is no change in prior results or in the selected convention.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. The bounded workload used two days per call with the Sun, eight planets and five major aspect angles.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcMoonVoidOfCourseInSign (9 x 5)` | — | — | 424.642 µs | 595.517 µs |
| `mdcMostRecentMoonAspect (9 x 5)` | 88.574 µs | 123.059 µs | 89.723 µs | 125.807 µs |
| `mdcNextMoonAspect (9 x 5)` | 88.758 µs | 125.593 µs | 90.623 µs | 126.879 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 0 | 1280 | 0 | 0 | 933 |
| Pre-expansion | 4100 | 10200 | 12168 | 3233 | 9152 | 10898 |
| 3.5.0 | 4308 | 7604 | 10204 | 3302 | 9898 | 12085 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 259, 259 and 259 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 74, 51 and 82 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 284 rows, 165 quoted figures and 25 test pins. No tag.

### 10 · House membership from supplied cusps, parent `4f7080c`

**Method and edge cases.** [The longitude lookup](../src/astro/mdc_astro.cpp) accepts one strictly ordered turn, with the supplied first cusp beginning house 1. It counts the last-to-first wrap and compares the input against half-open arcs. For negative angles it keeps the rounding residual of adding a turn so even adjacent negative longitudes remain distinct. The [tests](../tests/astro_chart_tests.cpp) use a separate signed cut at −π as well as exact cusps, both adjacent doubles, rotations, wrap, invalid arrays and narrow houses. The eight new snapshot integers cover a fixed point and cusp 12 on 2026-01-01 in each system and the fallback. Removing the added block left the parent snapshot byte-identical.

**Evidence.** The [sorted partition sweep](../tools/accuracy/src/houses.cpp) checked 50,001 rotating frames at 0.1 Julian year intervals over the full range and 30,060 frames near polar projection zeros per requested system. [All 11,335,632 assignments](../docs/accuracy.md#house-by-longitude) agreed at cusps, neighboring longitudes and midpoints. The polar grid produced 2,012 coincident-cusp arrays for Porphyry and the same 2,012 under Placidus fallback. All returned 5 under the planned duplicate rule. All Whole Sign arrays were usable. No change to existing cusp generation or fallback. Repeating the separate comparison with 775 cusps at the printed sidereal times in Dalton (1900) gave 3.014′ RMS and 17.106′ worst. No plan deviation.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. Fixed Greenwich Placidus cusps were computed once. The timed longitude varies as elapsed engine seconds since the first sample divided by 10⁷.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcHouseOfLongitude` | — | — | 48.023 ns | 44.429 ns |
| `mdcHouseCusps (Placidus)` | 3.171 µs | 3.286 µs | 3.085 µs | 3.181 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 528 | 528 | 0 | 788 | 788 |
| Pre-expansion | 4100 | 10728 | 12696 | 3233 | 9940 | 11686 |
| 3.5.0 | 4308 | 8132 | 10732 | 3302 | 10686 | 12873 |

**Gate repair.** The offline build-replacement test initially failed before reaching its simulated render. Its fixture supplied only a Python substitute, so the new partition command was absent. The marker remained current rather than changing and the two new files prevented cleanup. The revised fixture also supplies that command, checks the output, and cleans both outputs by name. All ten offline tests passed with the original build-change assertions intact.

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 264, 264 and 264 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 75, 51 and 83 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 290 rows, 165 quoted figures and 25 test pins. No tag.

### 11 · Pars Fortunae, parent `6fa28c4`

**Definition.** The first lot in [Paulus Alexandrinus, chapter 23](https://zodiac.stream/library/paulus/23-23-on-the-seven-lots-in-the-panaretos/) prescribes the arc from the Sun to the Moon by day and the reverse at night. The chapter gives no numerical example for this lot. Use the existing eastern intersection and topocentric solar centre. Altitude ≥ 0 counts as day by library convention. The [tests](../tests/astro_chart_tests.cpp) exercise both signed zeros, small positive and negative heights, conjunction and opposition, the two polar switches, and the seconds on either side of actual crossings. The six new snapshot pairs on 1700-01-01 and both 2026 solstice dates cover the night and day branches. The prior fields were byte-identical. No deviation.

**Evidence.** The [chart sweep](../tools/accuracy/src/frame.cpp) compared 365,251 sites and times every five days over the full interval, rotating longitude by 137.5° across nine latitudes from pole to pole. Independent DE441 and SOFA vectors gave the same day flag every time. [Longitude RMS / worst](../docs/accuracy.md#lot-of-fortune) was 0.14589 / 1.06893″. Repeating the sweep and printing both signs at each mismatch located two differences at grid indices 118450 and 275026, counting from zero. Both pairs lie within 0.456″ of the boundary. With identical inputs an independent vector rotation agreed to 2.79×10⁻¹⁶ / 1.78×10⁻¹⁵ rad RMS / worst. Using the daytime arc at night instead changed 170,684 signs and moved the point by 73.89961 / 179.99994° RMS / worst. A solar half-circle test changed 73,454 flags and the standard rise threshold changed 4,310. These are differences between conventions on a grid weighted toward polar latitudes.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. The chart and Lot workloads use Greenwich at 51.48° N, 0° longitude.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcParsFortunae` | — | — | 2.421 µs | 2.683 µs |
| `mdcChartAngles` | 715.744 ns | 672.710 ns | 626.617 ns | 650.819 ns |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 424 | 424 | 0 | 251 | 251 |
| Pre-expansion | 4100 | 11152 | 13120 | 3233 | 10191 | 11937 |
| 3.5.0 | 4308 | 8556 | 11156 | 3302 | 10937 | 13124 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 267, 267 and 267 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 76, 51 and 84 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 302 rows, 165 quoted figures and 25 test pins. No tag.

### 12 · Fagan–Bradley, parent `cdd437b`

> **2026-12-22.** These measurements describe the table that the library no longer contains. See
> [note 28](28-release-3.6.0-review.md#faganbradley).

**Source and rights.** Rechecked the [bibliographic record](https://books.google.com/books/about/Primer_of_Sidereal_Astrology.html?id=QO4x3xSDfVIC), title, ISBN and relevant pages, including Tables IV and V. The printing remains uncertain. The [digests and locators](../tools/ayanamsa/README.md#faganbradley) identify the exact copy and its pages. No open licence was found for the book. The input provides numerical facts, ordered by year with the locators needed to check them. It contains no book prose, layout or images. See the [source credit](../LICENSE) and the distinction between facts and authorship in the [U.S. Copyright Office Compendium §313.3(C)](https://www.copyright.gov/comp3/chap300/ch300-copyrightable-authorship.pdf#page=24). All inputs for regeneration are in the repository.

**Reproduction.** Both independent orderings of the 216 readings matched at every page, column and row. The [201-row input](../tools/ayanamsa/fagan.tsv) has SHA-256 `504f1a8691a799348666cb5ac2893d608723e318a51bf1cc70424dd819b7058e`. All five unusual steps in §4 remain unchanged. The [generator](../tools/ayanamsa/gen_tables.py) writes signed 32-bit tenths. After a focused lint check flagged an include used only by the generated array and C-style array declarations, the new table uses a named fixed-size array type. Regeneration retained every older calculation array and test row byte for byte. All 201 offsets inverted to the printed Pisces values. No lint setting changed.

**Choice of convention.** Build [the diagnostic](27-probes/fagan-check.cpp) with C++17 and the same include paths, library and SOFA objects as the accuracy programs. SOFA round-tripped all 216 Besselian epochs exactly. Advancing the p. 13 anchor alone differed from the 201 means by 0.644 / 1.328″ RMS / worst. The 15 entries outside the heading differed from the B2000 precession extension by 12.940 / 18.731″, or 0.820 / 1.273″ with SOFA longitude nutation. [The step comparison](../docs/accuracy.md#faganbradley-offsets) supports the approved B2000 cutoff. Applying the same six-hour and three-hour scans as in §4 on the current positions reproduced the differences for 2,407 lunar and 180 solar crossings in 2001–2015 UT. Appending the later rows as means would shift lunar crossings by 22.981 / 37.843 s and solar crossings by 306.370 / 456.133 s RMS / worst. At 1963-01-01 0 h UT the true offset was 0.117945″ above the example. The p. 138 discrepancy of 2.5055″ results from using the correction at 34° for a stated 24°21′. Nothing in that example justifies changing the mean table.

**Old models and snapshot.** Run [the comparison](27-probes/old-models.py) with each native baseline and the candidate. At 5,001 instants spaced a Julian year apart across the full domain, rotate the target by 37° and use all three prior models. Each of the eight shared functions gave 15,003 identical results against the parent. The four available in 3.5.0 also agreed. The 57 snapshot fields added for 1700, 1963 and 2026 include both crossing directions, the lookup, complete stays and the bounded void. The Moon signs were 0, 10 and 1 and the Sun gave 8 in all three. Every void had a selected contact, and its end was the corresponding Moon exit. Removing the new block recovered the parent snapshot byte for byte.

**Independent comparisons.** With SOFA epochs and precession, the [mean offset](../docs/accuracy.md#faganbradley-offsets) differed by at most 1.46×10⁻¹¹″ at the 201 year starts and 200 midpoints. The true offset comparison over 50,001 samples at 0.1 Julian year intervals gave 6.08×10⁻⁴ / 2.73×10⁻³″ RMS / worst. The [full-interval searches](../tools/accuracy/src/sidereal_signs.cpp) matched 802,110 Moon crossings in each direction at 0.2615 / 1.7084 s against DE441 and the independent mean offset, and 59,999 Sun crossings at 0.2658 / 1.3054 s. The [independent Horizons check](../docs/accuracy.md#most-recent-moon-crossings) on 32,244 previous Moon entries in 1900–2100 gave 0.1625 / 0.7978″. All 5,001 annual position classifications matched. In 2000–2050 TT and one year 70 years into each supported Julian century there were 16,044 Moon and 1,200 Sun exits. The separate [bounded contact calculation](../docs/accuracy.md#void-of-course-intervals) matched all 8,673 stays in its shorter windows, including 32-day samples in each century. No change of scope or selector numbering.

**Measured cost.** The affected [benchmark cases](../tests/bench/bench.cpp) used the [documented grid](../docs/performance.md#native-calls) from 2025-12-31, 2,000 warm-up calls and the best of seven batches of 20,000 calls. For the annual offsets and sidereal searches the timing grid shifts back 36,525 days to use the printed span. The Fagan–Bradley extension case and sign queries use the ordinary grid.

| Workload | Parent -O2 | Parent -Os | New -O2 | New -Os |
|---|---:|---:|---:|---:|
| `mdcAyanamsa` | 224.502 ns | 166.162 ns | 238.575 ns | 165.662 ns |
| `mdcAyanamsa (Fagan-Bradley)` | — | — | 170.838 ns | 157.525 ns |
| `mdcNextSunLongitudeSidereal (Fagan-Bradley)` | — | — | 2.300 µs | 2.138 µs |
| `mdcNextMoonLongitudeSidereal (Fagan-Bradley)` | — | — | 3.664 µs | 5.595 µs |
| `mdcMostRecentMoonLongitudeSidereal (Fagan-Bradley)` | — | — | 3.572 µs | 5.461 µs |
| `mdcMostRecentSunLongitudeSidereal (Fagan-Bradley)` | — | — | 2.349 µs | 2.135 µs |
| `mdcAyanamsa (Krishnamurti)` | 201.910 ns | 158.917 ns | 178.394 ns | 161.079 ns |
| `mdcNextSunLongitudeSidereal (KP)` | 2.393 µs | 2.206 µs | 2.382 µs | 2.204 µs |
| `mdcNextMoonLongitudeSidereal (KP)` | 3.669 µs | 5.637 µs | 3.673 µs | 5.655 µs |
| `mdcMostRecentMoonLongitudeSidereal (KP)` | — | — | 3.602 µs | 5.492 µs |
| `mdcMostRecentSunLongitudeSidereal (KP)` | 2.421 µs | 2.180 µs | 2.410 µs | 2.212 µs |
| `mdcAyanamsa (Raman)` | 178.456 ns | 156.910 ns | 178.892 ns | 159.142 ns |
| `mdcNextSunLongitudeSidereal (Raman)` | 2.355 µs | 2.198 µs | 2.397 µs | 2.187 µs |
| `mdcNextMoonLongitudeSidereal (Raman)` | 3.660 µs | 5.670 µs | 3.684 µs | 5.639 µs |
| `mdcMostRecentMoonLongitudeSidereal (Raman)` | — | — | 3.632 µs | 5.560 µs |
| `mdcMostRecentSunLongitudeSidereal (Raman)` | 2.431 µs | 2.176 µs | 2.368 µs | 2.228 µs |
| `mdcAyanamsa (Fagan-Bradley extension)` | — | — | 183.808 ns | 165.527 ns |
| `mdcNextSunLongitudeSidereal (search)` | 2.287 µs | 2.097 µs | 2.274 µs | 2.105 µs |
| `mdcNextMoonLongitudeSidereal (search)` | 3.435 µs | 5.341 µs | 3.447 µs | 5.403 µs |
| `mdcZodiacPosition (Lahiri)` | 201.925 ns | 189.742 ns | 206.496 ns | 190.373 ns |
| `mdcMoonSignBounds (Lahiri)` | 40.483 µs | 51.407 µs | 40.329 µs | 52.020 µs |
| `mdcSunSignBounds (Lahiri)` | 27.645 µs | 26.580 µs | 27.071 µs | 26.645 µs |
| `mdcZodiacPosition (Fagan-Bradley)` | — | — | 206.240 ns | 198.571 ns |
| `mdcMoonSignBounds (Fagan-Bradley)` | — | — | 43.314 µs | 55.737 µs |
| `mdcSunSignBounds (Fagan-Bradley)` | — | — | 28.353 µs | 27.513 µs |
| `mdcZodiacPosition (KP)` | 209.675 ns | 198.867 ns | 209.762 ns | 200.817 ns |
| `mdcMoonSignBounds (KP)` | 40.584 µs | 50.556 µs | 40.404 µs | 51.990 µs |
| `mdcSunSignBounds (KP)` | 28.045 µs | 26.894 µs | 28.365 µs | 26.836 µs |
| `mdcZodiacPosition (Raman)` | 209.792 ns | 197.287 ns | 212.973 ns | 196.217 ns |
| `mdcMoonSignBounds (Raman)` | 43.157 µs | 54.286 µs | 43.834 µs | 55.802 µs |
| `mdcSunSignBounds (Raman)` | 41.770 µs | 39.901 µs | 42.052 µs | 40.028 µs |
| `mdcMostRecentSunLongitudeSidereal (Lahiri)` | 2.330 µs | 2.063 µs | 2.342 µs | 2.086 µs |
| `mdcMostRecentMoonLongitudeSidereal` | 3.663 µs | 5.570 µs | 3.666 µs | 5.588 µs |

Changes in linked bytes from the [size measurement](../tests/measure_sizes.sh) for each baseline.

| Against | Core | Core + astro | All | Wasm core | Wasm core + astro | Wasm all |
|---|---:|---:|---:|---:|---:|---:|
| Parent | 0 | 1120 | 1120 | 0 | 1116 | 1115 |
| Pre-expansion | 4100 | 12272 | 14240 | 3233 | 11307 | 13052 |
| 3.5.0 | 4308 | 9676 | 12276 | 3302 | 12053 | 14239 |

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 270, 270 and 270 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 76, 51 and 84 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 317 rows, 167 quoted figures and 25 test pins. No tag.

### 13 · Integration candidate, production source `05d781d`

**Compatibility.** Rebuilt the shared libraries with C++17 and `-O2` from the local 3.5.0 tag, the pre-expansion revision `670c6e5` and the candidate. Run [the comparison](27-probes/compatibility.py) from the root with those three shared objects in that order. It reads the C11 function types and record layouts, then calls each old function with two scalar patterns, individual null pointers and out-of-range arguments. All 68 prior signatures, seven prior layouts and 658 status samples per baseline matched. The four existing model-selecting calls at engine zero gave 5 for model 1 on each baseline and 0 on the candidate as intended. There are 16 new calls and one additional public structure.

**Characterization.** At the 15 scenario starts in 1970–2126, all 645 fields matched the pre-expansion build. Relative to 3.5.0, only 11 tithi starts and 13 ends moved. Among those changed fields the RMS / worst in microseconds were 0.322 / 0.954 and 0.317 / 0.954 respectively. All other prior blocks matched exactly. The candidate adds 11 blocks and preserves the 25 old ones except for those approved time corrections.

**Independent feature review.** Replaying [the edge grid](27-probes/zodiac-edges.cpp) against the tag at 50,001 instants from the lower to upper limit reproduced the full [lookup comparison](28-release-3.6.0-review.md#8-figures-moved-from-the-accuracy-page). Across 14,861,862 queries, 1,441,346 signs changed and 2,100,722 offsets changed. All differences were within 8.89×10⁻¹⁶ rad of a boundary. This included 403,311 changes one representable step before the start. All 650,013 published starts and the 650,013 ordinary controls remained fixed. [The element comparison](27-probes/apogee-compatibility.py) found no changes in 400,008 node and apogee fields on the same date grid.

**Bridge.** Compile [the mixed-module caller](27-probes/integration.swift) with the two optional C headers imported together and all three modules linked. The UTC date 2000-01-30 yielded indices 6, 7 and 8. The 2002 tropical and 2001 astronomical empty stays retained their complete bounds. Checks also cover a repeated clock interval in 2005, exact tithi and local lunar-day resumption, a 25-hour transit window, a sublunar singularity, both valid and unsupported selector combinations, the polar house fallback, the projected apogee and the new offset. The chart tests cover exact equality at the airless solar horizon.

**Time and calendar review.** [The epoch round trip](27-probes/roundtrip.swift) over 2000–2049 reproduced the results from step 1. Direct reuse of 18,554 ends, 1,237 new or full moons and 618 oppositions gave no wrong boundary or repeat. Converting to a civil timestamp via Unix seconds before reuse returned the prior tithi 5,315 times and repeated 197 forward and 173 backward oppositions. In the [civil day enumeration](27-probes/sign-days.py), every whole day agreed with joining its two halves across seven time zones, including the skipped date in Apia. In UTC 330 days in the 50 years had two astronomical entries.

**Earlier corrections.** Reran the [continuation and clock probes](26-release-3.6.0.md#4-reproduction) and compared the full text with the earlier results. The 1,854,871 tithi steps in −1999 through 2999 all joined and the two aspect walks from 2000 to 2050 made 46,657 calls each without repeats. The 714 custom pairs at clock joins and 21 out-of-range previous results reproduced the clock record. Both solar reports matched byte for byte. Across 89 sea-level USNO inputs, 11,896 greatest-eclipse requests and 14 below-horizon or miss inputs, no results changed relative to the tag. One global event was unmatched in both. The [graze probe](26-probes/solar_changes.py) again moved eight of eight inner, six of 32 outer and four of four switch-case maxima in 1999, 2017, 2023 and 2024 by at most 0.234, 4.216051 and 11.498484 s respectively.

**Rise, elements and sidereal options.** The [lunar replay](27-probes/lunar_results.cpp) of all 210,000 grid and 17,648 boundary queries from step 2 gave byte-identical candidate results to that step. There were no changed day numbers on the regular grid and the same two one-day differences at the 68° N boundary against 3.5.0. All [four pre-existing sidereal functions](27-probes/old-models.py) agreed at 15,003 calls each against the pre-expansion build over 5,001 annual samples in the three older models. The new selector, geometry and interval APIs require no new module dependency.

**Client-facing checks.** The two read-only parity runs used the same compiled source as the bridge. The second took the first run's output directory and scanned lunar limb heights at 30 s intervals with bisection. All 43,469 noon counts at 17 sites over 2024–2030 matched that internal check. At 33,241 local noons, the complete interval supplied all 3,248 missing ends of the shorter call and every end joined the next start. Consecutive midnights covered 56 short and 56 long days as well as 33,129 ordinary days. Separately, a two-hour grid for 2026 at 0° N 0° E, 51.48° N 0° E, 65° N 18° W and 40° S 147° E gave the same Moon house, day flag and Lot sign on all 17,520 tropical Placidus charts. Client comparisons measure display changes only. The external handoff identifies both revisions, old workflows, selections, time conversion, limits and displayed changes.

**Verification environment.** During the final almanac run the temporary PDF dependency lost its Python files. The first run failed on the missing document reader before publishing results. Installing the documented version in the isolated build environment reproduced all 1,505 extracted lines from the 2024–2027 issues byte for byte. The inputs, solver, thresholds, goldens and snapshot were unchanged.

**Final rebuild.** All five accuracy reports reproduced step 12 byte for byte. The [observed-clock check](../docs/accuracy.md#tithi-ends-on-the-observed-clock) again gave a model mean of −4.404 s and an observed mean of +1.159 s on 1,018 common first ends in 2024 through 2026-11-15. The corresponding RMS / worst were 5.545 / 20.397 and 3.508 / 25.081 s. The separate suspect print and 397 ends beyond C04 coverage remain excluded from that paired sample. The public ΔT model is unchanged. The linked-size measurements matched the [published table](../docs/performance.md#linked-size). This review adds no production or benchmark code. The timings from the feature commits still apply. The candidate remains local and untagged pending separate owner approval.

**Verification.** All ten gates passed. The native, WebAssembly and sanitizer suites passed 270, 270 and 270 cases respectively. The two Android library targets and the test link were cross-builds. There was no device run. The C linkage checks found 43, 76, 51 and 84 symbols for core, core plus astro, core plus planets and all three. The five rebuilt accuracy groups matched 317 rows, 167 quoted figures and 25 test pins. No tag.
