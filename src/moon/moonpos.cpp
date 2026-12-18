#include "moonpos.h"
#include "../math/deltat.h"
#include "../math/utils.h"
#include "lunar_series.h"

namespace mdc
{

// Geocentric ecliptic longitude and latitude of the Moon (true ecliptic and equinox of date) and
// its distance as a fraction of the mean distance 384 400 km.
//
// Provenance: the Nautical Almanac Office's Improved Lunar Ephemeris (E. W. Brown's lunar theory)
// in the compact form published by Montenbruck & Pfleger, implemented in moon/lunar_series.cpp;
// plus a DE441 residual fit for apparent direction and geometric range.
void MoonPos(double time, double& lambda, double& beta, double& distance)
{
    const double ut = (time * kJulianCenturySeconds - kEngineEpochToUtSeconds) / 86400.0;
    const MoonEcliptic moon = EclipticGeoMoon(TerrestrialTimeDays(ut));

    // Keep the half-open interval for zodiac boundary arithmetic.
    lambda = norm(moon.lonDeg * Deg(), 360 * Deg());
    beta = moon.latDeg * Deg();
    // Convert au to units of the Moon's mean distance (384 400 km) using the same
    // au scale (kKmPerAu) as the lunar series.
    distance = moon.distAu * (kKmPerAu / 384400.0);
}
} // namespace mdc
