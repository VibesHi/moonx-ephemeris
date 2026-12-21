#ifndef MDC_MDC_H
#define MDC_MDC_H

/* MoonDataCalculator public API — stateless, C-valid header.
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
 * Status 5 (ArgumentRange) means a null output pointer, a non-finite input, a time,
 * location or longitude target outside its range, or a negative capacity.
 * Only mdcPhasesInRange returns 3 (InvalidDate), for otherwise valid inputs with t1 <= t0.
 */

/* NOLINTBEGIN(modernize-macro-to-enum) -- preprocessor-checkable version macros are the point
   (C header; sqlite3 idiom) */
#define MDC_VERSION_MAJOR 3
#define MDC_VERSION_MINOR 6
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
    /* Apparent geocentric solar right ascension [0,2*pi) and declination [-pi/2,pi/2]
     * in radians on the true equator and equinox of date. Same retarded km as
     * mdcSunEcliptic. Return 5 on an invalid time or null output. */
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
    /* Physical lunar phase angle at Earth centre, Horizons quantity 43.
     * Radians in [0, pi], zero at the fully lit limit. At lunar reflection
     * use the apparent solar direction and the astrometric observer leg.
     * Engine seconds at reception over the full supported range.
     * Returns 5 for invalid time or null output. */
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
     * 45-degree sectors, so the two can differ at the same t, and some days have no name
     * for a given phase (docs/phases-and-new-moon.md). Both pointers are required. */
    MDC_API int mdcPhaseUsno(double t, int* phase, int* percent);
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
    /* Position angle of the zenith at the airless topocentric Moon,
     * from celestial north toward east, radians in (-pi, pi]. Same
     * sea-level WGS84 site as mdcMoonHorizontal. At the geographic
     * north and south poles return 0 and pi, respectively. If the
     * absolute cosine of altitude is at most 4e-12 return success and
     * NaN because the direction of the vertical is undefined.
     * Return 5 for invalid time, location or null output. */
    MDC_API int mdcMoonParallacticAngle(double t, double lonRad, double latRad, double* angleRad);
    /* WGS84 sea-level points where the apparent centres are overhead at
     * engine time t. East longitude in [-pi, pi), geodetic latitude in
     * [-pi/2, pi/2], radians. No polar motion or refraction. Return 5
     * for an invalid time or any null output. */
    MDC_API int mdcSunMoonSubpoints(double t, double* sunLonRad, double* sunLatRad,
                                    double* moonLonRad, double* moonLatRad);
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
    /* Same first events and upper limbs in [from,to), engine seconds. Both times
     * must be supported, 0 < to-from <= 172800. Missing events are NaN.
     * Both calls return 5 for invalid times, span, location or null outputs. */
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
    /* A meridian passage at an engine time. kind 0 is upper (hour angle
     * zero), 1 lower (pi). A passage below the horizon still counts. */
    typedef struct MdcMoonTransitEvent /* NOLINT(modernize-use-using) -- public C type */
    {
        double when;
        int kind;
    } MdcMoonTransitEvent;
    /* First passage of the requested kind strictly after from. Resume
     * at the exact returned time. NaN on success if the supported upper
     * limit comes first. Longitude defines the meridian at either pole.
     * Both calls validate latitude but the time depends on longitude
     * alone. Return 5 on invalid time, location, kind, null output or
     * failure to find a passage with a full search interval available. */
    MDC_API int mdcNextMoonTransit(double from, double lonRad, double latRad, int kind, double* when);
    /* All passages in [from, to), 0 < to-from <= 172800 engine seconds.
     * Both times must be supported. Write the earliest events that fit
     * in chronological order. Set count to the total even at capacity 0.
     * Both out and count are required. Return 5 for invalid times, span,
     * location, negative capacity or either null pointer. */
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
     * Adding your ayanamsa to the target once gives a fixed offset. For a moving Lahiri
     * boundary, use mdcNextMoonLongitudeSidereal in mdc_astro.h. */
    MDC_API int mdcNextMoonLongitude(double from, double targetLonRad, double* when);
    /* The same crossing strictly before 'before', in engine seconds. An equal
     * target requests the previous revolution. NaN if outside the supported
     * range or unbracketed. Same argument checks and status 5 as the forward call. */
    MDC_API int mdcMostRecentMoonLongitude(double before, double targetLonRad, double* when);

    /* Traditional lunar day, one plus the number of moonrises after the most recent
     * new moon through t, including a rise at t. Compare the refined rise
     * time with t. A rise exactly at the new moon adds nothing. */
    MDC_API int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day);
    /* The same number and its bounds in engine seconds. Start at the latest new moon
     * or moonrise through t, end at mdcNextLunarDayStart (30 h limit). NaN for a
     * start before the supported interval or no end in the search window.
     * Return 5 on an invalid time, location or null output. */
    MDC_API int mdcLunarDayBounds(double t, double lonRad, double latRad, int* number, double* start, double* end);
    /* Local lunar day containing t. Same observer, number and start as
     * mdcLunarDayBounds. End at the first moonrise or new moon strictly
     * after t, even more than 30 hours away. Times are engine seconds.
     * Each bound outside the supported range is NaN. Reuse a finite end
     * to enter the next day. Return 5 on invalid time, location, null
     * output or failure to locate a boundary within a lunation. */
    MDC_API int mdcLunarDayInterval(double t, double lonRad, double latRad, int* number, double* start, double* end);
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
