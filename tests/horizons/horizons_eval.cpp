// Evaluate this library's ephemeris at pinned Terrestrial Time, for comparison against JPL
// Horizons (audit G40 / acceptance criterion 2 of _analysis/02-fix-plan.md).
//
// Reads JD(TT) values on stdin, one per line; writes CSV on stdout.
//
// TIME SCALE. Horizons is queried with TIME_TYPE='TT', so both sides are evaluated at the SAME
// Terrestrial Time and no ΔT model enters the comparison. That is deliberate: it isolates the
// ephemeris series from the ΔT convention (audit G57), which is measured separately.
//
// WHAT IS COMPARED.
//   Moon: EclipticGeoMoon(tt) — ECT, and by design carries NO light-time/aberration (audit G11).
//         Horizons ObsEcLon/ObsEcLat is apparent, so the residual contains the light-time term.
//   Sun:  ApparentSunEcliptic(ut) — the full apparent chain including the ~499 s retardation.
//         It takes UT, so `ut` is solved from the target `tt` by fixed-point iteration below;
//         dΔT/dut is ~1e-8, so this converges in a couple of steps.
#include <cmath>
#include <cstdio>

#include "src/math/deltat.h"
#include "src/moon/lunar_series.h"
#include "src/sun/solar_series.h"

namespace
{
// JD of J2000.0; the series take days from this epoch.
constexpr double kJ2000 = 2451545.0;

// Invert tt = ut + ΔT(ut)/86400 for ut. ΔT varies by ~1 s/yr at most, so the map is essentially
// the identity plus a slowly varying offset and the naive fixed point converges immediately.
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

// Speed of light in au/day (the value solar_series.cpp uses for the Sun's retardation).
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

        // G11 candidate: the same position retarded by one light time. The Moon's distance changes
        // by ~1 m over the 1.28 s of travel, so a single iteration converges far below the
        // arcsecond scale this comparison works at.
        const mdc::MoonEcliptic mlt = mdc::EclipticGeoMoon(tt - m.distAu / kCAuPerDay);

        std::printf("%.9f,%.10f,%.10f,%.14f,%.10f,%.10f,%.14f,%.10f,%.10f,%.14f\n", jdTt, m.lonDeg,
                    m.latDeg, m.distAu, s.lonDeg, s.latDeg, s.distAu, mlt.lonDeg, mlt.latDeg,
                    mlt.distAu);
    }
    return 0;
}
