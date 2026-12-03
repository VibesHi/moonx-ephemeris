#pragma once
#ifndef MDC_ASTRO_SIDEREAL_H
#define MDC_ASTRO_SIDEREAL_H

namespace mdc::astro
{

// Apparent (Greenwich) sidereal time, RADIANS, the IAU 2006 way: GST = ERA - EO (IERS Conventions
// 2010 eq. 5.30), with the equation of the origins EO computed rigorously from the bias-precession-
// nutation matrix — Wallace & Capitaine (2006), "Precession-nutation procedures consistent with IAU
// 2006 resolutions", A&A 459, 981, eqs. (13)-(17) — the procedure IAU SOFA implements (iauGst06a).
//
//   ERA   Earth Rotation Angle, IAU 2000 (IERS 2010 eq. 5.15)
//   EO    s - atan2(y.Sigma, Upsilon.Sigma), from the IAU 2006 Fukushima-Williams precession angles
//         (IERS 2010 eq. 5.40) with the nutation added to psi-bar and eps_A, and the CIO locator s from
//         IERS 2010 Table 5.2d (s + XY/2 series, IAU 2006 precession)
//   nutation: the FULL IAU 2000B (math/nutation2000b.h) in place of IAU 2000A — within 1 mas of it
//         over 1995-2050 (IERS 2010 section 5.5.1; SOFA's iauNut00b, which this matches, gives
//         1.001 mas at most)
//
// Why not the shorter series form GST = ERA + polynomial + dpsi cos(eps) + complementary terms (IERS
// Table 5.2e)? Measured against SOFA's Gst06a it is <= 0.015" in 1500-2500 but departs by up to 143"
// at -2000, where its fifth-degree polynomial no longer represents the precession in right ascension;
// the matrix form tracks SOFA across the whole supported domain (_analysis/16 section 13).
//
// `ut` is UT1 days from J2000.0 (the library takes UTC for UT1: |DUT1| <= 0.9 s, as mdcGmst does);
// `tt` is Terrestrial Time days from J2000.0 (TDB taken for TT: < 2 ms).
double EarthRotationAngle(double ut);
double EquationOfOrigins(double tt);
double Gast2006(double ut, double tt); // ERA - EO, reduced to [0, 2pi)

// The same, given the nutation at `tt` (arcseconds, Nutation2000BFull), for callers that also need
// it — the chart angles take their true obliquity from the same evaluation. The one-argument forms
// above call these, so both give bit-identical results.
double EquationOfOrigins(double tt, double dpsiArcsec, double depsArcsec);
double Gast2006(double ut, double tt, double dpsiArcsec, double depsArcsec);

} // namespace mdc::astro

#endif
