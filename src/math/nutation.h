#pragma once
#ifndef MDC_MATH_NUTATION_H
#define MDC_MATH_NUTATION_H

namespace mdc
{

// ---------------------------------------------------------------------------------------------
// Angle units shared by the frame layer.
// ---------------------------------------------------------------------------------------------

// Radians per arcsecond: π / (180 × 3600).
constexpr double kArcsecToRad = 4.848136811095359935899141e-6;
// Radians per degree: π / 180.
constexpr double kDegToRad = 0.017453292519943296;
// Degrees per radian: 180 / π.
constexpr double kRadToDeg = 57.295779513082321;

// Mean obliquity of the ecliptic, in degrees, at Terrestrial Time `tt` (days from J2000).
//
// IAU 2006 (P03) precession: Capitaine, Wallace & Chapront (2003), "Expressions for IAU 2000
// precession quantities", A&A 412, 567 — the ε_A polynomial, with ε0 = 84381.406″.
double MeanObliquityDeg(double tt);

// Nutation in longitude and obliquity for apparent positions, in arcseconds at Terrestrial Time
// `tt` (days from J2000). Like Nutation2000BFull, this uses all 77 IAU 2000B terms and the fixed
// planetary offsets. It replaces the linear Delaunay arguments with polynomials and applies the
// IAU 2006 adjustment.
void PositionNutation(double tt, double& dpsiArcsec, double& depsArcsec);

// Earth's orientation angles at one instant. NutationRot takes an EarthTilt.
// EclipticToEquatorial and EquatorialToEcliptic take an obliquity in degrees.
struct EarthTilt
{
    double dpsi; // nutation in longitude, arcseconds
    double deps; // nutation in obliquity, arcseconds
    double mobl; // mean obliquity of date, degrees
    double tobl; // true obliquity of date, degrees (mean + Δε)
};

// Mean and true obliquity plus the nutation angles at Terrestrial Time `tt`.
EarthTilt EarthTiltAt(double tt);

} // namespace mdc

#endif
