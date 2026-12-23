#pragma once
#ifndef MDC_CORE_H
#define MDC_CORE_H

// Internal interface for Sun and Moon calculations. It may change without notice.
// Embedders should include mdc.h for the core and mdc_astro.h or mdc_planets.h
// for the corresponding optional modules.
//
// These functions keep no state or cache. Concurrent calls are safe with separate outputs.
// Angles are in radians. Instants are in engine seconds since 2000-01-01T11:58:56Z.
// Lunar distance is a fraction of the mean Earth–Moon distance. Solar distance is in AU.
// The public wrappers in mdc.cpp validate inputs and convert distances to kilometers.

namespace mdc::core
{

// positions (geocentric, equinox of date)
void MoonEclipticAt(double tSec, double& lonRad, double& latRad, double& distRatio);
void MoonEquatorialAt(double tSec, double& raRad, double& decRad, double& distRatio);
void SunEclipticAt(double tSec, double& lonRad, double& distAu);
void SunEquatorialAt(double tSec, double& raRad, double& decRad, double& distAu);
[[nodiscard]] double MoonSemidiameterAt(double tSec);   // apparent geocentric, radians
[[nodiscard]] double SunSemidiameterAt(double tSec);

// phase scalars
[[nodiscard]] double ElongationAt(double tSec);
[[nodiscard]] double ElongationPreciseAt(double tSec);
void PhaseInfoAt(double tSec, double& phaseFraction, double& illuminatedFraction);
[[nodiscard]] double MoonPhaseAngleAt(double tSec); // Horizons 43, radians
[[nodiscard]] int PhaseOctantAt(double tSec);   // 0..7, the 45-degree-sector convention
void PhaseUsnoAt(double tSec, int& phase, int& percent);   // USNO's day name 0..7 and lit percent
void TithiAt(double tSec, int& tithi, double& start, double& end);   // 1..30 and its 12-degree bounds
[[nodiscard]] double MoonAgeAt(double tSec);   // days since the preceding new moon (a search)
[[nodiscard]] double EarthshineAt(double tSec);   // illuminated fraction of Earth seen from the Moon

// sidereal
[[nodiscard]] double GmstAt(double tSec);
[[nodiscard]] double LmstAt(double tSec, double lonRad);   // lonRad east-positive

// Airless pointing from WGS84 at zero height, geodetic latitude north-positive.
void MoonHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad);
[[nodiscard]] double MoonParallacticAngleAt(double tSec, double lonRad, double latRad);
void SunMoonSubpoints(double tSec, double& sunLon, double& sunLat, double& moonLon, double& moonLat);
// Same upper-limb criterion as the rise/set search.
bool MoonAboveHorizon(double tSec, double lonRad, double latRad);
bool SunAboveHorizon(double tSec, double lonRad, double latRad);
// Apparent angle of the meridian used by the local sky functions, radians.
double LocalMeridian(double tSec, double lonRad);
void SunHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad);
// Zenith-referenced angle from the geocentric directions.
[[nodiscard]] double MoonBrightLimbAngleAt(double tSec, double lonRad, double latRad);

// First rise and first set in [windowStart, windowStart + 86400), clipped to supported times.
void MoonRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set);
void SunRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set);
void RiseSetInWindow(double start, double end, double lon, double lat, bool moon, double& rise, double& set);
void SunAltitudeCrossings(double start, double lon, double lat, double altitude, double& rising, double& setting);
void MoonTransit(double start, double lon, double& upper, double& lower);
// First passage in [first,last]. Kind -1 accepts either and receives the kind found.
[[nodiscard]] double MoonTransitBetween(double first, double last, double lon, int& kind);
[[nodiscard]] double MoonNextRise(double fromSec, double lonRad, double latRad);   // NaN if none within 30 h
[[nodiscard]] double MostRecentNewMoon(double tSec);
void NextPhaseAfter(double fromSec, double& when, int& kind);
void NextOctantAfter(double fromSec, double& when, int& octant);
// Name of the day [from, to), 0..7, from the main phases or from the sectors; -1 if none is found.
[[nodiscard]] int DayPhase(double from, double to, bool sectors);
// The first engine time with the same Terrestrial Time as tSec: earlier than tSec only where the
// Delta T model has just stepped back.
[[nodiscard]] double FirstTimeAt(double tSec);
// That first engine time for Terrestrial Time tt, days from J2000.
[[nodiscard]] double TimeOfTt(double tt);
[[nodiscard]] double NextMoonElongation(double fromSec, double targetRad);
[[nodiscard]] double PreviousMoonElongation(double before, double targetRad);   // NaN before the domain
// The first perigee (kind 0) or apogee (1) after tSec, or the last before it for direction -1. The
// time can lie outside the domain.
void MoonApsis(double tSec, int direction, double& when, int& kind);
[[nodiscard]] double NextZodiacIngress(double fromSec, double& boundaryRad);
[[nodiscard]] double NextMoonLongitudeAfter(double fromSec, double targetLonRad);
[[nodiscard]] double PreviousMoonLongitude(double before, double targetLonRad);
void LunarDayBounds(double t, double lon, double lat, int& number, double& start, double& end);
[[nodiscard]] bool LunarDayInterval(double t, double lon, double lat, int& number, double& start,
                                    double& end);
[[nodiscard]] int LunarDayNumber(double tSec, double lonRad, double latRad);
[[nodiscard]] double NextLunarDayStart(double fromSec, double lonRad, double latRad);

} // namespace mdc::core

#endif
