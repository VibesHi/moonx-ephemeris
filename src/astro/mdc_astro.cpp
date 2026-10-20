// ASTRO module public surface: validation + unit conversion over mdc::astro (design: _analysis/16).
#include "../mdc_astro.h"
#include <cmath>
#include "../api_common.h"
#include "../math/deltat.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "nutation2000b.h"
#include "sidereal.h"

namespace
{

using mdc::api::Bad;
using mdc::api::kPi;
using mdc::api::Ok;
using mdc::api::ValidTime;

constexpr double kArcsecToRad = 4.848136811095359935899141e-6;

// The engine-time bridge every module uses: UT days from J2000.0 noon (kEngineEpochToUtSeconds,
// math/utils.h; docs/conventions.md section 3), and TT through the library's own Delta-T model.
double UtDays(double t)
{
    return (t - mdc::kEngineEpochToUtSeconds) / 86400.0;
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
        if (!ValidTime(t) || !std::isfinite(lonRad) || lonRad < -kPi || lonRad > 2 * kPi || !seconds)
            return Bad();
        const double ut = UtDays(t);
        *seconds = RadToSeconds(mdc::astro::Gast2006(ut, mdc::TerrestrialTimeDays(ut)) + lonRad);
        return Ok();
    }

} // extern "C"
