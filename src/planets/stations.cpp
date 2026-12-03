#include "stations.h"
#include "apparent.h"
#include "planet_data.h"

#include <array>
#include <cmath>

namespace mdc::planets
{

namespace
{

constexpr double kPi = 3.14159265358979323846;
// Half-step of the central difference for the longitude rate, days. Both points are evaluated on the
// same segments (apparent.h, ApparentEclipticPair), so no segment join enters. The truncation error is
// ~0.02"/day away from the Sun (Mercury 0.022", Venus 0.015", Mars-Pluto within 0.005"); near
// conjunction, where the light deflection changes steeply, it reaches ~1.5"/day (mdc_planets.h). A station is never there (stations sit at large elongation), and
// there its effect on the instant is <= 2 s.
constexpr double kRateHalfStepDays = 1.0 / 24.0;
// Iteration cap of the Illinois refinement: from a bracket of at most a scan step (<= 20 d) to 1 s
// takes about 25 halvings in the worst case; Illinois converges far faster (census: _analysis/16
// section 22). The cap only guarantees termination.
constexpr int kMaxRefine = 100;
// Where a search for the NEXT station starts after one just found: 60 s past it, the API's documented
// enumeration step. (At the station itself the rate is ~0 with either sign, so starting there could
// find the same station again.)
constexpr double kPastStationDays = 60.0 / 86400.0;

// Per series: the scan step and the mean synodic period, days. The step is under half the body's
// shortest retrograde arc (Mercury's, about 21 days, is the shortest), so no sign change is skipped.
// The Earth-Moon barycentre (index 2) is not a published body. Chiron's synodic period is from JPL's
// osculating mean motion, 0.019552262 deg/day (its eccentric orbit moves it by a few days).
constexpr std::array<double, kSeriesCount> kScanStepDays = {4.0, 8.0, 0.0, 10.0, 20.0, 20.0, 20.0, 20.0, 20.0, 20.0};
constexpr std::array<double, kSeriesCount> kSynodicDays = {115.88, 583.92, 0.0,    779.94, 398.88,
                                                           378.09, 369.66, 367.49, 366.73, 372.65};

double ApparentLongitude(int index, double tt, bool& ok)
{
    Apparent a{};
    ok = ApparentEcliptic(index, tt, a);
    return a.lonRad;
}

// Illinois (modified regula falsi) on f over [a, b] with f(a), f(b) of opposite signs; to `tol`.
template <typename F> bool Solve(F f, double a, double fa, double b, double fb, double& root)
{
    int side = 0;
    for (int i = 0; i < kMaxRefine && b - a > kStationToleranceDays; ++i)
    {
        const double c = (a * fb - b * fa) / (fb - fa);
        bool ok = false;
        const double fc = f(c, ok);
        if (!ok) return false;
        if (fc == 0) // exactly on the root (it happens: near a station the rate is ~1e-15 rad/day)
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
    return b - a <= kStationToleranceDays;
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
    // A station exactly at `from` is not after it: start the scan just past it. (The rate is ~1e-15
    // rad/day near a station, so an exact zero does happen.)
    if (fa == 0)
    {
        a = fromTt + kStationToleranceDays;
        fa = rate(a, ok);
        if (!ok) return false;
    }
    const int steps = static_cast<int>(std::ceil(1.5 * kSynodicDays[index] / stepDays));
    for (int i = 0; i < steps; ++i)
    {
        const double b = a + stepDays;
        const double fb = rate(b, ok);
        if (!ok) return false;
        if (fb == 0 || (fa > 0) != (fb > 0)) // fa is never 0 here: a sample on the station ends the scan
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
// Termination only: the longest stay in one sign is Pluto's ~32 years (Taurus); a 40-year search
// always reaches a crossing inside the data.
constexpr double kMaxIngressSearchDays = 40 * 365.25;
// Per series: an upper bound of |apparent longitude rate|, deg/day: the largest found sampling the
// whole data every 12 h (Chiron: its span), plus 5 % (_analysis/17). Mercury's peak is 2.20493 deg/day
// at superior conjunction; the peaks are days wide, so 12 h sampling misses under 0.1 % of them.
constexpr std::array<double, kSeriesCount> kMaxRateDegPerDay = {2.32, 1.33, 0.0,   0.84,  0.26,
                                                                0.14, 0.068, 0.043, 0.043, 0.156};

// How far `lon` is past boundary k (longitude k * 30 deg) in direction `dir`: negative before it. The
// boundary choice and the crossing's bracket both use this one function, so the compiler's contraction
// of k * kSignRad into a fused multiply-add cannot make them disagree on a longitude that sits exactly
// on the rounded boundary (_analysis/17 section 8).
double PastBoundary(double lon, int k, int dir)
{
    return dir * std::remainder(lon - k * kSignRad, 2 * kPi);
}

// The next boundary (index k, may be -1 or 12) from `lon` in direction `dir`, and the distance to it,
// > 0. A longitude exactly on a boundary is on it. (No tolerance: the input is a time, and the computed
// longitude is itself a staircase with ~1e-11 rad steps, _analysis/17.)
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
        la = ApparentLongitude(index, t, ok); // the longitude AT t decides the next boundary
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
    const double endTt = fromTt + kMaxIngressSearchDays;
    while (a < endTt)
    {
        // Far from every boundary the body cannot reach one sooner than that distance at its fastest
        // motion, stations or not: jump there and start afresh, instead of walking the grid.
        const double inSign = std::fmod(la, kSignRad);
        const double reachDays = std::fmin(inSign, kSignRad - inSign) / maxRate;
        if (reachDays > 2 * stepDays)
        {
            if (!start(a + reachDays)) return false;
            continue;
        }
        const double b = a + stepDays;
        const double rb = rate(b, ok);
        if (!ok) return false;
        const double lb = ApparentLongitude(index, b, ok);
        if (!ok) return false;
        if (rb != 0 && (rb > 0) == (dir > 0)) // no station in (a, b]: one monotonic piece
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
    // Pre-shadow: before the retrograde station the planet moves direct, from below lonD up to lonR.
    // The retrograde arc is shorter than the direct arc that precedes it, so stepping back one
    // retrograde duration at a time brackets the crossing within a few steps.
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
