#ifndef MDC_MDC_ASTRO_H
#define MDC_MDC_ASTRO_H

/* MoonDataCalculator — ASTRO module (3.2.0): chart math and astrology-oriented searches on top of
 * the core. Same rules as mdc.h: stateless, C-valid, thread-safe; RADIANS / KILOMETERS /
 * engine-seconds; int status (0 Success, 3 InvalidDate, 5 ArgumentRange). Design and sources:
 * _analysis/16-astrology-extension.md (sections 11-12).
 *
 * Link this module only if you need it: the core (mdc.h) never depends on it.
 */

#include "mdc.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Nutation and obliquity of date, radians: dpsi/deps by the full IAU 2000B model (McCarthy &
     * Luzum 2003, 77 terms; within 1 mas of IAU 2000A over 1995-2050 by IERS 2010 section 5.5.1,
     * at most 1.001 mas per SOFA's iauNut00b, which this matches), mean obliquity IAU 2006,
     * true obliquity = mean + deps. (The core keeps its own 5-term truncation for its positions.) */
    MDC_API int mdcNutation(double t, double* dpsiRad, double* depsRad, double* meanOblRad,
                            double* trueOblRad);

    /* Apparent sidereal time, seconds in [0, 86400): GAST = ERA - EO, the IAU 2006 definition
     * (IERS Conventions 2010 eq. 5.30), with the equation of the origins from the IAU 2006
     * precession and the nutation of mdcNutation (Wallace & Capitaine 2006 — SOFA's iauGst06a
     * procedure, IAU 2000B in place of 2000A). UTC is taken for UT1 (|DUT1| <= 0.9 s), exactly as
     * mdcGmst does. mdcGmst itself stays the IAU 1982 mean sidereal time it has always been. */
    MDC_API int mdcGast(double t, double* seconds);
    /* Local apparent sidereal time at east-positive longitude lonRad, seconds in [0, 86400). */
    MDC_API int mdcLast(double t, double lonRad, double* seconds);

    /* Chart angles for an observer at east longitude lonRad, latitude latRad; radians in [0, 2pi):
     *   ramcRad  right ascension of the meridian: mdcLast's local apparent sidereal time, as an angle;
     *   ascRad   Ascendant: ecliptic longitude of the point on the EASTERN horizon, the one rising —
     *            at every latitude, inside the polar circles too (there the usual closed form gives
     *            the Descendant for part of each day). So (ascRad - mcRad) mod 2pi is in (0, pi);
     *   mcRad    Midheaven: ecliptic longitude of the point on the upper meridian (hour angle 0).
     * Ecliptic and equinox of date, true obliquity (mdcNutation's). */
    MDC_API int mdcChartAngles(double t, double lonRad, double latRad, double* ramcRad, double* ascRad,
                               double* mcRad);

    /* Twelve house cusps into cusps[0..11] (cusps[0] = 1st house), radians in [0, 2pi), on the
     * ecliptic of date. system: 0 Placidus, 1 Porphyry, 2 Whole Sign.
     *   Placidus  each cusp degree's semi-diurnal (11, 12) or semi-nocturnal (2, 3) arc trisected;
     *   Porphyry  each quadrant between the angles trisected in longitude;
     *             both: cusp 1 = Ascendant, 10 = Midheaven (mdcChartAngles), opposite cusps pi apart;
     *   Whole Sign  cusp 1 = start of the sign holding the Ascendant, then every 30 deg. Signs start
     *             at signOriginRad: 0 for the tropical zodiac, the ayanamsa for a sidereal one. The
     *             other systems ignore it, but it is validated like every longitude, [-pi, 2pi].
     * Placidus is undefined where some ecliptic degree never rises or sets, |latRad| >= pi/2 minus
     * the true obliquity: Porphyry is used there. *systemUsed reports the system actually used. */
    MDC_API int mdcHouseCusps(double t, double lonRad, double latRad, int system, double signOriginRad,
                              double* cusps, int* systemUsed);

    /* Ayanamsa, radians (signed: negative before about 285 AD). model 0 = Lahiri, as the Indian
     * Astronomical Ephemeris defines it: 23 deg 51' 25.53" at J2000.0 plus the IAU 2006 general
     * precession in longitude. TRUE ayanamsa, the nutation in longitude (mdcNutation's) included, so a
     * sidereal longitude is this library's true-of-date longitude (mdcSunEcliptic, mdcMoonEcliptic,
     * mdcChartAngles) minus this value. (The core Sun and Moon carry the core's 5-term nutation, up to
     * 0.27" from the full IAU 2000B this value uses; the chart angles and planets use the full one.)
     * Any other model: ArgumentRange. */
    MDC_API int mdcAyanamsa(double t, int model, double* rad);

    /* The Moon's ascending node: ecliptic longitude of date from the true equinox, radians in [0, 2pi),
     * and the rate of that longitude, radians per day (negative = moving backward).
     *   kind 0 MEAN  the mean node, IERS Conventions 2010 eq. 5.43 (Simon et al. 1994), plus the
     *                nutation in longitude;
     *   kind 1 TRUE  the osculating node: where the plane of the Moon's instantaneous geocentric orbit
     *                (the core's Moon, position and velocity) crosses the ecliptic. */
    MDC_API int mdcMoonNode(double t, int kind, double* lonRad, double* rateRadPerDay);

    /* Next instant strictly after `from` at which the Sun's apparent longitude (mdcSunEcliptic's)
     * reaches targetLonRad ([-pi, 2pi], taken mod 2pi): the Sun's mirror of mdcNextMoonLongitude.
     * Sign ingresses at k*30 deg; equinoxes and solstices at k*90 deg. A target equal to the current
     * longitude (within 1e-12 rad, so a client's own rounding of it counts) answers one year out; the
     * answer is always strictly after `from`, and may sit a fraction of a millisecond before the exact
     * crossing, so enumerate by continuing from when + 60 (the library's idiom). Near the domain top
     * the answer may lie up to a year past it; NaN only on a never-observed rate-envelope violation. */
    MDC_API int mdcNextSunLongitude(double from, double targetLonRad, double* when);
    /* The same for a SIDEREAL longitude (ayanamsa `model`, as mdcAyanamsa): the next instant at which
     * the Sun's apparent longitude (mdcSunEcliptic's) / the Moon's true-of-date longitude
     * (mdcMoonEcliptic's, no light time) minus mdcAyanamsa equals siderealLonRad, the ayanamsa's own
     * motion included in the solve. The same rules: a target equal to the current sidereal longitude
     * answers one revolution out, so a sidereal return searched from the natal instant with the natal
     * sidereal longitude is the next return, never the natal instant. */
    MDC_API int mdcNextSunLongitudeSidereal(double from, int model, double siderealLonRad, double* when);
    MDC_API int mdcNextMoonLongitudeSidereal(double from, int model, double siderealLonRad, double* when);

    /* Eclipses: the first whose greatest eclipse lies strictly after `from`. kind: 1 penumbral (lunar),
     * 2 partial, 3 annular (solar), 4 total, 5 hybrid (solar). `peak` is greatest eclipse in engine
     * time, by NASA's definitions (Five Millennium Canons): lunar — the Moon's centre closest to the
     * axis of the Earth's shadow; solar — the Moon's shadow axis closest to the Earth's centre.
     * Computed on this library's Sun and Moon: seconds from NASA's canons from 500 AD on; before that
     * NASA's instants run early, ~5 min at -2000, which is NASA's ephemeris against DE441 (ours is
     * within ~10 s of DE441's own; docs/accuracy.md section 11). Enumerate by continuing from
     * peak + 60. Near the domain top the answer may lie past it. On the never-observed search
     * exhaustion: peak NaN, kind -1. */
    MDC_API int mdcNextLunarEclipse(double from, double* peak, int* kind);
    MDC_API int mdcNextSolarEclipse(double from, double* peak, int* kind);

    /* An aspect rule: the exact angle, [0, pi], and its orb, [0, pi], radians. */
    typedef struct MdcAspectRule /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        double angleRad;
        double orbRad;
    } MdcAspectRule;
    /* An aspect found: points a < b (indices into the longitudes), the rule (index into the rules), and
     * the signed orb, separation minus the rule's angle, radians. */
    typedef struct MdcAspect /* NOLINT(modernize-use-using) -- must stay valid C */
    {
        int a;
        int b;
        int rule;
        double orbRad;
    } MdcAspect;
    /* Aspects among `count` ecliptic longitudes (each [-pi, 2pi]). Two points are in aspect when their
     * separation — the shorter arc between the longitudes, [0, pi] — is within a rule's orb of its
     * angle: |separation - angle| <= orb, the definition of an orb. Where several rules match, the
     * closest wins (the first listed on a tie); both comparisons allow 1e-12 rad for the inputs'
     * rounding, so an exact edge or tie stays one. rules = NULL with ruleCount = 0 is the default set, in
     * this order: 0 conjunction 0 deg orb 10, 1 opposition 180/10, 2 trine 120/8, 3 square 90/5,
     * 4 sextile 60/6, 5 quintile 72/1. Writes up to `capacity` aspects into out (NULL allowed when
     * capacity is 0), pairs in index order, and sets *found to the total, which may exceed capacity.
     * count <= 65536. */
    MDC_API int mdcAspects(const double* lonRad, int count, const MdcAspectRule* rules, int ruleCount,
                           MdcAspect* out, int capacity, int* found);

    /* Constellations: the IAU boundaries (Delporte 1930, adopted 1928), drawn along lines of constant
     * right ascension and declination of the equinox B1875.0, found by Roman's (1987) method: the
     * direction is precessed to B1875.0 (IAU 2006 precession) and looked up in the boundaries. Inputs
     * are true ecliptic longitude and latitude of date, the frame of mdcSunEcliptic and mdcMoonEcliptic;
     * the nutation of mdcNutation turns them to the mean equinox. Precession is why a fixed table of
     * boundary longitudes is wrong away from its own year: the boundaries move about 1.4 deg a century
     * in longitude. docs/conventions.md section 2 and docs/api.md list the indices.
     *
     * The constellation (0..87, the IAU abbreviations in case-insensitive alphabetical order: 0 And,
     * 1 Ant, ... 87 Vul) containing the direction lonRad ([-pi, 2pi]), latRad ([-pi/2, pi/2]). */
    MDC_API int mdcConstellation(double t, double lonRad, double latRad, int* index);
    /* The 13-sign zodiac by constellation: the constellation containing the ECLIPTIC point at longitude
     * lonRad, latitude ignored by definition. *sign: 0 Aries, 1 Taurus, 2 Gemini, 3 Cancer, 4 Leo,
     * 5 Virgo, 6 Libra, 7 Scorpius, 8 Ophiuchus, 9 Sagittarius, 10 Capricornus, 11 Aquarius, 12 Pisces
     * (the ecliptic crosses no other constellation from -2000 to +3000). *offsetRad: how far past the
     * sign's start, radians, [0, 2pi). Signs are 6.0 to 44.1 deg wide. */
    MDC_API int mdcZodiacConstellation(double t, double lonRad, int* sign, double* offsetRad);
    /* The 13 signs' starts at t: starts[k] is the true ecliptic longitude of date, radians in [0, 2pi),
     * where the ecliptic enters sign k (numbered as mdcZodiacConstellation). In zodiac order, so
     * ascending except for one wrap through 0. */
    MDC_API int mdcZodiacConstellationStarts(double t, double* starts);
    /* The next instant strictly after `from` at which the Sun's apparent longitude (mdcSunEcliptic's) /
     * the Moon's true-of-date longitude (mdcMoonEcliptic's) enters a new sign of the 13-sign zodiac by
     * constellation, and that sign (*signEntered, numbered as mdcZodiacConstellation): the instant the
     * longitude equals the sign's start, the start's own motion included in the solve. Neither body
     * moves backward, so the sign entered is always the next one. A body already at a start (within
     * 1e-12 rad) has entered that sign, and the answer is the start after it. As with
     * mdcNextSunLongitude, the answer is always strictly after `from` and may sit a fraction of a
     * millisecond before the exact crossing, so enumerate by continuing from when + 60. Near the domain
     * top the answer may lie past it; NaN only on a never-observed rate-envelope violation. */
    MDC_API int mdcNextSunZodiacConstellation(double from, double* when, int* signEntered);
    MDC_API int mdcNextMoonZodiacConstellation(double from, double* when, int* signEntered);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* MDC_MDC_ASTRO_H */
