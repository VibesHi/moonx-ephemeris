#ifndef MDC_MDC_PLANETS_H
#define MDC_MDC_PLANETS_H

/* MoonDataCalculator — PLANETS module (3.2.0; sign changes 3.3.0): Mercury ... Pluto from JPL DE441 and Chiron from JPL's
 * small-body integration, compiled in. Same rules as mdc.h: stateless, C-valid, thread-safe; RADIANS /
 * KILOMETERS / engine-seconds; int status (0 Success, 5 ArgumentRange). Design and sources:
 * _analysis/16-astrology-extension.md (sections 10, 11, 22, 23).
 *
 * Link this module only if you need it: it carries about 2.1 MB of ephemeris data, and the core (mdc.h)
 * never depends on it.
 *
 * Bodies are NAIF integer codes: 1 Mercury, 2 Venus, 4 Mars, 5 Jupiter, 6 Saturn, 7 Uranus, 8 Neptune,
 * 9 Pluto, 2002060 Chiron. For 4-9 the position is DE441's system barycentre (the planet's centre
 * differs by at most about 0.1", Pluto's; Jupiter's 0.08"). Chiron exists only over JPL's integration
 * span, 1600-01-01 .. 2500-01-01 TDB, and outside it every call is ArgumentRange; a position needs
 * Chiron one light time earlier, so the span's first ~1.2 h are ArgumentRange too. Any other code is
 * ArgumentRange.
 */

#include "mdc.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Apparent geocentric position in the TRUE ecliptic and equinox of date: light time, the Sun's light
     * deflection, annual aberration, the IAU 2006 frame bias and precession, and the full IAU 2000B
     * nutation (the IAU definition of an apparent place; the astro module's frame). mdcSunEcliptic and
     * mdcMoonEcliptic use a 5-term truncation of that nutation, up to 0.27" apart, the same for every
     * body. lonRad in [0, 2pi), latRad in [-pi/2, pi/2]; distKm is the light-time distance. */
    MDC_API int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm);

    /* d(lonRad)/dt of mdcPlanetEcliptic's longitude, radians per day; negative while retrograde. A
     * +-1 h difference: within ~0.02"/day (Mercury; Mars-Pluto within 0.005"), except within a few
     * degrees of the Sun, where the light
     * deflection changes steeply and the error reaches ~1.5"/day. */
    MDC_API int mdcPlanetLongitudeRate(double t, int body, double* rateRadPerDay);

    /* The first station strictly after `from`: the instant mdcPlanetEcliptic's longitude stops and
     * reverses (its rate changes sign). kind 1: turns retrograde; 2: turns direct. Enumerate from
     * when + 60. ArgumentRange if the search would leave the supported domain (or Chiron's span): unlike
     * the core's and the astro module's searches, these never answer past it. */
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
     * cycle.stationRetrograde + 60. ArgumentRange if any of its four instants falls outside the
     * supported domain (or Chiron's span), even when `from` and the stations lie inside. */
    MDC_API int mdcNextRetrogradeCycle(double from, int body, MdcRetrogradeCycle* cycle);

    /* The first sign change strictly after `from` (3.3.0): the instant mdcPlanetEcliptic's longitude
     * crosses a multiple of 30 degrees (the tropical zodiac of the true equinox of date), in either
     * direction. *signEntered is the sign the body is in just after *when, 0 Aries .. 11 Pisces;
     * *retrograde is 1 when the longitude is decreasing there (back into the previous sign), else 0.
     * Inside a retrograde loop each crossing of a boundary is its own event; a station that turns back
     * short of a boundary crosses nothing. Enumerate from when + 60: no crossing is skipped (two
     * crossings of one boundary closer than 60 s would need a station within ~0.00004" of it; none in
     * the domain comes within 0.1"). Solved to 1 s; the instant's error is the position's over the
     * rate, a few seconds for most crossings, more near a station (docs/accuracy.md section 12).
     * ArgumentRange, like mdcNextPlanetStation, if the search would leave the supported domain (or
     * Chiron's span). */
    MDC_API int mdcNextPlanetZodiacIngress(double from, int body, double* when, int* signEntered,
                                           int* retrograde);

#ifdef __cplusplus
}
#endif

#endif
