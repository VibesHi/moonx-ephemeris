#include "constellations.h"

#include <array>
#include <cmath>
#include "../math/frames.h"
#include "../math/nutation.h"
#include "constellation_data.h"

namespace mdc::astro
{

namespace
{

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;

// The boundary each zodiac sign starts on, between the sign before and it. Over the supported
// interval (-2000..+3000) the ecliptic enters each of the 13 signs across the same boundary:
// tests/astro_constellations_tests.cpp checks both sides of each sign start with Roman's search
// every 25 years. A
// meridian is RA in seconds of time; a parallel is declination in arcminutes, which the ecliptic
// crosses going south (Scorpius) or north (Pisces).
enum class Edge
{
    Meridian,
    ParallelSouthward,
    ParallelNorthward
};
struct StartEdge
{
    Edge kind;
    int value;
};
constexpr std::array<StartEdge, kZodiacSignCount> kZodiacStartEdges = {{
    {Edge::Meridian, 6000},           // Aries        RA  1h40m, from Pisces
    {Edge::Meridian, 11820},          // Taurus       RA  3h17m
    {Edge::Meridian, 21180},          // Gemini       RA  5h53m
    {Edge::Meridian, 28380},          // Cancer       RA  7h53m
    {Edge::Meridian, 33300},          // Leo          RA  9h15m
    {Edge::Meridian, 41460},          // Virgo        RA 11h31m
    {Edge::Meridian, 51300},          // Libra        RA 14h15m
    {Edge::ParallelSouthward, -1200}, // Scorpius     Dec -20 deg
    {Edge::Meridian, 58560},          // Ophiuchus    RA 16h16m
    {Edge::Meridian, 63360},          // Sagittarius  RA 17h36m
    {Edge::Meridian, 72000},          // Capricornus  RA 20h00m
    {Edge::Meridian, 78720},          // Aquarius     RA 21h52m
    {Edge::ParallelNorthward, -240},  // Pisces       Dec -4 deg
}};

double Wrap(double rad) // [0, 2pi)
{
    double r = std::fmod(rad, kTwoPi);
    if (r < 0) r += kTwoPi;
    return r >= kTwoPi ? 0.0 : r;
}

} // namespace

int ConstellationB1875(double raHours, double decDeg)
{
    if (!std::isfinite(raHours) || !std::isfinite(decDeg) || decDeg < -90.0 || decDeg > 90.0) return -1;
    double ra = std::fmod(raHours, 24.0);
    if (ra < 0) ra += 24.0;
    if (ra >= 24.0) ra = 0.0;
    const double raSeconds = ra * 3600.0, decArcmin = decDeg * 60.0;
    for (const ConstellationBand& b : kConstellationBands)
    {
        if (b.decLo > decArcmin || b.raHi <= raSeconds || b.raLo > raSeconds) continue;
        return b.index;
    }
    return -1;
}

Frame1875 MeanEclipticToB1875(double tt)
{
    const double eps = MeanObliquityDeg(tt);
    const RotationMatrix toJ2000 = PrecessionRot(tt, PrecessDir::Into2000);
    const RotationMatrix to1875 = PrecessionRot(kB1875TtDays, PrecessDir::From2000);
    Frame1875 f{};
    for (int c = 0; c < 3; ++c)
    {
        Vector3 v;
        v.x = c == 0 ? 1.0 : 0.0;
        v.y = c == 1 ? 1.0 : 0.0;
        v.z = c == 2 ? 1.0 : 0.0;
        const Vector3 w = Rotate(to1875, Rotate(toJ2000, EclipticToEquatorial(eps, v)));
        f.m[0][c] = w.x;
        f.m[1][c] = w.y;
        f.m[2][c] = w.z;
    }
    return f;
}

int ConstellationOfMeanEcliptic(const Frame1875& f, double meanLonRad, double latRad)
{
    const double cb = std::cos(latRad);
    const std::array<double, 3> v = {cb * std::cos(meanLonRad), cb * std::sin(meanLonRad),
                                     std::sin(latRad)};
    std::array<double, 3> e;
    for (int i = 0; i < 3; ++i) e[i] = f.m[i][0] * v[0] + f.m[i][1] * v[1] + f.m[i][2] * v[2];
    double ra = std::atan2(e[1], e[0]);
    if (ra < 0) ra += kTwoPi;
    const double dec = std::asin(std::fmax(-1.0, std::fmin(1.0, e[2])));
    return ConstellationB1875(ra * (12.0 / kPi), dec * (180.0 / kPi));
}

double ZodiacStartMean(const Frame1875& f, int k)
{
    // The ecliptic point at mean longitude L is P(L) = cos L c1 + sin L c2, c1 and c2 the images of the
    // ecliptic frame's x and y axes in B1875.0 equatorial coordinates.
    const std::array<double, 3> c1 = {f.m[0][0], f.m[1][0], f.m[2][0]};
    const std::array<double, 3> c2 = {f.m[0][1], f.m[1][1], f.m[2][1]};
    const StartEdge& e = kZodiacStartEdges[k];
    double lon;
    if (e.kind == Edge::Meridian)
    {
        // P(L) on the half-plane of RA a: P . (-sin a, cos a, 0) = 0 and P . (cos a, sin a, 0) > 0.
        const double a = e.value * (kTwoPi / 86400.0);
        const double sa = std::sin(a), ca = std::cos(a);
        const double p = -c1[0] * sa + c1[1] * ca, q = -c2[0] * sa + c2[1] * ca;
        lon = std::atan2(-p, q);
        const double cosLon = std::cos(lon), sinLon = std::sin(lon);
        if ((cosLon * c1[0] + sinLon * c2[0]) * ca + (cosLon * c1[1] + sinLon * c2[1]) * sa < 0)
            lon += kPi;
    }
    else
    {
        // P(L).z = R cos(L - phi) = sin(dec): two solutions, the southward crossing at phi + acos,
        // where P.z decreases with L, the northward at phi - acos.
        const double r = std::hypot(c1[2], c2[2]), phi = std::atan2(c2[2], c1[2]);
        const double w = std::acos(std::sin(e.value * (kPi / 10800.0)) / r);
        lon = e.kind == Edge::ParallelSouthward ? phi + w : phi - w;
    }
    return Wrap(lon);
}

void ZodiacStartsMean(const Frame1875& f, std::array<double, kZodiacSignCount>& starts)
{
    for (int k = 0; k < kZodiacSignCount; ++k) starts[k] = ZodiacStartMean(f, k);
}

int ZodiacSignOf(const std::array<double, kZodiacSignCount>& starts, double meanLonRad,
                 double* offsetRad)
{
    int best = 0;
    double bestOffset = kTwoPi;
    for (int k = 0; k < kZodiacSignCount; ++k)
    {
        const double offset = Wrap(meanLonRad - starts[k]);
        if (offset < bestOffset)
        {
            best = k;
            bestOffset = offset;
        }
    }
    *offsetRad = bestOffset;
    return best;
}

} // namespace mdc::astro
