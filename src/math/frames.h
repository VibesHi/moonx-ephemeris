#pragma once
#ifndef MDC_MATH_FRAMES_H
#define MDC_MATH_FRAMES_H

namespace mdc
{

// Reference-frame conversions between the four frames this library computes in:
//
//   EQJ  mean equator and equinox of J2000
//   EQM  mean equator and equinox of date        (EQJ + precession)
//   EQD  true equator and equinox of date        (EQM + nutation)
//   ECT  true ecliptic and equinox of date       (EQD rotated by the true obliquity)
//
// Every rotation here is a pure function of Terrestrial Time; nothing is cached. The ephemeris
// this layer is transcribed from caches the nutation angles inside its time object, but that is
// only an optimization over a function of `tt` alone — recomputing yields the identical double.

// A geocentric Cartesian direction/position. Units are whatever the caller supplies (au for the
// Sun, Earth radii-free mean-distance units for the Moon); the rotations are unit-agnostic.
struct Vector3
{
    double x;
    double y;
    double z;
};

// A 3×3 rotation matrix, stored as its three rows. Applied by Rotate() below, which uses the
// transposed contraction the source rotations were written against — r0/r1/r2 are therefore the
// COLUMNS of the transform in the usual convention. Kept in the source's layout on purpose: the
// nine assignments in PrecessionRot/NutationRot are order-sensitive transcription, and rewriting
// them into the conventional orientation would be exactly the kind of "improvement" that silently
// transposes a frame.
struct RotationMatrix
{
    Vector3 r0;
    Vector3 r1;
    Vector3 r2;
};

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
//
// IAU 2006 (P03) precession angles ψ_A, ω_A, χ_A from Capitaine, Wallace & Chapront (2003),
// "Expressions for IAU 2000 precession quantities", A&A 412, 567, with ε0 = 84381.406″; composed
// as the four-rotation product R3(χ_A)·R1(−ω_A)·R3(−ψ_A)·R1(ε0), the same composition NOVAS uses.
RotationMatrix PrecessionRot(double tt, PrecessDir dir);

// Nutation matrix between the mean and true equator of date, at Terrestrial Time `tt`.
// The classical R1(−ε_true)·R3(−Δψ)·R1(ε_mean), on the IAU 2000B angles from math/nutation.h.
RotationMatrix NutationRot(double tt, PrecessDir dir);

// The same matrix from given angles (Δψ, mean and true obliquity), for a frame whose nutation is not
// the core's 5-term series: the planets module's, on the full IAU 2000B (math/nutation2000b.h).
struct EarthTilt;
RotationMatrix NutationRot(const EarthTilt& tilt, PrecessDir dir);

// Applies a rotation matrix to a vector.
Vector3 Rotate(const RotationMatrix& r, Vector3 v);

// Convenience wrappers: the two rotations above applied directly to a vector.
Vector3 Precess(Vector3 pos, double tt, PrecessDir dir);
Vector3 Nutate(Vector3 pos, double tt, PrecessDir dir);

// Ecliptic -> equatorial, both of the SAME equinox: a rotation about the x-axis by +obliquity.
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
