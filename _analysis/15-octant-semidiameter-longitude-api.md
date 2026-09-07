# Surface expansion at 3.1.0: octant, semidiameter, generic longitude crossing (design)

Status: **implemented and verified 2026-09-07** — the record is §7; the design below is as
locked, with two deviations noted where they occurred (the bracket extension in §4; the
ulp-plateau contract in §4's invariants, found by the −O0 coverage build). The engine can now
identify the lunar phase octant, find its next boundary, compute lunar and solar semidiameters
and find the Moon's next crossing of a chosen ecliptic longitude. The owner approved the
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
published zodiac surface is unchanged. Ayanamsas drift at precession-class rates (~50.3″/yr);
across even the longest search span this call supports — a full revolution, ~27.3 d — the target
moves ≤ ~3.8″ ≈ 7 s of event time at the mean lunar rate, so a fixed target serves the sidereal
case at the solver's seconds scale. (This sentence's first edition said "≈0.4″ ≈ 3 s", failing
both its own factors — corrected in the §8 review pass.)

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
with margin); the internal offset t > 0 always (found in verification: `from + t` may round to
`from` itself for a sub-representable crossing, and a one-ulp target legitimately answers either
essentially-now or one revolution out depending on whether the ulp survives the degree
conversion — the -O0 coverage build takes the other branch than -O2 on the same inputs, so the
contract and its test admit both); the r₀ ≈ 2π case lands one sidereal month (~27.3 d) out.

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

## 7. Verification record (all measured 2026-09-07, Apple clang 17/arm64)

**Gates.** Suite **96 cases / 31 015 assertions** green (was 90 / 25 076); tidy 0; exports
`mdc*`-only with exactly the five new symbols; TSan 0 races with the new entry points hammered;
cmake + demo build. Characterization regenerated **once**; the mechanical review script verified
all 30 pre-existing tokens of each of the 15 scenario rows byte-identical, the phase/zodiac
sequences and four pinned scalars byte-identical, and only the declared additions present (2
semidiameter columns, the octant column, a 16-event octant sequence cycling +1 mod 8, one pinned
crossing).

**Octant solver.** Independent first-boundary check (2 h fine scan + bisection on the octant
scalar, no shared solver code): **0 mismatches over 2 500 whole-domain probes**, worst
|solver−scan| 8.8 s (both methods' tolerance class). Boundary spacing 3.177–4.164 d over
2020–2030. **The §2.1 obligation returned the campaign's main finding:** drift vs the mean grid
is 0.895 d (odd) / 0.74 d (quarters) in the modern era, but **domain-wide reaches 1.348 d (odd)
and 1.352 d (quarters)**, worst at the −2000 edge — the existing in-code claim that the 1.5 d
guard is "~2× the measured bound" was a modern-era measurement silently generalized (the
conventions.md rule-3 pattern, found in our own solver comment). The guard is verified **per
consumer**, because its two consumers lean on opposite drift signs — the review pass caught the
first edition of this paragraph claiming "proven everywhere" from the forward-walk check alone:
the forward walks' pruning by the 0/2 500 scan above, and `MostRecentNewMoon`'s drift-early gate
by a dedicated independent backward elongation-wrap check, **0 mismatches over 4 000
whole-domain probes, worst 0.3 s**. The constant stands and the comment carries both; dense
signed drift at the edges: −1.348…+0.249 d (bottom), −0.977…+0.608 d (top).

**Semidiameters vs JPL Horizons** (`QUANTITIES='13'`, TT-pinned, 2020–2030 daily, n = 3 654 per
body; Horizons' result headers state radii **identical** to ours — 1737.4 km, 695 700 km — so
the radius-constant term is mechanically zero): Moon diameter mean +0.051″, **RMS 0.141″**,
worst +0.253″ — the known 29.3 km distance error at its predicted size, 2·SD·Δd/d ≈ **0.142″**
(the first edition printed 0.148″, a mis-evaluation of this formula caught in review; §3's
pre-registered "≈0.07″ semidiameter class" is the same prediction halved, and reconciles);
Sun mean +0.0003″, **RMS 0.0078″**, worst +0.021″ — likewise the 607 km prediction exactly. Rig
committed (`tests/horizons/horizons_angdiam_compare.py`, hardened in review: one evaluator run,
length-checked pairing, radius-equality asserted, the library's own `kKmPerAu`; fetch needs the
usual unsandboxed curl).

**Crossing solver.** Residual worst **4.2e-8°**, agreement with `mdcNextZodiacIngress` at its
boundaries worst **4.4 ms**, revolution length 27.223–27.451 d — 4 000 whole-domain probes
(review re-measurement; the first edition quoted 2.4e-8°/2.3 ms from a sweep that was actually
2020–2030, mislabeled whole-domain — the committed test now probes the whole domain too). Suite
bands 1e-5° / 0.5 s. The −O0 coverage build then
exposed the **ulp-plateau contract**: a target one ulp above the current longitude answers
either essentially-now — where `from + t` can round to `from` itself, t > 0 notwithstanding —
or one revolution out, depending on whether the radian ulp survives the internal degree
conversion; −O0 and −O2 legitimately take different branches on the same inputs. The contract,
its test, api.md and the header now admit both readings.

**Guard census** (the _analysis/13 discipline extended to the new code; verbatim copies with
counters, 1 345 242 calls incl. slot-boundary, syzygy-adjacent, domain-edge and
adversarial-target probes): **14 new untaken sides**, matching coverage — 13 of them carried
census counters and fired zero times (the octant clamp, the odd solver's two caps, the
composition's `isnan` pair, and the crossing's extension pair with its give-up NaN,
bracket-escape pair, zero-step, cap and final-polish guards), and the 14th (the odd solver's
correction wrap) is the uncounted sampling shadow of its heavily-exercised quarter twin. The
first edition of this paragraph said "12", counting counters that fired zero while the coverage
gate counts sides — the reconciliation lives in _analysis/13 §7, which owns the list.
**Two further guarded branches are reachable semantics, not armor**, and are suite-covered:
`r0 == 0 → 360` (the exactly-current-longitude reading; fired 2 866× in census, test case (c))
and the mean-rate fallback (fires **only** for ulp-ahead targets, always at iteration 0, result
correct to 1.1e-13° — measured by dedicated attribution; test case (d)).

**Cost** ([performance.md](../docs/performance.md), whole table re-measured as one run):
semidiameters 301/367 ns, `mdcPhaseOctant` 689 ns, `mdcNextMoonLongitude` 2.39 µs,
`mdcNextOctantAfter` 6.48 µs at `-O2` — each where its construction predicts. Code size, dylib
method: `__text` 23 516 → **25 368 bytes** (+1 852 for the five entry points).

## 8. Review-pass record (2026-09-07) and the follow-ups it put on file

The change set was reviewed the house way: nine independent finder angles over all of
it (line-by-line, removed-behavior, cross-file, reuse, simplification, efficiency,
altitude, conventions, claims-vs-evidence), candidates deduplicated and each surviving one
verified — by direct mechanical check or a dedicated measurement — before anything was fixed or
recorded. Ten findings survived; all fixes landed in the review commit (stale-quote sweeps
across seven docs pages plus the index and architecture pages this range had never opened; the
arithmetic corrections marked "first edition" through this note; the `NextOctantAfter` loud-fail
rework; the crossing's fold hardening onto `norm()` and the whole-domain re-measurements above;
contract documentation for the NaN/overshoot/tolerance semantics; the rig hardening).

**On file, deliberately not taken now** (solver changes gated on the A/B-before-swap rule, and
owner-visible because outputs would move within tolerance):

1. **Seed-ordering skip for `NextOctantAfter`.** The two families' seed grids interleave exactly
   q/2 = 3.6913 d apart while every true event sits within the 1.5 d guard of its slot, so the
   earlier seed's family wins with ≥ 16 h of margin — refining only that family would cut the
   call from ~9.4 to ~5 elongation evaluations (6.48 → ~3.4 µs). Needs the full A/B discipline:
   the ambiguous band (a slot within ±1.5 d of `from`) still requires refining one extra
   candidate, and the even-boundary bit-identity claim must be re-proven under the new control
   flow.
2. **`NextZodiacIngress` delegating to `NextMoonLongitudeAfter`.** The review established that
   the characterization pin is 1e-9 *relative* (~0.83 s at zodiac timestamps) — the "pinned"
   rationale in §4 was really this phase's stricter byte-identity rule — and the measured
   disagreement is milliseconds, so delegation would pass every existing test without a golden
   regeneration. It would leave ONE crossing solver, giving the zodiac path the crossing's
   rate-envelope bracket and never-answer-wrongly NaN posture in place of its fixed 3.5 d
   bracket and silent-midpoint worst case; the G26 episode ("both surfaces carried their own
   copy of this loop and both were changed") is the precedent for why two copies eventually
   bite. A/B: old-vs-new over the ingress sweeps, byte-diff of the goldens documented as
   an intended sub-tolerance move if taken.
