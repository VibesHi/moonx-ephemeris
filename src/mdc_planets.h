#ifndef MDC_MDC_PLANETS_H
#define MDC_MDC_PLANETS_H

/* MoonX Ephemeris — Planets module. The compiled tables cover Mercury through Pluto from
 * JPL DE441 and five small bodies from JPL Horizons. See docs/api.md.
 *
 * The core (mdc.h) is independent of these tables. See docs/performance.md for sizes.
 *
 * This header is valid C, and its interface is stateless. Calls can run concurrently with
 * separate output storage.
 * Times are in engine seconds as defined in mdc.h. Angles are in radians and distances in
 * kilometres. Longitude rates are in radians per day of Terrestrial Time (TT).
 *
 * Provide writable storage for every output. Read outputs only on status 0 (Success).
 * Every function returns 0 (Success) or 5 (ArgumentRange). All return 5 for a null output
 * pointer, an unsupported body, a non-finite or out-of-range time, missing ephemeris data or a
 * failed evaluation or search.
 * The time limits in mdc.h apply to inputs and returned times. Intermediate search samples may
 * fall outside those limits if the ephemeris covers the required lookups.
 *
 * Bodies are NAIF integer codes: 1 Mercury, 2 Venus, 4 Mars, 5 Jupiter, 6 Saturn, 7 Uranus, 8 Neptune,
 * 9 Pluto, 2000001 Ceres, 2000002 Pallas, 2000003 Juno, 2000004 Vesta, 2002060 Chiron.
 * Codes 4-9 give DE441's system barycentres. All functions accept these small bodies
 * within JPL's integration span, 1600-01-01 .. 2500-01-01 TDB. A position also
 * needs data one light time earlier, which excludes that interval at the start.
 */

#include "mdc.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Apparent geocentric position in the true ecliptic and equinox of date: light time, the Sun's light
     * deflection, annual aberration, IAU 2006 bias and precession, and the same nutation
     * as the Sun and Moon. Longitude is in [0, 2pi) and latitude in [-pi/2, pi/2]. The distance
     * in km is from Earth at `t` to the body one light time earlier. */
    MDC_API int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm);

    /* Rate of mdcPlanetEcliptic's longitude in radians per TT day, negative while retrograde.
     * The centred difference uses longitudes one hour before and after the TT instant of `t`.
     * Both samples use Earth's ephemeris segment at `t` and the body's segment selected by the
     * first sample's light-time calculation. Returns 5 if either evaluation fails.
     * Near solar conjunction the deflection can change sharply across the two hours.
     * See docs/accuracy.md for the measured errors. */
    MDC_API int mdcPlanetLongitudeRate(double t, int body, double* rateRadPerDay);

    /* The first station strictly after `from`: the instant mdcPlanetEcliptic's longitude stops and
     * reverses (its rate changes sign). kind 1: turns retrograde; 2: turns direct. Enumerate from
     * when + 60. Returns 5 if `from` or the station is out of range, if data for any rate sample
     * are missing or if the search cannot find or refine the reversal. */
    MDC_API int mdcNextPlanetStation(double from, int body, double* when, int* kind);

    /* One retrograde cycle, engine seconds and radians. The pre-shadow begins when the planet, still
     * direct, first reaches the longitude where it will turn direct again (lonStationDirect); the
     * post-shadow ends when, direct again, it passes the longitude where it turned retrograde
     * (lonStationRetrograde). */
    typedef struct MdcRetrogradeCycle /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        double shadowStart;
        double stationRetrograde;
        double stationDirect;
        double shadowEnd;
        double lonStationRetrograde;
        double lonStationDirect;
    } MdcRetrogradeCycle;

    /* The cycle whose retrograde station is the first one strictly after `from`. Enumerate from
     * cycle.stationRetrograde + 60. The pre-shadow can start before `from`. Bracketing the
     * shadows can require samples before shadowStart and after shadowEnd.
     * Returns 5 if `from` or any of the four instants is out of range, if any required sample
     * is unavailable or if a station or shadow search fails. */
    MDC_API int mdcNextRetrogradeCycle(double from, int body, MdcRetrogradeCycle* cycle);

    /* The first sign change strictly after `from`: the instant mdcPlanetEcliptic's longitude
     * crosses a multiple of 30 degrees (the tropical zodiac of the true equinox of date), in either
     * direction. *signEntered is the sign the body is in just after *when, 0 Aries .. 11 Pisces;
     * *retrograde is 1 when the longitude is decreasing there (back into the previous sign), else 0.
     * Inside a retrograde loop each crossing of a boundary is its own event; a station that turns back
     * short of a boundary crosses nothing. Enumerate from when + 60.
     * The 1 s refinement tolerance applies to the solver. Near stations, small longitude errors
     * can move the crossing by minutes (docs/accuracy.md).
     * Returns 5 if `from` or the crossing is out of range, if data for any search sample are
     * missing, if no crossing is found within 40 years of `from`, or if the search cannot bracket
     * or refine the crossing. */
    MDC_API int mdcNextPlanetZodiacIngress(double from, int body, double* when, int* signEntered,
                                           int* retrograde);

    /* The first time strictly after `from` when mdcPlanetEcliptic's longitude reaches one of the targets,
     * in either direction of motion. `targetsRad` holds `targetCount` longitudes in [-pi, 2*pi] radians,
     * taken modulo 2*pi. *targetIndex is the zero-based index of the one reached. *retrograde is 1 when
     * the longitude is decreasing there, else 0.
     * Inside a retrograde loop each passage is its own event. A planet that turns back short of a target
     * does not reach it. A target less than 1e-6 radian (0.2 arcsecond) from the longitude where the
     * planet turns is within the error of the positions: the search can find two passages, one or none.
     * Targets reached at the same returned time, such as equal ones or 0 and 2*pi, are one event with
     * the lowest index. Times are solved to 0.01 s, so targets reached closer together than that can
     * come out in either order.
     * Resume at the exact returned time: at when + 60 another target can be missed.
     * The search has no time limit of its own. The longest wait is 246 years, for Pluto.
     * Returns 5 for an empty list, a target outside the range, `from` out of range or outside the body's
     * data, or if no target is reached within the supported times and the data. */
    MDC_API int mdcNextPlanetLongitude(double from, int body, const double* targetsRad, int targetCount,
                                       double* when, int* targetIndex, int* retrograde);
    /* The last such time strictly before `before`, with the same time, index and direction that the
     * next search returns for it. Same arguments and errors. Resume at the exact returned time. */
    MDC_API int mdcMostRecentPlanetLongitude(double before, int body, const double* targetsRad, int targetCount,
                                             double* when, int* targetIndex, int* retrograde);

    /* Latest exact aspect strictly before 'before', in engine seconds. Apparent geocentric
     * Moon minus body longitude of date equals +angle or -angle modulo 2*pi. The caller
     * supplies bodies (planet codes above plus 10 for the Sun) and angles in [0, pi] radians.
     * The zero-based indices identify the pair, first body then first angle in a tie.
     * Resume at the exact returned time. Both searches refine the same
     * crossing in time order from a common whole-second bracket, clipped
     * to coverage. Both signs of pi denote one opposition.
     * Both domain endpoints are eligible. If a Delta T step repeats a TT
     * crossing, both searches return only its earlier engine time.
     * There may be no aspect during a whole Moon sign, so check the returned time against
     * the start of the sign. Both calls return 5 for an empty list, null pointer, invalid
     * argument or search outside the available times of any requested body. */
    MDC_API int mdcMostRecentMoonAspect(double before, const int* bodies, int bodyCount,
                                        const double* anglesRad, int angleCount, double* when,
                                        int* bodyIndex, int* angleIndex);
    /* Earliest exact aspect strictly after 'from'. Same lists, indices and errors as above. */
    MDC_API int mdcNextMoonAspect(double from, const int* bodies, int bodyCount,
                                  const double* anglesRad, int angleCount, double* when,
                                  int* bodyIndex, int* angleIndex);

    /* The void-of-course part of one stay of the Moon in a sign: from its last exact aspect in the
     * stay to the end of the stay. entry and exit are the two bounds from mdcMoonSignBounds. The
     * lists, body codes and rule for ties are those of mdcMostRecentMoonAspect.
     * With an aspect in [entry, exit), *start is its time, *hasAspect is 1 and the indices name
     * the body and the angle. Without one the whole stay is void: *start is entry, *hasAspect 0
     * and both indices -1. *end is always exit.
     * Pass the whole stay. The call cannot tell a shortened one, and for that it returns 0 with
     * the void period of the shortened interval, which can be wrong.
     * Returns 5 for a null pointer, an invalid list, a bound that is NaN or outside the supported
     * times, exit <= entry, a body whose data do not cover the stay, or a failed search. */
    MDC_API int mdcMoonVoidOfCourseInSign(double entry, double exit, const int* bodies, int bodyCount,
                                          const double* anglesRad, int angleCount, double* start, double* end,
                                          int* hasAspect, int* bodyIndex, int* angleIndex);

#ifdef __cplusplus
}
#endif

#endif
