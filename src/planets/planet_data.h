#pragma once
#ifndef MDC_PLANETS_PLANET_DATA_H
#define MDC_PLANETS_PLANET_DATA_H

#include <array>
#include <cstdint>

namespace mdc::planets
{

// One body's packed Chebyshev series, as tools/planets/gen_planets.py writes them: into planet_data.cpp
// from JPL DE441, and into chiron_data.cpp and asteroid_data.cpp from JPL Horizons.
// Barycentric ICRF position, au, TDB.
//
// Segment s covers [jd0 + s * segmentDays, jd0 + (s + 1) * segmentDays).
// Only the last segment includes its upper endpoint. Each segment's 3 x (degree + 1)
// coefficients are stored as signed integers (multiples of quantumAu), bit-packed little-endian in
// `words` at a fixed stride: x orders 0..degree, then y, then z, order k taking widths[k] bits.
// For the inner bodies (kepler) the series is DE441 minus JPL's Keplerian orbit (KeplerIcrf,
// ephemeris.h), which the evaluator adds back. The tables are `extern const`, not `extern constexpr`
// (which MSVC gives internal linkage without /Zc:externConstexpr); this constexpr constructor keeps
// them constant-initialized all the same: no dynamic initializer is emitted.
struct Series
{
    constexpr Series(double jd0In, double segmentDaysIn, int segmentsIn, int degreeIn, double quantumAuIn,
                     int strideBitsIn, const unsigned char* widthsIn, const std::uint64_t* wordsIn,
                     bool keplerIn) noexcept
        : jd0(jd0In), segmentDays(segmentDaysIn), segments(segmentsIn), degree(degreeIn), quantumAu(quantumAuIn),
          strideBits(strideBitsIn), widths(widthsIn), words(wordsIn), kepler(keplerIn)
    {
    }

    double jd0;
    double segmentDays;
    int segments;
    int degree;
    double quantumAu;
    int strideBits;
    const unsigned char* widths;
    const std::uint64_t* words;
    bool kepler;
};

// Series index: Mercury, Venus, the Earth-Moon barycentre, the system barycentres of Mars
// through Pluto, then 2060 Chiron and asteroids 1 through 4.
enum SeriesIndex : int
{
    kMercury = 0,
    kVenus,
    kEarthMoonBarycentre,
    kMars,
    kJupiter,
    kSaturn,
    kUranus,
    kNeptune,
    kPluto,
    kChiron,
    kCeres,
    kPallas,
    kJuno,
    kVesta,
    kSeriesCount
};

// Series 0 .. kDe441SeriesCount - 1 come from JPL DE441 (planet_data.cpp).
constexpr int kDe441SeriesCount = kChiron;

// The highest degree any series uses; the evaluator's fixed buffers are sized by it.
constexpr int kMaxDegree = 16;

extern const std::array<Series, kDe441SeriesCount> kSeries;
// Chiron: JPL's small-body solution, 1600-2500 only (chiron_data.cpp).
extern const Series kChironSeries;
extern const std::array<Series, 4> kAsteroids;

inline const Series& SeriesAt(int index)
{
    if (index >= kCeres) return kAsteroids[index-kCeres];
    return index == kChiron ? kChironSeries : kSeries[index];
}

} // namespace mdc::planets

#endif
