# v2 API design note (reviewed 2026-09-02 — decisions final)

Reviewed by the owner; three proposals were amended in review (units, planetshine, posAngle).
This is now the contract for the stateless surface (A3/A5/A6).

## Decisions (final)

| # | decision | resolution |
|---|---|---|
| V1 | Header | `src/mdc.h`, compiles as C **and** C++ (pointer out-params, no references) |
| V2 | Prefix | **`mdc*`** functions, keeping `mc*` = v1 (matches `namespace mdc`, `libmdc.so`) |
| V3 | **Units — one unit per dimension, the lossless native one** (owner decision): **radians** for every angle, in and out; **kilometers** for every distance (single exact-constant multiply from native model units); engine-seconds for time; dimensionless fractions and days as-is. Clients convert per call at their own precision cost — never the framework |
| V4 | Time type | `double t` = engine seconds (consumer J2000 epoch); semantics improve later without signature change |
| V5 | Errors | same `int` status values as v1; **non-finite inputs → ArgumentRange** natively (D16 correct from day one) |
| V6 | Day windows | rise/set take an explicit window start `[dayStart, dayStart+86400)`; **no timezone parameter anywhere** — D4-class ambiguity impossible by design |
| V7 | Phase events | `mdcNextPhaseAfter` + batch `mdcPhasesInRange` + `mdcMostRecentNewMoon`; no cursor protocol |
| V8 | **Fix, don't drop** (owner decision): `planetshine` becomes **`mdcEarthshine`** — corrected name AND calculation: the illuminated fraction of Earth seen from the Moon, cos²(e/2) (the physical driver of earthshine; v1's `illum^1.25` display curve stays derivable in one line and is documented as such). `posAngle` becomes **`mdcMoonBrightLimbAngle`** — the CORRECT zenith-referenced bright-limb position angle, χ = atan2(cos aₛ·sin Δz, sin aₛ·cos aₘ − cos aₛ·sin aₘ·cos Δz) (standard spherical astronomy; Meeus ch. 48 family). v1's mangled `acos(cos·cos·sin)` stays pinned in v1 only; D9 register updated with the identified intent |
| V9 | Versioning | semver adopted now: this refactor = **v2.0.0** (`mdcVersion()` + `MDC_VERSION_*` macros, sqlite3 header/binary-assert idiom); `mc*` documented deprecated at 2.0.0 and **removed at 3.0.0** (the major after the accuracy phase) |

## Surface (final)

```c
/* lifecycle: none. thread-safety: total. all functions return int status.
   units: radians, kilometers, engine-seconds. */
MDC_API int mdcVersion(int* major, int* minor, int* patch);

/* positions (geocentric, equinox of date) */
MDC_API int mdcMoonEcliptic(double t, double* lonRad, double* latRad, double* distKm);
MDC_API int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm);
MDC_API int mdcSunEcliptic(double t, double* lonRad, double* distKm);

/* phase scalars */
MDC_API int mdcElongation(double t, double* elongRad);
MDC_API int mdcElongationPrecise(double t, double* elongRad);
MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* ageDays, double* illuminatedFraction);
MDC_API int mdcEarthshine(double t, double* earthIlluminatedFraction);   /* cos^2(e/2) */

/* topocentric (lonRad east-positive, latRad north-positive) */
MDC_API int mdcMoonHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
MDC_API int mdcSunHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
MDC_API int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad);
MDC_API int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set); /* NaN = none */
MDC_API int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
MDC_API int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise);

/* events */
typedef struct MdcPhaseEvent { double when; int kind; /* 0 new,1 FQ,2 full,3 LQ */ } MdcPhaseEvent;
MDC_API int mdcNextPhaseAfter(double from, double* when, int* kind);
MDC_API int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count);
MDC_API int mdcMostRecentNewMoon(double t, double* when);
MDC_API int mdcNextZodiacIngress(double from, double* when, double* boundaryRad);
MDC_API int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day);
MDC_API int mdcNextLunarDayStart(double from, double lonRad, double latRad, double* when);

/* sidereal */
MDC_API int mdcGmst(double t, double* seconds);
```

## Implementation shape (A3 mechanics, invariant-safe)

1. Extract the math **mechanically** from `MCObject::Data` into pure `mdc::core` functions (same
   expressions, same evaluation order). v1 methods call the core; v1's cache/bitmask/quirk layer
   stays verbatim on top → v1 outputs bit-identical (characterization gates every step).
2. `src/mdc.h` + `src/mdc.cpp` expose the core with v2 validation and unit conversion.
   New-correct functions (`mdcEarthshine`, `mdcMoonBrightLimbAngle`) are v2-only code —
   new surface, no pinned behavior, full truth-testing.
3. Tests: `v2_tests.cpp` mirrors v1 coverage; cross-checks v1 ≡ v2 (± unit conversion, 1e-12)
   everywhere quirk-free; USNO goldens reused with the same current-state bands; bright-limb
   angle validated by two independent derivations (equatorial vs horizontal frames) agreeing
   plus geometry sanity cases. Export gate extended to `mdc[A-Z]*`.
4. v1 headers/docs marked deprecated per V9.
