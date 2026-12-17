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

// Arcseconds in a full turn (360 × 3600), the modulus for the nutation arguments.
constexpr double kArcsecPerTurn = 1296000.0;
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

// Nutation in longitude (Δψ) and obliquity (Δε), both in ARCSECONDS, at Terrestrial Time `tt`.
//
// IAU 2000B: McCarthy & Luzum (2003), "An abridged model of the precession-nutation of the
// celestial pole", Celest. Mech. Dyn. Astr. 85, 37 — the same model NOVAS implements as `nu2000k`.
// APPROXIMATION, inherited deliberately and recorded here rather than silently: only the five
// largest lunisolar terms of that model are evaluated (arguments Ω, 2(F−D+Ω), 2(F+Ω), 2Ω, l′),
// not its full 77. The constant offsets −0.000135″ and +0.000388″ are IAU 2000B's own planetary
// bias, which the model publishes as fixed values rather than as a series.
void Nutation2000B(double tt, double& dpsiArcsec, double& depsArcsec);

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
