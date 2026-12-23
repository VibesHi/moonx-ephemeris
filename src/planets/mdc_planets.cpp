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
    const auto delta = [](double u)
    { return mdc::DeltaTSeconds((u - mdc::kEngineEpochToUtSeconds) / 86400.); };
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

// A small body's emission time can cut a whole second short. Keep the
// supported part so an event at its edge is reachable from either side.
double CoveredEdge(double inside, double outside, int body)
{
    while (std::nextafter(inside, outside) != outside)
    {
        const double mid = (inside + outside) / 2;
        double phase;
        (MoonMinusBody(mid, body, phase) ? inside : outside) = mid;
    }
    return inside;
}

// Rounding can put successive ticks on alternating sides of a crossing.
// Refine the same whole second in time order regardless of the query.
// The interval is (lo, hi], except at the lower end of the time domain.
double AspectInSecond(double lo, double hi, int body, double target)
{
    const double missing = std::nan("");
    double left, right;
    if (!MoonMinusBody(lo, body, left))
    {
        lo = CoveredEdge(hi, lo, body);
        if (!MoonMinusBody(lo, body, left)) return missing;
    }
    if (!MoonMinusBody(hi, body, right))
    {
        hi = CoveredEdge(lo, hi, body);
        if (!MoonMinusBody(hi, body, right)) return missing;
    }
    double fa = std::remainder(left - target, kTurn);
    double fb = std::remainder(right - target, kTurn);
    if (lo == mdc::kMinSupportedTimeSeconds && fa == 0) return lo;
    if (fa >= 0 || fb < 0) return missing;
    for (int i = 0; std::nextafter(lo, hi) != hi; ++i)
    {
        double t = i < 6 ? lo - fa * (hi - lo) / (fb - fa) : (lo + hi) / 2;
        if (t <= lo) t = std::nextafter(lo, hi);
        if (t >= hi) t = std::nextafter(hi, lo);
        double phase;
        if (!MoonMinusBody(t, body, phase)) return missing;
        const double f = std::remainder(phase - target, kTurn);
        if (f < 0)
        {
            lo = t;
            fa = f;
        }
        else
        {
            hi = t;
            fb = f;
        }
    }
    return hi;
}

// In increasing distance from the input, locate the whole second that
// contains the crossing. The measured relative rate stays between 9 and
// 17 degrees/day. In 40 days the prediction at 13 degrees/day misses by
// less than half a turn, so it identifies the intended revolution.
double AspectRoot(double start, int direction, int body, double target, double gap, double limit)
{
    const double missing = std::nan("");
    double a = start, b = start + direction * std::fmin(limit, 40 * 86400.);
    double fa = -gap, fb = 0;
    bool bracketed = false;
    double t = start + direction * gap / (13 * kDailyDegree);
    for (int i = 0; std::abs(b - a) > 1; ++i)
    {
        t = std::round(t);
        if (direction * (t-b) > 0) t = b;
        if (i >= 12 || direction * (t - a) <= 0 || (bracketed && t == b)) t = std::round((a + b) / 2);
        double phase;
        if (!MoonMinusBody(t, body, phase))
        {
            // A trial can overrun a short ephemeris even when the event is in it.
            b = t;
            t = (a+b) / 2;
            continue;
        }
        const double prediction = direction * (t-start) * 13 * kDailyDegree - gap;
        const double raw = direction * (phase-target);
        const double f = raw + kTurn * std::round((prediction-raw) / kTurn);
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
            if (std::round(t) == a) t = a + direction;
            if (std::round(t) == b && std::abs(b - a) > 1) t = b - direction;
        }
        else
        {
            t = direction * slope > 0 ? a - fa / slope : (a+b) / 2;
            if (std::round(t) == a) t = a + direction;
        }
    }
    if (-fa > 2 * 18 * kDailyDegree) return missing;
    return AspectInSecond(std::fmin(a, b), std::fmax(a, b), body, target);
}

// The endpoints straddle one signed target. Subdivide only on whole
// seconds so both directions and this bounded search use the same
// last bracket, including at a clipped ephemeris edge.
double BoundedAspectRoot(double lo, double hi, int body, double target)
{
    for (;;)
    {
        double m = std::floor((lo + hi) / 2);
        if (m <= lo) m = std::floor(lo) + 1;
        if (m >= hi) return AspectInSecond(lo, hi, body, target);
        double phase;
        if (!MoonMinusBody(m, body, phase)) return std::nan("");
        if (std::remainder(phase - target, kTurn) < 0)
            lo = m;
        else
            hi = m;
    }
}

// Inspect the whole seconds touching the requested interval, clipping
// to available data. Only roots in [entry, exit) qualify. Eight days
// at the upper relative speed bound advances less than half a turn.
bool LastInWindow(double entry, double exit, int body, const double* angles, int count, double& best,
                  int& index)
{
    const double last = std::nextafter(exit, entry);
    double startPhase, endPhase;
    if (!MoonMinusBody(entry, body, startPhase) || !MoonMinusBody(last, body, endPhase)) return false;
    double first = std::fmax(mdc::kMinSupportedTimeSeconds, std::ceil(entry) - 1);
    double hi = std::ceil(last);
    double left, right;
    if (!MoonMinusBody(first, body, left)) first = CoveredEdge(entry, first, body);
    if (!MoonMinusBody(hi, body, right))
    {
        hi = CoveredEdge(last, hi, body);
        if (!MoonMinusBody(hi, body, right)) return false;
    }
    index = -1;
    for (;;)
    {
        const double lo = std::fmax(first, std::floor(hi) - 8 * 86400.);
        if (!MoonMinusBody(lo, body, left)) return false;
        for (int j = 0; j < count; ++j)
        {
            for (const double target : {angles[j], -angles[j]})
            {
                const double a = std::remainder(left - target, kTurn);
                const double b = std::remainder(right - target, kTurn);
                if ((a < 0 && b >= 0) || (lo == entry && a == 0))
                {
                    const double root = a == 0 ? lo : BoundedAspectRoot(lo, hi, body, target);
                    if (!ValidTime(root)) return false;
                    if (entry <= root && root < exit && (index < 0 || root > best))
                    {
                        best = root;
                        index = j;
                    }
                }
                if (target == 0 || target == mdc::api::kPi) break;
            }
        }
        if (index >= 0 || lo == first) return true;
        hi = lo;
        right = left;
    }
}

int MoonAspect(double from, int direction, const int* bodies, int bodyCount, const double* angles,
               int angleCount, double* when, int* bodyIndex, int* angleIndex)
{
    if (!ValidTime(from) || !bodies || !angles || !when || !bodyIndex || !angleIndex ||
        bodyCount <= 0 || angleCount <= 0) return Bad();
    for (int j = 0; j < angleCount; ++j)
        if (!(angles[j] >= 0 && angles[j] <= mdc::api::kPi)) return Bad();

    // Include the second containing the query. Test each close target
    // against the exact time before selecting the nearest remaining angle.
    const double edge = direction > 0 ? mdc::kMaxSupportedTimeSeconds : mdc::kMinSupportedTimeSeconds;
    if (from == edge) return Bad();
    double best = edge;
    int bi = -1, ai = -1;
    for (int i = 0; i < bodyCount; ++i)
    {
        double start = direction > 0 ? std::floor(from) : std::ceil(from);
        double phase;
        if (bodies[i] >= 2000000 && !MoonMinusBody(from, bodies[i], phase)) return Bad();
        if (!MoonMinusBody(start, bodies[i], phase))
        {
            if (bodies[i] < 2000000) return Bad();
            start = CoveredEdge(from, start, bodies[i]);
            if (!MoonMinusBody(start, bodies[i], phase)) return Bad();
        }
        const auto consider = [&](double t, int j)
        {
            if (ValidTime(t) && direction * (t - from) > 0 &&
                (bi < 0 || direction * (t - best) < 0 || (t == best && i == bi && j < ai)))
            {
                best = t;
                bi = i;
                ai = j;
            }
        };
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
                if (d < 2 * 18 * kDailyDegree)
                {
                    // More than one requested target can fall in this second.
                    const double other = direction > 0 ? std::floor(start) + 1 : std::ceil(start) - 1;
                    const double t =
                        AspectInSecond(std::fmin(start, other), std::fmax(start, other), bodies[i], angle);
                    if (ValidTime(t))
                    {
                        consider(t, j);
                        d += kTurn;
                    }
                }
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
        const double limit = direction * ((direction > 0 ? std::ceil(best) : std::floor(best)) - start);
        // Allow for rounding at adjacent times and a forward clock step.
        if (gap > (limit + 1) * 18 * kDailyDegree) continue;
        consider(AspectRoot(start, direction, bodies[i], target, gap, limit), index);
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

// Both directions of the search for a planet's longitude.
int PlanetLongitude(double t, int direction, int body, const double* targets, int count, double* when,
                    int* targetIndex, int* retrograde)
{
    const int index = SeriesOf(body);
    if (!ValidTime(t) || index < 0 || !targets || count <= 0 || !when || !targetIndex || !retrograde) return Bad();
    for (int j = 0; j < count; ++j)
        if (!(targets[j] >= -mdc::api::kPi && targets[j] <= kTurn)) return Bad();
    double at = 0;
    int target = 0;
    bool back = false;
    if (!mdc::planets::LongitudeEvent(index, t, direction, targets, count, at, target, back) || !ValidTime(at))
        return Bad();
    *when = at;
    *targetIndex = target;
    *retrograde = back ? 1 : 0;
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

    int mdcNextPlanetLongitude(double from, int body, const double* targetsRad, int targetCount, double* when,
                               int* targetIndex, int* retrograde)
    {
        return PlanetLongitude(from, 1, body, targetsRad, targetCount, when, targetIndex, retrograde);
    }

    int mdcMostRecentPlanetLongitude(double before, int body, const double* targetsRad, int targetCount,
                                     double* when, int* targetIndex, int* retrograde)
    {
        return PlanetLongitude(before, -1, body, targetsRad, targetCount, when, targetIndex, retrograde);
    }

    int mdcMoonVoidOfCourseInSign(double entry, double exit, const int* bodies, int bodyCount,
                                  const double* anglesRad, int angleCount, double* start, double* end,
                                  int* hasAspect, int* bodyIndex, int* angleIndex)
    {
        if (!ValidTime(entry) || !ValidTime(exit) || !(entry < exit) || !bodies || !anglesRad ||
            bodyCount <= 0 || angleCount <= 0 || !start || !end || !hasAspect || !bodyIndex || !angleIndex)
            return Bad();
        for (int j = 0; j < angleCount; ++j)
            if (!(anglesRad[j] >= 0 && anglesRad[j] <= mdc::api::kPi)) return Bad();
        double result = entry;
        int bi = -1, ai = -1;
        for (int i = 0; i < bodyCount; ++i)
        {
            double root = entry;
            int j;
            if (!LastInWindow(entry, exit, bodies[i], anglesRad, angleCount, root, j)) return Bad();
            if (j >= 0 && (bi < 0 || root > result))
            {
                result = root;
                bi = i;
                ai = j;
            }
        }
        *start = result;
        *end = exit;
        *hasAspect = bi >= 0 ? 1 : 0;
        *bodyIndex = bi;
        *angleIndex = ai;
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
