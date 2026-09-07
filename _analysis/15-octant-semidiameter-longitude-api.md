# Surface expansion at 3.1.0: octant, semidiameter, generic longitude crossing (design)

Status: **design locked 2026-09-07; implementation follows in this change set.**

The owner approved the
proposed API shape on 2026-09-07. Per the standing rule, each addition is justified on engine
merits — citable definition, pure function of its arguments, testable — never by consumer
adoption. This note fixes the design: names, conventions, algorithms, invariants, the test and
verification plan, and every constant's source. Version: **3.0.0 → 3.1.0** (additive, no
existing behavior may move — the characterization golden's existing columns must regenerate
byte-identical).

## 1. The additions

```c
/* phase scalars */
MDC_API int mdcPhaseOctant(double t, int* octant);
/* phase events */
MDC_API int mdcNextOctantAfter(double from, double* when, int* octant);
/* apparent size */
MDC_API int mdcMoonSemidiameter(double t, double* semidiamRad);
MDC_API int mdcSunSemidiameter(double t, double* semidiamRad);
/* zodiac / longitude */
MDC_API int mdcNextMoonLongitude(double from, double targetLonRad, double* when);
```

Validation follows the surface rules exactly: non-finite or out-of-domain `t`/`from`, null out
pointers → `ArgumentRange`; `targetLonRad` accepted in [−π, 2π] like every longitude argument,
reduced mod 2π, non-finite rejected.

## 2. The octant — a convention fixed here, by choice

**Definition (normative, joins conventions.md §2).** The lunation is partitioned into eight
half-open sectors of Sun–Moon elongation, 45° each, **starting at the quarter events**:
octant(t) = floor(elongation(t) / 45°) ∈ {0..7} — 0 new, 1 waxing crescent, 2 first quarter,
3 waxing gibbous, 4 full, 5 waning gibbous, 6 last quarter, 7 waning crescent. No external
authority publishes octants (USNO defines the four quarters only), so this is the third
convention this library fixes by choice, alongside the lunar day and the tropical ingress.
Consequences that become truth assertions:

- **A quarter event of kind k begins octant 2k.** `mdcNextOctantAfter`'s even-boundary instants
  are the *same instants* `mdcNextPhaseAfter` returns — bit-identical, by construction (§2.1).
- The octant sequence advances +1 mod 8; spacing is bounded by the elongation-rate bounds
  (measured envelope: the elongation moves 45° in no less than ~3 days).

**Why not sector-centered octants** (boundaries at 22.5° + 45k, "New Moon" as a window around
the event): the event-anchored form keeps the quarters' published instants as boundaries, which
is what makes the identity above exact and the convention testable against the existing,
USNO-verified phase machinery. A sector-centered consumer can shift by 22.5° of elongation
themselves; the engine publishes one convention, not a family.

### 2.1 `mdcNextOctantAfter` algorithm

Composition, not a new solver family: the answer is the earlier of

1. `NextPhaseAfter(from)` — **unchanged code**, returning (when, kind→octant 2k); and
2. the next **odd** boundary (targets 45° + 90°·j), found by the same mean-grid method: seed on
   the odd-offset quarter-month grid (slots at `kFirstNewMoonSec + (j + 0.5)·q`, q = synodic/4),
   same two-slots-back seeding with the same 1.5 d drift guard, same Newton on the elongation
   with the same 60 s step exit, same 16-slot/10-iteration caps.

Even boundaries therefore inherit every accuracy statement already made for phase events
verbatim; odd boundaries inherit the solver-tolerance class. The two candidates are ≥ ~3 d
apart, so "earlier" is never ambiguous. Cost estimate: one phase search + one odd search ≈ 6 µs
class (bench row will say).

**Obligation before shipping:** the 1.5 d drift guard is justified for quarters by the measured
±0.74 d event-vs-mean-grid drift (D7 analysis). The same bound must be **measured for the odd
boundaries** (sweep 2020–2030: |odd event − its mean slot| max), not assumed; the guard is kept
at 1.5 d only if the measured drift stays comfortably inside it.

## 3. Apparent semidiameter (geocentric)

**Definition.** `asin(R / d)` in radians, with d the same true-of-date distance the position
surface publishes (Moon: ratio × 384 400 km, no light-time, per G11's accepted omission; Sun:
the apparent, retardation-included distance `mdcSunEcliptic` returns). Geocentric, like every
other geocentric output; topocentric enlargement is out of scope with the rest of topocentric
refinement (accuracy.md §5.3).

**Constants.** Moon: 1737.4 km — the IAU mean radius already used by the rise/set condition;
one constant, one home. Sun: **695 700 km** — the IAU 2015 Resolution B3 *nominal* solar radius
(6.957 × 10⁸ m), read live 2026-09-07 (Wikipedia "Solar radius"; the resolution is
Mamajek et al., arXiv:1510.07674). Consistency: asin(695 700 / 1 au) = 959.2″ = 15.99′, which is
the "16′ mean solar semidiameter" of USNO's rise/set definition — the fixed 50′ rise/set
convention is **not** changed by this addition; `mdcSunSemidiameter` returns the true
instantaneous value (≈15.7′–16.3′ over the year), the rise/set condition keeps its published
fixed constant.

**Verification (authority).** JPL Horizons `QUANTITIES='13'` (angular diameter), geocentric,
`TIME_TYPE='TT'`, sampled 2020–2030 for both bodies; the rig joins `tests/horizons/`. The
comparison must read Horizons' own target-radius constants from the result header and reconcile
any constant offset mechanically (Horizons may embed 696 000 km for the Sun; a fixed-ratio
offset is the radius constant, not an error in d). Expected agreement from already-measured
distance errors: Moon ≈ 0.07″ RMS class (29.3 km on 385 000 km), Sun ≈ 0.004″ class.

## 4. `mdcNextMoonLongitude` — the well-posed problem, with policy left outside

**Contract.** Next instant strictly after `from` at which the Moon's apparent ecliptic longitude
of date equals `targetLonRad`. The tropical ingress is the special case target = k·30°
(`mdcNextZodiacIngress` remains, untouched). A *sidereal* ingress is target = boundary +
ayanamsa(t) for the **caller's** ayanamsa model — the model is policy with several published
variants, and none enters the engine; conventions.md's tropical-no-ayanamsa stance for the
published zodiac surface is unchanged. Ayanamsa drift across one search span is ≈0.4″ ≈ 3 s of
event time, so a fixed target serves the sidereal case to seconds.

**Algorithm** (bracketed secant, the zodiac solver's family; that solver's code is not touched —
its outputs are characterization-pinned):

- r₀ = mod(target − λ(from), 2π); r₀ = 2π when the mod is 0 ("next" is strict).
- Bracket [0, r₀/rate_min + 0.5 d], rate bounds the **in-repo measured** 11.76–15.39°/day; the
  upper end is past the crossing by the bound and short of the next revolution's crossing by
  >15 d. A defensive extension (+2 d steps, at most 4 — fixed steps rather than doubling, so the
  bracket can never grow to contain the next revolution's crossing; NaN if even that fails)
  guards the bracket invariant if the rate bound is ever violated; it is expected never to fire
  (census class).
- Longitude unwrap across the bracket: advance(t) = mod(λ(t) − λ(from), 2π) + 2π·k, k resolved
  by rounding against the mid-rate estimate — unambiguous while the true advance deviates from
  the mid-rate line by <180°, which the rate bounds cap at ≈62° over the widest bracket.
- Signed gap d(t) = advance(t) − r₀ is monotone with a sign change in the bracket; solve with
  the same safeguarded secant + final sub-second linear polish as the zodiac's, same caps.

**Invariants to verify:** residual |λ(when) − target| in the zodiac solver's 1e-6° class
(measured, then banded with margin); at 30° targets, agreement with `mdcNextZodiacIngress`
(measured — both converge on the same monotone function, expected within milliseconds; banded
with margin); when > from always; the r₀ ≈ 2π case lands one sidereal month (~27.3 d) out.

## 5. What this change set must touch (the production-grade checklist)

**Code.** `core.h`/`core.cpp`: `PhaseOctantAt`, `NextOctantAfter`, `MoonSemidiameterAt`,
`SunSemidiameterAt`, `NextMoonLongitudeAfter` (+ `kSunRadiusKm` with citation).
`mdc.h`/`mdc.cpp`: the five wrappers with validation; version macros → 3.1.0. **No existing
function's code path changes.** `demo.cpp` prints the new values. `thread_safety_check.cpp`
hammers the new entry points. `tests/bench/bench.cpp` gains five rows.

**Tests** (truth vs current-state, marked as always):

- octant partitions and cycles: monotone +1 mod 8 across lunations; octant(quarter event + 5 min)
  == 2·kind (truth; 5 min clears the 60 s solver tolerance).
- `mdcNextOctantAfter` even boundaries **==** `mdcNextPhaseAfter` results, exactly (truth, by
  construction); odd-boundary spacing bands from measurement.
- semidiameters: bit-level self-consistency with asin(R/d) on the published distances (truth);
  range bands — Moon within the documented 14.7′–16.8′, Sun within 15.7′–16.3′.
- `mdcNextMoonLongitude`: residual band; 30°-target agreement band vs the zodiac solver;
  strict-after and full-revolution semantics; validation (non-finite/out-of-range target).
- validation coverage for all five entry points in the existing rejection tests.
- characterization: `CharScenario` gains `moonSemidiam`, `sunSemidiam`, `octant`; a
  `kCharOctantsFrom2026` sequence and a pinned `mdcNextMoonLongitude` scalar join the golden.
  **One regeneration**, reviewed mechanically: a field-map compare against the pre-change golden
  asserting every pre-existing column byte-identical and only the new columns added.

**Verification campaign** (results land in accuracy.md/this note):

1. Horizons angular-diameter run, both bodies, 2020–2030 (§3), rig committed.
2. Odd-boundary drift measurement (§2.1 obligation).
3. Crossing/octant residual + agreement sweeps (§4 invariants), whole-domain adversarial.
4. **Census extension:** the new solvers add defensive branch sides; per
   [_analysis/13](13-untested-defensive-branches.md)'s standing expectation, run the same
   verbatim-copy census over the new guards and append the verdicts there; update the expected
   missed-set in tests/README.
5. Bench: five rows into performance.md (the only perf home).

**Docs.** conventions.md §2 (octant convention; semidiameter definition; the crossing/ayanamsa
stance), api.md (blocks + validation), phases-and-new-moon.md (octant), moon-days-and-zodiac.md
(crossing + sidereal paragraph), moon-position.md/sun-position.md (semidiameter),
references.md (IAU B3 citation), accuracy.md (Horizons semidiameter rows; solver residual rows;
"what is not measured" update), performance.md (rows), tests/README (suite state, coverage
re-measure, census expectation), README (roadmap item; the engineering-contract text is
unchanged by design).

**Gates to green before the stamp:** run_tests, run_tidy, check_exports (five new `mdc*`
symbols, nothing else), run_tsan, coverage (re-measured triple recorded), cmake + demo build,
bench run. CI list unchanged (`tests/sources.sh` untouched — no new translation units).

## 6. Explicitly not in scope

A baked-in ayanamsa model (policy; §4 makes any model correct downstream), octants/ingresses
range enumerators (µs-cost composition over the `Next…` calls), composite phase structs (the
surface is scalar pure functions), topocentric semidiameter, and any change to the existing
zodiac/phase solver code paths.
