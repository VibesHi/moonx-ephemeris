# v2 API design note (pre-A3/A5 checkpoint — awaiting review)

Written 2026-09-02, as required by the refactor plan before any A3/A5/A6 coding. Everything here
is a **proposal**; the ⚑ items are judgment calls needing an explicit owner decision. Once
approved, this becomes the contract for the stateless surface.

## Principles (from the approved plans)

Pure functions of explicit inputs (ERFA-style); no lifecycle, no hidden state, no threading
rules, no result caching; C-valid header; only the exported API visible. v2 is NEW surface —
it is not bound by v1's pinned quirks, so it validates inputs correctly from day one (the D16
rejection lives here natively; v1 keeps its quirk until the accuracy phase).

## Proposed decisions

| # | decision | proposal | rationale |
|---|---|---|---|
| V1 | Header | `src/mdc.h`, compiles as C **and** C++ (pointer out-params, no references) | A5; hourglass waist |
| V2 | Prefix | **`mdc*`** functions (e.g. `mdcMoonEcliptic`), keeping `mc*` = v1 | matches `namespace mdc`; no version digit cruft |
| V3 ⚑ | **Units** | **degrees at the surface** (lat/lon in, all angles out), km for Moon distance, AU for Sun distance, engine-seconds for time | USNO/JPL publish degrees; kills v1's mixed rad/deg trap. The alternative — radians, ERFA-style — is defensible; owner's call |
| V4 | Time type | `double t` = engine seconds (consumer J2000 epoch), unchanged | signature-stable while the accuracy phase later improves the *semantics* (ΔT etc.) |
| V5 | Errors | same `int` status values as v1 (Success=0 …); **non-finite inputs → ArgumentRange** from day one | consistency; D16 correctness native to the new surface |
| V6 | Day windows | rise/set take an **explicit window start**: events searched in `[dayStart, dayStart+86400)`; no timezone parameter anywhere in v2 | the caller defines "the day" — D4-class ambiguity impossible by design |
| V7 | Phase events | `mdcNextPhaseAfter(t, …)` + batch `mdcPhasesInRange(t0, t1, out[], cap, &n)`; `mdcMostRecentNewMoon(t, …)` | cursor protocol gone (A3); matches astronomy-engine's search shape |
| V8 ⚑ | **Dropped from v2**: `planetshine` (misnamed display heuristic = luminance^1.25 — trivially derivable by callers) and `posAngle` (quadrant-ambiguous, unidentified formula, D9) | don't carry wrong/decorative math into a clean surface; a *correct* bright-limb angle can join v2 in the accuracy phase. Owner may veto either |
| V9 | Version query | `mdcVersion(int* major, int* minor, int* patch)` + `MDC_VERSION_*` header macros (sqlite3 pattern incl. the header/binary assert idiom) | A6 |

## Proposed surface (complete)

```c
/* lifecycle: none. thread-safety: total. all functions return int status. */
MDC_API int mdcVersion(int* major, int* minor, int* patch);

/* positions (geocentric, equinox of date) */
MDC_API int mdcMoonEcliptic(double t, double* lonDeg, double* latDeg, double* distKm);
MDC_API int mdcMoonEquatorial(double t, double* raDeg, double* decDeg, double* distKm);
MDC_API int mdcSunEcliptic(double t, double* lonDeg, double* distAu);

/* phase scalars */
MDC_API int mdcElongation(double t, double* elongDeg);
MDC_API int mdcElongationPrecise(double t, double* elongDeg);
MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* ageDays, double* illuminatedFraction);

/* topocentric */
MDC_API int mdcMoonHorizontal(double t, double lonDeg, double latDeg, double* altDeg, double* azDeg);
MDC_API int mdcSunHorizontal(double t, double lonDeg, double latDeg, double* altDeg, double* azDeg);
MDC_API int mdcMoonRiseSet(double dayStart, double lonDeg, double latDeg, double* rise, double* set); /* NaN = none in window */
MDC_API int mdcSunRiseSet(double dayStart, double lonDeg, double latDeg, double* rise, double* set);
MDC_API int mdcMoonNextRise(double from, double lonDeg, double latDeg, double* rise);

/* events */
typedef struct MdcPhaseEvent { double when; int kind; /* 0 new,1 FQ,2 full,3 LQ */ } MdcPhaseEvent;
MDC_API int mdcNextPhaseAfter(double from, double* when, int* kind);
MDC_API int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count);
MDC_API int mdcMostRecentNewMoon(double t, double* when);
MDC_API int mdcNextZodiacIngress(double from, double* when, double* boundaryDeg);
MDC_API int mdcLunarDayNumber(double t, double lonDeg, double latDeg, int* day);
MDC_API int mdcNextLunarDayStart(double from, double lonDeg, double latDeg, double* when);

/* sidereal */
MDC_API int mdcGmst(double t, double* seconds);
```

## Implementation shape (A3 mechanics, invariant-safe)

1. Extract the math **mechanically** from `MCObject::Data` into pure `mdc::core` functions
   (same expressions, same evaluation order). v1 methods become calls into the core; v1's
   cache/bitmask/quirk layer stays verbatim on top → v1 outputs bit-identical
   (characterization gates every step).
2. `src/mdc.h` + `src/mdc.cpp` expose the core with v2 validation and unit conversion.
3. Tests: a new `v2_tests.cpp` mirroring v1 coverage classes, plus cross-checks v1 ≡ v2
   (± unit conversion, tolerance 1e-12) everywhere quirk-free; USNO goldens reused with the
   same current-state bands. Export gate extended to allow `mdc[A-Z]*`.
4. v1 headers/docs marked deprecated per fix-plan 0.3 (removal version = owner's call, ⚑).

## Awaiting review

⚑ V3 units (degrees vs radians) · ⚑ V8 drops (planetshine, posAngle) · ⚑ v1 removal version.
Everything else follows the already-approved plans. On approval, A3+A5+A6 proceed.
