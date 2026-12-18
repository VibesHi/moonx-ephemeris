#pragma once
#ifndef MDC_MATH_FRAMES_H
#define MDC_MATH_FRAMES_H

namespace mdc
{

// Selected reference frames used by these conversions
//
//   EQJ  mean equator and equinox of J2000
//   EQM  mean equator and equinox of date        (EQJ + precession)
//   EQD  true equator and equinox of date        (EQM + nutation)
//   ECT  true ecliptic and equinox of date       (EQD rotated by the true obliquity)
//
// The transforms are stateless and depend only on their arguments. The `tt` overload of
// NutationRot computes Earth tilt on each call.

// A Cartesian vector. Rotations preserve the caller's units.
struct Vector3
{
    double x;
    double y;
    double z;
};

// A 3×3 rotation matrix with columns r0, r1 and r2.
// Rotate() computes v.x * r0 + v.y * r1 + v.z * r2. PrecessionRot and NutationRot fill the nine
// entries in this layout; writing them as rows would transpose the frame.
struct RotationMatrix
{
    Vector3 r0;
    Vector3 r1;
    Vector3 r2;
};

// ICRF to date. TT days and nutation in arcseconds (zero for the mean equator).
RotationMatrix BiasPrecession(double tt, double dpsi, double deps);

// Which way a precession/nutation rotation runs.
//   From2000: J2000 mean equator (EQJ) -> of-date  (precession: EQJ->EQM; nutation: EQM->EQD)
//   Into2000: of-date -> J2000 mean equator (EQJ)  (nutation: EQD->EQM; precession: EQM->EQJ)
// The names come from the paired use of the two rotations; a nutation alone never touches J2000.
enum class PrecessDir
{
    From2000,
    Into2000
};

// Precession matrix between EQJ and the mean equator of date, at Terrestrial Time `tt` (days from
// J2000).
// IAU 2006 Fukushima-Williams angles with the J2000 frame bias removed.
RotationMatrix PrecessionRot(double tt, PrecessDir dir);

// Nutation matrix between the mean and true equator of date, at Terrestrial Time `tt`.
// R1(−ε_true)·R3(−Δψ)·R1(ε_mean) using the common position model.
RotationMatrix NutationRot(double tt, PrecessDir dir);

// The same matrix given an existing evaluation of Earth tilt.
struct EarthTilt;
RotationMatrix NutationRot(const EarthTilt& tilt, PrecessDir dir);

// Applies a rotation matrix to a vector.
Vector3 Rotate(const RotationMatrix& r, Vector3 v);

// Convenience wrappers: the two rotations above applied directly to a vector.
Vector3 Precess(Vector3 pos, double tt, PrecessDir dir);
Vector3 Nutate(Vector3 pos, double tt, PrecessDir dir);

// Ecliptic -> equatorial of the same equinox (rotation about the x-axis by +obliquity).
// Pass the mean obliquity to go ECM -> EQM, the true obliquity to go ECT -> EQD.
// `obliquityDeg` is in degrees, matching EarthTilt's mobl/tobl.
Vector3 EclipticToEquatorial(double obliquityDeg, Vector3 ecl);

// Equatorial -> ecliptic of the same equinox (rotation about x by −obliquity), plus the spherical
// angles that come with it.
struct EclipticCoords
{
    Vector3 vec;
    double elon; // ecliptic longitude, degrees in [0, 360]
    double elat; // ecliptic latitude, degrees in [−90, +90]
};

EclipticCoords EquatorialToEcliptic(Vector3 pos, double obliquityDeg);

} // namespace mdc

#endif
