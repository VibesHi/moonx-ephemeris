#pragma once
#ifndef MDC_ASTRO_SIDEREAL_H
#define MDC_ASTRO_SIDEREAL_H

namespace mdc::astro
{

// Greenwich apparent sidereal time in radians. The IAU 2006 expression is GST = ERA - EO (IERS
// Conventions 2010 eq. 5.30). The equation of the origins (EO) comes from the bias-precession-
// nutation matrix — Wallace & Capitaine (2006), "Precession-nutation procedures consistent with IAU
// 2006 resolutions", A&A 459, 981, eqs. (13)-(17) — the procedure IAU SOFA implements (iauGst06a).
//
//   ERA   Earth Rotation Angle, IAU 2000 (IERS 2010 eq. 5.15)
//   EO    s - atan2(y.Sigma, Upsilon.Sigma), from the IAU 2006 Fukushima-Williams precession angles
//         (IERS 2010 eq. 5.40) with the nutation added to psi-bar and eps_A, and the CIO locator s from
//         IERS 2010 Table 5.2d (s + XY/2 series, IAU 2006 precession)
//   nutation: the full IAU 2000B model (math/nutation2000b.h) in place of IAU 2000A, which it
//         follows within 1 mas over 1995-2050 (IERS 2010 section 5.5.1)
//
// For clock comparisons with SOFA, see "Clocks, chart angles and astrology" in docs/accuracy.md.
//
// The library reads the input as UT1 (`ut`) and derives Terrestrial Time (`tt`) using Delta T.
// Both are in days from J2000.0. The library uses TT for the fundamental arguments where the
// IERS expressions call for TDB (IERS 2010 section 5.7).
double EarthRotationAngle(double ut);
double EquationOfOrigins(double tt);
double Gast2006(double ut, double tt); // ERA - EO, reduced to [0, 2pi)

// Supply arcseconds explicitly to use the chart frame instead of the standalone clock model.
double EquationOfOrigins(double tt, double dpsiArcsec, double depsArcsec);
double Gast2006(double ut, double tt, double dpsiArcsec, double depsArcsec);

} // namespace mdc::astro

#endif
