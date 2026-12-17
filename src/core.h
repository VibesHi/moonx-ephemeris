#pragma once
#ifndef MDC_CORE_H
#define MDC_CORE_H

// INTERNAL — no API-stability promise; embedders must use the public surfaces (mdc.h, or the
// deprecated mcapi.h). The stateless computation core (refactor decision A3, design
// _analysis/05-v2-api-design.md).
// Every function is a pure function of its arguments: no state, no caching, thread-safe.
// Internal units here mirror the engine's native ones: radians, engine-seconds (consumer J2000
// epoch), Moon distance as a fraction of the mean distance, Sun distance in AU. The public v2
// surface (mdc.h/mdc.cpp) converts distances to kilometers and validates inputs.
//
// The quirk-free algorithms are mechanical extractions of the v1 expressions (same math, same
// evaluation order); v1 (mcobject.cpp) keeps its own pinned layer untouched until its removal.

namespace mdc::core
{

// positions (geocentric, equinox of date)
void MoonEclipticAt(double tSec, double& lonRad, double& latRad, double& distRatio);
void MoonEquatorialAt(double tSec, double& raRad, double& decRad, double& distRatio);
void SunEclipticAt(double tSec, double& lonRad, double& distAu);
[[nodiscard]] double MoonSemidiameterAt(double tSec);   // apparent geocentric, radians
[[nodiscard]] double SunSemidiameterAt(double tSec);

// phase scalars
[[nodiscard]] double ElongationAt(double tSec);
[[nodiscard]] double ElongationPreciseAt(double tSec);
void PhaseInfoAt(double tSec, double& phaseFraction, double& illuminatedFraction);
[[nodiscard]] int PhaseOctantAt(double tSec);   // 0..7, the 45-degree-sector convention
[[nodiscard]] double MoonAgeAt(double tSec);   // days since the preceding new moon (a search)
[[nodiscard]] double EarthshineAt(double tSec);   // illuminated fraction of Earth seen from the Moon

// sidereal
[[nodiscard]] double GmstAt(double tSec);
[[nodiscard]] double LmstAt(double tSec, double lonRad);   // lonRad east-positive

// Airless pointing from WGS84 at zero height, geodetic latitude north-positive.
void MoonHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad);
void SunHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad);
// Zenith-referenced angle from the geocentric directions.
[[nodiscard]] double MoonBrightLimbAngleAt(double tSec, double lonRad, double latRad);

// First rise and first set in [windowStart, windowStart + 86400), clipped to supported times.
void MoonRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set);
void SunRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set);
[[nodiscard]] double MoonNextRise(double fromSec, double lonRad, double latRad);   // NaN if none within 30 h
[[nodiscard]] double MostRecentNewMoon(double tSec);
void NextPhaseAfter(double fromSec, double& when, int& kind);
void NextOctantAfter(double fromSec, double& when, int& octant);
[[nodiscard]] double NextZodiacIngress(double fromSec, double& boundaryRad);
[[nodiscard]] double NextMoonLongitudeAfter(double fromSec, double targetLonRad);
[[nodiscard]] int LunarDayNumber(double tSec, double lonRad, double latRad);
[[nodiscard]] double NextLunarDayStart(double fromSec, double lonRad, double latRad);

} // namespace mdc::core

#endif
