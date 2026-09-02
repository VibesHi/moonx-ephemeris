#include "moonpos.h"
#include "../astronomy/astronomy.h"
#include "../math/utils.h"
#include <cmath>

namespace mdc
{

// Geocentric ecliptic longitude and latitude of the Moon (true ecliptic and equinox of date) and
// its distance as a fraction of the mean distance 384 400 km — the engine's native Moon unit.
//
// Provenance: astronomy-engine's implementation of the Nautical Almanac Office's Improved Lunar
// Ephemeris (E. W. Brown's theory), adapted from Montenbruck & Pfleger — i.e. the UNABRIDGED form
// of the very series this file used to carry truncated to its 14 largest longitude terms
// (defect D1 / audit G6: mean -15", RMS 74", extremes ±270" against JPL DE441). The truncation
// also carried a transcription error in the Sun's mean-anomaly epoch (audit G51), which dies here
// with the series itself. See src/astronomy/README.md and docs/moon-position.md.
//
// Time bridge as in sunpos.cpp: ut = (t_seconds - 64) / 86400.
void MoonPos(double time, double& lambda, double& beta, double& distance)
{
    const double ut = (time * (86400.0 * 36525.0) - kEngineEpochToUtSeconds) / 86400.0;
    const astro_time_t t = Astronomy_TimeFromDays(ut);
    const astro_spherical_t moon = Astronomy_EclipticGeoMoon(t);

    if (moon.status != ASTRO_SUCCESS)
    {
        lambda = std::nan("");
        beta = std::nan("");
        distance = std::nan("");
        return;
    }

    // The engine reports longitude in [0, 360] INCLUSIVE; norm() keeps the documented [0, 2pi)
    // half-open range, on which the zodiac boundary arithmetic depends.
    lambda = norm(moon.lon * Deg(), 360 * Deg());
    beta = moon.lat * Deg();
    // AU -> mean-distance ratio. KM_PER_AU is astronomy-engine's own constant: the Moon's distance
    // is *defined* in terms of it upstream, so this round-trips exactly. (mdc.cpp's IAU-2012
    // kAstronomicalUnitKm differs by 9 m and is used only for the Sun's public distance.)
    distance = moon.dist * (KM_PER_AU / 384400.0);
}
} // namespace mdc
