#ifndef MDC_MDC_H
#define MDC_MDC_H

/* MoonDataCalculator public API — stateless, C-valid header.
 *
 * Every function is a pure function of its arguments: no objects, no lifecycle, no hidden
 * state, safe from any thread. Units, uniformly: RADIANS for every angle (in and out),
 * KILOMETERS for every distance, engine-seconds for time (seconds since the consumer J2000
 * epoch 2000-01-01T11:58:56Z; see docs/time-and-coordinates.md). Longitude east-positive,
 * accepted range [-pi, 2*pi]; latitude
 * north-positive, [-pi/2, +pi/2] (both poles valid); azimuth from North increasing eastward.
 *
 * Returns: int status — 0 Success, 3 InvalidDate, 5 ArgumentRange. ArgumentRange covers four
 * cases: a non-finite argument, a time outside the supported domain (-40 to +10 Julian
 * centuries from the engine epoch), a null required output pointer, and an
 * out-of-range location. Absent rise/set events are NaN WITH Success.
 */

/* NOLINTBEGIN(modernize-macro-to-enum) -- preprocessor-checkable version macros are the point
   (C header; sqlite3 idiom) */
#define MDC_VERSION_MAJOR 3
#define MDC_VERSION_MINOR 3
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

    /* Apparent directions on the true ecliptic of date. Solar range is retarded, lunar range geometric. */
    MDC_API int mdcMoonEcliptic(double t, double* lonRad, double* latRad, double* distKm);
    MDC_API int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm);
    MDC_API int mdcSunEcliptic(double t, double* lonRad, double* distKm);
    /* Geocentric semidiameter, radians: asin(R/d) on the same distances the position calls
     * publish. The Moon uses the reception range and the Sun the retarded range.
     * Radii: IAU mean 1737.4 km (the rise/set condition's constant, same shared expression);
     * IAU 2015 nominal 695 700 km. Solar rise/set uses a fixed 16 arcmin regardless of distance. */
    MDC_API int mdcMoonSemidiameter(double t, double* semidiamRad);
    MDC_API int mdcSunSemidiameter(double t, double* semidiamRad);

    /* phase scalars */
    MDC_API int mdcElongation(double t, double* elongRad);
    MDC_API int mdcElongationPrecise(double t, double* elongRad);
    /* Instantaneous phase scalars, one ephemeris evaluation. phaseFraction is the elongation
     * fraction (0 new, 0.25 first quarter, 0.5 full, 0.75 last quarter); illuminatedFraction is
     * the lit fraction of the disc, from the true phase angle. */
    MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction);
    /* The 8-phase octant, a convention fixed by this library (docs/conventions.md):
     * eight half-open 45-degree sectors of elongation starting AT the quarter events — 0 new,
     * 1 waxing crescent, 2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous,
     * 6 last quarter, 7 waning crescent. A quarter event of kind k begins octant 2k. */
    MDC_API int mdcPhaseOctant(double t, int* octant);
    /* Age of the Moon: days elapsed since the actual preceding new moon (USNO's definition).
     * This runs a bounded search. See docs/performance.md for timings. */
    MDC_API int mdcMoonAge(double t, double* ageDays);
    /* Illuminated fraction of Earth as seen from the Moon ((1 - cos i)/2, i the Sun-Moon-Earth
     * angle). This complement of mdcPhaseInfo's illuminated fraction approximates Earth's phase. */
    MDC_API int mdcEarthshine(double t, double* earthIlluminatedFraction);

    /* Airless topocentric direction of the centre, including vector parallax for a
     * sea-level observer on WGS84. latRad is geodetic latitude. */
    MDC_API int mdcMoonHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
    MDC_API int mdcSunHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad);
    /* Zenith-referenced position angle of the bright limb, atan2 full-quadrant, (-pi, pi]. */
    MDC_API int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad);

    /* First rise and first set in [dayStart, dayStart + 86400), limited to supported times.
     * Each absent event is NaN. Uses standard upper-limb thresholds (34' refraction,
     * fixed 16' solar or distance-dependent lunar semidiameter, spherical lunar parallax). */
    MDC_API int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    MDC_API int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    /* First moonrise strictly after `from`, through 30 h later or the supported upper
     * limit, whichever comes first. NaN when none. Resume at the returned time. */
    MDC_API int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise);

    /* phase events; kind: 0 new, 1 first quarter, 2 full, 3 last quarter */
    typedef struct MdcPhaseEvent /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        double when;
        int kind;
    } MdcPhaseEvent;
    /* The phase, octant, zodiac and longitude searches below may look and land past the domain
     * top when queried near it, up to a synodic month (docs/api.md, "Continuation and endpoint
     * rules"). On the never-observed solver-exhaustion path, `when` is NaN and the kind/octant
     * out-param is -1 — a loud failure, not a value. */
    MDC_API int mdcNextPhaseAfter(double from, double* when, int* kind);
    /* Fills up to `capacity` events. When *count == capacity the range may hold more events:
     * continue with t0 = out[*count-1].when + 60 to skip the last event. */
    MDC_API int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count);
    /* Most recent new moon at or before t. Passing a returned instant back gives that same instant. */
    MDC_API int mdcMostRecentNewMoon(double t, double* when);
    /* Next octant boundary (see mdcPhaseOctant). Even boundaries ARE the quarter events — the
     * same instants mdcNextPhaseAfter returns — and odd boundaries are the 45+90k-degree
     * elongation crossings, found by the same solver method at the same tolerance. The returned
     * instant can round to either side. To continue enumeration, use
     * `when + 60` (the mdcPhasesInRange idiom). */
    MDC_API int mdcNextOctantAfter(double from, double* when, int* octant);

    /* tropical-zodiac ingress: next multiple-of-30-degrees boundary crossing of the Moon */
    MDC_API int mdcNextZodiacIngress(double from, double* when, double* boundaryRad);
    /* Next instant the Moon's ecliptic longitude of date reaches targetLonRad — the same
     * apparent longitude mdcMoonEcliptic publishes. Target accepted [-pi, 2*pi] like every longitude
     * argument, reduced mod 2*pi. NaN `when` is returned only if the measured longitude-rate
     * envelope is violated twice over (never observed). Strictly next:
     * a target equal to the current longitude answers one revolution out; a target
     * within one ulp of it is a sub-representable crossing and may answer `from` itself by
     * rounding (the internal offset is strictly positive) — or one revolution out, both
     * faithful (docs/api.md). The tropical ingress is the k*30-degree special case; a SIDEREAL
     * boundary is this call with the caller's ayanamsa added — the ayanamsa model is
     * deliberately the caller's, not the engine's (docs/conventions.md). */
    MDC_API int mdcNextMoonLongitude(double from, double targetLonRad, double* when);

    /* Traditional lunar day, one plus the number of moonrises after the most recent
     * new moon through t, including a rise at t. */
    MDC_API int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day);
    /* Earlier of a new moon and a moonrise strictly after `from`, within the same 30 h and
     * supported-time limits as mdcMoonNextRise. A new moon starts day 1 even without a rise.
     * NaN when neither event is in the window. Resume at the returned time. */
    MDC_API int mdcNextLunarDayStart(double from, double lonRad, double latRad, double* when);

    /* Greenwich mean sidereal time, seconds in [0, 86400) */
    MDC_API int mdcGmst(double t, double* seconds);
    /* Local mean sidereal time at `lonRad` (east-positive), seconds in [0, 86400).
     * Uses mdcGmst and longitude alone. For apparent time see mdcLast in mdc_astro.h. */
    MDC_API int mdcLmst(double t, double lonRad, double* seconds);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* MDC_MDC_H */
