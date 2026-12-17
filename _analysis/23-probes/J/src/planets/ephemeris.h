#pragma once
#ifndef MDC_PLANETS_EPHEMERIS_H
#define MDC_PLANETS_EPHEMERIS_H

#include "../math/frames.h"

namespace mdc::planets
{

// JPL's approximate Keplerian orbit for series 0..3 (Mercury, Venus, Earth-Moon barycentre, Mars):
// E. M. Standish, "Keplerian Elements for Approximate Positions of the Major Planets", Table 2a
// (3000 BC - 3000 AD, mean ecliptic and equinox of J2000), rotated to the ICRF equator with JPL's
// 23.43928 deg; heliocentric, au. tools/planets/kepler.py is the same computation; the data
// stores DE441 minus this, so the two must agree to rounding.
Vector3 KeplerIcrf(int series, double tdbJd);

// The same orbit's position and velocity (au, au/day). The velocity is the orbit's own motion; the
// slow drift of the elements, which it ignores, adds up to 3e-5 of it (Mars; 9e-6 for the Earth-Moon
// barycentre, the only series whose velocity is used, in the aberration: 0.26 m/s).
void KeplerIcrfState(int series, double tdbJd, Vector3& pos, Vector3& vel);

// Series `index`'s DE441 position (planet_data.h): barycentric, ICRF, au, at TDB Julian date
// `tdbJd`. False if the date is outside the data's coverage.
bool Barycentric(int index, double tdbJd, Vector3& out);

// The same, evaluated on the segment that contains `segmentJd` (which must be covered) — `tdbJd` may
// lie a little outside it. Differences taken this way stay on one polynomial, so a segment boundary
// (where neighbouring fits differ by up to the tolerance) never enters a derivative.
bool BarycentricOn(int index, double tdbJd, double segmentJd, Vector3& out);

// Position and velocity (au, au/day) at `tdbJd` on the segment of `segmentJd`, as BarycentricOn:
// the series' derivative, plus the Keplerian orbit's velocity for the inner bodies.
bool BarycentricState(int index, double tdbJd, double segmentJd, Vector3& pos, Vector3& vel);

} // namespace mdc::planets

#endif
