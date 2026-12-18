// Compute the Moon's and Sun's topocentric altitude and azimuth at a sea-level site for
// comparison with JPL Horizons Q4 (airless apparent azimuth and elevation) at the same
// Terrestrial Time (TT).
//
// Usage:  horizons_topo_eval <lonDeg> <latDeg>   < list of JD(TT), one per line
//
// For Horizons TIME_TYPE='TT', invert the time conversion in HorizonFrame (src/core.cpp).
// Solve TerrestrialTimeDays(ut) = tt by fixed-point iteration, then convert UT to engine
// seconds with t = ut*86400 + 64. Even at the same TT, different ΔT models can give
// different UT1 values for Earth's rotation.
//
// The apparent geocentric directions of both bodies include light time. The library subtracts
// the sea-level WGS84 station vector from each body's geocentric position, so both altitude
// and azimuth include parallax. Geodetic latitude sets the local vertical. Neither side applies
// atmospheric refraction.
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "src/math/deltat.h"
#include "src/math/utils.h"
#include "src/mdc.h"

namespace
{
constexpr double kJ2000 = 2451545.0;
constexpr double kPi = 3.14159265358979323846;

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

int main(int argc, char** argv)
{
    if (argc < 3) return 2;
    const double lon = std::atof(argv[1]) * kPi / 180.0;
    const double lat = std::atof(argv[2]) * kPi / 180.0;

    std::printf("jd_tt,moon_alt_deg,moon_az_deg,sun_alt_deg,sun_az_deg\n");
    double jdTt;
    while (std::scanf("%lf", &jdTt) == 1)
    {
        const double t = UtFromTt(jdTt - kJ2000) * 86400.0 + mdc::kEngineEpochToUtSeconds;
        double mAlt = 0, mAz = 0, sAlt = 0, sAz = 0;
        if (mdcMoonHorizontal(t, lon, lat, &mAlt, &mAz) != 0) continue;
        if (mdcSunHorizontal(t, lon, lat, &sAlt, &sAz) != 0) continue;
        std::printf("%.9f,%.9f,%.9f,%.9f,%.9f\n", jdTt, mAlt * 180.0 / kPi, mAz * 180.0 / kPi,
                    sAlt * 180.0 / kPi, sAz * 180.0 / kPi);
    }
    return 0;
}
