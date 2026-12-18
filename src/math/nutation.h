#pragma once
#ifndef MDC_MATH_NUTATION_H
#define MDC_MATH_NUTATION_H

namespace mdc
{

// ---------------------------------------------------------------------------------------------
// Angle units shared by the frame layer.
//
// These are the literals the ephemeris this layer is transcribed from uses, kept to the digit so
// that every ported expression parses to the same double and the port is checkable by bit
// equality rather than by tolerance. Duplicating a constant is normally a defect, so: math/utils.h
// spells π/180 as Deg() = 0.78539816339744830962/45.0, and that was MEASURED to be the same double
// as kDegToRad below, bit for bit (0.017453292519943295474). They are interchangeable; the frame
// layer keeps the source's spelling anyway, because "the literal the transcription was checked
// against" is the property that makes the port auditable, and the two can be collapsed once the
// port is finished and the vendored reference is gone.
// ---------------------------------------------------------------------------------------------

// Radians per arcsecond: π / (180 × 3600).
constexpr double kArcsecToRad = 4.848136811095359935899141e-6;
// Radians per degree: π / 180.
constexpr double kDegToRad = 0.017453292519943296;
// Degrees per radian: 180 / π.
constexpr double kRadToDeg = 57.295779513082321;

// Mean obliquity of the ecliptic, in DEGREES, at Terrestrial Time `tt` (days from J2000).
//
// IAU 2006 (P03) precession: Capitaine, Wallace & Chapront (2003), "Expressions for IAU 2000
// precession quantities", A&A 412, 567 — the ε_A polynomial, with ε0 = 84381.406″.
double MeanObliquityDeg(double tt);

// Shared position model. Polynomial Delaunay arguments, truncated luni-solar series,
// fixed planetary offsets and IAU 2006 adjustment. Returns arcseconds at TT.
void PositionNutation(double tt, double& dpsiArcsec, double& depsArcsec);

// The Earth's orientation angles at one instant, in the units the rotations below consume.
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
