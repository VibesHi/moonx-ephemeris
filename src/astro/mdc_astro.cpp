// The astro module's C API: validates inputs and converts units for mdc::astro.
#include "../mdc_astro.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <utility>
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
#include "constellation_data.h"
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

// Convert engine seconds to UT1 days from noon on 2000-01-01. See "Time" in docs/conventions.md
// for the epoch offset and the Delta-T model used to obtain TT.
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

// One-hour half-step for the true node's central differences, in engine seconds.
constexpr double kNodeStepSeconds = 3600.0;
// Half-step for the nutation's rate in the mean node's, TT days.
constexpr double kNutationStepDays = 1.0 / 24.0;

double SunLongitude(double t)
{
    double lon, au;
    mdc::core::SunEclipticAt(t, lon, au);
    return lon;
}

// Match the century round trip in the public position calls exactly. A rounding
// difference can make a sidereal return appear to occur immediately.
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

bool ValidAyanamsa(int model)
{
    return model == MDC_AYANAMSA_LAHIRI || model == MDC_AYANAMSA_FAGAN_BRADLEY ||
           model == MDC_AYANAMSA_KRISHNAMURTI || model == MDC_AYANAMSA_RAMAN;
}

double MeanOffsetArcsec(double tt, int model)
{
    if (model == MDC_AYANAMSA_LAHIRI) return mdc::astro::LahiriMeanArcsec(tt);
    if (model == MDC_AYANAMSA_FAGAN_BRADLEY) return mdc::astro::FaganBradleyMeanArcsec(tt);
    return mdc::astro::AnnualMeanArcsec(tt, model);
}

// Sidereal searches subtract this from a longitude before nutation: the nutation is common to both.
double MeanOffsetRad(double t, int model)
{
    return MeanOffsetArcsec(mdc::TerrestrialTimeDays(UtDays(t)), model) * kArcsecToRad;
}

// Longitude rate limits for NextLongitudeCrossing, in degrees per day. For rates measured
// from consecutive hourly positions, see the output ranges in docs/accuracy.md.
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

// Find the next sign entry strictly after `from` in the 13-sign zodiac and set `signEntered`.
// At each trial time, compare lonAt(t) with the sign boundary on the mean axes of date.
// The boundary moves with precession. The common nutation in longitude cancels in the difference.
// If the next boundary is at most kSameLongitudeRad ahead at `from`, count it as reached
// and search for the following boundary.
template <typename Longitude>
double NextZodiacConstellation(double from, Longitude lonAt, double rateMin, double rateMax, int* signEntered)
{
    const auto frame = [](double t) {
        return mdc::astro::MeanEclipticToB1875(mdc::TerrestrialTimeDays(UtDays(t)));
    };
    std::array<double, mdc::astro::kZodiacSignCount> starts;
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

// Negating both the clock and the moving longitude turns the previous
// crossing into a forward search with the same positive rate bounds.
template <typename Longitude>
double PreviousCrossing(double before, double target, Longitude lonAt, double rateMin, double rateMax)
{
    const double t = -mdc::astro::NextLongitudeCrossing(-before, -target, rateMin, rateMax,
                                                        [&](double u) { return -lonAt(-u); });
    return ValidTime(t) ? t : std::nan("");
}

template <typename Longitude> double PreviousMoonCrossing(double before, double target, Longitude lonAt)
{
    return PreviousCrossing(before, target, lonAt, kMoonRateMin, kMoonRateMax);
}

template <typename Longitude>
double PreviousZodiacConstellation(double before, Longitude lonAt, double rateMin, double rateMax,
                                   int* signEntered)
{
    constexpr int count = mdc::astro::kZodiacSignCount;
    const auto frame = [](double t)
    { return mdc::astro::MeanEclipticToB1875(mdc::TerrestrialTimeDays(UtDays(t))); };
    std::array<double, count> starts;
    mdc::astro::ZodiacStartsMean(frame(before), starts);
    double offset;
    int sign = mdc::astro::ZodiacSignOf(starts, WrapRad(lonAt(before)), &offset);
    if (offset <= mdc::astro::kSameLongitudeRad) sign = (sign + count - 1) % count;
    const double t = PreviousCrossing(
        before, 0, [&](double u) { return lonAt(u) - mdc::astro::ZodiacStartMean(frame(u), sign); }, rateMin,
        rateMax);
    *signEntered = std::isfinite(t) ? sign : -1;
    return t;
}

bool ValidZodiac(int system, int model)
{
    if (system == MDC_ZODIAC_SIDEREAL) return ValidAyanamsa(model);
    return (system == MDC_ZODIAC_TROPICAL || system == MDC_ZODIAC_ASTRONOMICAL) && model == 0;
}

constexpr int SignCount(int system)
{
    return system == MDC_ZODIAC_ASTRONOMICAL ? mdc::astro::kZodiacSignCount : 12;
}

double SignStart(double t, int system, int model, int k)
{
    if (system == MDC_ZODIAC_ASTRONOMICAL)
    {
        const auto z = ZodiacFrameAt(t);
        return WrapRad(mdc::astro::ZodiacStartMean(z.frame, k) + z.dpsiRad);
    }
    double origin = 0;
    if (system == MDC_ZODIAC_SIDEREAL) mdcAyanamsa(t, model, &origin);
    return mdc::astro::SignStartLongitude(origin, k);
}

struct ZodiacPlace
{
    int sign;
    double offset;
    double width;
};

ZodiacPlace LocateSign(double t, double lon, int system, int model)
{
    const int count = SignCount(system);
    std::array<double, mdc::astro::kZodiacSignCount> starts{};
    std::array<double, mdc::astro::kZodiacSignCount> mean{};
    double psi = 0;
    if (system == MDC_ZODIAC_ASTRONOMICAL)
    {
        const auto z = ZodiacFrameAt(t);
        mdc::astro::ZodiacStartsMean(z.frame, mean);
        psi = z.dpsiRad;
        for (int k = 0; k < count; ++k)
            starts[k] = WrapRad(mean[k] + psi);
    }
    else
    {
        double origin = 0;
        if (system == MDC_ZODIAC_SIDEREAL) mdcAyanamsa(t, model, &origin);
        for (int k = 0; k < count; ++k)
            starts[k] = mdc::astro::SignStartLongitude(origin, k);
    }
    // Compare on the input turn. Adding a full turn to a negative
    // longitude just below zero can round it up to zero.
    const double x = lon == 2 * kPi ? 0 : lon;
    const auto edge = [&](int k) { return x < 0 ? starts[k] - 2 * kPi : starts[k]; };
    int sign = 0;
    for (int k = 0; k < count; ++k)
    {
        const double a = edge(k), b = edge((k + 1) % count);
        if (a < b ? (x >= a && x < b) : (x >= a || x < b))
        {
            sign = k;
            break;
        }
    }
    const double width =
        system == MDC_ZODIAC_ASTRONOMICAL ? WrapRad(starts[(sign + 1) % count] - starts[sign]) : kPi / 6;
    if (x == edge(sign)) return {sign, 0, width};

    // Keep the original constellation offset arithmetic away from
    // boundaries. A subtraction rounded to either endpoint must still
    // leave the result strictly inside its selected interval.
    double offset =
        system == MDC_ZODIAC_ASTRONOMICAL ? WrapRad((lon - psi) - mean[sign]) : WrapRad(x - edge(sign));
    if (offset == 0) offset = WrapRad(x - edge(sign));
    if (offset >= width) offset = std::nextafter(width, 0.);
    return {sign, offset, width};
}

double BodyLongitude(double t, bool moon)
{
    if (!moon) return SunLongitude(t);
    double lon, lat, distance;
    mdc::core::MoonEclipticAt(t, lon, lat, distance);
    return lon;
}

// The search clock holds the pre-step location until TT catches up.
// Positions and the public time model retain their original definitions.
double SignClock(double t)
{
    const double pre = mdc::DeltaTSeconds(UtDays(t - 1)), post = mdc::DeltaTSeconds(UtDays(t));
    if (pre - post < .0005) return t;
    double a = t - 1, b = t;
    while (std::nextafter(a, b) != b)
    {
        const double mid = a + (b - a) / 2;
        (mdc::DeltaTSeconds(UtDays(mid)) > (pre + post) / 2 ? a : b) = mid;
    }
    return mdc::TerrestrialTimeDays(UtDays(t)) <= mdc::TerrestrialTimeDays(UtDays(a)) ? a : t;
}

enum class EdgeStatus
{
    Found,
    Before,
    After,
    Failed
};

struct SignEdge
{
    EdgeStatus status;
    double time;
};

// The input is in or immediately adjacent to the wanted stay. All
// supported widths are under 45 degrees. A six-hour Moon cell or a
// four-day Sun cell is narrower than the shortest stay. Always refine
// the whole grid cell, regardless of which side supplied the query.
SignEdge FindSignEdge(double t, bool moon, int system, int model, int k)
{
    const double step = moon ? 21600. : 345600.;
    const auto residual = [=](double u)
    {
        const double time = SignClock(u);
        return std::remainder(BodyLongitude(time, moon) - SignStart(time, system, model, k), 2 * kPi);
    };
    double a = std::floor(t / step) * step;
    if (a > t) a -= step;
    a = std::fmax(a, mdc::kMinSupportedTimeSeconds);
    double fa = residual(a), b = a, fb = fa;
    for (int i = 0; i < 20 && !(fa < 0 && fb >= 0); ++i)
    {
        if (fa >= 0)
        {
            if (a == mdc::kMinSupportedTimeSeconds) return {EdgeStatus::Before, std::nan("")};
            b = a;
            fb = fa;
            a = std::fmax(a - step, mdc::kMinSupportedTimeSeconds);
            fa = residual(a);
        }
        else
        {
            if (b == mdc::kMaxSupportedTimeSeconds) return {EdgeStatus::After, std::nan("")};
            a = b;
            fa = fb;
            b = std::fmin(b + step, mdc::kMaxSupportedTimeSeconds);
            fb = residual(b);
        }
    }
    if (!(fa < 0 && fb >= 0)) return {EdgeStatus::Failed, std::nan("")};
    for (int i = 0; i < 160; ++i)
    {
        if (std::nextafter(a, b) == b) return {EdgeStatus::Found, b};
        double x = a - fa * (b - a) / (fb - fa);
        if (i % 2 || !(x > a && x < b)) x = a + (b - a) / 2;
        const double fx = residual(x);
        if (fx < 0)
        {
            a = x;
            fa = fx;
        }
        else
        {
            b = x;
            fb = fx;
        }
    }
    return {EdgeStatus::Failed, std::nan("")};
}

int SignBounds(double t, bool moon, int system, int model, int* sign, double* entry, double* exit)
{
    if (!ValidTime(t) || !ValidZodiac(system, model) || !sign || !entry || !exit) return Bad();
    const int count = SignCount(system);
    const double u = SignClock(t);
    int current = LocateSign(u, BodyLongitude(u, moon), system, model).sign;
    const auto find = [&](int k) { return FindSignEdge(t, moon, system, model, k); };
    auto start = find(current);
    auto end = find((current + 1) % count);
    if (start.status == EdgeStatus::Failed || end.status == EdgeStatus::Failed) return Bad();
    // Near a crossing, adjacent ticks can lie on alternating sides
    // because of rounding. Membership follows the refined instants.
    if (start.status == EdgeStatus::After || start.time > t)
    {
        current = (current + count - 1) % count;
        end = start;
        start = find(current);
    }
    else if (end.status == EdgeStatus::Before || end.time <= t)
    {
        current = (current + 1) % count;
        start = end;
        end = find((current + 1) % count);
    }
    if (!(start.status == EdgeStatus::Before || start.time <= t) ||
        !(end.status == EdgeStatus::After || end.time > t))
        return Bad();
    *sign = current;
    *entry = start.time;
    *exit = end.time;
    return Ok();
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

    int mdcHouseOfLongitude(double lonRad, const double* cusps, int* house)
    {
        if (!ValidLongitude(lonRad) || !cusps || !house) return Bad();
        // Retain the rounding residual when lifting a negative angle by
        // one turn. Otherwise adjacent negative longitudes can coincide.
        // The turn is larger in magnitude, so the subtraction is exact.
        const auto key = [](double x) -> std::pair<double, double>
        {
            if (x >= 0) return {x == 2 * kPi ? 0. : x, 0.};
            const double sum = 2 * kPi + x;
            return {sum, x - (sum - 2 * kPi)};
        };
        const auto point = key(lonRad);
        if (!ValidLongitude(cusps[0])) return Bad();
        const auto first = key(cusps[0]);
        auto start = first;
        int wraps = 0, selected = 0;
        for (int i = 1; i <= 12; ++i)
        {
            if (i < 12 && !ValidLongitude(cusps[i])) return Bad();
            const auto end = i == 12 ? first : key(cusps[i]);
            if (start == end) return Bad();
            if (end < start) ++wraps;
            if (start < end ? (start <= point && point < end) : (start <= point || point < end)) selected = i;
            start = end;
        }
        if (wraps != 1 || selected == 0) return Bad();
        *house = selected;
        return Ok();
    }

    int mdcParsFortunae(double t, double lonRad, double latRad, double* longitudeRad, int* isDay)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !longitudeRad || !isDay) return Bad();
        const auto frame = FrameAt(t, lonRad);
        const double asc = mdc::astro::AscendantLongitude(frame.ramc, frame.eps, latRad);
        double alt, az;
        mdc::core::SunHorizontalAt(t, lonRad, latRad, alt, az);
        *longitudeRad = mdc::astro::LotOfFortune(asc, BodyLongitude(t, true), SunLongitude(t), alt, *isDay);
        return Ok();
    }

    int mdcAyanamsa(double t, int model, double* rad)
    {
        if (!ValidTime(t) || !ValidAyanamsa(model) || !rad) return Bad();
        const double tt = mdc::TerrestrialTimeDays(UtDays(t));
        double dpsi, deps;
        mdc::PositionNutation(tt, dpsi, deps);
        *rad = (MeanOffsetArcsec(tt, model) + dpsi) * kArcsecToRad;
        return Ok();
    }

    int mdcMoonApogee(double t, int kind, double* lonRad, double* rateRadPerDay)
    {
        if (!ValidTime(t) || kind < 0 || kind > 1 || !lonRad || !rateRadPerDay) return Bad();
        const double tt = mdc::TerrestrialTimeDays(UtDays(t));
        constexpr double h = .01;
        *lonRad = WrapRad(mdc::astro::ApogeeLongitude(tt, kind));
        const double difference = mdc::astro::ApogeeLongitude(tt+h, kind) - mdc::astro::ApogeeLongitude(tt-h, kind);
        *rateRadPerDay = std::remainder(difference, 2*kPi) / (2*h);
        return Ok();
    }

    int mdcMoonApogeeEcliptic(double t, int kind, double* lonRad, double* latRad, double* rateRadPerDay)
    {
        if (!ValidTime(t) || kind < 0 || kind > 1 || !lonRad || !latRad || !rateRadPerDay) return Bad();
        const double tt = mdc::TerrestrialTimeDays(UtDays(t));
        constexpr double h = .01;
        double lon, lat, before, after, unused;
        mdc::astro::ApogeeDirection(tt, kind, lon, lat);
        mdc::astro::ApogeeDirection(tt - h, kind, before, unused);
        mdc::astro::ApogeeDirection(tt + h, kind, after, unused);
        *lonRad = WrapRad(lon);
        *latRad = lat;
        *rateRadPerDay =
            std::isfinite(lon) ? std::remainder(after - before, 2 * kPi) / (2 * h) : std::nan("");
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
        // Sample the Moon's position at t and estimate velocity and acceleration by central differences.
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
        *lonRad = WrapRad(*lonRad); // l + 2pi rounds to 2pi for l just below zero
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
        if (!ValidTime(from) || !ValidAyanamsa(model) || !ValidLongitude(siderealLonRad) || !when) return Bad();
        *when = mdc::astro::NextLongitudeCrossing(from, siderealLonRad, kSunRateMin, kSunRateMax, [model](double t)
                                                  { return SolarMeanAxes(t) - MeanOffsetRad(t, model); });
        return Ok();
    }

    int mdcNextMoonLongitudeSidereal(double from, int model, double siderealLonRad, double* when)
    {
        if (!ValidTime(from) || !ValidAyanamsa(model) || !ValidLongitude(siderealLonRad) || !when) return Bad();
        *when =
            mdc::astro::NextLongitudeCrossing(from, siderealLonRad, kMoonRateMin, kMoonRateMax,
                                              [model](double t) { return MoonLongitude(t) - MeanOffsetRad(t, model); });
        return Ok();
    }

    int mdcMostRecentSunLongitude(double before, double targetLonRad, double* when)
    {
        if (!ValidTime(before) || !ValidLongitude(targetLonRad) || !when) return Bad();
        *when = PreviousCrossing(before, targetLonRad, SunLongitude, kSunRateMin, kSunRateMax);
        return Ok();
    }

    int mdcMostRecentSunLongitudeSidereal(double before, int model, double siderealLonRad, double* when)
    {
        if (!ValidTime(before) || !ValidAyanamsa(model) || !ValidLongitude(siderealLonRad) || !when)
            return Bad();
        *when = PreviousCrossing(
            before, siderealLonRad, [model](double t) { return SolarMeanAxes(t) - MeanOffsetRad(t, model); },
            kSunRateMin, kSunRateMax);
        return Ok();
    }

    int mdcMostRecentMoonLongitudeSidereal(double before, int model, double siderealLonRad, double* when)
    {
        if (!ValidTime(before) || !ValidAyanamsa(model) || !ValidLongitude(siderealLonRad) || !when) return Bad();
        *when = PreviousMoonCrossing(before, siderealLonRad,
                                     [model](double t) { return MoonLongitude(t) - MeanOffsetRad(t, model); });
        return Ok();
    }

    int mdcMostRecentMoonZodiacConstellation(double before, double* when, int* signEntered)
    {
        if (!ValidTime(before) || !when || !signEntered) return Bad();
        *when = PreviousZodiacConstellation(before, MoonLongitude, kMoonRateMin, kMoonRateMax, signEntered);
        return Ok();
    }

    int mdcMostRecentSunZodiacConstellation(double before, double* when, int* signEntered)
    {
        if (!ValidTime(before) || !when || !signEntered) return Bad();
        *when = PreviousZodiacConstellation(before, SolarMeanAxes, kSunRateMin, kSunRateMax, signEntered);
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

    int mdcLunarEclipseDetails(double peak, MdcLunarEclipse* out)
    {
        if (!out || !ValidTime(peak)) return Bad();
        return mdc::astro::LunarDetails(peak, *out) ? Ok() : Bad();
    }

    int mdcLunarEclipseLocal(double peak, double lonRad, double latRad, MdcLunarLocal* out)
    {
        MdcLunarEclipse e{};
        if (!out || !ValidLocation(lonRad, latRad) || mdcLunarEclipseDetails(peak, &e) != Ok()) return Bad();
        const std::array<double, 7> times = {e.p1, e.u1, e.u2, e.greatest, e.u3, e.u4, e.p4};
        out->visibleMask = 0;
        for (std::size_t i = 0; i < times.size(); ++i)
        {
            const double t = times[i];
            out->altitude[i] = std::nan("");
            if (!std::isfinite(t)) continue;
            double az = 0;
            mdc::core::MoonHorizontalAt(t, lonRad, latRad, out->altitude[i], az);
            if (mdc::core::MoonAboveHorizon(t, lonRad, latRad)) out->visibleMask |= 1 << i;
        }
        return Ok();
    }

    int mdcSolarEclipseLocal(double peak, double lonRad, double latRad, MdcSolarLocal* out)
    {
        if (!out || !ValidTime(peak) || !ValidLocation(lonRad, latRad)) return Bad();
        return mdc::astro::SolarLocal(peak, lonRad, latRad, *out) ? Ok() : Bad();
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
        const auto place = LocateSign(t, lonRad, MDC_ZODIAC_ASTRONOMICAL, 0);
        *sign = place.sign;
        *offsetRad = place.offset;
        return Ok();
    }

    int mdcZodiacPosition(double t, double lonRad, int system, int model, int* sign, double* offsetRad,
                          double* widthRad)
    {
        if (!ValidTime(t) || !ValidLongitude(lonRad) || !ValidZodiac(system, model) || !sign || !offsetRad ||
            !widthRad)
            return Bad();
        const auto place = LocateSign(t, lonRad, system, model);
        *sign = place.sign;
        *offsetRad = place.offset;
        *widthRad = place.width;
        return Ok();
    }

    int mdcMoonSignBounds(double t, int system, int model, int* sign, double* entry, double* exit)
    {
        return SignBounds(t, true, system, model, sign, entry, exit);
    }

    int mdcSunSignBounds(double t, int system, int model, int* sign, double* entry, double* exit)
    {
        return SignBounds(t, false, system, model, sign, entry, exit);
    }

    int mdcZodiacConstellationStarts(double t, double* starts)
    {
        if (!ValidTime(t) || !starts) return Bad();
        const ZodiacFrame z = ZodiacFrameAt(t);
        std::array<double, mdc::astro::kZodiacSignCount> mean;
        mdc::astro::ZodiacStartsMean(z.frame, mean);
        for (int k = 0; k < mdc::astro::kZodiacSignCount; ++k) starts[k] = WrapRad(mean[k] + z.dpsiRad);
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
