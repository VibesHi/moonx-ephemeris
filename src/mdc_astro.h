#ifndef MDC_MDC_ASTRO_H
#define MDC_MDC_ASTRO_H

/* MoonDataCalculator — optional astro module for chart calculations and event searches.
 * This C interface depends on the core (mdc.h). Calls are stateless and can run
 * concurrently with separate output storage.
 *
 * Angles are in radians. Input longitudes are in [-pi, 2pi] and latitudes in [-pi/2, pi/2].
 * Geographic longitude is east-positive and latitude north-positive. mdcMoonNode, mdcMoonApogee
 * and mdcMoonApogeeEcliptic give rates in radians per day. mdcGast and mdcLast give sidereal seconds.
 * Input instants and event times are in engine seconds since 2000-01-01T11:58:56Z.
 * Inputs `t` and `from` span -40 through +10 Julian centuries from that epoch.
 *
 * Provide writable storage for every output except as noted for mdcAspects.
 * Status 5 (ArgumentRange) means a null required pointer, a non-finite or out-of-range
 * input, an invalid selector or an invalid array size.
 * Read outputs only on status 0 (Success). Check the event time even on success: it can be NaN or
 * beyond the input range. To get the event after the one returned, call a next search again at
 * `when + 60` and a previous search (mdcMostRecent...) again at `when - 60`. The complete sign
 * stays continue from their exact exit. docs/api.md, "Continuing a search", has the full table.
 */

#include "mdc.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Nutation and obliquity of date, radians: dpsi/deps by the full IAU 2000B model (McCarthy &
     * Luzum 2003, 77 terms with linear arguments as in SOFA iauNut00b), mean obliquity IAU 2006,
     * true obliquity = mean + deps. Positions use separate polynomial-argument nutation. */
    MDC_API int mdcNutation(double t, double* dpsiRad, double* depsRad, double* meanOblRad,
                            double* trueOblRad);

    /* Apparent sidereal time, seconds in [0, 86400): GAST = ERA - EO, the IAU 2006 definition
     * (IERS Conventions 2010 eq. 5.30), with the equation of the origins from the IAU 2006
     * precession and the nutation of mdcNutation (Wallace & Capitaine 2006 — SOFA's iauGst06a
     * procedure, IAU 2000B in place of 2000A). As in mdcGmst (IAU 1982), the input clock
     * supplies UT1. Passing UTC leaves the UT1-UTC difference uncorrected. */
    MDC_API int mdcGast(double t, double* seconds);
    /* Local apparent sidereal time at east-positive longitude lonRad, seconds in [0, 86400). */
    MDC_API int mdcLast(double t, double lonRad, double* seconds);

    /* Chart angles in [0, 2pi) for an observer at east longitude lonRad and latitude latRad.
     *   ramcRad  Local apparent sidereal angle using position nutation. mdcLast uses IAU 2000B.
     *   ascRad   Ascendant, the longitude where the ecliptic meets the eastern horizon, even
     *            inside the polar circles. (ascRad - mcRad) mod 2pi is in (0, pi), except at
     *            the poles and where neither end of the horizon-ecliptic line points strictly
     *            east (only inside the polar circles): there it can be exactly 0 or pi.
     *   mcRad    Midheaven, the ecliptic longitude on the upper meridian (hour angle 0).
     * True obliquity and equinox of date shared with the position calls. */
    MDC_API int mdcChartAngles(double t, double lonRad, double latRad, double* ramcRad, double* ascRad,
                               double* mcRad);

    /* Twelve house cusps into cusps[0..11] (cusps[0] = 1st house), radians in [0, 2pi), on the
     * ecliptic of date. system: 0 Placidus, 1 Porphyry, 2 Whole Sign.
     *   Placidus  each cusp degree's semi-diurnal (11, 12) or semi-nocturnal (2, 3) arc trisected;
     *   Porphyry  each quadrant between the angles trisected in longitude;
     *             both: cusp 1 = Ascendant, 10 = Midheaven (mdcChartAngles), opposite cusps pi apart;
     *   Whole Sign  cusp 1 = start of the sign holding the Ascendant, then every 30 deg. Signs
     *             start at signOriginRad: use 0 for the tropical zodiac or the ayanamsa for a
     *             sidereal one.
     * All systems require a finite signOriginRad in [-pi, 2pi], even those that ignore it.
     * Returns 5 for an invalid time, location, system or origin, or if either output is null.
     * *systemUsed reports the system used. At |latRad| >= pi/2 - true obliquity, Placidus is
     * undefined. A valid Placidus request there returns 0 with Porphyry cusps and *systemUsed = 1. */
    MDC_API int mdcHouseCusps(double t, double lonRad, double latRad, int system, double signOriginRad,
                              double* cusps, int* systemUsed);
    /* The house, 1..12, that contains an ecliptic longitude, for twelve given cusps with house 1
     * first. All angles are in one frame and in [-pi, 2pi]. A longitude exactly on a cusp is in
     * the house that begins there. Returns 5 for a null pointer, an invalid angle, or cusps that do
     * not go once round the circle in strictly increasing order, such as two equal polar cusps. */
    MDC_API int mdcHouseOfLongitude(double lonRad, const double* cusps, int* house);

    /* The Lot of Fortune (Pars Fortunae), tropical longitude in [0, 2pi): by day the Ascendant plus
     * the Moon minus the Sun, by night the Ascendant plus the Sun minus the Moon. The longitudes
     * are those of mdcChartAngles, mdcMoonEcliptic and mdcSunEcliptic. *isDay is 1 when the
     * altitude of the Sun's centre in mdcSunHorizontal is 0 or more, and 0 otherwise.
     * Returns 5 for an invalid time or location, or a null output. */
    MDC_API int mdcParsFortunae(double t, double lonRad, double latRad, double* longitudeRad, int* isDay);

    /* The zodiacs and ayanamsas that the calls below accept. The sidereal zodiac takes one of the
     * ayanamsa models. The tropical and astronomical zodiacs require model 0. */
    enum MdcZodiacSystem
    {
        MDC_ZODIAC_TROPICAL = 0,
        MDC_ZODIAC_SIDEREAL = 1,
        MDC_ZODIAC_ASTRONOMICAL = 2
    };
    enum MdcAyanamsaModel
    {
        MDC_AYANAMSA_LAHIRI = 0,
        MDC_AYANAMSA_FAGAN_BRADLEY = 1,
        MDC_AYANAMSA_KRISHNAMURTI = 2,
        MDC_AYANAMSA_RAMAN = 3
    };

    /* Ayanamsa in radians: the angle to subtract from a true longitude of date to get a sidereal
     * longitude. It is signed and can be negative. Each model is a mean value plus the nutation
     * in longitude used for positions.
     *   0 Lahiri          23 deg 51' 25.53" at J2000.0 plus the IAU 2006 general precession, as
     *                     the Indian Astronomical Ephemeris defines it
     *   1 Fagan-Bradley   24 deg 2' 31.36" at B1950.0 plus the same precession
     *   2 Krishnamurti    his yearly table for 1840-2001, read at January 1, 00:00 TT and
     *                     interpolated. Earlier the same precession, later 50.2388475" a year
     *   3 Raman           his yearly table for 1880-2000, read the same way. Outside it 50 1/3" a year
     * Other models return 5. */
    MDC_API int mdcAyanamsa(double t, int model, double* rad);

    /* Ecliptic longitude of the Moon's ascending node and its rate in radians per day.
     * Longitude is in [0, 2pi) from the true equinox of date. A negative rate means backward motion.
     *   kind 0  Mean node from IERS Conventions 2010 eq. 5.43 (Simon et al. 1994), plus
     *           the position nutation in longitude.
     *   kind 1  True (osculating) node where the Moon's instantaneous orbital plane crosses the
     *           ecliptic. The estimate uses central differences of the Moon's apparent geocentric
     *           position at t and one hour either side of t to find velocity and acceleration.
     * Returns 5 for any other kind. */
    MDC_API int mdcMoonNode(double t, int kind, double* lonRad, double* rateRadPerDay);

    /* Lunar apogee longitude (Lilith) from the true equinox of date, [0, 2pi), and
     * signed rate in radians per TT day (centred at +/-0.01 day). Kind 0 uses the
     * mean longitude of perigee of Simon et al. (1994), section 3.4(b.3), plus pi.
     * Its node is that of mdcMoonNode kind 0. Kind 1 estimates the osculating
     * geocentric element sum Omega + omega + pi. Both add position nutation.
     * The full time range applies. Invalid time, kind or null pointer returns 5. */
    MDC_API int mdcMoonApogee(double t, int kind, double* lonRad, double* rateRadPerDay);

    /* The direction in the sky of the same apogee, seen from the Earth's centre: longitude in
     * [0, 2pi) and latitude in [-pi/2, pi/2] on the true ecliptic and equinox of date, and the
     * rate of that longitude in radians per TT day (centred at +/-0.01 day). Kinds as above.
     * If the orbit has no defined plane or apogee at t, the call succeeds with NaN. The rate
     * alone can be NaN if that happens 0.01 day to either side.
     * Returns 5 for an invalid time or kind, or a null output. */
    MDC_API int mdcMoonApogeeEcliptic(double t, int kind, double* lonRad, double* latRad,
                                      double* rateRadPerDay);

    /* Next instant strictly after `from` when the Sun's apparent longitude (mdcSunEcliptic)
     * reaches targetLonRad modulo 2pi. Multiples of 30 deg mark sign changes and multiples
     * of 90 deg mark equinoxes and solstices. If the forward gap to the target is in
     * [0, 1e-12] rad, the search uses a full turn.
     * Returns 5 if `from` is invalid, `when` is null or targetLonRad is non-finite or
     * outside [-pi, 2pi].
     * If the search cannot bracket the crossing, it returns 0 with *when = NaN. */
    MDC_API int mdcNextSunLongitude(double from, double targetLonRad, double* when);
    /* The last such crossing strictly before `before`. If the Sun is at the target or at most
     * 1e-12 rad past it, the crossing one year earlier. Resume at `when - 60`. `when` is NaN if
     * the crossing lies before the supported times or cannot be bracketed.
     * Returns 5 for an invalid time or target, or a null output. */
    MDC_API int mdcMostRecentSunLongitude(double before, double targetLonRad, double* when);
    /* Next instant strictly after `from` when the Sun's or Moon's apparent longitude minus
     * the moving ayanamsa (mdcAyanamsa) reaches siderealLonRad modulo 2pi.
     * Both searches count a forward gap in [0, 1e-12] rad as a full turn.
     * Both require a model in 0..3, a finite siderealLonRad in [-pi, 2pi], a valid `from` and a
     * non-null `when`. Otherwise they return 5. If either search cannot bracket the crossing,
     * it returns 0 with *when = NaN. */
    MDC_API int mdcNextSunLongitudeSidereal(double from, int model, double siderealLonRad, double* when);
    MDC_API int mdcNextMoonLongitudeSidereal(double from, int model, double siderealLonRad, double* when);
    /* The last crossing of the same moving target strictly before `before`, for the Moon and for
     * the Sun. If the body is at the target or at most 1e-12 rad past it, the crossing one turn
     * earlier. Resume at `when - 60`. `when` is NaN if the crossing lies before the supported
     * times or cannot be bracketed.
     * Both return 5 for an invalid time, model or longitude, or a null output. */
    MDC_API int mdcMostRecentMoonLongitudeSidereal(double before, int model, double siderealLonRad, double* when);
    MDC_API int mdcMostRecentSunLongitudeSidereal(double before, int model, double siderealLonRad,
                                                  double* when);

    /* Eclipses: the first whose greatest eclipse lies strictly after `from`. kind: 1 penumbral (lunar),
     * 2 partial, 3 annular (solar), 4 total, 5 hybrid (solar). `peak` is greatest eclipse in engine
     * time, by NASA's definitions (Five Millennium Canons): lunar — the Moon's centre closest to the
     * axis of the Earth's shadow; solar — the Moon's shadow axis closest to the Earth's centre.
     * Solar occurrence and kind use the shadow cones against Earth's ellipsoid. Even when the axis
     * misses Earth, the eclipse can be total or annular near the limb. Grazing events are sensitive
     * to the adopted radii and positions. Peaks use this library's Sun and Moon and can differ from
     * the canons by several minutes in antiquity. If the search reaches its limit without finding
     * an eclipse, it returns 0 with *peak = NaN and *kind = -1. */
    MDC_API int mdcNextLunarEclipse(double from, double* peak, int* kind);
    MDC_API int mdcNextSolarEclipse(double from, double* peak, int* kind);

    typedef struct MdcLunarEclipse /* NOLINT(modernize-use-using) -- C ABI */
    {
        double gamma, penumbralMagnitude, umbralMagnitude;
        double p1, u1, u2, greatest, u3, u4, p4;
    } MdcLunarEclipse;

    /* Details of the lunar eclipse whose peak mdcNextLunarEclipse returned. Returns 5 for invalid
     * arguments or if there is no greatest eclipse within one hour of `peak`. Gamma is the signed axis
     * distance in Earth equatorial radii (north positive). Danjon magnitudes are fractions
     * of the lunar diameter at greatest eclipse. P1/P4, U1/U4 and U2/U3 bound penumbral,
     * partial and total phases in engine seconds. Absent contacts are NaN. */
    MDC_API int mdcLunarEclipseDetails(double peak, MdcLunarEclipse* out);

    typedef struct MdcLunarLocal /* NOLINT(modernize-use-using) -- C ABI */
    {
        double altitude[7]; /* NOLINT(modernize-avoid-c-arrays) -- C ABI */
        int visibleMask;
    } MdcLunarLocal;

    /* Airless topocentric centre altitude in radians at sea level, in P1, U1, U2, greatest,
     * U3, U4, P4 order. Bit k is set when above the mdcMoonRiseSet threshold at instant k.
     * Missing contacts have NaN altitude and a clear bit. Same peak and errors as
     * mdcLunarEclipseDetails, also 5 for an invalid location. */
    MDC_API int mdcLunarEclipseLocal(double peak, double lonRad, double latRad, MdcLunarLocal* out);

    typedef struct MdcSolarLocal /* NOLINT(modernize-use-using) -- C ABI */
    {
        double c1, c2, maximum, c3, c4;
        double magnitude, obscuration;
        double altitude[5], azimuth[5]; /* NOLINT(modernize-avoid-c-arrays) -- C ABI */
        int visibleMask;
    } MdcSolarLocal;

    /* Local solar contacts and maximum at sea level, in engine seconds.
     * Maximum is the closest approach of the two centres. At the very edge of a path that can fall
     * just outside the contacts: maximum is then the nearest of C2 and C3, or of C1 and C4 when
     * there is no C2 and C3.
     * Supply a supported mdcNextSolarEclipse peak. Invalid inputs, a null output or
     * no global peak within one hour return 5. At maximum, magnitude is in solar
     * diameters (can exceed 1), obscuration is the area fraction [0,1]. Airless
     * altitudes and azimuths (radians, east of north) and visibleMask bits 0..4
     * follow C1, C2, maximum, C3, C4. Bits use the mdcSunRiseSet threshold.
     * Missing times and angles are NaN, including C2/C3 for a partial eclipse.
     * A local miss returns 0 with all times and angles NaN and other fields zero.
     * A graze has finite C1 and C4. */
    MDC_API int mdcSolarEclipseLocal(double peak, double lonRad, double latRad, MdcSolarLocal* out);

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
    /* Aspects among `count` ecliptic longitudes. Separation is the shorter arc between two points.
     * A rule matches if |separation - angle| <= orb + 1e-12 rad. A later match replaces the
     * current one only if it reduces the absolute difference by more than 1e-12 rad.
     * With ruleCount = 0, a non-null `rules` pointer selects no rules. A null pointer selects
     * the defaults in this order (angle/orb in degrees) — 0 conjunction 0/10, 1 opposition 180/10,
     * 2 trine 120/8, 3 square 90/5, 4 sextile 60/6, 5 quintile 72/1.
     * Writes up to `capacity` aspects into `out` in pair index order. *found gives the total,
     * which may exceed capacity.
     *
     * Requires 0 <= count <= 65536 and nonnegative ruleCount and capacity. Always supply `found`.
     * Each buffer may be null only when its size is zero — count for lonRad, ruleCount for
     * rules and capacity for out.
     * Each longitude must be in [-pi, 2pi] and each rule's angle and orb in [0, pi].
     * Returns 5 for an invalid size, longitude or rule, or a null required pointer. */
    MDC_API int mdcAspects(const double* lonRad, int count, const MdcAspectRule* rules, int ruleCount,
                           MdcAspect* out, int capacity, int* found);

    /* Constellations: the IAU boundaries (Delporte 1930, adopted 1928), drawn along lines of constant
     * right ascension and declination of the equinox B1875.0, found by Roman's (1987) method: the
     * direction is precessed to B1875.0 (IAU 2006 precession) and looked up in the boundaries. Inputs
     * are true ecliptic longitude and latitude of date, the frame of mdcSunEcliptic and mdcMoonEcliptic;
     * position nutation is removed before precession. Boundary longitudes depend on the date.
     * docs/api.md lists the indices.
     *
     * The constellation (0..87, the IAU abbreviations in case-insensitive alphabetical order: 0 And,
     * 1 Ant, ... 87 Vul) containing the direction lonRad ([-pi, 2pi]), latRad ([-pi/2, pi/2]). */
    MDC_API int mdcConstellation(double t, double lonRad, double latRad, int* index);
    /* The 13-sign zodiac by constellation: the constellation containing the ecliptic point at longitude
     * lonRad, latitude ignored by definition. *sign: 0 Aries, 1 Taurus, 2 Gemini, 3 Cancer, 4 Leo,
     * 5 Virgo, 6 Libra, 7 Scorpius, 8 Ophiuchus, 9 Sagittarius, 10 Capricornus, 11 Aquarius, 12 Pisces
     * within the supported domain. *offsetRad: how far past the sign's start, radians, [0, 2pi).
     * Signs have unequal widths. A longitude returned by
     * mdcZodiacConstellationStarts begins its sign at offset zero. */
    MDC_API int mdcZodiacConstellation(double t, double lonRad, int* sign, double* offsetRad);
    /* The 13 signs' starts at t: starts[k] is the true ecliptic longitude of date, radians in [0, 2pi),
     * where the ecliptic enters sign k (numbered as mdcZodiacConstellation). In zodiac order, so
     * ascending except for one wrap through 0. */
    MDC_API int mdcZodiacConstellationStarts(double t, double* starts);

    /* The sign that contains an apparent geocentric longitude of date, in [-pi, 2pi]. Tropical and
     * sidereal signs are numbered 0 Aries to 11 Pisces, astronomical ones as in
     * mdcZodiacConstellation. *offsetRad is how far the longitude is past the start of the sign
     * and *widthRad the width of the sign, 0 <= offset < width. The start of a sign belongs to
     * it. Latitude plays no part.
     * Returns 5 for an invalid time, longitude or combination of system and model, or a null
     * output. */
    MDC_API int mdcZodiacPosition(double t, double lonRad, int system, int model, int* sign,
                                  double* offsetRad, double* widthRad);
    /* The sign the Moon or the Sun is in at time t, and the whole stay in it: entry <= t < exit.
     * Same systems, models and numbering as mdcZodiacPosition. Pass the exact exit as t to get
     * the next stay. A side outside the supported times is NaN.
     * Do not pass the `when` of a crossing search to get the sign entered: it can fall just before
     * the entry found here, and then the answer is the old sign, about every second time in the
     * tropical zodiac. Pass `when + 60`, or continue from the exit of the previous stay.
     * Both return 5 for an invalid time or combination of system and model, a null output, or if
     * a boundary within the supported times cannot be found. */
    MDC_API int mdcMoonSignBounds(double t, int system, int model, int* sign, double* entry, double* exit);
    MDC_API int mdcSunSignBounds(double t, int system, int model, int* sign, double* entry, double* exit);
    /* Next instant strictly after `from` when the Sun or Moon enters a new sign of the 13-sign
     * zodiac by constellation. *signEntered uses the numbering of mdcZodiacConstellation.
     * The search finds when the body's apparent ecliptic longitude reaches the moving sign boundary.
     * A boundary at most 1e-12 rad ahead counts as reached, so the search skips to the next one.
     * If the search cannot bracket the crossing, it returns 0 with *when = NaN. Check that
     * *when is finite before using *signEntered. */
    MDC_API int mdcNextSunZodiacConstellation(double from, double* when, int* signEntered);
    MDC_API int mdcNextMoonZodiacConstellation(double from, double* when, int* signEntered);
    /* The last time strictly before `before` when the Moon or the Sun entered a sign of that zodiac.
     * *signEntered is the sign it entered then, as time runs forward. A boundary at most 1e-12 rad
     * behind counts as reached, so the search goes to the one before. Resume at `when - 60`.
     * If the entry lies before the supported times or cannot be bracketed, the call succeeds with
     * NaN and -1. Both return 5 for an invalid time or a null output. */
    MDC_API int mdcMostRecentMoonZodiacConstellation(double before, double* when, int* signEntered);
    MDC_API int mdcMostRecentSunZodiacConstellation(double before, double* when, int* signEntered);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* MDC_MDC_ASTRO_H */
