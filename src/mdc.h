#ifndef MDC_MDC_H
#define MDC_MDC_H

/* MoonX Ephemeris public API — stateless, C-valid header.
 *
 * Calls have no hidden state and can run concurrently with separate output storage.
 * Angles are in radians and distances in kilometers. Geographic longitude is east-positive
 * in [-pi, 2*pi] and latitude north-positive in [-pi/2, pi/2]. Both poles are valid.
 * Azimuth increases eastward from north.
 *
 * Input instants and event times are in engine seconds since 2000-01-01T11:58:56Z.
 * Input times span -40 through +10 Julian centuries from that epoch (docs/time-and-coordinates.md).
 * mdcMoonAge gives elapsed days. mdcGmst and mdcLmst give sidereal seconds.
 *
 * The same checks apply to every function here, including those that share a comment.
 * Provide writable storage for every output, even the phase buffer at zero capacity.
 * Read outputs only on status 0 (Success). An absent rise or set is NaN on success.
 * Status 5 (ArgumentRange) means a null output pointer, a non-finite input, an argument outside
 * its range (time, place, target longitude, altitude, window length, kind, system or capacity),
 * or a search that should have found an event and did not.
 * Only mdcPhasesInRange returns 3 (InvalidDate), for otherwise valid inputs with t1 <= t0.
 *
 * To get the event after the one returned, call a next search again at `when + 60` and a previous
 * search again at `when - 60`. The returned time can round to either side of the event, and at
 * the time itself the same event can be found again. Rises, transits, lunar days, tithis,
 * Moon-Sun angles, perigees and apogees continue from the exact returned time. docs/api.md,
 * "Continuing a search", has the full table.
 */

/* NOLINTBEGIN(modernize-macro-to-enum) -- preprocessor-checkable version macros are the point
   (C header; sqlite3 idiom) */
#define MDC_VERSION_MAJOR 3
#define MDC_VERSION_MINOR 7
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

    /* Writes the compiled library's major, minor and patch versions for comparison with
     * the MDC_VERSION_* macros. All three pointers are required or the call returns 5. */
    MDC_API int mdcVersion(int* major, int* minor, int* patch);

    /* Apparent geocentric lunar longitude and latitude on the true ecliptic of date,
     * and geometric distance at reception. */
    MDC_API int mdcMoonEcliptic(double t, double* lonRad, double* latRad, double* distKm);
    /* Apparent geocentric right ascension and declination of the Moon on the true equator
     * and equinox of date, with the same reception distance as mdcMoonEcliptic. */
    MDC_API int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm);
    /* Apparent geocentric right ascension [0, 2*pi) and declination [-pi/2, pi/2] of the Sun on the
     * true equator and equinox of date, with the same distance as mdcSunEcliptic. */
    MDC_API int mdcSunEquatorial(double t, double* raRad, double* decRad, double* distKm);
    /* Apparent geocentric solar longitude on the true ecliptic of date and retarded distance. */
    MDC_API int mdcSunEcliptic(double t, double* lonRad, double* distKm);
    /* Geocentric semidiameter, radians: asin(R/d) on the same distances the position calls
     * publish. The Moon uses the reception range and the Sun the retarded range.
     * The Moon uses the mean radius of 1737.4 km from NASA's Moon Fact Sheet, as for rise/set.
     * The Sun uses the nominal radius of 695 700 km (IAU 2015 B3). Solar rise/set uses a
     * fixed 16 arcmin regardless of distance. */
    MDC_API int mdcMoonSemidiameter(double t, double* semidiamRad);
    MDC_API int mdcSunSemidiameter(double t, double* semidiamRad);

    /* Apparent geocentric ecliptic longitude of the Moon minus that of the Sun, wrapped
     * to [0, 2*pi). Returns 5 for an invalid t or a null elongRad. */
    MDC_API int mdcElongation(double t, double* elongRad);
    /* Geocentric angular separation of the Moon and Sun in [0, pi], taking solar latitude
     * as zero. When mdcElongation exceeds pi (waning), writes 2*pi minus the separation,
     * in [pi, 2*pi].
     * Returns 5 for an invalid t or a null elongRad. */
    MDC_API int mdcElongationPrecise(double t, double* elongRad);
    /* One evaluation gives phaseFraction (mdcElongation in turns) in [0, 1) and
     * illuminatedFraction (the lit fraction from the apparent triangle) in [0, 1].
     * New, first quarter, full and last quarter occur at 0, 0.25, 0.5 and 0.75 turns.
     * The common time and output checks apply to t and both pointers. */
    MDC_API int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction);
    /* The Sun-Moon-observer angle for an observer at the Earth's centre, as JPL Horizons defines
     * its quantity 43. Radians in [0, pi]: 0 for a fully lit disc, pi for a dark one. It is the
     * angle at the Moon, when the light left it, between the apparent direction of the Sun and
     * the direction to the observer at time t.
     * Returns 5 for an invalid time or a null output. */
    MDC_API int mdcMoonPhaseAngle(double t, double* angleRad);
    /* The 8-phase octant, a convention fixed by this library (docs/conventions.md):
     * eight half-open 45-degree sectors of elongation starting at the quarter events — 0 new,
     * 1 waxing crescent, 2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous,
     * 6 last quarter, 7 waning crescent. A quarter event of kind k begins octant 2k. */
    MDC_API int mdcPhaseOctant(double t, int* octant);
    /* The name USNO gives a day, for the instant t the caller chooses (USNO uses local noon of
     * the civil day). percent is the lit percent of the disc, rounded to a whole number. phase
     * takes the eight values of mdcPhaseOctant: 0 at 0 percent, 4 at 100, 2 or 6 at 50, and
     * otherwise a crescent (1 waxing, 7 waning) below 50 or a gibbous (3 waxing, 5 waning)
     * above, waxing while mdcElongation is under pi. The names follow the percent, not the
     * 45-degree sectors, so the two can differ at the same t. Every day has a name, but a
     * phase can give its name to no day or to two (docs/phases-and-new-moon.md).
     * Both pointers are required. */
    MDC_API int mdcPhaseUsno(double t, int* phase, int* percent);
    /* The ways mdcDayPhase can name a day. */
    enum MdcDayPhaseSystem
    {
        MDC_DAY_PHASE_ASTRONOMICAL = 0,
        MDC_DAY_PHASE_ASTROLOGICAL = 1
    };
    /* The one phase that names a whole day [from, to), normally from one local midnight to the
     * next. The values are those of mdcPhaseOctant.
     * System 0 (astronomical): a day that contains a new moon, first quarter, full moon or last
     * quarter takes its name (0, 2, 4 or 6). Any other day is the crescent or gibbous between them
     * (1, 3, 5 or 7).
     * System 1 (astrological): the 45-degree sector that begins in the day, or else the sector the
     * whole day lies in.
     * An event at `from` belongs to this day and an event at `to` to the next. For a moment, such
     * as a birth, use mdcPhaseOctant. docs/choosing-a-phase.md tells which to use where.
     * Both times must be supported and 0 < to - from <= 172800. Returns 5 for an invalid time,
     * length or system, or a null output. */
    MDC_API int mdcDayPhase(double from, double to, int system, int* phase);
    /* The tithi containing t: one of the thirty 12-degree steps of mdcElongation, numbered from
     * the new moon. *tithi is 1 to 30: 1-15 waxing (15 ends at the full moon), 16-30 waning (30
     * ends at the new moon). *start and *end are the instants at which mdcElongation reaches
     * (tithi-1)*12 and tithi*12 degrees, start <= t < end, in engine seconds; they can lie outside
     * the supported times when t is near their ends. A tithi does not depend on place or ayanamsa.
     * Reusing an in-range start selects the same tithi. Reusing an in-range end selects the
     * next tithi, including 30 to 1. All pointers are required. */
    MDC_API int mdcTithi(double t, int* tithi, double* start, double* end);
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
    /* The parallactic angle: the direction of the zenith at the Moon, measured from celestial
     * north toward east, radians in (-pi, pi]. The Moon is seen without air from the same
     * sea-level site as in mdcMoonHorizontal. The angle is 0 at the North Pole and pi at the
     * South Pole. With the Moon exactly overhead or underfoot (|cos altitude| <= 4e-12) there is
     * no such direction, and the call succeeds with NaN.
     * Returns 5 for an invalid time or location, or a null output. */
    MDC_API int mdcMoonParallacticAngle(double t, double lonRad, double latRad, double* angleRad);
    /* The places on the Earth where the Sun and the Moon are exactly overhead at time t. East
     * longitude in [-pi, pi) and geodetic latitude in [-pi/2, pi/2] on the WGS84 ellipsoid at
     * sea level, radians, without polar motion or refraction.
     * Returns 5 for an invalid time or any null output. */
    MDC_API int mdcSunMoonSubpoints(double t, double* sunLonRad, double* sunLatRad, double* moonLonRad,
                                    double* moonLatRad);
    /* Position angle of the bright limb in (-pi, pi], using both bodies' directions before
     * parallax. At the Moon, measure the direction to the Sun from the zenith, positive
     * toward increasing azimuth. */
    MDC_API int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad);

    /* First rise and first set in [dayStart, dayStart + 86400), limited to supported times.
     * Each absent event is NaN. Uses standard upper-limb thresholds (34' refraction,
     * fixed 16' solar or distance-dependent lunar semidiameter, spherical lunar parallax).
     * All local Moon calls select the same refined rise or set time regardless of window origin. */
    MDC_API int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    MDC_API int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set);
    /* The first rise and first set of the upper limb in [from, to), for a day of any length up to
     * 48 hours: both times must be supported and 0 < to - from <= 172800. An absent event is NaN.
     * Both calls return 5 for an invalid time, length or location, or a null output. */
    MDC_API int mdcMoonRiseSetWindow(double from, double to, double lonRad, double latRad, double* rise, double* set);
    MDC_API int mdcSunRiseSetWindow(double from, double to, double lonRad, double latRad, double* rise, double* set);
    /* First upward and downward crossings of altRad by the Sun's centre as in mdcSunHorizontal.
     * Civil, nautical and astronomical twilight use -6, -12 and -18 degrees. Pass radians in
     * [-pi/2, pi/2]. Neither endpoint can be crossed. Both calls below search supported times in
     * [dayStart, dayStart + 86400) in engine seconds. Absent events are NaN on success.
     * Invalid time, location, altitude or null output returns 5. */
    MDC_API int mdcSunAltitudeCrossings(double dayStart, double lonRad, double latRad, double altRad,
                                        double* rising, double* setting);
    /* Moon crossing the meridian at apparent hour angles 0 and pi, even below the horizon.
     * Upper transit can differ from the instant of highest altitude. Longitude defines the
     * meridian at either pole. Same window, missing events and argument checks as above. */
    MDC_API int mdcMoonTransit(double dayStart, double lonRad, double latRad, double* upper, double* lower);
    /* One meridian passage of the Moon: kind 0 is the upper transit (hour angle 0), kind 1 the
     * lower (pi). Passages below the horizon are included. */
    typedef struct MdcMoonTransitEvent /* NOLINT(modernize-use-using) -- public C type */
    {
        double when;
        int kind;
    } MdcMoonTransitEvent;
    /* The first passage of the given kind strictly after `from`. Resume at the exact returned
     * time. `when` is NaN if the supported times end first. The time depends on the longitude
     * alone, also at a pole, but latRad must still be valid.
     * Returns 5 for an invalid time, location or kind, a null output, or if no passage is found
     * although the supported times leave room for one. */
    MDC_API int mdcNextMoonTransit(double from, double lonRad, double latRad, int kind, double* when);
    /* All passages in [from, to), in time order. Both times must be supported and
     * 0 < to - from <= 172800. Writes the first `capacity` passages to `out` and the total number
     * to *count, which can exceed the capacity. Both pointers are required, even at capacity 0.
     * Returns 5 for an invalid time, length or location, a negative capacity or a null pointer. */
    MDC_API int mdcMoonTransitsWindow(double from, double to, double lonRad, double latRad,
                                      MdcMoonTransitEvent* out, int capacity, int* count);
    /* First moonrise strictly after `from`, through 30 h later or the supported upper
     * limit, whichever comes first. NaN when none. Resume at the returned time. */
    MDC_API int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise);

    /* phase events; kind: 0 new, 1 first quarter, 2 full, 3 last quarter */
    typedef struct MdcPhaseEvent /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        double when;
        int kind;
    } MdcPhaseEvent;
    /* Forward phase, octant, zodiac and longitude searches can look beyond the upper
     * input limit and return times past it. Check that any new start time is finite and
     * within the input range before continuing (docs/api.md, "Continuation and endpoint rules").
     *
     * Next quarter event strictly after `from`. Writes the event time to `when` and one
     * of the four codes above to `kind`. Use that code directly and resume at `when + 60`.
     * Returns 5 for an invalid start or either null pointer.
     * If no candidate yields a later event, status is 0 with NaN for `when` and -1 for `kind`.
     * If refinement reaches its iteration limit, the search uses that candidate's last estimate. */
    MDC_API int mdcNextPhaseAfter(double from, double* when, int* kind);
    /* Writes up to `capacity` quarter events to `out` in time order for t0 < when < t1.
     * Sets *count to the number written, zero for zero capacity. Both `out` and `count`
     * must be non-null even then. Returns 5 for either null pointer, an invalid time or
     * negative capacity. With otherwise valid arguments, t1 <= t0 returns 3.
     * If capacity > 0 and *count == capacity, more events may remain. In that case set
     * t0 = out[*count - 1].when + 60 and continue only if t0 < t1. */
    MDC_API int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count);
    /* Most recent new moon at or before t. It can precede the lower input limit.
     * Passing an in-range result back as t gives the same instant. */
    MDC_API int mdcMostRecentNewMoon(double t, double* when);
    /* Next octant boundary strictly after `from`. Even boundaries are the quarter events
     * from mdcNextPhaseAfter. Odd boundaries are the 45 + 90*k degree elongation crossings.
     * Use the returned `octant` directly for the sector entered. The time in `when` can
     * round to either side of the boundary, so mdcPhaseOctant can give the previous sector.
     * Resume at `when + 60`.
     * Returns 5 for an invalid start or either null pointer. If either search runs out of
     * candidates, status is 0 with NaN for `when` and -1 for `octant`. */
    MDC_API int mdcNextOctantAfter(double from, double* when, int* octant);
    /* Next time strictly after `from` when mdcElongation reaches targetRad, reduced modulo 2*pi.
     * The target must be finite and in [-pi, 2*pi]. Multiples of 90, 45 and 12 degrees give the
     * times of mdcNextPhaseAfter, mdcNextOctantAfter and mdcTithi. Like those, the result can lie
     * past the upper input limit. Resume at the exact returned time.
     * If the elongation at `from` equals the target, or falls short of it by less than 1e-9 rad
     * (0.4 ms), the result can be the event one lunation later. From an exact new moon both 0 and
     * 2*pi give the next new moon. docs/phases-and-new-moon.md shows how to map a whole cycle.
     * Returns 5 for an invalid start or target, or a null `when`. */
    MDC_API int mdcNextMoonElongation(double from, double targetRad, double* when);
    /* The last such time strictly before `before`, the same instant that the next search returns
     * for it. If the elongation at `before` equals the target, or exceeds it by less than
     * 1e-9 rad, the result can be the event one lunation earlier. `when` is NaN if the event lies
     * before the supported times. Resume at the exact returned time. Same argument checks as the
     * next search. */
    MDC_API int mdcMostRecentMoonElongation(double before, double targetRad, double* when);

    /* The first perigee (kind 0) or apogee (kind 1) of the Moon strictly after `from`: the time when
     * the distance between the centres of the Earth and the Moon is least or greatest, and the
     * distance in kilometres that mdcMoonEcliptic gives at that time. The distance hardly changes
     * around it, so the time is known to seconds and the distance to a fraction of a kilometre.
     * Resume at the exact returned time.
     * If the event lies outside the supported times, no distance can be given for it: the status is
     * 0, `when` and `distKm` are NaN and `kind` is -1.
     * Returns 5 for an invalid start or a null pointer. */
    MDC_API int mdcNextMoonApsis(double from, double* when, int* kind, double* distKm);
    /* The last one strictly before `before`, the same time and distance that the next search returns
     * for it. Same outputs outside the supported times and same checks. Resume at the exact
     * returned time. */
    MDC_API int mdcMostRecentMoonApsis(double before, double* when, int* kind, double* distKm);

    /* Next tropical zodiac ingress of the Moon after `from`. Writes the crossing time to
     * `when` and the multiple of 30 degrees crossed to `boundaryRad` in radians, with
     * 360 degrees wrapped to zero. Resume at `when + 60`.
     * Returns 5 for an invalid start or either null pointer. */
    MDC_API int mdcNextZodiacIngress(double from, double* when, double* boundaryRad);
    /* Next time after `from` that the apparent longitude from mdcMoonEcliptic reaches
     * targetLonRad, reduced modulo 2*pi. The target must be finite and in [-pi, 2*pi].
     * Returns 5 for an invalid start or target, or a null `when`.
     * Check `when` even on status 0. It is NaN if the longitude gap (advance minus required
     * advance) at the upper end of the bracket is still not positive after four extensions.
     * An equal target requests the next revolution. For a target one ulp ahead, the crossing
     * can round back to `from` or the target can round to equality. Resume at `when + 60`
     * (docs/moon-days-and-zodiac.md, "Search and continuation").
     * Adding an ayanamsa to the target gives a fixed offset. For a sidereal boundary that moves
     * with the ayanamsa, use mdcNextMoonLongitudeSidereal in mdc_astro.h. */
    MDC_API int mdcNextMoonLongitude(double from, double targetLonRad, double* when);
    /* The last such crossing strictly before `before`. If the Moon is exactly at the target, the
     * crossing one revolution earlier. Resume at `when - 60`. `when` is NaN if the crossing lies
     * before the supported times or cannot be bracketed. Same argument checks as the next call.
     * Where the Delta-T model steps back, the previous and the next search can return times up to
     * 0.26 s apart for one crossing. */
    MDC_API int mdcMostRecentMoonLongitude(double before, double targetLonRad, double* when);

    /* Traditional lunar day: one plus the number of moonrises after the most recent new moon, up
     * to and including t. A rise at the very instant of the new moon adds nothing. */
    MDC_API int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day);
    /* The same number with the start and end of that day. The start is the latest new moon or
     * moonrise at or before t. The end is that of mdcNextLunarDayStart, which looks 30 hours
     * ahead. A start before the supported times is NaN, and so is an end beyond the 30 hours.
     * Returns 5 for an invalid time or location, or a null output. */
    MDC_API int mdcLunarDayBounds(double t, double lonRad, double latRad, int* number, double* start, double* end);
    /* The whole lunar day containing t: the number and start of mdcLunarDayBounds, and as its end
     * the first moonrise or new moon strictly after t, however far away. At high latitudes that
     * can be more than 30 hours. A bound outside the supported times is NaN. Pass a finite end
     * as t to get the next day.
     * Returns 5 for an invalid time or location, a null output, or if a boundary that should lie
     * within one lunation is not found. */
    MDC_API int mdcLunarDayInterval(double t, double lonRad, double latRad, int* number, double* start,
                                    double* end);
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
