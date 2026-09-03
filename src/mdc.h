#ifndef MDC_MDC_H
#define MDC_MDC_H

/* MoonDataCalculator v2 public API — stateless, C-valid header (design: _analysis/05).
 *
 * Every function is a pure function of its arguments: no objects, no lifecycle, no hidden
 * state, safe from any thread. Units, uniformly: RADIANS for every angle (in and out),
 * KILOMETERS for every distance, engine-seconds for time (seconds since the consumer J2000
 * epoch 2000-01-01T11:58:56Z; see docs/time-and-coordinates.md). Longitude east-positive,
 * accepted range [-pi, 2*pi] (the radian mirror of the historical v1 range); latitude
 * north-positive, [-pi/2, +pi/2] (both poles valid); azimuth from North increasing eastward.
 *
 * Returns: int status — 0 Success, 3 InvalidDate, 5 ArgumentRange. ArgumentRange covers four
 * cases: a non-finite argument, a time outside the supported domain (about years -1999..+3000,
 * the published coverage of the ephemeris' Delta-T model), a null output pointer, and an
 * out-of-range location. Absent rise/set events are NaN WITH Success.
 *
 * The mc* API (mcapi.h) is v1: deprecated as of 2.0.0, removed in 3.0.0.
 */

/* NOLINTBEGIN(modernize-macro-to-enum) -- preprocessor-checkable version macros are the point
   (C header; sqlite3 idiom) */
#define MDC_VERSION_MAJOR 3
#define MDC_VERSION_MINOR 0
#define MDC_VERSION_PATCH 0
/* NOLINTEND(modernize-macro-to-enum) */

#ifndef MDC_API
#if defined(__GNUC__) || defined(__clang__)
#define MDC_API __attribute__((visibility("default")))
#else
#define MDC_API
#endif
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    /* Version of the compiled library (the sqlite3 idiom: assert against the header macros to
     * catch a header/binary mismatch in vendored builds). */
    MDC_API int mdcVersion(int* major, int* minor, int* patch);

    /* positions (geocentric, equinox of date) */
    MDC_API int mdcMoonEcliptic(double t, double* lonRad, double* latRad, double* distKm);
    MDC_API int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm);
    MDC_API int mdcSunEcliptic(double t, double* lonRad, double* distKm);

    /* phase scalars */
    MDC_API int mdcElongation(double t, double* elongRad);
    MDC_API int mdcElongationPrecise(double t, double* elongRad);
    /* Instantaneous phase scalars, one ephemeris evaluation. phaseFraction is the elongation
     * fraction (0 new, 0.25 first quarter, 0.5 full, 0.75 last quarter); illuminatedFraction is
     * the lit fraction of the disc, from the true phase angle. */
    MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction);
    /* Age of the Moon: days elapsed since the actual preceding new moon (USNO's definition).
     * This one runs a bounded search and costs about an order of magnitude more than the two
     * scalars above — it is a separate call so that callers pay for it only when they want it. */
    MDC_API int mdcMoonAge(double t, double* ageDays);
    /* Illuminated fraction of Earth as seen from the Moon (cos^2(e/2)) — the physical earthshine
     * driver. v1's "planetshine" display curve is derivable as pow(illuminatedFraction, 1.25). */
    MDC_API int mdcEarthshine(double t, double* earthIlluminatedFraction);

    /* topocentric */
    MDC_API int mdcMoonHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
    MDC_API int mdcSunHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
    /* Zenith-referenced position angle of the bright limb, atan2 full-quadrant, (-pi, pi]. */
    MDC_API int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad);

    /* rise/set in the EXPLICIT window [dayStart, dayStart + 86400); NaN = no such event there */
    MDC_API int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    MDC_API int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    /* first moonrise after `from`, searched over a flat 30 h horizon; NaN when none (polar
     * night, or a high-latitude day on which the Moon does not rise) */
    MDC_API int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise);

    /* phase events; kind: 0 new, 1 first quarter, 2 full, 3 last quarter */
    typedef struct MdcPhaseEvent /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        double when;
        int kind;
    } MdcPhaseEvent;
    MDC_API int mdcNextPhaseAfter(double from, double* when, int* kind);
    /* Fills up to `capacity` events. When *count == capacity the range may hold more events:
     * continue with t0 = out[*count-1].when + 60 (past the 60 s solver tolerance). */
    MDC_API int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count);
    MDC_API int mdcMostRecentNewMoon(double t, double* when);

    /* tropical-zodiac ingress: next multiple-of-30-degrees boundary crossing of the Moon */
    MDC_API int mdcNextZodiacIngress(double from, double* when, double* boundaryRad);

    /* traditional lunar day: day 1 starts at the new moon, later days at each moonrise */
    MDC_API int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day);
    MDC_API int mdcNextLunarDayStart(double from, double lonRad, double latRad, double* when);

    /* Greenwich mean sidereal time, seconds in [0, 86400) */
    MDC_API int mdcGmst(double t, double* seconds);
    /* Local mean sidereal time at `lonRad` (east-positive), seconds in [0, 86400). MEAN, not
     * apparent — the equation of the equinoxes (<= ~1.1 s) is not applied, exactly as for
     * mdcGmst; see docs/conventions.md section 3. Latitude does not enter. */
    MDC_API int mdcLmst(double t, double lonRad, double* seconds);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* MDC_MDC_H */
