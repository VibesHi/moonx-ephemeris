// Evaluate this library's Moon illuminated fraction (mdcPhaseInfo) and apparent equatorial position
// (mdcMoonEquatorial) at pinned Terrestrial Time, for comparison against JPL Horizons
// QUANTITIES='2,10' (apparent RA/Dec and Illu%). Added 2026-12-03, so that these two outputs are
// measured against JPL rather than only against astronomy-engine.
//
// Usage:  horizons_illum_eq_eval   < list of JD(TT), one per line
//
// TIME. As horizons_topo_eval.cpp: TT -> UT by fixed-point iteration on TerrestrialTimeDays, then
// t = ut*86400 + 64, so both sides are evaluated at the same Terrestrial Time and no ΔT enters the
// residual.
//
// WHAT THE RESIDUAL CONTAINS. For RA/Dec: the mean-obliquity frame pairing (accuracy.md §5.2), the
// Moon's omitted light-time (G11) and the series error. For illumination: the phase-angle formula
// and the position error of both bodies.
#include <cmath>
#include <cstdio>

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

int main()
{
    std::printf("jd_tt,illum,ra_deg,dec_deg,dist_km\n");
    double jdTt;
    while (std::scanf("%lf", &jdTt) == 1)
    {
        const double t = UtFromTt(jdTt - kJ2000) * 86400.0 + mdc::kEngineEpochToUtSeconds;
        double phase = 0, illum = 0, ra = 0, dec = 0, dist = 0;
        if (mdcPhaseInfo(t, &phase, &illum) != 0 || mdcMoonEquatorial(t, &ra, &dec, &dist) != 0)
        {
            std::printf("%.9f,nan,nan,nan,nan\n", jdTt);
            continue;
        }
        std::printf("%.9f,%.12f,%.12f,%.12f,%.6f\n", jdTt, illum, ra * 180.0 / kPi,
                    dec * 180.0 / kPi, dist);
    }
    return 0;
}
