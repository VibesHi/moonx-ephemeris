#pragma once
#ifndef MDC_PLANETS_EPHEMERIS_H
#define MDC_PLANETS_EPHEMERIS_H

#include "../math/frames.h"

namespace mdc::planets
{

// JPL's approximate Keplerian orbit for series 0..3 (Mercury, Venus, Earth-Moon barycentre, Mars):
// E. M. Standish, "Keplerian Elements for Approximate Positions of the Major Planets", Table 2a
// (3000 BC - 3000 AD, mean ecliptic and equinox of J2000), rotated to the ICRF equator with JPL's
// 23.43928 deg. Heliocentric, au. The generator fits DE441 minus the orbit computed by
// tools/planets/kepler.py, so this function must match that calculation to rounding.
Vector3 KeplerIcrf(int series, double tdbJd);

// The same orbit's position and velocity (au, au/day). The velocity calculation uses the rate of
// change of mean anomaly and holds the semimajor axis, eccentricity and orbital orientation fixed.
void KeplerIcrfState(int series, double tdbJd, Vector3& pos, Vector3& vel);

// Barycentric ICRF position (au) of series `index` (planet_data.h) at TDB Julian date `tdbJd`.
// The Chebyshev fits use JPL Horizons for small bodies and JPL DE441 for the planets.
// Returns false if the date is outside the series' coverage.
bool Barycentric(int index, double tdbJd, Vector3& out);

// The same, evaluated on the segment that contains `segmentJd` (which must be covered) — `tdbJd` may
// lie a little outside it. Reuse `segmentJd` for both points of a finite difference to keep any
// jump between neighbouring fits out of the derivative.
bool BarycentricOn(int index, double tdbJd, double segmentJd, Vector3& out);

// Position and velocity (au, au/day) at `tdbJd` on the segment of `segmentJd`, as BarycentricOn:
// the series' derivative, plus the Keplerian orbit's velocity for the inner bodies.
bool BarycentricState(int index, double tdbJd, double segmentJd, Vector3& pos, Vector3& vel);

} // namespace mdc::planets

#endif
