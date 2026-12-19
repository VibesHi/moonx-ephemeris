// Probe for _analysis/25 (E1 void-of-course): the void-of-course rule built from EXISTING calls only,
// to size the work and its cost for a library function.
//
//   bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/25-probes/voc_existing_calls.cpp \
//       $MDC_SRCS -o "$TMPDIR/voc_existing_calls"'
//   "$TMPDIR/voc_existing_calls"
//
// The rule (from the Moon's last exact major aspect to the Sun or a planet through Pluto
// until the Moon enters the next tropical sign): for each sign ingress (mdcNextZodiacIngress), the
// latest instant before it at which the Moon's longitude minus a body's longitude equals 0, 60, 90,
// 120, 180, 240, 270 or 300 degrees. Moon: mdcMoonEcliptic; Sun: mdcSunEcliptic; planets:
// mdcPlanetEcliptic.
//
// It measures:
//   1. the relative-rate envelope, Moon minus body, deg/day, over the whole domain (-1999 .. +2999)
//      every 6 h: if its minimum is
//      positive the Moon-minus-body angle only ever increases, so each aspect is ONE root per cycle and
//      needs no scan grid;
//   2. the cost per void-of-course period and per year, and how many positions it takes;
//   3. how often the Moon makes no aspect at all inside a sign (the period then starts in the previous
//      sign and overlaps the previous one), 2000-2050.
#include "src/mdc.h"
#include "src/mdc_planets.h"

#include <chrono>
#include <cmath>
#include <cstdio>

namespace
{
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180;
constexpr double kDay = 86400;
constexpr int kBodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};   // 10 = the Sun (core), NAIF codes otherwise
constexpr double kSeparations[] = {0, 60, 90, 120, 180, 240, 270, 300};
long gPositions = 0;

double MoonLon(double t)
{
    double lon = 0, lat = 0, d = 0;
    mdcMoonEcliptic(t, &lon, &lat, &d);
    ++gPositions;
    return lon;
}
double BodyLon(int body, double t)
{
    double lon = 0, lat = 0, d = 0;
    if (body == 10)
        mdcSunEcliptic(t, &lon, &d);
    else
        mdcPlanetEcliptic(t, body, &lon, &lat, &d);
    ++gPositions;
    return lon;
}
// Moon minus body minus separation, in (-pi, pi].
double Offset(int body, double sep, double t)
{
    return std::remainder(MoonLon(t) - BodyLon(body, t) - sep * kDeg, 2 * kPi);
}

// The latest root of Offset strictly before tEnd: the angle increases (envelope, part 1), so the root
// lies `x` radians of relative motion back, x = Offset(tEnd) mapped to (0, 2pi]. Secant from a
// mean-rate guess, on a function that is near zero there, so remainder() never wraps.
double LastRoot(int body, double sep, double tEnd)
{
    double x = Offset(body, sep, tEnd);
    if (x <= 0) x += 2 * kPi;
    const double meanRate = 12.2 * kDeg / kDay;   // rad/s, a guess only
    double t1 = tEnd - x / meanRate, f1 = Offset(body, sep, t1);
    double t2 = t1 - f1 / meanRate, f2 = Offset(body, sep, t2);
    for (int i = 0; i < 20 && std::fabs(t2 - t1) > 0.01; ++i)
    {
        const double t3 = t2 - f2 * (t2 - t1) / (f2 - f1);
        t1 = t2;
        f1 = f2;
        t2 = t3;
        f2 = Offset(body, sep, t2);
    }
    return t2;
}

double EngineFromYear(int year) { return (year - 2000) * 365.2425 * kDay; }
} // namespace

int main()
{
    // 1. Relative-rate envelope, the whole domain, every 6 h, 1-minute central differences.
    double minRel = 1e9, maxRel = -1e9;
    int minBody = 0;
    for (double t = EngineFromYear(-1999); t < EngineFromYear(2999); t += 6 * 3600)
    {
        const double moonRate = std::remainder(MoonLon(t + 60) - MoonLon(t - 60), 2 * kPi) / 120 * kDay / kDeg;
        for (int body : kBodies)
        {
            const double rate = std::remainder(BodyLon(body, t + 60) - BodyLon(body, t - 60), 2 * kPi) / 120 * kDay / kDeg;
            const double rel = moonRate - rate;
            if (rel < minRel) { minRel = rel; minBody = body; }
            if (rel > maxRel) maxRel = rel;
        }
    }
    std::printf("1. Moon minus body longitude rate, -1999..+2999 every 6 h: min %.3f deg/day (body %d), max %.3f\n",
                minRel, minBody, maxRel);

    // 2 and 3. Every void-of-course period whose ingress falls in [2000, 2050).
    gPositions = 0;
    const auto start = std::chrono::steady_clock::now();
    double t = EngineFromYear(2000), prevIngress = NAN, longest = 0;
    int periods = 0, noAspectInSign = 0;
    while (t < EngineFromYear(2050))
    {
        double ingress = 0, boundary = 0;
        mdcNextZodiacIngress(t, &ingress, &boundary);
        double last = -1e300;
        for (int body : kBodies)
            for (double sep : kSeparations)
            {
                const double root = LastRoot(body, sep, ingress);
                if (root < ingress && root > last) last = root;
            }
        if (!std::isnan(prevIngress) && last < prevIngress) ++noAspectInSign;
        longest = std::fmax(longest, ingress - last);
        ++periods;
        prevIngress = ingress;
        t = ingress + 60;
    }
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("2. %d periods 2000-2050: %.1f us per period, %.1f ms per year, %.0f positions per period "
                "(all 72 pairs solved; no pruning)\n",
                periods, seconds / periods * 1e6, seconds / 50 * 1e3, (double)gPositions / periods);
    std::printf("3. signs with no aspect inside: %d of %d (period starts in the previous sign); longest period %.1f h\n",
                noAspectInSign, periods, longest / 3600);
    return 0;
}
