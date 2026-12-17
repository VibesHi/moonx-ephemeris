#include "solar_series.h"
#include "../math/deltat.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include <cmath>
#include <cstdint>

namespace mdc
{

namespace
{

// π to more digits than a double carries, so kTwoPi rounds to the intended value.
constexpr double kPi = 3.14159265358979323846;
// One full turn in radians.
constexpr double kTwoPi = 2.0 * kPi;

// Days in a Julian millennium: the fit's time argument is millennia from J2000.
constexpr double kDaysPerMillennium = 365250.0;

} // namespace

SolarSeries SunBeforeNutation(double tt)
{
    const double t = tt / kDaysPerMillennium, x = (t + 1.5) / 2.501;
    double L = 0, B = 0, R = 0;
#include "solar_fit.inc"
    const double turns = (4.895 + 6283.32 * t + L * kArcsecToRad) / kTwoPi;
    return {kTwoPi * (turns - std::floor(turns)), B * kArcsecToRad, 1 + R * kArcsecToRad};
}

SolarEcliptic ApparentSunEcliptic(double ut)
{
    const double tt = TerrestrialTimeDays(ut);
    double dp, de;
    PositionNutation(tt, dp, de);
    auto sun = SunBeforeNutation(tt);
    double lon = sun.lonRad + dp * kArcsecToRad;
    if (lon < 0) lon += kTwoPi;
    if (lon >= kTwoPi) lon -= kTwoPi;
    const double r = sun.radiusAu, h = r * std::cos(sun.latRad);
    return {lon * kRadToDeg, sun.latRad * kRadToDeg, r,
            {h * std::cos(lon), h * std::sin(lon), r * std::sin(sun.latRad)}};
}

} // namespace mdc
