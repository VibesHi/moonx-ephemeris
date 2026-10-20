// ASTRO module public surface: validation + unit conversion over mdc::astro (design: _analysis/16).
#include "../mdc_astro.h"
#include <array>
#include <cmath>
#include <cstddef>
#include "../api_common.h"
#include "../math/deltat.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "chart.h"
#include "nutation2000b.h"
#include "sidereal.h"

namespace
{

using mdc::api::Bad;
using mdc::api::kPi;
using mdc::api::Ok;
using mdc::api::ValidLocation;
using mdc::api::ValidTime;

constexpr double kArcsecToRad = 4.848136811095359935899141e-6;

// The engine-time bridge every module uses: UT days from J2000.0 noon (kEngineEpochToUtSeconds,
// math/utils.h; docs/conventions.md section 3), and TT through the library's own Delta-T model.
double UtDays(double t)
{
    return (t - mdc::kEngineEpochToUtSeconds) / 86400.0;
}

double WrapRad(double rad) // [0, 2pi)
{
    double r = std::fmod(rad, 2 * kPi);
    if (r < 0) r += 2 * kPi;
    return r >= 2 * kPi ? 0.0 : r;
}

bool ValidLongitude(double rad)
{
    return std::isfinite(rad) && rad >= -kPi && rad <= 2 * kPi;
}

// The chart frame at t for east longitude lonRad: RAMC (local apparent sidereal time, radians) and
// the true obliquity — both from ONE nutation evaluation, and bit-identical to what mdcLast and
// mdcNutation compute.
struct ChartFrame
{
    double ramc;
    double eps;
};

ChartFrame FrameAt(double t, double lonRad)
{
    const double ut = UtDays(t);
    const double tt = mdc::TerrestrialTimeDays(ut);
    double dpsi, deps;
    mdc::astro::Nutation2000BFull(tt, dpsi, deps);
    ChartFrame f{};
    f.ramc = WrapRad(mdc::astro::Gast2006(ut, tt, dpsi, deps) + lonRad);
    f.eps = mdc::MeanObliquityDeg(tt) * (kPi / 180.0) + deps * kArcsecToRad;
    return f;
}

double RadToSeconds(double rad)
{
    double s = std::fmod(rad / (2 * kPi) * 86400.0, 86400.0);
    if (s < 0) s += 86400.0;
    return s >= 86400.0 ? 0.0 : s;
}

} // namespace

extern "C"
{

    int mdcNutation(double t, double* dpsiRad, double* depsRad, double* meanOblRad, double* trueOblRad)
    {
        if (!ValidTime(t) || !dpsiRad || !depsRad || !meanOblRad || !trueOblRad) return Bad();
        const double tt = mdc::TerrestrialTimeDays(UtDays(t));
        double dpsi, deps;
        mdc::astro::Nutation2000BFull(tt, dpsi, deps);
        *dpsiRad = dpsi * kArcsecToRad;
        *depsRad = deps * kArcsecToRad;
        *meanOblRad = mdc::MeanObliquityDeg(tt) * (kPi / 180.0);
        *trueOblRad = *meanOblRad + *depsRad;
        return Ok();
    }

    int mdcGast(double t, double* seconds)
    {
        if (!ValidTime(t) || !seconds) return Bad();
        const double ut = UtDays(t);
        *seconds = RadToSeconds(mdc::astro::Gast2006(ut, mdc::TerrestrialTimeDays(ut)));
        return Ok();
    }

    int mdcLast(double t, double lonRad, double* seconds)
    {
        if (!ValidTime(t) || !ValidLongitude(lonRad) || !seconds) return Bad();
        const double ut = UtDays(t);
        *seconds = RadToSeconds(mdc::astro::Gast2006(ut, mdc::TerrestrialTimeDays(ut)) + lonRad);
        return Ok();
    }

    int mdcChartAngles(double t, double lonRad, double latRad, double* ramcRad, double* ascRad, double* mcRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !ramcRad || !ascRad || !mcRad) return Bad();
        const ChartFrame f = FrameAt(t, lonRad);
        *ramcRad = f.ramc;
        *ascRad = mdc::astro::AscendantLongitude(f.ramc, f.eps, latRad);
        *mcRad = mdc::astro::MidheavenLongitude(f.ramc, f.eps);
        return Ok();
    }

    int mdcHouseCusps(double t, double lonRad, double latRad, int system, double signOriginRad, double* cusps,
                      int* systemUsed)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || system < 0 || system > 2 ||
            !ValidLongitude(signOriginRad) || !cusps || !systemUsed)
            return Bad();
        const ChartFrame f = FrameAt(t, lonRad);
        std::array<double, 12> c{};
        const mdc::astro::HouseSystem used = mdc::astro::HouseCusps(
            static_cast<mdc::astro::HouseSystem>(system), f.ramc, f.eps, latRad, signOriginRad, c);
        for (std::size_t i = 0; i < c.size(); ++i)
            cusps[i] = c[i];
        *systemUsed = static_cast<int>(used);
        return Ok();
    }

} // extern "C"
