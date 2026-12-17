// ASTRO module public surface: validation + unit conversion over mdc::astro (design: _analysis/16).
#include "../mdc_astro.h"
#include <array>
#include <cmath>
#include <cstddef>
#include "../api_common.h"
#include "../math/deltat.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "../core.h"
#include "../moon/lunar_series.h"
#include "../sun/solar_series.h"
#include "aspects.h"
#include "ayanamsa.h"
#include "chart.h"
#include "constellations.h"
#include "crossings.h"
#include "eclipses.h"
#include "lunar_node.h"
#include "../math/nutation2000b.h"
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

// Chart frame on the same true axes as the bodies. The standalone clock retains 2000B.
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
    mdc::PositionNutation(tt, dpsi, deps);
    ChartFrame f{};
    f.ramc = WrapRad(mdc::astro::Gast2006(ut, tt, dpsi, deps) + lonRad);
    f.eps = mdc::MeanObliquityDeg(tt) * (kPi / 180.0) + deps * kArcsecToRad;
    return f;
}

// The Moon's true-of-date ecliptic position (the core's, as mdcMoonEcliptic publishes it) as a
// vector, in units of its mean distance.
std::array<double, 3> MoonVector(double t)
{
    double lon, lat, ratio;
    mdc::core::MoonEclipticAt(t, lon, lat, ratio);
    return {ratio * std::cos(lat) * std::cos(lon), ratio * std::cos(lat) * std::sin(lon),
            ratio * std::sin(lat)};
}

// Half-step of the true node's central differences, engine seconds. Measured 2026-10-20
// (_analysis/16 section 15): 600 s to 7200 s give the same longitude against JPL DE441 (the core Moon's
// own error dominates), while the rate's consistency with d(lon)/dt improves to 3e-7 rad/day at 1 h,
// where the longitude's truncation is still only 0.03".
constexpr double kNodeStepSeconds = 3600.0;
// Half-step for the nutation's rate in the mean node's, TT days.
constexpr double kNutationStepDays = 1.0 / 24.0;

// Sidereal searches subtract the two mean longitudes directly.
double LahiriTrueRad(double t)
{
    const double tt = mdc::TerrestrialTimeDays(UtDays(t));
    double dpsi, deps;
    mdc::PositionNutation(tt, dpsi, deps);
    return (mdc::astro::LahiriMeanArcsec(tt) + dpsi) * kArcsecToRad;
}

double SunLongitude(double t)
{
    double lon, au;
    mdc::core::SunEclipticAt(t, lon, au);
    return lon;
}

// Match the century round trip in the public position calls exactly. A few
// microseconds of mismatch can turn a sidereal return into an immediate hit.
double PositionTime(double t)
{
    const double seconds = t / mdc::kJulianCenturySeconds * mdc::kJulianCenturySeconds;
    return mdc::TerrestrialTimeDays(UtDays(seconds));
}

double SolarMeanAxes(double t)
{
    return mdc::SunBeforeNutation(PositionTime(t)).lonRad;
}

double MoonLongitude(double t)
{
    return mdc::MoonBeforeNutation(PositionTime(t)).lonRad;
}

double LahiriMeanRad(double t)
{
    return mdc::astro::LahiriMeanArcsec(mdc::TerrestrialTimeDays(UtDays(t))) * kArcsecToRad;
}

// Rate envelopes of the published longitudes (the Sun's apparent, the Moon's true-of-date), degrees
// per day, for NextLongitudeCrossing. The Sun:
// measured 2026-10-20 over the whole domain at +-1 h, 0.95010-1.02280 (extremes near -2000; 1900-2100:
// 0.95293-1.01982), the ayanamsa's 0.00014 deg/day inside the margin. The Moon: the core's measured
// 11.758-15.402 (core.cpp NextMoonLongitudeAfter), widened for the same reason.
constexpr double kSunRateMin = 0.94, kSunRateMax = 1.03;
constexpr double kMoonRateMin = 11.70, kMoonRateMax = 15.45;

// The constellation frame at t: mean ecliptic of date to B1875.0, and the nutation in longitude
// for converting a position longitude to mean axes.
struct ZodiacFrame
{
    mdc::astro::Frame1875 frame;
    double dpsiRad;
};

ZodiacFrame ZodiacFrameAt(double t)
{
    const double tt = mdc::TerrestrialTimeDays(UtDays(t));
    double dpsi, deps;
    mdc::PositionNutation(tt, dpsi, deps);
    return {mdc::astro::MeanEclipticToB1875(tt), dpsi * kArcsecToRad};
}

// The next instant strictly after `from` at which the body (its true-of-date longitude lonAt, never
// retrograde, rate inside the envelope) enters a new sign of the 13-sign zodiac by constellation, and that
// sign. The target is the start of the sign after the current one, solved with the start's own motion
// (precession and nutation) inside the search, as the sidereal searches solve the ayanamsa's. A body
// within kSameLongitudeRad of that start has reached it (NextLongitudeCrossing's rule), so the answer is
// the start after, never one revolution out.
template <typename Longitude>
double NextZodiacConstellation(double from, Longitude lonAt, double rateMin, double rateMax, int* signEntered)
{
    const auto frame = [](double t) {
        return mdc::astro::MeanEclipticToB1875(mdc::TerrestrialTimeDays(UtDays(t)));
    };
    double starts[mdc::astro::kZodiacSignCount];
    mdc::astro::ZodiacStartsMean(frame(from), starts);
    const double meanLon = WrapRad(lonAt(from));
    double offset;
    int next = (mdc::astro::ZodiacSignOf(starts, meanLon, &offset) + 1) % mdc::astro::kZodiacSignCount;
    if (WrapRad(starts[next] - meanLon) <= mdc::astro::kSameLongitudeRad)
        next = (next + 1) % mdc::astro::kZodiacSignCount;
    *signEntered = next;
    return mdc::astro::NextLongitudeCrossing(from, 0.0, rateMin, rateMax,
                                             [&](double t)
                                             {
                                                 return lonAt(t) - mdc::astro::ZodiacStartMean(frame(t), next);
                                             });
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
        mdc::Nutation2000BFull(tt, dpsi, deps);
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

    int mdcAyanamsa(double t, int model, double* rad)
    {
        if (!ValidTime(t) || model != 0 || !rad) return Bad();
        *rad = LahiriTrueRad(t);
        return Ok();
    }

    int mdcMoonNode(double t, int kind, double* lonRad, double* rateRadPerDay)
    {
        if (!ValidTime(t) || kind < 0 || kind > 1 || !lonRad || !rateRadPerDay) return Bad();
        if (kind == 0)
        {
            // The rate is that of the returned longitude: the polynomial's, plus the nutation's.
            const double tt = mdc::TerrestrialTimeDays(UtDays(t));
            double dpsi, deps, dpsiBefore, dpsiAfter;
            mdc::PositionNutation(tt, dpsi, deps);
            mdc::PositionNutation(tt - kNutationStepDays, dpsiBefore, deps);
            mdc::PositionNutation(tt + kNutationStepDays, dpsiAfter, deps);
            *lonRad = WrapRad(mdc::astro::MeanNodeLongitude(tt) + dpsi * kArcsecToRad);
            *rateRadPerDay = mdc::astro::MeanNodeRate(tt) +
                             (dpsiAfter - dpsiBefore) * kArcsecToRad / (2 * kNutationStepDays);
            return Ok();
        }
        // Position, velocity and acceleration of the core's Moon by central differences.
        const std::array<double, 3> before = MoonVector(t - kNodeStepSeconds);
        const std::array<double, 3> r = MoonVector(t);
        const std::array<double, 3> after = MoonVector(t + kNodeStepSeconds);
        std::array<double, 3> v{}, a{};
        for (std::size_t k = 0; k < 3; ++k)
        {
            v[k] = (after[k] - before[k]) / (2 * kNodeStepSeconds);
            a[k] = (after[k] - 2 * r[k] + before[k]) / (kNodeStepSeconds * kNodeStepSeconds);
        }
        double ratePerSecond;
        mdc::astro::OsculatingNode(r, v, a, *lonRad, ratePerSecond);
        *rateRadPerDay = ratePerSecond * 86400.0;
        return Ok();
    }

    int mdcNextSunLongitude(double from, double targetLonRad, double* when)
    {
        if (!ValidTime(from) || !ValidLongitude(targetLonRad) || !when) return Bad();
        *when = mdc::astro::NextLongitudeCrossing(from, targetLonRad, kSunRateMin, kSunRateMax, SunLongitude);
        return Ok();
    }

    int mdcNextSunLongitudeSidereal(double from, int model, double siderealLonRad, double* when)
    {
        if (!ValidTime(from) || model != 0 || !ValidLongitude(siderealLonRad) || !when) return Bad();
        *when = mdc::astro::NextLongitudeCrossing(from, siderealLonRad, kSunRateMin, kSunRateMax, [](double t)
                                                  { return SolarMeanAxes(t) - LahiriMeanRad(t); });
        return Ok();
    }

    int mdcNextMoonLongitudeSidereal(double from, int model, double siderealLonRad, double* when)
    {
        if (!ValidTime(from) || model != 0 || !ValidLongitude(siderealLonRad) || !when) return Bad();
        *when =
            mdc::astro::NextLongitudeCrossing(from, siderealLonRad, kMoonRateMin, kMoonRateMax,
                                              [](double t) { return MoonLongitude(t) - LahiriMeanRad(t); });
        return Ok();
    }

    int mdcNextLunarEclipse(double from, double* peak, int* kind)
    {
        if (!ValidTime(from) || !peak || !kind) return Bad();
        const mdc::astro::Eclipse e = mdc::astro::NextLunarEclipse(from);
        *peak = e.peakSec;
        *kind = e.kind == mdc::astro::EclipseKind::None ? -1 : static_cast<int>(e.kind);
        return Ok();
    }

    int mdcNextSolarEclipse(double from, double* peak, int* kind)
    {
        if (!ValidTime(from) || !peak || !kind) return Bad();
        const mdc::astro::Eclipse e = mdc::astro::NextSolarEclipse(from);
        *peak = e.peakSec;
        *kind = e.kind == mdc::astro::EclipseKind::None ? -1 : static_cast<int>(e.kind);
        return Ok();
    }

    int mdcAspects(const double* lonRad, int count, const MdcAspectRule* rules, int ruleCount, MdcAspect* out,
                   int capacity, int* found)
    {
        if (count < 0 || count > 65536 || (count > 0 && !lonRad) || ruleCount < 0 ||
            (!rules && ruleCount != 0) || capacity < 0 || (capacity > 0 && !out) || !found)
            return Bad();
        for (int i = 0; i < count; ++i)
            if (!ValidLongitude(lonRad[i])) return Bad();
        for (int k = 0; k < ruleCount; ++k)
            if (!(rules[k].angleRad >= 0 && rules[k].angleRad <= kPi && rules[k].orbRad >= 0 &&
                  rules[k].orbRad <= kPi))
                return Bad();
        const MdcAspectRule* use = rules ? rules : mdc::astro::kDefaultAspectRules.data();
        const int useCount = rules ? ruleCount : static_cast<int>(mdc::astro::kDefaultAspectRules.size());
        *found = mdc::astro::FindAspects(lonRad, count, use, useCount, out, capacity);
        return Ok();
    }

    int mdcConstellation(double t, double lonRad, double latRad, int* index)
    {
        if (!ValidTime(t) || !ValidLongitude(lonRad) || !std::isfinite(latRad) || latRad < -kPi / 2 ||
            latRad > kPi / 2 || !index)
            return Bad();
        const ZodiacFrame z = ZodiacFrameAt(t);
        *index = mdc::astro::ConstellationOfMeanEcliptic(z.frame, lonRad - z.dpsiRad, latRad);
        return Ok();
    }

    int mdcZodiacConstellation(double t, double lonRad, int* sign, double* offsetRad)
    {
        if (!ValidTime(t) || !ValidLongitude(lonRad) || !sign || !offsetRad) return Bad();
        const ZodiacFrame z = ZodiacFrameAt(t);
        double starts[mdc::astro::kZodiacSignCount];
        mdc::astro::ZodiacStartsMean(z.frame, starts);
        *sign = mdc::astro::ZodiacSignOf(starts, lonRad - z.dpsiRad, offsetRad);
        return Ok();
    }

    int mdcZodiacConstellationStarts(double t, double* starts)
    {
        if (!ValidTime(t) || !starts) return Bad();
        const ZodiacFrame z = ZodiacFrameAt(t);
        mdc::astro::ZodiacStartsMean(z.frame, starts);
        for (int k = 0; k < mdc::astro::kZodiacSignCount; ++k) starts[k] = WrapRad(starts[k] + z.dpsiRad);
        return Ok();
    }

    int mdcNextSunZodiacConstellation(double from, double* when, int* signEntered)
    {
        if (!ValidTime(from) || !when || !signEntered) return Bad();
        *when = NextZodiacConstellation(from, SolarMeanAxes, kSunRateMin, kSunRateMax, signEntered);
        return Ok();
    }

    int mdcNextMoonZodiacConstellation(double from, double* when, int* signEntered)
    {
        if (!ValidTime(from) || !when || !signEntered) return Bad();
        *when = NextZodiacConstellation(from, MoonLongitude, kMoonRateMin, kMoonRateMax, signEntered);
        return Ok();
    }

} // extern "C"
