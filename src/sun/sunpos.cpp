#include "sunpos.h"
#include "../astronomy/astronomy.h"
#include "../math/utils.h"
#include <cmath>

namespace mdc
{

// Apparent geocentric ecliptic longitude of the Sun (true equinox of date) and its distance in AU.
//
// Provenance: astronomy-engine (VSOP87-derived, calibrated against JPL DE405) — see
// src/astronomy/README.md and docs/sun-position.md. It replaces the two-term MiniSun series this
// file used to carry, which was measured at +29.8" bias with no aberration term at all (defect D2
// / audit G9); Astronomy_SunPosition corrects for light travel time, precession and nutation.
//
// `time` is Julian centuries of engine time. The vendored engine takes days since 2000-01-01
// 12:00 UT, so the bridge is ut = (t_seconds - 64) / 86400. Terrestrial Time — and therefore
// ΔT — is applied inside the engine (Espenak/Meeus); do NOT pre-apply it here (measured: doing so
// costs 7 percentage points of minute-exact phase agreement).
void SunPos(double time, double& longitude, double& distance)
{
    const double ut = (time * (86400.0 * 36525.0) - kEngineEpochToUtSeconds) / 86400.0;
    const astro_time_t t = Astronomy_TimeFromDays(ut);
    const astro_ecliptic_t sun = Astronomy_SunPosition(t);

    if (sun.status != ASTRO_SUCCESS)
    {
        // The library never throws, aborts or allocates: an unusable result is NaN, and the public
        // surfaces validate their inputs so callers cannot reach this with a sane time.
        longitude = std::nan("");
        distance = std::nan("");
        return;
    }

    longitude = norm(sun.elon * Deg(), 360 * Deg());
    distance = std::sqrt(sun.vec.x * sun.vec.x + sun.vec.y * sun.vec.y + sun.vec.z * sun.vec.z);
}
} // namespace mdc
