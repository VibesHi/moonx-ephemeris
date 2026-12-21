// The planets module's C API: validates inputs and converts units for mdc::planets.
#include "../mdc_planets.h"
#include "../mdc.h"
#include "../api_common.h"
#include "../math/deltat.h"
#include "../math/utils.h"
#include "apparent.h"
#include "planet_data.h"
#include "stations.h"
#include <cmath>
#include <initializer_list>

namespace
{

using mdc::api::Bad;
using mdc::api::Ok;
using mdc::api::ValidTime;

// NAIF code -> series index (planet_data.h); -1 for anything that is not a published body.
int SeriesOf(int body)
{
    switch (body)
    {
    case 1:
        return mdc::planets::kMercury;
    case 2:
        return mdc::planets::kVenus;
    case 4:
        return mdc::planets::kMars;
    case 5:
        return mdc::planets::kJupiter;
    case 6:
        return mdc::planets::kSaturn;
    case 7:
        return mdc::planets::kUranus;
    case 8:
        return mdc::planets::kNeptune;
    case 9:
        return mdc::planets::kPluto;
    case 2002060:
        return mdc::planets::kChiron;
    case 2000001:
        return mdc::planets::kCeres;
    case 2000002:
        return mdc::planets::kPallas;
    case 2000003:
        return mdc::planets::kJuno;
    case 2000004:
        return mdc::planets::kVesta;
    default:
        return -1;
    }
}

// Terrestrial Time, days from J2000, of engine time t (the core's bridge and Delta-T).
double TtDays(double t)
{
    return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}

// Invert TtDays with four fixed-point iterations to estimate engine time from TT.
double EngineOfTt(double tt)
{
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * 86400.0 + mdc::kEngineEpochToUtSeconds;
}

// Find the final tick before a backward step in the preceding second.
// The smallest step is 1 ms. Within a polynomial the change over one
// second is far smaller than half a millisecond.
double LastBeforeStep(double t)
{
    const auto delta = [](double u) {
        return mdc::DeltaTSeconds((u - mdc::kEngineEpochToUtSeconds) / 86400.);
    };
    double a = t - 1, b = t;
    const double before = delta(a), after = delta(b);
    if (before - after < .0005) return std::nan("");
    const double threshold = (before + after) / 2;
    while (std::nextafter(a, b) != b)
    {
        const double mid = (a + b) / 2;
        (delta(mid) > threshold ? a : b) = mid;
    }
    return a;
}

bool MoonMinusBody(double t, int body, double& separation)
{
    // Hold the search at the last pre-step position until TT catches up.
    // Position calls themselves continue to use the unmodified model.
    const double last = LastBeforeStep(t);
    if (std::isfinite(last) && TtDays(t) <= TtDays(last)) t = last;
    double moon, other, lat, dist;
    if (mdcMoonEcliptic(t, &moon, &lat, &dist)) return false;
    if (body == 10)
    {
        if (mdcSunEcliptic(t, &other, &dist)) return false;
    }
    else if (mdcPlanetEcliptic(t, body, &other, &lat, &dist)) return false;
    separation = moon - other;
    return true;
}

constexpr double kTurn = 2 * mdc::api::kPi;
constexpr double kDailyDegree = kTurn / (360 * 86400.);

// In the fraction of a second repeated by a clock step, use the same
// bracket in both directions. Rounding in ancient longitudes can otherwise
// put alternate adjacent ticks on opposite sides of the target.
double EarlierCrossing(double t, int body, double target)
{
    double b = LastBeforeStep(t + 1);
    if (!std::isfinite(b)) return t;
    double a = b - 1;
    while (std::nextafter(a, b) != b)
    {
        const double mid = (a + b) / 2;
        double phase;
        if (!MoonMinusBody(mid, body, phase)) return t;
        (std::remainder(phase - target, kTurn) < 0 ? a : b) = mid;
    }
    return b;
}

// Work in increasing distance from the input, even for the backward search.
// The measured relative rate stays between 9 and 17 degrees/day. In 40 days
// the prediction at 13 degrees/day misses by less than half a turn, so it
// identifies the intended revolution even across the longitude wrap.
double AspectRoot(double start, int direction, int body, double target, double gap, double limit)
{
    const double missing = std::nan("");
    double a = start, b = start + direction * std::fmin(limit, 40 * 86400.);
    double fa = -gap, fb = 0;
    bool bracketed = false;
    double t = start + direction * std::fmin(limit, gap / (13 * kDailyDegree));
    if (direction < 0 && start == mdc::kMinSupportedTimeSeconds && gap == 0) return start;
    // Near engine zero a fixed iteration count can leave many doubles
    // between the bounds. After the secant trials halve until adjacent.
    for (int i = 0; ; ++i)
    {
        if (a == b) return missing;
        const bool adjacent = std::nextafter(a, b) == b;
        if (adjacent && bracketed) return EarlierCrossing(direction > 0 ? b : a, body, target);
        if (direction * (t-b) > 0) t = b;
        if (adjacent) t = b;
        else if (direction * (t-a) <= 0 || (bracketed && t == b) || i >= 12)
            t = (a+b) / 2;
        double phase;
        if (!MoonMinusBody(t, body, phase))
        {
            // A trial can overrun a short ephemeris even when the event is in it.
            if (adjacent) return missing;
            b = t;
            t = (a+b) / 2;
            continue;
        }
        const double prediction = direction * (t-start) * 13 * kDailyDegree - gap;
        const double raw = direction * (phase-target);
        const double f = raw + kTurn * std::round((prediction-raw) / kTurn);
        // In both directions return the first representable instant on the new side.
        const double slope = (f-fa) / (t-a);
        if (direction < 0 && t == mdc::kMinSupportedTimeSeconds && f == 0) return t;
        if (direction > 0 ? f >= 0 : f > 0)
        {
            b = t;
            fb = f;
            bracketed = true;
        }
        else
        {
            if (t == b) return missing;
            a = t;
            fa = f;
        }
        if (bracketed)
        {
            t = a - fa * (b-a) / (fb-fa);
            if (t == a || t == b) t = std::nextafter(t, t == a ? b : a);
        }
        else
        {
            t = direction * slope > 0 ? a - fa / slope : (a+b) / 2;
            if (t == a) t = std::nextafter(a, b);
        }
    }
}

int MoonAspect(double from, int direction, const int* bodies, int bodyCount, const double* angles,
               int angleCount, double* when, int* bodyIndex, int* angleIndex)
{
    if (!ValidTime(from) || !bodies || !angles || !when || !bodyIndex || !angleIndex ||
        bodyCount <= 0 || angleCount <= 0) return Bad();
    for (int j = 0; j < angleCount; ++j)
        if (!(angles[j] >= 0 && angles[j] <= mdc::api::kPi)) return Bad();

    // At a returned crossing, the preceding double still belongs to the old side.
    const double edge = direction > 0 ? mdc::kMaxSupportedTimeSeconds : mdc::kMinSupportedTimeSeconds;
    if (from == edge) return Bad();
    const double start = direction > 0 ? from : std::nextafter(from, edge);
    double best = edge;
    int bi = -1, ai = -1;
    for (int i = 0; i < bodyCount; ++i)
    {
        double phase;
        if (!MoonMinusBody(start, bodies[i], phase)) return Bad();
        // Relative longitude increases, so only the nearest signed angle for
        // each body can win. Reject even that one if it cannot beat the leader.
        double gap = 2 * kTurn, target = 0;
        int index = 0;
        for (int j = 0; j < angleCount; ++j)
        {
            for (const double angle : {angles[j], -angles[j]})
            {
                double d = std::remainder(direction * (angle-phase), kTurn);
                if (d < 0 || (direction > 0 && d == 0)) d += kTurn;
                if (d < gap)
                {
                    gap = d;
                    target = angle;
                    index = j;
                }
                // At opposition +pi and -pi coincide. Subtracting both can
                // round one residual to zero and put the other just ahead.
                if (angle == mdc::api::kPi || angle == 0) break;
            }
        }
        const double limit = direction * (best-start);
        // Allow for rounding at adjacent times and a forward clock step.
        if (gap > (limit + 1) * 18 * kDailyDegree) continue;
        const double t = AspectRoot(start, direction, bodies[i], target, gap, limit);
        if (ValidTime(t) && direction * (t-from) > 0 && (bi < 0 || direction * (t-best) < 0))
        {
            best = t;
            bi = i;
            ai = index;
        }
    }
    if (bi < 0) return Bad();
    for (int i = 0; i < bodyCount; ++i)
    {
        double phase;
        if (bodies[i] >= 2000000 && !MoonMinusBody(best, bodies[i], phase)) return Bad();
    }
    *when = best;
    *bodyIndex = bi;
    *angleIndex = ai;
    return Ok();
}

} // namespace

extern "C"
{

    int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm)
    {
        const int index = SeriesOf(body);
        mdc::planets::Apparent a{};
        if (!ValidTime(t) || index < 0 || !lonRad || !latRad || !distKm ||
            !mdc::planets::ApparentEcliptic(index, TtDays(t), a))
            return Bad();
        *lonRad = a.lonRad;
        *latRad = a.latRad;
        *distKm = a.distKm;
        return Ok();
    }

    int mdcPlanetLongitudeRate(double t, int body, double* rateRadPerDay)
    {
        const int index = SeriesOf(body);
        if (!ValidTime(t) || index < 0 || !rateRadPerDay) return Bad();
        return mdc::planets::LongitudeRate(index, TtDays(t), *rateRadPerDay) ? Ok() : Bad();
    }

    int mdcNextPlanetStation(double from, int body, double* when, int* kind)
    {
        const int index = SeriesOf(body);
        mdc::planets::Station s{};
        if (!ValidTime(from) || index < 0 || !when || !kind || !mdc::planets::NextStation(index, TtDays(from), s))
            return Bad();
        const double t = EngineOfTt(s.tt);
        if (!ValidTime(t)) return Bad();
        *when = t > from ? t : from + 1.0; // rounding across the Delta-T inversion never makes it "not after"
        *kind = s.retrograde ? 1 : 2;
        return Ok();
    }

    int mdcNextRetrogradeCycle(double from, int body, MdcRetrogradeCycle* cycle)
    {
        const int index = SeriesOf(body);
        mdc::planets::RetrogradeCycle c{};
        if (!ValidTime(from) || index < 0 || !cycle || !mdc::planets::NextRetrogradeCycle(index, TtDays(from), c))
            return Bad();
        MdcRetrogradeCycle out{};
        out.shadowStart = EngineOfTt(c.shadowStartTt);
        out.stationRetrograde = EngineOfTt(c.stationRetrogradeTt);
        out.stationDirect = EngineOfTt(c.stationDirectTt);
        out.shadowEnd = EngineOfTt(c.shadowEndTt);
        out.lonStationRetrograde = c.lonStationRetrogradeRad;
        out.lonStationDirect = c.lonStationDirectRad;
        if (!ValidTime(out.shadowStart) || !ValidTime(out.shadowEnd)) return Bad();
        *cycle = out;
        return Ok();
    }

    int mdcNextPlanetZodiacIngress(double from, int body, double* when, int* signEntered, int* retrograde)
    {
        const int index = SeriesOf(body);
        mdc::planets::Ingress g{};
        if (!ValidTime(from) || index < 0 || !when || !signEntered || !retrograde ||
            !mdc::planets::NextZodiacIngress(index, TtDays(from), g))
            return Bad();
        const double t = EngineOfTt(g.tt);
        if (!ValidTime(t)) return Bad();
        *when = t > from ? t : from + 1.0; // rounding across the Delta-T inversion never makes it "not after"
        *signEntered = g.sign;
        *retrograde = g.retrograde ? 1 : 0;
        return Ok();
    }

    int mdcMostRecentMoonAspect(double before, const int* bodies, int bodyCount, const double* anglesRad,
                                int angleCount, double* when, int* bodyIndex, int* angleIndex)
    {
        return MoonAspect(before, -1, bodies, bodyCount, anglesRad, angleCount, when, bodyIndex, angleIndex);
    }

    int mdcNextMoonAspect(double from, const int* bodies, int bodyCount, const double* anglesRad,
                          int angleCount, double* when, int* bodyIndex, int* angleIndex)
    {
        return MoonAspect(from, 1, bodies, bodyCount, anglesRad, angleCount, when, bodyIndex, angleIndex);
    }

} // extern "C"
