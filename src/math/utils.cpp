#include "utils.h"
#include <cmath>

namespace mdc
{

double norm(double value, double range)
{
    // Contract: the result is in [0, range). Floating point can break that at a wrap boundary —
    // when `value` sits an ulp below an exact multiple of an INEXACT range (2*pi is the case that
    // matters here), value/range rounds up across the integer and the subtraction yields a tiny
    // NEGATIVE number (measured: norm(nextbelow(17*2pi), 2pi) = -1.4e-14). Downstream that turns a
    // longitude a hair before 0 deg Aries into "360 deg", which made the zodiac search skip the
    // imminent ingress and return the next one, ~2.3 days late (audit G54). Clamp both ends.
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

double HMS(double hours, double min, double sec)
{
    return DMS(hours * 15, min, sec);
}

double sec(double s)
{
    return s / 3600 * Deg();
}
} // namespace mdc
