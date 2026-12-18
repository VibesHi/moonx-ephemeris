#pragma once
#ifndef MDC_ASTRO_CROSSINGS_H
#define MDC_ASTRO_CROSSINGS_H

#include <cmath>
#include <limits>

namespace mdc::astro
{

// Next engine-second instant strictly after `fromSec` at which the longitude L(t) (radians, any
// range) reaches `targetRad` mod 2pi, for an L that never retrogrades and whose rate stays inside
// [rateMinDegPerDay, rateMaxDegPerDay]. Returns NaN if the search cannot bracket the crossing.
//
// Unwrap the advance since `fromSec` by adding whole turns to bring it closest to the advance
// predicted by the average of the two rate bounds. This selects the correct turn while the true
// advance differs from the prediction by less than 180 deg. A safeguarded secant search starts
// at the fast bound and uses the bracket midpoint whenever a step leaves the bracket. It applies
// the final sub-second step as a linear refinement.
//
// Treat a forward gap of at most 1e-12 rad as zero and search one full turn ahead. This keeps
// rounding in the caller's sidereal longitude from counting the natal instant as its own return.
// If the crossing time rounds to `fromSec`, return the next representable instant.
constexpr double kSameLongitudeRad = 1e-12;

template <typename Longitude>
double NextLongitudeCrossing(double fromSec, double targetRad, double rateMinDegPerDay,
                             double rateMaxDegPerDay, Longitude lonAt)
{
    constexpr double kTwoPi = 6.283185307179586476925287;
    constexpr double kDaySec = 86400.0;
    const double l0 = lonAt(fromSec);
    double r0 = std::fmod(targetRad - l0, kTwoPi);
    if (r0 < 0) r0 += kTwoPi;
    if (!(r0 > kSameLongitudeRad) || r0 >= kTwoPi) r0 = kTwoPi; // strictly next: at the crossing, one revolution out
    const double rateMin = rateMinDegPerDay * (kTwoPi / 360.0) / kDaySec; // radians per second
    const double rateMax = rateMaxDegPerDay * (kTwoPi / 360.0) / kDaySec;
    const double rateMid = (rateMin + rateMax) / 2;
    const auto gap = [&](double t)
    {
        double adv = std::fmod(lonAt(fromSec + t) - l0, kTwoPi);
        if (adv < 0) adv += kTwoPi;
        adv += kTwoPi * std::floor((rateMid * t - adv) / kTwoPi + 0.5);
        return adv - r0;
    };

    double a = 0.0;                          // gap(a) = -r0 < 0 by construction
    double b = r0 / rateMin + 0.5 * kDaySec; // past the crossing by the rate bound
    double db = gap(b);
    for (int i = 0; i < 4 && !(db > 0); ++i)
    {
        b += 2 * kDaySec; // try a later upper endpoint
        db = gap(b);
    }
    if (!(db > 0)) return std::nan(""); // no positive gap at the upper endpoint after all retries

    double tPrev = 0.0, dPrev = -r0;
    double t = r0 / rateMax; // first step at the fast bound: never overshoots the crossing
    for (int i = 0; i < 30; ++i)
    {
        if (!(t > a && t < b)) t = (a + b) / 2.0; // safeguard: never leave the bracket
        const double d = gap(t);
        if (d < 0)
            a = t;
        else
            b = t;
        double rate = (t != tPrev) ? (d - dPrev) / (t - tPrev) : 0.0;
        if (!(rate > 0)) rate = rateMid;
        const double step = -d / rate;
        tPrev = t;
        dPrev = d;
        t += step;
        if (std::fabs(step) < .01) break; // final linear polish applied
    }
    if (!(t > 0)) t = (a + b) / 2.0;
    const double when = fromSec + t;
    return when > fromSec ? when : std::nextafter(fromSec, std::numeric_limits<double>::infinity());
}

} // namespace mdc::astro

#endif
