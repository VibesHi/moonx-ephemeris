#pragma once
#ifndef MDC_ASTRO_LUNAR_NODE_H
#define MDC_ASTRO_LUNAR_NODE_H

#include <array>

namespace mdc::astro
{

// Mean longitude of the Moon's ascending node Omega, radians in [0, 2pi), referred to the mean equinox
// of date, at Terrestrial Time `tt` (days from J2000.0): IERS Conventions 2010 eq. 5.43 (Simon et al.
// 1994), the Delaunay argument F5 — the same polynomial as SOFA's iauFaom03.
double MeanNodeLongitude(double tt);
// d(Omega)/dt, radians per TT day (negative: the node regresses), from the same polynomial.
double MeanNodeRate(double tt);

// Mean (kind 0) or osculating (kind 1) apogee element, radians before wrapping.
double ApogeeLongitude(double tt, int kind);
// Geometric direction from the geocentre on true axes of date, before longitude wrapping.
void ApogeeDirection(double tt, int kind, double& longitude, double& latitude);

// The osculating ascending node of an orbit: where the plane through the origin spanned by the
// position r and velocity v crosses the reference plane z = 0, as a longitude in [0, 2pi), and the
// rate at which that longitude moves given the acceleration a (radians per unit of the time in which
// v and a are expressed). h = r x v is the orbit normal; its time derivative is r x a, so the rate is
// the exact derivative of the longitude along the path r(t). Any consistent units.
void OsculatingNode(const std::array<double, 3>& r, const std::array<double, 3>& v,
                    const std::array<double, 3>& a, double& lonRad, double& rate);

} // namespace mdc::astro

#endif
