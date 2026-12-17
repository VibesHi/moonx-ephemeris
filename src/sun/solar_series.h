#pragma once
#ifndef MDC_SUN_SOLAR_SERIES_H
#define MDC_SUN_SOLAR_SERIES_H

#include "../math/frames.h"

namespace mdc
{

// The Sun's ecliptic spherical coordinates as SunBeforeNutation returns them.
struct SolarSeries
{
    double lonRad;   // ecliptic longitude, radians in [0, 2π)
    double latRad;   // ecliptic latitude, radians
    double radiusAu; // distance, astronomical units
};

// The Sun's geocentric position in ECT: the TRUE ecliptic and equinox of date.
struct SolarEcliptic
{
    double lonDeg; // ecliptic longitude, degrees in [0, 360]
    double latDeg; // ecliptic latitude, degrees in [−90, +90]
    double distAu; // geocentric distance, au — the length of vecAu
    Vector3 vecAu; // the same position as an ECT Cartesian vector, au
};

// Apparent geocentric λ, β and retarded distance (radians, au) on the mean ecliptic
// of date. The DE441 fit includes aberration and light travel. TT days from J2000.
SolarSeries SunBeforeNutation(double tt);

// Same place on true axes, including the Cartesian vector. UT days from J2000.
SolarEcliptic ApparentSunEcliptic(double ut);

} // namespace mdc

#endif
