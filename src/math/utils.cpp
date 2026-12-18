#include "utils.h"
#include <cmath>

namespace mdc
{

double norm(double value, double range)
{
    // Keep the result in [0, range). Near a wrap boundary, `value / range` can round up to
    // an integer, leaving a slightly negative remainder. Clamp any remainder outside the
    // interval to zero.
    const double r = value - floor(value / range) * range;
    if (!(r > 0)) return 0.0;        // also maps -0.0 and the tiny-negative case to +0.0
    if (r >= range) return 0.0;
    return r;
}

double DMS(double deg, double min, double sec)
{
    const double sign = deg < 0 ? -1 : 1;
    deg += sign * min / 60;
    deg += sign * sec / 3600;
    return Deg() * deg;
}
} // namespace mdc
