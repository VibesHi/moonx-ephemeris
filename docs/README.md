# Documentation index

Written 2026-09-02 as part of the baseline (docs + tests before any behavior change). Every
behavioral claim in these pages is either verified by running the code or marked otherwise; the
measured numbers come from the comparisons described in [accuracy.md](accuracy.md).

| doc | contents |
|---|---|
| [architecture.md](architecture.md) | layering, object model/ABI, the status-bit cache, iteration pattern, build |
| [api-v2.md](api-v2.md) | **the primary API since 2.0.0**: stateless `mdc*` surface — units, validation, equivalence to v1 |
| [api.md](api.md) | v1 (`mc*`, deprecated, removed in 3.0.0): all 23 functions, units, status codes, quirks |
| [time-and-coordinates.md](time-and-coordinates.md) | the J2000/TT epoch convention, sidereal time, obliquity, rotations, angle utilities |
| [sun-position.md](sun-position.md) | MiniSun series — formula, provenance, what's missing, measured error |
| [moon-position.md](moon-position.md) | truncated Brown/ILE (MiniMoon) series — arguments, terms, measured error |
| [phases-and-new-moon.md](phases-and-new-moon.md) | elongation-derived scalars, `mcEnumeratePhases`/`mcNextPhase`, `mcGetNewMoon` |
| [rise-set.md](rise-set.md) | horizontal positions, the noon-anchored day window, scan+bisection, measured errors |
| [moon-days-and-zodiac.md](moon-days-and-zodiac.md) | lunar-day numbering and boundaries, zodiac ingresses |
| [accuracy.md](accuracy.md) | **the honest summary: what to trust, measured against USNO/JPL** |
| [references.md](references.md) | books/sources each formula was identified against |

Related, outside `docs/`:

- [`_analysis/00-current-state.md`](../_analysis/00-current-state.md) — the as-found survey and
  defect register D1–D15 (referenced throughout as "D#").
- [`_analysis/01-handoff-phase-accuracy-fix.md`](../_analysis/01-handoff-phase-accuracy-fix.md) —
  the investigation handoff describing the planned accuracy fix.
- `tests/` — the suite pinning all of this ([../tests/README.md](../tests/README.md)).
