# v2 phase-scalar split — design note

> **STATUS: APPROVED AND IMPLEMENTED, 2026-09-03.** Option A shipped: `mdcPhaseInfo(t, &phase,
> &illum)` + `mdcMoonAge(t, &ageDays)`. Measured after: **`mdcPhaseInfo` 10.85 → 0.709 µs** (15×
> cheaper for the common case), `mdcMoonAge` 13.6 µs when actually wanted. Suite 107 cases /
> 11 742 assertions green; the characterization golden is untouched (v1 only).

Written 2026-09-03, after the accuracy phase. Follows the pattern of
[05-v2-api-design.md](05-v2-api-design.md): propose, get reviewed, then code.

## The problem, measured

`mdcPhaseInfo(t, &phaseFraction, &ageDays, &illuminatedFraction)` returns three scalars whose costs
differ by more than an order of magnitude, and the caller cannot decline the expensive one.

Best-of-7 on an idle machine, −O2, Apple M4 Max:

| what | ephemeris evaluations | µs |
|---|---|---|
| `mdcPhaseInfo` as it stands | 44 | **10.85** |
| ↳ `ageDays` (a new-moon search) | 42 | 10.1 |
| ↳ phase fraction + illuminated fraction (one shared evaluation) | 2 | ~0.7 |
| the same call before the accuracy phase | 2 | 0.095 |

So a caller who wants only the illuminated fraction — the most common thing an app asks the Moon —
pays **~15× for a number it did not request**. The duplicate-evaluation waste inside the function
was already removed (`6fa485a`, output-neutral); this is the part that remains, and it cannot be
optimised away because the cost is the *definition*: age is time since the actual new moon, and
finding that new moon is a search.

Attempting to make the search itself cheap was tried and rejected on evidence: a secant iteration
on the signed residual converges in ~5 iterations instead of ~20, but over 12 010 query instants it
left the correct lunation on 6 of them, returning a new moon up to 5.5 years early. The damping is
what keeps the backward walk inside the right lunation. A bracketed fast solver is possible and
would cut the 10.1 µs, but it is a separate piece of numerical work with its own test campaign —
and it does not remove the objection that the caller is charged for an unrequested quantity.

## The window

**v2 has never been released.** `mdcVersion()` reports 2.0.0 and the header macros agree, but the
repository has no git tag and no release exists — the version numbers describe an intent, not a
shipped artifact. There are therefore no v2 consumers, and reshaping this surface costs nothing
today. After a tag it costs a deprecation cycle. This is the last cheap moment.

## Options

| # | shape | cost to callers | verdict |
|---|---|---|---|
| A | `mdcPhaseInfo(t, &phase, &illum)` + new `mdcMoonAge(t, &ageDays)` | phase+illum ~0.7 µs; age ~10 µs, only when asked | **recommended** |
| B | keep the signature, let `ageDays` be NULL to skip the search | free for existing shape | breaks v2's uniform rule that a null out-param is `ArgumentRange` — one parameter would become magic |
| C | three single-value functions | phase+illum callers evaluate the ephemeris twice | reintroduces the waste just removed |
| D | leave as is, document the cost | zero work | charges every caller ~15× for an unrequested number |

**Recommendation: A.** Reasons, in order:

1. **Cost classes should be visible in the surface.** Every other search in this library is its own
   entry point (`mdcNextPhaseAfter`, `mdcMostRecentNewMoon`, `mdcNextZodiacIngress`,
   `mdcNextLunarDayStart`). `ageDays` is the only search hidden inside a getter. Splitting it makes
   the API consistent with itself rather than adding a special case.
2. **It matches what the quantities are.** Phase fraction and illuminated fraction are instantaneous
   properties of one instant, and share one ephemeris evaluation. Age is *event-relative* — it is
   defined by a search for a previous event, like every other event function here.
3. **B's cost is a contract regression.** `d9b3fec:docs/api-v2.md` and `src/mdc.h` both state, without
   exception, that a null output pointer returns `ArgumentRange`; `tests/v2_tests.cpp`'s
   `v2_every_out_param_is_null_checked` asserts it across all 19 entry points. Carving out one
   optional parameter would make the rule "null is an error, except here", which is exactly the kind
   of undocumented-special-case this project has spent two phases removing.

## Proposed surface (option A)

```c
/* Instantaneous phase scalars: one ephemeris evaluation, ~0.7 us. */
MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction);

/* Age of the Moon: elapsed time since the actual preceding new moon, in days (USNO's definition).
   Runs a bounded new-moon search, ~10 us — the same cost class as the other event functions. */
MDC_API int mdcMoonAge(double t, double* ageDays);
```

Everything else is unchanged: same units, same status codes, same domain rule, same NaN
conventions. `mdcMoonAge` is exactly `(t − mdcMostRecentNewMoon(t)) / 86400`, so it introduces no
new mathematics and no new precision claim — the value is bit-identical to today's `ageDays`, which
the existing test `v2_phase_scalars_are_true_geometry` already pins.

v1 is untouched: `mcGetPhaseInformation` keeps its three out-params and its documented mean-age
formula, as decided in the accuracy phase.

## Work if approved

1. `core::PhaseInfoAt` loses its age computation; add `core::MoonAgeAt`.
2. `mdc.h` / `mdc.cpp`: the two signatures above.
3. Tests: split `v2_phase_scalars_are_true_geometry` accordingly, keep the bit-exact
   `age == (t − mostRecentNewMoon)/86400` assertion against the new function, and extend
   `v2_every_out_param_is_null_checked` to the new entry point.
4. Docs: `d9b3fec:docs/api-v2.md` (function table, and the per-call cost note that currently warns
   `mdcPhaseInfo` is no longer O(1)), `accuracy.md` §4, `README.md`'s performance bullet.
5. No characterization change: the golden covers v1 only.

## Not in this note

- Making the new-moon search itself faster (bracketed secant). Separate, evidence-first, and
  orthogonal to the shape question.
- The ΔT question (audit G57): whether to accept the vendored Espenak/Meeus model's drift, expose a
  caller-supplied ΔT, or embed a measured table. Also a v2 surface question, but a different one,
  and it should get its own note if it is pursued.
