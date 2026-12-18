// Evaluate geocentric Moon and Sun positions for comparison with JPL Horizons at the same
// Terrestrial Time (TT).
//
// Reads JD(TT) values on stdin, one per line; writes CSV on stdout.
//
// Querying Horizons with TIME_TYPE='TT' isolates the ephemeris comparison from differences
// in ΔT models. EclipticGeoMoon takes TT directly. For ApparentSunEcliptic, UtFromTt finds
// the UT that the library converts back to the requested TT.
//
// Both fits include light time and aberration. Longitude and latitude refer to the true
// ecliptic and equinox of date.
//   Moon: The first sample gives apparent direction and geometric range at reception.
//   Sun:  The solar fit gives apparent direction and retarded range.
#include <cmath>
#include <cstdio>

#include "src/math/deltat.h"
#include "src/moon/lunar_series.h"
#include "src/sun/solar_series.h"

namespace
{
// JD of J2000.0; the series take days from this epoch.
constexpr double kJ2000 = 2451545.0;

// Invert tt = ut + ΔT(ut)/86400 for ut. The annual change in ΔT is small compared with the
// number of seconds in a year, so the fixed-point iteration has a small slope.
double UtFromTt(double tt)
{
    double ut = tt;
    for (int i = 0; i < 80; ++i)
    {
        const double f = mdc::TerrestrialTimeDays(ut) - tt;
        if (std::fabs(f) < 1e-13) break;
        ut -= f;
    }
    return ut;
}
} // namespace

// Speed of light in au/day, for the moonlt columns below.
constexpr double kCAuPerDay = 173.1446326846693;

int main()
{
    std::printf("jd_tt,moon_lon_deg,moon_lat_deg,moon_dist_au,"
                "sun_lon_deg,sun_lat_deg,sun_dist_au,"
                "moonlt_lon_deg,moonlt_lat_deg,moonlt_dist_au\n");
    double jdTt;
    while (std::scanf("%lf", &jdTt) == 1)
    {
        const double tt = jdTt - kJ2000;
        const mdc::MoonEcliptic m = mdc::EclipticGeoMoon(tt);
        const mdc::SolarEcliptic s = mdc::ApparentSunEcliptic(UtFromTt(tt));

        // The moonlt columns sample the Moon one light time earlier. This extra shift uses
        // the geometric range from the first sample.
        const mdc::MoonEcliptic mlt = mdc::EclipticGeoMoon(tt - m.distAu / kCAuPerDay);

        std::printf("%.9f,%.10f,%.10f,%.14f,%.10f,%.10f,%.14f,%.10f,%.10f,%.14f\n", jdTt, m.lonDeg,
                    m.latDeg, m.distAu, s.lonDeg, s.latDeg, s.distAu, mlt.lonDeg, mlt.latDeg,
                    mlt.distAu);
    }
    return 0;
}
