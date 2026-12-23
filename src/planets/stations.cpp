#include "stations.h"
#include "../core.h"
#include "../math/deltat.h"
#include "../math/utils.h"
#include "apparent.h"
#include "planet_data.h"

#include <array>
#include <cmath>

namespace mdc::planets
{

namespace
{

constexpr double kPi = 3.14159265358979323846;
// The longitude rate uses a central difference at ±1 h. ApparentEclipticPair evaluates both points
// on the same segments to avoid differencing across a join. See docs/accuracy.md for measured
// errors in longitude rates and station times. The rate is least accurate near conjunction, where
// the light deflection changes steeply; stations sit at large elongation, away from it.
constexpr double kRateHalfStepDays = 1.0 / 24.0;
// Cap Illinois iterations to guarantee termination. Station and ingress brackets span at most one
// scan step. Shadow brackets can span several retrograde durations.
constexpr int kMaxRefine = 100;
// Start the search for the next station 60 s past the last one, as the API specifies, to avoid
// finding the same station again.
constexpr double kPastStationDays = 60.0 / 86400.0;

// All four asteroid series end on the same TDB day. Scan the last partial step
// too, so an event just inside the integration span still gets a bracket.
double ScanEnd(int index, double proposed)
{
    return index >= kCeres ? std::fmin(proposed, 2634166.5 - 2451545.0) : proposed;
}

// Scan step and mean synodic period in days for each series. Each step is under half the body's
// shortest retrograde arc, so one step cannot hold two stations. Stations and ingresses use the
// same scan step. The station search rounds 1.5 periods up to a whole number of steps.
// The Earth-Moon barycentre (index 2) is not a published body. Chiron's synodic period is from
// JPL's osculating mean motion, 0.019552262 deg/day.
// The final four periods are mean spacings of like stations in the 1600-2500
// Horizons tables. Their closest successive turns are at least 72 days apart.
constexpr std::array<double, kSeriesCount> kScanStepDays = {4.0, 8.0, 0.0, 10.0, 20.0, 20.0, 20.0, 20.0,
                                                           20.0, 20.0, 20.0, 20.0, 20.0, 20.0};
constexpr std::array<double, kSeriesCount> kSynodicDays = {115.88, 583.92, 0.0,    779.94, 398.88,
                                                           378.09, 369.66, 367.49, 366.73, 372.65,
                                                           466.59, 466.35, 473.90, 504.21};

double ApparentLongitude(int index, double tt, bool& ok)
{
    Apparent a{};
    ok = ApparentEcliptic(index, tt, a);
    return a.lonRad;
}

// Use Illinois (modified regula falsi) to narrow the root bracket [a, b] to `tolerance` days.
// f(a) and f(b) must have opposite signs.
template <typename F>
bool Solve(F f, double a, double fa, double b, double fb, double& root, double tolerance = kStationToleranceDays)
{
    int side = 0;
    for (int i = 0; i < kMaxRefine && b - a > tolerance; ++i)
    {
        const double c = (a * fb - b * fa) / (fb - fa);
        bool ok = false;
        const double fc = f(c, ok);
        if (!ok) return false;
        if (fc == 0) // exactly on the root
        {
            root = c;
            return true;
        }
        if ((fc > 0) == (fb > 0))
        {
            b = c;
            fb = fc;
            if (side == -1) fa *= 0.5;
            side = -1;
        }
        else
        {
            a = c;
            fa = fc;
            if (side == 1) fb *= 0.5;
            side = 1;
        }
    }
    root = 0.5 * (a + b);
    return b - a <= tolerance;
}

} // namespace

bool LongitudeRate(int index, double tt, double& rateRadPerDay)
{
    Apparent before{}, after{};
    if (!ApparentEclipticPair(index, tt - kRateHalfStepDays, tt + kRateHalfStepDays, tt, before, after))
        return false;
    rateRadPerDay = std::remainder(after.lonRad - before.lonRad, 2 * kPi) / (2 * kRateHalfStepDays);
    return true;
}

bool NextStation(int index, double fromTt, Station& out)
{
    const double stepDays = kScanStepDays[index];
    const auto rate = [index](double tt, bool& ok)
    {
        double r = 0;
        ok = LongitudeRate(index, tt, r);
        return r;
    };
    bool ok = false;
    double a = fromTt, fa = rate(a, ok);
    if (!ok) return false;
    // Skip a station exactly at `fromTt` so the result is strictly after it.
    if (fa == 0)
    {
        a = fromTt + kStationToleranceDays;
        fa = rate(a, ok);
        if (!ok) return false;
    }
    const int steps = static_cast<int>(std::ceil(1.5 * kSynodicDays[index] / stepDays));
    for (int i = 0; i < steps; ++i)
    {
        const double b = ScanEnd(index, a + stepDays);
        if (b <= a) return false;
        const double fb = rate(b, ok);
        if (!ok) return false;
        if (fb == 0 || (fa > 0) != (fb > 0)) // a sample on the station ends the scan
        {
            double root = b;
            if (fb != 0 && !Solve(rate, a, fa, b, fb, root)) return false;
            out.tt = root;
            out.retrograde = fa > 0;
            return true;
        }
        a = b;
        fa = fb;
    }
    return false;
}

bool LongitudeCrossing(int index, double targetRad, double aTt, double bTt, double& whenTt)
{
    const auto offset = [index, targetRad](double tt, bool& ok)
    { return std::remainder(ApparentLongitude(index, tt, ok) - targetRad, 2 * kPi); };
    bool ok = false;
    const double fa = offset(aTt, ok);
    if (!ok) return false;
    const double fb = offset(bTt, ok);
    if (!ok || !(fa <= 0 && fb > 0)) return false;
    return Solve(offset, aTt, fa, bTt, fb, whenTt);
}

namespace
{

constexpr double kSignRad = kPi / 6;
// Start ingress scan steps only within 40 years of `fromTt`. The search fails if it runs out of
// data or exhausts the scan without finding a crossing. No body stays in one sign that long, so the
// limit only guarantees termination.
constexpr double kMaxIngressSearchDays = 40 * 365.25;
// An upper bound on the absolute apparent longitude rate for each series, deg/day: the largest rate
// found by sampling every 12 h (6 h for asteroids 1-4), plus 5 %. The ingress jump below is safe only while
// this is a true upper bound.
constexpr std::array<double, kSeriesCount> kMaxRateDegPerDay = {2.32, 1.33, 0.0,   0.84,  0.26,
                                                                0.14, 0.068, 0.043, 0.043, 0.156,
                                                                0.49, 0.65, 0.63, 0.58};

// How far `lon` is past boundary k (longitude k * 30 deg) in direction `dir`: negative before it. The
// boundary choice and the crossing's bracket both use this one function, so the compiler's contraction
// of k * kSignRad into a fused multiply-add cannot make them disagree on a longitude that sits exactly
// on the rounded boundary.
double PastBoundary(double lon, int k, int dir)
{
    return dir * std::remainder(lon - k * kSignRad, 2 * kPi);
}

// The next boundary (index k, may be -1 or 12) from `lon` in direction `dir`, and the distance to it.
// Require a strictly positive distance with no tolerance, skipping a boundary exactly at `lon`.
int BoundaryAhead(double lon, int dir, double& distance)
{
    int k = static_cast<int>(std::floor(lon / kSignRad)) + (dir > 0 ? 1 : 0);
    distance = -PastBoundary(lon, k, dir);
    if (!(distance > 0))
    {
        k += dir;
        distance = -PastBoundary(lon, k, dir);
    }
    return k;
}

} // namespace

bool NextZodiacIngress(int index, double fromTt, Ingress& out)
{
    const double stepDays = kScanStepDays[index];
    const double maxRate = kMaxRateDegPerDay[index] * (kPi / 180);
    const auto rate = [index](double tt, bool& ok)
    {
        double r = 0;
        ok = LongitudeRate(index, tt, r);
        return r;
    };
    bool ok = false;
    // The search state: grid point a, its rate and longitude, the direction of motion, the next
    // boundary k in that direction, its distance, and the advance since the piece began.
    double a = 0, ra = 0, la = 0, distance = 0, advance = 0;
    int dir = 0, k = 0;
    const auto start = [&](double t) -> bool
    {
        a = t;
        ra = rate(a, ok);
        if (!ok) return false;
        if (ra == 0) // exactly on a station: the motion's direction is the one after it
        {
            a += kStationToleranceDays;
            ra = rate(a, ok);
            if (!ok) return false;
        }
        la = ApparentLongitude(index, t, ok); // the longitude at t decides the next boundary
        if (!ok) return false;
        dir = ra > 0 ? 1 : -1;
        k = BoundaryAhead(la, dir, distance);
        advance = 0;
        return true;
    };

    // The crossing of boundary k on a monotonic piece [t0, t1] whose advance reaches it.
    const auto solveCrossing = [&](double t0, double t1) -> bool
    {
        const int boundary = k, d = dir;
        const auto offset = [index, boundary, d](double tt, bool& good)
        { return PastBoundary(ApparentLongitude(index, tt, good), boundary, d); };
        const double f0 = offset(t0, ok);
        if (!ok) return false;
        const double f1 = offset(t1, ok);
        if (!ok || !(f0 < 0 && f1 >= 0)) return false;
        double root = t1;
        if (f1 != 0 && !Solve(offset, t0, f0, t1, f1, root)) return false;
        out.tt = root;
        out.retrograde = dir < 0;
        out.sign = ((dir > 0 ? k : k - 1) % 12 + 12) % 12;
        return true;
    };

    if (!start(fromTt)) return false;
    const double endTt = ScanEnd(index, fromTt + kMaxIngressSearchDays);
    while (a < endTt)
    {
        // Estimate the time to the nearer boundary at the assumed maximum rate. If it exceeds
        // two scan steps, jump ahead by that time and check the direction again. No boundary can
        // be reached sooner, whatever stations fall in between.
        const double inSign = std::fmod(la, kSignRad);
        const double reachDays = std::fmin(inSign, kSignRad - inSign) / maxRate;
        if (reachDays > 2 * stepDays)
        {
            if (!start(a + reachDays)) return false;
            continue;
        }
        const double b = ScanEnd(index, a + stepDays);
        const double rb = rate(b, ok);
        if (!ok) return false;
        const double lb = ApparentLongitude(index, b, ok);
        if (!ok) return false;
        if (rb != 0 && (rb > 0) == (dir > 0)) // treat (a, b] as one monotonic piece
        {
            advance += dir * std::remainder(lb - la, 2 * kPi);
            if (advance >= distance) return solveCrossing(a, b);
        }
        else // a station in (a, b]: the piece ends there and the motion reverses
        {
            double s = b;
            if (rb != 0 && !Solve(rate, a, ra, b, rb, s)) return false;
            const double ls = ApparentLongitude(index, s, ok);
            if (!ok) return false;
            if (advance + dir * std::remainder(ls - la, 2 * kPi) >= distance) return solveCrossing(a, s);
            dir = -dir;
            k = BoundaryAhead(ls, dir, distance);
            advance = dir * std::remainder(lb - ls, 2 * kPi);
            if (advance >= distance) return solveCrossing(s, b);
        }
        a = b;
        ra = rb;
        la = lb;
    }
    return false;
}

namespace
{

// A sample of the motion. `rate` is NaN until something needs it: it costs two positions.
struct Place
{
    double tt, lon, rate;
};

bool LongitudeAt(int index, double tt, Place& p)
{
    bool ok = false;
    p = {tt, ApparentLongitude(index, tt, ok), std::nan("")};
    return ok;
}

bool PlaceAt(int index, double tt, Place& p)
{
    return LongitudeAt(index, tt, p) && LongitudeRate(index, tt, p.rate);
}

// The last place with data on the way from `inside`, which has them, to `outside`.
void ClipToData(int index, const Place& inside, double outside, Place& p)
{
    p = inside;
    for (;;)
    {
        const double mid = (p.tt + outside) / 2;
        if (mid == p.tt || mid == outside) return;
        Place m{};
        if (PlaceAt(index, mid, m)) p = m;
        else outside = mid;
    }
}

} // namespace

bool LongitudeEvent(int index, double tSec, int direction, const double* targets, int count, double& when,
                    int& target, bool& retrograde)
{
    constexpr double second = 1. / 86400;
    // The longitude can step back by up to 0.9 microradians where two data segments join. Targets this
    // close can be reached in another order than that of their longitudes.
    constexpr double close = 2e-6;
    const double step = kScanStepDays[index], reach = step * kMaxRateDegPerDay[index] * (kPi / 180);
    const auto ttOf = [](double t) { return TerrestrialTimeDays((t - kEngineEpochToUtSeconds) / 86400); };
    // In [0, 2*pi), so that 0 and 2*pi are one target and not two that differ by rounding.
    const auto lonOf = [targets](int j)
    {
        const double lon = std::fmod(targets[j], 2 * kPi);
        return lon < 0 ? lon + 2 * kPi : lon;
    };
    const auto rate = [index](double tt, bool& ok)
    {
        double r = 0;
        ok = LongitudeRate(index, tt, r);
        return r;
    };

    // Look from a second behind tSec: a Delta T step can repeat up to 0.26 s of Terrestrial Time.
    const double from = ttOf(tSec) - direction * second;
    const double end = ttOf(direction > 0 ? kMaxSupportedTimeSeconds : kMinSupportedTimeSeconds);
    Place a{}, b{};
    if (!LongitudeAt(index, ttOf(tSec), a)) return false;

    // Look for the event on one piece of one-way motion from lo to hi, in time order.
    const auto findOn = [&](const Place& lo, const Place& hi)
    {
        if (direction * (from - (direction > 0 ? hi : lo).tt) >= 0) return false;
        const int sense = std::remainder(hi.lon - lo.lon, 2 * kPi) < 0 ? -1 : 1;
        const auto past = [sense](const Place& p, double lon) { return sense * std::remainder(p.lon - lon, 2 * kPi); };
        // Take the targets in the order of motion. `done` is how far the last one lies from lo.
        double done = direction > 0 ? -1 : 2 * kPi;
        if (direction * (from - (direction > 0 ? lo : hi).tt) > 0)
        {
            Place p{};
            if (LongitudeAt(index, from, p)) done = -past(lo, p.lon) - direction * close;
        }
        bool found = false;
        double foundAt = 0;
        for (;;)
        {
            int next = -1;
            double at = 0;
            for (int j = 0; j < count; ++j)
            {
                const double lon = lonOf(j), before = past(lo, lon);
                if (before < 0 && past(hi, lon) >= 0 && direction * (-before - done) > 0 &&
                    (next < 0 || direction * (-before - at) < 0))
                {
                    next = j;
                    at = -before;
                }
            }
            if (next < 0 || (found && direction * (at - foundAt) > close)) return found;
            const double lon = lonOf(next);
            const auto offset = [index, lon, sense](double tt, bool& good)
            { return sense * std::remainder(ApparentLongitude(index, tt, good) - lon, 2 * kPi); };
            double root = hi.tt;
            if (past(hi, lon) > 0)
                Solve(offset, lo.tt, past(lo, lon), hi.tt, past(hi, lon), root, .01 * second);
            const double t = core::TimeOfTt(root);
            if (direction * (t - tSec) > 0 &&
                (!found || direction * (t - when) < 0 || (t == when && next < target)))
            {
                if (!found) foundAt = at;
                found = true;
                when = t;
                target = next;
                retrograde = sense < 0;
            }
            done = at;
        }
    };

    int k = static_cast<int>(std::floor(from / step)) + (direction > 0 ? 0 : 1);
    bool covered = LongitudeAt(index, k * step, a);
    for (;;)
    {
        if (covered)
        {
            // Skip the steps in which the fastest motion reaches no target.
            double nearest = 2 * kPi;
            for (int j = 0; j < count; ++j)
                nearest = std::fmin(nearest, std::fabs(std::remainder(lonOf(j) - a.lon, 2 * kPi)));
            const int skip = static_cast<int>(nearest / reach);
            if (skip > 0)
            {
                k += direction * skip;
                if (direction * (k * step - end) > 0 || !LongitudeAt(index, k * step, a)) return false;
                continue;
            }
            if (std::isnan(a.rate)) covered = LongitudeRate(index, a.tt, a.rate);
        }
        k += direction;
        const bool more = PlaceAt(index, k * step, b);
        if (!more)
        {
            if (!covered) return false;
            ClipToData(index, a, k * step, b);
        }
        if (!covered) ClipToData(index, b, (k - direction) * step, a);
        const Place& lo = direction > 0 ? a : b;
        const Place& hi = direction > 0 ? b : a;
        if ((lo.rate > 0) == (hi.rate > 0))
        {
            if (findOn(lo, hi)) return true;
        }
        else
        {
            Place turn{};
            if (!Solve(rate, lo.tt, lo.rate, hi.tt, hi.rate, turn.tt)) return false;
            if (!LongitudeAt(index, turn.tt, turn)) return false;
            if (direction > 0 ? findOn(lo, turn) || findOn(turn, hi) : findOn(turn, hi) || findOn(lo, turn))
                return true;
        }
        if (!more || direction * (b.tt - end) > 0) return false;
        a = b;
        covered = true;
    }
}

bool NextRetrogradeCycle(int index, double fromTt, RetrogradeCycle& out)
{
    Station s{};
    double t = fromTt;
    // The first station after `from` may be a direct one; the cycle starts at the next retrograde.
    for (int i = 0; i < 2; ++i)
    {
        if (!NextStation(index, t, s)) return false;
        if (s.retrograde) break;
        t = s.tt + kPastStationDays;
    }
    if (!s.retrograde) return false;
    Station d{};
    if (!NextStation(index, s.tt + kPastStationDays, d) || d.retrograde) return false;
    bool ok = false;
    const double lonR = ApparentLongitude(index, s.tt, ok);
    if (!ok) return false;
    const double lonD = ApparentLongitude(index, d.tt, ok);
    if (!ok) return false;
    // To bracket the pre-shadow crossing of lonD, step back from the retrograde station
    // one retrograde duration at a time. The retrograde arc is shorter than the direct arc before
    // it, so a few steps bracket the crossing.
    const double arc = d.tt - s.tt;
    double a = s.tt;
    for (int i = 0; i < 8; ++i)
    {
        a -= arc;
        const double f = std::remainder(ApparentLongitude(index, a, ok) - lonD, 2 * kPi);
        if (!ok) return false;
        if (f <= 0) break;
    }
    if (!LongitudeCrossing(index, lonD, a, s.tt, out.shadowStartTt)) return false;
    // Post-shadow: after the direct station it moves direct again, from lonD up past lonR.
    double b = d.tt;
    for (int i = 0; i < 8; ++i)
    {
        b += arc;
        const double f = std::remainder(ApparentLongitude(index, b, ok) - lonR, 2 * kPi);
        if (!ok) return false;
        if (f > 0) break;
    }
    if (!LongitudeCrossing(index, lonR, d.tt, b, out.shadowEndTt)) return false;
    out.stationRetrogradeTt = s.tt;
    out.stationDirectTt = d.tt;
    out.lonStationRetrogradeRad = lonR;
    out.lonStationDirectRad = lonD;
    return true;
}

} // namespace mdc::planets
