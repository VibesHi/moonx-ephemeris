#include "sunpos.h"
#include "../math/deltat.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "solar_series.h"

namespace mdc
{

// Apparent geocentric ecliptic longitude of the Sun (true equinox of date) and its distance in AU.
//
// Direct apparent fit with reception-time nutation. Engine centuries to TT days.
void SunPos(double time, double& longitude, double& distance)
{
    const double ut = (time * kJulianCenturySeconds - kEngineEpochToUtSeconds) / 86400.0;
    const double tt = TerrestrialTimeDays(ut);
    double dp, de;
    PositionNutation(tt, dp, de);
    const auto s = SunBeforeNutation(tt);
    longitude = norm(s.lonRad + dp * kArcsecToRad, 360 * Deg());
    distance = s.radiusAu;
}
} // namespace mdc
