#include "transform.h"
#include "utils.h"
#include <cmath>

namespace mdc
{

// asin's domain is [-1, 1]. e2q's argument is a sum of products of sines and cosines: each term is
// within range, but the sum can exceed 1 by an ulp when the true declination is within an ulp of
// ±90°. Some libms return NaN for asin(1 + ulp), others a finite value; clamping gives ±π/2 on all.
static double SafeAsin(double x)
{
    if (x <= -1.0) return -3.14159265358979323846 / 2;
    if (x >= 1.0) return 3.14159265358979323846 / 2;
    return asin(x);
}

static double GetUTC(double time)
{
    const double days = time * 36525;
    const double partOfDay = days - floor(days);
    return partOfDay * 86400;
}

double GlobalStellarTime(double time)
{
    // Sidereal time is a function of UT, not of the engine's TT-flavoured scale. The engine's
    // origin sits kEngineEpochToUtSeconds (64 s) before 2000-01-01T12:00 UT, and feeding the
    // unshifted value into the IAU-1982 polynomial produced a constant +64.18 s sidereal bias —
    // 64 s of UT times the 1.0027379 sidereal/solar ratio — i.e. +0.267° of hour angle on every
    // horizontal position and rise/set scan (defect D5, audit G1).
    // Verified after the shift: GMST(2000-01-01 12:00:00 UTC) = 67310.548 s = 18:41:50.548,
    // matching the published value exactly.
    time -= kEngineEpochToUtSeconds / (86400.0 * 36525.0);
    const double t = time * 36525;
    const double T = time;
    const double T0 = floor(t) / 36525;
    const double utc = GetUTC(time);
    const double A = 86400.0 / 2 + 24110.54841 + 8640184.812866 * T0 + 1.0027379093 * utc + 0.093104 * T * T -
                     6.2e-6 * T * T * T;
    return norm(A, 86400);
}

double LocalStellarTime(double time, double longitudeRad)
{
    return GlobalStellarTime(time) + longitudeRad / (360 * Deg()) * 86400;
}

void e2q(double lambda, double beta, double epsilon, double& ra, double& dec)
{
    const double sinDelta = cos(epsilon) * sin(beta) + sin(epsilon) * cos(beta) * sin(lambda);
    const double cosDeltaCosAlpha = cos(beta) * cos(lambda);
    const double cosDeltaSinAlpha = -sin(beta) * sin(epsilon) + cos(beta) * cos(epsilon) * sin(lambda);

    dec = SafeAsin(sinDelta);
    ra = norm(atan2(cosDeltaSinAlpha, cosDeltaCosAlpha), 360 * Deg());
}
} // namespace mdc
