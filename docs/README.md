# Documentation index

Started 2026-09-02 as the docs+tests baseline (documentation before any behavior change) and
rewritten the same day, page by page, as the accuracy phase, the architecture refactor, the
coverage sweep and the post-sweep audit landed. Every behavioral claim in these pages is either
verified by running the code or marked otherwise; the measured numbers come from the comparisons
described in [accuracy.md](accuracy.md), which labels each time comparison against USNO as **RAW**
(engine minus the published instant) or **ROUNDED** (engine rounded to the minute, minus the same
instant) — the two are different statistics and are never mixed unlabelled.

| doc | contents |
|---|---|
| [sources.md](sources.md) | **to check a claim about the library**: every result, what it is computed from, the authority behind it (linked), which part is NASA's and which is not, and the statements about the library that are and are not accurate |
| [conventions.md](conventions.md) | **the contract, read first**: what each result means — whose definition it follows (USNO for the Moon events; the IAU, IERS, the Indian Astronomical Ephemeris, NASA and JPL for the modules), the event definitions in USNO's own words, units, time scales and frames, the ΔT convention, and what the library does *not* claim |
| [../CONTRIBUTING.md](../CONTRIBUTING.md) | rules for any change to a figure or a claim: where each kind of statement goes, and how accuracy claims are made |
| [architecture.md](architecture.md) | layering (public surface → core → the two position funnels → this repo's own ephemeris), status-bit cache, the internal-iteration pattern, build, and the machine-checked gates |
| [performance.md](performance.md) | **all performance figures**, one reproducible harness (`tests/bench/`): per entry point at `-O2` and `-Os`, code size, and the cost/accuracy trade the ephemeris swap made |
| [api.md](api.md) | **the API** (the only one since 3.0.0): stateless `mdc*` surface — the core (`mdc.h`) and, since 3.2.0, the astro module (`mdc_astro.h`) and the planets module (`mdc_planets.h`, JPL DE441 and Chiron) — radians/kilometers/engine-seconds, input validation and the supported time domain, per-function notes, measured accuracy, equivalence to v1 |
| [time-and-coordinates.md](time-and-coordinates.md) | the J2000 epoch convention and the 64 s engine-time → UT bridge, the ephemeris's Espenak/Meeus ΔT model and its measured drift, the supported time domain, sidereal time, obliquity, rotations, angle utilities |
| [sun-position.md](sun-position.md) | `SunPos`: the **apparent** solar longitude from this repo's VSOP87-derived series (light time, precession, nutation) and its JPL DE441-fitted corrections; measured error, what is still not modelled, and the MiniSun series it replaced (kept as history) |
| [moon-position.md](moon-position.md) | `MoonPos`: this repo's **unabridged** Brown/ILE lunar series and its JPL DE441-fitted corrections, true ecliptic of date; the UT bridge, what is still not modelled, and the 14-term truncation it replaced (kept as history) |
| [phases-and-new-moon.md](phases-and-new-moon.md) | elongation-derived scalars, phase-event enumeration (`mdcNextPhaseAfter`/`mdcPhasesInRange`), the grid-seeded most-recent-new-moon solver, and the 3.1.0 octant convention |
| [rise-set.md](rise-set.md) | horizontal positions; the **local civil day** window, taken explicitly; the scan + bisection; USNO's apparent-upper-limb event definition; the flat 30 h next-rise horizon; measured errors |
| [moon-days-and-zodiac.md](moon-days-and-zodiac.md) | lunar-day numbering and boundaries, zodiac ingresses |
| [accuracy.md](accuracy.md) | **the honest summary: what to trust, measured against USNO and JPL Horizons** — phase instants per method, positions per era (the 2026-09-03 Horizons campaign), rise/set, derived quantities, the residual error sources incl. the ~2055 ΔT boundary, and what is still *not* measured; §11 the astro module against IAU SOFA and USNO; §12 the planets module against JPL DE441, Horizons and NAOJ |
| [references.md](references.md) | provenance: the ported ephemeris and the models inside it, the formulas this repo still writes itself, which oracles were actually fetched — and the correction notice for what the previous edition certified wrongly |

Related, outside `docs/`:

- [`../README.md`](../README.md) — the front page: what the library computes, the current accuracy
  status, and the **engineering contract** (normative — language/ABI, no dependencies, the rules a
  change may not break).
- [`../tests/third_party/astronomy/README.md`](../tests/third_party/astronomy/README.md) — the
  **test-only oracle**: astronomy-engine v2.1.19, which this library's ephemeris was transcribed
  from and is verified against. Checksums, the one recorded patch, licence and upgrade procedure.
  It, not `references.md`, is the authority on the pin. Note it is no longer a dependency: nothing
  in `src/` links it.
- [`../tests/README.md`](../tests/README.md) — the suite that pins all of this: layers, the defect
  flip list, the gate scripts, and the current suite/coverage state (one home; a count copied
  here once went stale).
- [`_analysis/00-current-state.md`](../_analysis/00-current-state.md) — the as-found survey and the
  defect register **D1–D16** (referenced throughout as "D#").
- [`_analysis/01-handoff-phase-accuracy-fix.md`](../_analysis/01-handoff-phase-accuracy-fix.md) —
  the investigation handoff that started the accuracy work, and the source of the pre-fix
  JPL DE441 baseline numbers.
- [`_analysis/02-fix-plan.md`](../_analysis/02-fix-plan.md) — the accuracy & correctness fix plan
  (complete) and its acceptance criteria; criterion 2, the JPL Horizons measurement, was
  **discharged 2026-09-03** ([`_analysis/11`](../_analysis/11-jpl-horizons.md)).
- [`_analysis/03-architecture-review.md`](../_analysis/03-architecture-review.md) and
  [`_analysis/04-architecture-refactor-plan.md`](../_analysis/04-architecture-refactor-plan.md) —
  the architecture review and the behavior-preserving refactor it drove (decisions A1–A9).
- [`_analysis/05-v2-api-design.md`](../_analysis/05-v2-api-design.md) — the v2 API design record
  (owner-reviewed decisions V1–V9, including the radians/kilometers units rule and the
  fix-don't-drop calls behind `mdcEarthshine` and `mdcMoonBrightLimbAngle`).
- [`_analysis/06-refactor-review.md`](../_analysis/06-refactor-review.md) — the adversarial review
  of what the refactor shipped (findings F1–F15).
- [`_analysis/07-calculation-audit.md`](../_analysis/07-calculation-audit.md) — the calculation
  audit and its gap register **G#** (closed; its pass 5 is what found the `mcGetNextMoonDayStart`
  hang that [accuracy.md](accuracy.md) §5.4 records).
- [`_analysis/08`](../_analysis/08-v2-phase-scalars-split.md) — why `mdcMoonAge` is its own entry point.
- [`_analysis/09`](../_analysis/09-port-vs-vendor.md) — the port of the ephemeris out of the vendored
  astronomy-engine into this repo's own files.
- [`_analysis/10`](../_analysis/10-delta-t.md) — the ΔT measurement behind the convention in
  [conventions.md](conventions.md) §3.
- [`_analysis/11-jpl-horizons.md`](../_analysis/11-jpl-horizons.md) — the JPL Horizons comparison:
  method, both spans, the era parabola, G11's cancelling pair, the whole-domain measurement, the
  USNO-range ΔT boundary, and the topocentric run.
- [`_analysis/12-solver-efficiency.md`](../_analysis/12-solver-efficiency.md) — the solver audit:
  which searches were re-seeded or replaced (with A/B evidence), and which were audited and
  deliberately left alone.
- [`_analysis/13`](../_analysis/13-untested-defensive-branches.md) — the census of the solvers'
  untested defensive branches, behind the coverage figures.

  
- [`_analysis/15`](../_analysis/15-octant-semidiameter-longitude-api.md) — the 3.1.0 octant,
  semidiameter and longitude-crossing design and its verification.
- [`_analysis/16`](../_analysis/16-astrology-extension.md) — the 3.2.0 astrology extension: the astro
  and planets modules and the core's DE441 corrections, with every measurement behind them.
- [`_analysis/17`](../_analysis/17-planet-ingress.md) — 3.3.0 planet sign changes.
- [`_analysis/18`](../_analysis/18-one-phase-type.md) — the Moon-phase-type analysis (open: awaiting
  the owner's decision).
- [`_analysis/21`](../_analysis/21-nasa-sources.md) — what JPL tables for the
  Moon and Sun would cost (measured), and why [sources.md](sources.md) was written instead.
- [`_analysis/22`](../_analysis/22-constellations.md) — constellations: one IAU method for the 13-sign
  zodiac and the real constellation; the plan, then what was built and measured (§9; not yet released).
