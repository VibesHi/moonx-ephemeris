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
// ~0.01"/day away from the Sun; near conjunction, where the light deflection changes steeply, it
// reaches ~1.5"/day (mdc_planets.h). A station is never there (stations sit at large elongation), and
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
