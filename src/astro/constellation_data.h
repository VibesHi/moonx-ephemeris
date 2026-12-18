#pragma once
#ifndef MDC_ASTRO_CONSTELLATION_DATA_H
#define MDC_ASTRO_CONSTELLATION_DATA_H

#include <array>
#include <cstdint>

namespace mdc::astro
{

// One band of Roman's (1987) table of the IAU boundaries, equinox B1875.0, in Delporte's (1930) exact
// units: every boundary is a whole second of time in RA or a whole arcminute in declination
// (tools/constellations/gen_constellations.py restores them from Roman's 1e-4 h, 1e-4 deg print).
struct ConstellationBand
{
    std::int32_t raLo;  // RA low, seconds of time, inclusive
    std::int32_t raHi;  // RA high, seconds of time, exclusive
    std::int32_t decLo; // southern declination, arcminutes, inclusive
    std::int32_t index; // constellation, 0..87 (kConstellationAbbrev)
};

constexpr int kConstellationCount = 88;
constexpr int kConstellationBandCount = 357;
constexpr int kZodiacSignCount = 13;

using ConstellationAbbreviations = std::array<const char*, kConstellationCount>;
using ZodiacIndices = std::array<unsigned char, kZodiacSignCount>;
using ConstellationBands = std::array<ConstellationBand, kConstellationBandCount>;

extern const ConstellationAbbreviations kConstellationAbbrev;
extern const ZodiacIndices kZodiacConstellation;
extern const ConstellationBands kConstellationBands;

} // namespace mdc::astro

#endif
