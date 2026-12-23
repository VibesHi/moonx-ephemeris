#pragma once
#ifndef MDC_MOON_LUNAR_SERIES_H
#define MDC_MOON_LUNAR_SERIES_H

namespace mdc
{

// The Moon's geocentric position in the frame of the mean ecliptic and equinox of date (ECM).
struct LunarSeries
{
    double lonRad; // geocentric ecliptic longitude λ, radians
    double latRad; // geocentric ecliptic latitude β, radians
    double distAu; // geocentric distance, astronomical units
};

// Offsets in radians to the Moon's mean longitude l0, mean anomaly l, argument of latitude F
// and mean elongation D. The series adds them after evaluating the argument polynomials.
struct LunarArgumentOffsets
{
    double l0, l, f, d;
    double e; // added to the eccentricity factor of the Sun's anomaly
};

// Evaluates the lunar series with the supplied offsets at `centuriesTt`, Julian centuries of
// Terrestrial Time from J2000 (tt / 36525). CalcLunarSeries wraps longitude to [0, 2π).
//
// The *Improved Lunar Ephemeris* (1954) is based on E. W. Brown's lunar theory. The series
// follows the compact form published by O. Montenbruck and T. Pfleger in *Astronomy on the
// Personal Computer* (Springer). The base series in lunar_series.cpp is transcribed from
// Don Cross's Astronomy Engine (see THIRD_PARTY_NOTICES.md).
//
// The 104 periodic terms in l, l′, F and D contribute to longitude, the latitude argument S
// and amplitude Γ, and sine parallax. Ten more terms give the N component of latitude. The series
// also includes long-period terms in the arguments and 11 planetary terms in longitude.
//
// With zero offsets, tests/oracle_tests.cpp compares EclipticGeoMoon's true ecliptic longitude,
// latitude and distance with Astronomy Engine's results at the same TT and Earth tilt.
// Only MDC_ORACLE_STRICT builds require bitwise equality for latitude and distance and a zero
// longitude difference modulo 360°.
//
// Each call keeps its working state on the stack, so calls can run concurrently.
LunarSeries CalcLunarSeries(double centuriesTt, const LunarArgumentOffsets& offsets);

// Returns the DE441-fitted offsets to l0, l, F, D and the eccentricity factor.
LunarArgumentOffsets LunarArgumentFit(double centuriesTt);

// The Moon's geocentric position in the frame of the true ecliptic and equinox of date (ECT).
// EclipticGeoMoon(tt) returns the fitted geometric range at reception. With explicit offsets,
// it returns the range from CalcLunarSeries.
struct MoonEcliptic
{
    double lonDeg; // ecliptic longitude, degrees in [0, 360]
    double latDeg; // ecliptic latitude, degrees in [−90, +90]
    double distAu; // geocentric distance, astronomical units
};

// Returns apparent direction before nutation and geometric range at reception for `tt` in
// TT days from J2000. MoonBeforeNutation uses the offsets from LunarArgumentFit, then
// adds the residual fit to JPL DE441 for longitude, latitude and range. The resulting longitude
// can fall outside [0, 2π) because the function does not wrap it again.
// See docs/accuracy.md for measured errors in the final lunar position.
LunarSeries MoonBeforeNutation(double tt);

// Both overloads apply nutation to the direction at `tt` (TT days from J2000) and preserve range.
// This overload adds nutation in longitude to the result of MoonBeforeNutation and wraps longitude.
MoonEcliptic EclipticGeoMoon(double tt);

// With explicit offsets, the rotation takes the CalcLunarSeries direction through the mean and
// true equatorial frames of date. This overload bypasses the DE441 residual fit.
MoonEcliptic EclipticGeoMoon(double tt, const LunarArgumentOffsets& offsets);

} // namespace mdc

#endif
