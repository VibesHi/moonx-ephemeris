#include "transform.h"
#include "utils.h"
#include <cmath>

namespace mdc
{

// Near a celestial pole, rounding in e2q can push sinDelta just outside [-1, 1].
// Clamp it to asin's domain to return the limiting declination of ±π/2.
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
    // The engine epoch precedes 2000-01-01 12:00 UT1, the origin for the GMST polynomial.
    // Convert the offset to Julian centuries before subtracting it.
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
