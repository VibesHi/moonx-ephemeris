// Evaluate this library's TOPOCENTRIC alt/az at pinned Terrestrial Time, for comparison against
// JPL Horizons (audit G17/G18/G56 — the topocentric approximations, which until 2026-09-03 were
// bounded only against the retained oracle's internal chain and never against external truth).
//
// Usage:  horizons_topo_eval <lonDeg> <latDeg>   < list of JD(TT), one per line
//
// TIME. Horizons is queried with TIME_TYPE='TT'. Our public surface takes engine-seconds, so the
// bridge is inverted here exactly as the library applies it forward
// (moon/moonpos.cpp: ut = (t − kEngineEpochToUtSeconds)/86400, then TT via math/deltat.h):
//     tt -> ut  by fixed-point iteration on TerrestrialTimeDays
//     ut -> t   = ut*86400 + 64
// so both sides are evaluated at the SAME Terrestrial Time and no ΔT enters the residual.
//
// WHAT THE RESIDUAL CONTAINS. Horizons is asked for airless apparent alt/az, which matches this
// library's no-refraction contract (audit G19). What remains is ours: the altitude-only
// spherical-Earth parallax (G17 — 6378.0 km, geographic latitude used as geocentric, no observer
// height), the uncorrected azimuth (G18), the omitted solar parallax (G56), the Moon's omitted
// light-time (G11), and the series error itself.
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
