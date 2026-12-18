#pragma once
#ifndef MDC_ASTRO_CONSTELLATIONS_H
#define MDC_ASTRO_CONSTELLATIONS_H

#include <array>
#include "constellation_data.h"

namespace mdc::astro
{

// The IAU constellations (Delporte 1930), found by Roman's (1987) method: a direction is turned into
// the mean equator and equinox of B1875.0, the frame the boundaries are drawn in, and looked up in
// the bands (constellation_data.cpp).
// See docs/references.md for sources and docs/accuracy.md for measurements.

// Terrestrial Time of the Besselian epoch B1875.0, days from J2000.0: JD 2405889.258550475, from
// B = 1900 + (JD - 2415020.31352) / 365.242198781.
constexpr double kB1875TtDays = -45655.741449525;

// Constellation index (0..87, kConstellationAbbrev) of a direction in the mean equator and equinox of
// B1875.0: RA in hours (taken mod 24), declination in degrees. Roman's search: the first band whose
// RA range holds the RA and whose southern declination is at or below the declination. -1 only for a
// declination outside [-90, 90] or a non-finite input.
int ConstellationB1875(double raHours, double decDeg);

// The rotation from the mean ecliptic and equinox of date at `tt` (TT days from J2000.0) to the mean
// equator and equinox of B1875.0: the IAU 2006 mean obliquity of date, then the IAU 2006 precession
// to J2000.0 and back to B1875.0 (math/frames.h). m[row][column]: column c is the image of the c-th
// unit vector of the ecliptic frame.
struct Frame1875
{
    std::array<std::array<double, 3>, 3> m;
};
Frame1875 MeanEclipticToB1875(double tt);

// Constellation of a direction given on the mean ecliptic and equinox of date, radians.
int ConstellationOfMeanEcliptic(const Frame1875& frame, double meanLonRad, double latRad);

// The 13-sign zodiac's starts, mean longitude of date in [0, 2pi), radians: ZodiacStartMean(frame, k)
// is where the ecliptic of date enters sign k (0 Aries ... 8 Ophiuchus ... 12 Pisces,
// kZodiacConstellation), in closed form on the boundary it crosses there (constellations.cpp
// kZodiacStartEdges); ZodiacStartsMean writes all 13.
double ZodiacStartMean(const Frame1875& frame, int k);
void ZodiacStartsMean(const Frame1875& frame, std::array<double, kZodiacSignCount>& starts);

// The sign holding mean longitude meanLonRad, given the 13 mean starts: the start least far behind it,
// and how far behind, radians in [0, 2pi).
int ZodiacSignOf(const std::array<double, kZodiacSignCount>& starts, double meanLonRad,
                 double* offsetRad);

} // namespace mdc::astro

#endif
