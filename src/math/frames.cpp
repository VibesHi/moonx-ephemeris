#include "frames.h"
#include "nutation.h"
#include <cmath>

namespace mdc
{

// Brace-initializing Vector3 would need C++20 designated initializers to satisfy clang-tidy; this
// keeps the matrix assignments below readable as the nine-element transcription they are.
static Vector3 MakeVector(double x, double y, double z)
{
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

// IAU 2006 (P03) precession, per Capitaine, Wallace & Chapront (2003), A&A 412, 567 (eq. 37):
//
//   ψ_A =  5038.481507″ t − 1.0790069″ t² − 0.00114045″ t³ + 0.000132851″ t⁴ − 0.0000000951″ t⁵
//   ω_A =  ε0 − 0.025754″ t + 0.0512623″ t² − 0.00772503″ t³ − 0.000000467″ t⁴ + 0.0000003337″ t⁵
//   χ_A = 10.556403″ t − 2.3814292″ t² − 0.00121197″ t³ + 0.000170663″ t⁴ − 0.0000000560″ t⁵
//
// with ε0 = 84381.406″ and t in Julian centuries of TT from J2000. The nine matrix elements below
// are the expanded product R3(χ_A)·R1(−ω_A)·R3(−ψ_A)·R1(ε0) — the same expansion NOVAS carries —
// written out term by term rather than as matrix multiplications so that the arithmetic, and hence
// the last bit of every element, is the one this library has always produced.
RotationMatrix PrecessionRot(double tt, PrecessDir dir)
{
    RotationMatrix rotation;
    double xx, yx, zx, xy, yy, zy, xz, yz, zz;
    double t, psia, omegaa, chia, sa, ca, sb, cb, sc, cc, sd, cd;
    double eps0 = 84381.406;

    t = tt / 36525;

    psia = (((((-0.0000000951 * t + 0.000132851) * t - 0.00114045) * t - 1.0790069) * t + 5038.481507) * t);

    omegaa =
        (((((+0.0000003337 * t - 0.000000467) * t - 0.00772503) * t + 0.0512623) * t - 0.025754) * t + eps0);

    chia = (((((-0.0000000560 * t + 0.000170663) * t - 0.00121197) * t - 2.3814292) * t + 10.556403) * t);

    eps0 = eps0 * kArcsecToRad;
    psia = psia * kArcsecToRad;
    omegaa = omegaa * kArcsecToRad;
    chia = chia * kArcsecToRad;

    sa = sin(eps0);
    ca = cos(eps0);
    sb = sin(-psia);
    cb = cos(-psia);
    sc = sin(-omegaa);
    cc = cos(-omegaa);
    sd = sin(chia);
    cd = cos(chia);

    xx = cd * cb - sb * sd * cc;
    yx = cd * sb * ca + sd * cc * cb * ca - sa * sd * sc;
    zx = cd * sb * sa + sd * cc * cb * sa + ca * sd * sc;
    xy = -sd * cb - sb * cd * cc;
    yy = -sd * sb * ca + cd * cc * cb * ca - sa * cd * sc;
    zy = -sd * sb * sa + cd * cc * cb * sa + ca * cd * sc;
    xz = sb * sc;
    yz = -sc * cb * ca - sa * cc;
    zz = -sc * cb * sa + cc * ca;

    if (dir == PrecessDir::Into2000)
    {
        // Rotation from the equator of date to J2000.0.
        rotation.r0 = MakeVector(xx, yx, zx);
        rotation.r1 = MakeVector(xy, yy, zy);
        rotation.r2 = MakeVector(xz, yz, zz);
    }
    else
    {
        // Rotation from J2000.0 to the equator of date.
        rotation.r0 = MakeVector(xx, xy, xz);
        rotation.r1 = MakeVector(yx, yy, yz);
        rotation.r2 = MakeVector(zx, zy, zz);
    }

    return rotation;
}

// Nutation matrix: the classical composition R1(−ε_true)·R3(−Δψ)·R1(ε_mean), expanded, on the
// IAU 2000B angles (math/nutation.h). Δψ enters in radians, both obliquities in radians.
RotationMatrix NutationRot(double tt, PrecessDir dir)
{
    return NutationRot(EarthTiltAt(tt), dir);
}

RotationMatrix NutationRot(const EarthTilt& tilt, PrecessDir dir)
{
    RotationMatrix rotation;
    double oblm, oblt, psi, cobm, sobm, cobt, sobt, cpsi, spsi;
    double xx, yx, zx, xy, yy, zy, xz, yz, zz;

    oblm = tilt.mobl * kDegToRad;
    oblt = tilt.tobl * kDegToRad;
    psi = tilt.dpsi * kArcsecToRad;
    cobm = cos(oblm);
    sobm = sin(oblm);
    cobt = cos(oblt);
    sobt = sin(oblt);
    cpsi = cos(psi);
    spsi = sin(psi);

    xx = cpsi;
    yx = -spsi * cobm;
    zx = -spsi * sobm;
    xy = spsi * cobt;
    yy = cpsi * cobm * cobt + sobm * sobt;
    zy = cpsi * sobm * cobt - cobm * sobt;
    xz = spsi * sobt;
    yz = cpsi * cobm * sobt - sobm * cobt;
    zz = cpsi * sobm * sobt + cobm * cobt;

    if (dir == PrecessDir::From2000)
    {
        // Add nutation: mean equator of date (EQM) -> true equator of date (EQD).
        rotation.r0 = MakeVector(xx, xy, xz);
        rotation.r1 = MakeVector(yx, yy, yz);
        rotation.r2 = MakeVector(zx, zy, zz);
    }
    else
    {
        // Remove nutation: true equator of date (EQD) -> mean equator of date (EQM).
        rotation.r0 = MakeVector(xx, yx, zx);
        rotation.r1 = MakeVector(xy, yy, zy);
        rotation.r2 = MakeVector(xz, yz, zz);
    }

    return rotation;
}

Vector3 Rotate(const RotationMatrix& r, Vector3 v)
{
    Vector3 out;
    out.x = r.r0.x * v.x + r.r1.x * v.y + r.r2.x * v.z;
    out.y = r.r0.y * v.x + r.r1.y * v.y + r.r2.y * v.z;
    out.z = r.r0.z * v.x + r.r1.z * v.y + r.r2.z * v.z;
    return out;
}

Vector3 Precess(Vector3 pos, double tt, PrecessDir dir)
{
    return Rotate(PrecessionRot(tt, dir), pos);
}

Vector3 Nutate(Vector3 pos, double tt, PrecessDir dir)
{
    return Rotate(NutationRot(tt, dir), pos);
}

// Rotation about the x-axis (the equinox direction, common to both frames) by +ε.
Vector3 EclipticToEquatorial(double obliquityDeg, Vector3 ecl)
{
    const double oblRad = obliquityDeg * kDegToRad;
    const double cosObl = cos(oblRad);
    const double sinObl = sin(oblRad);

    Vector3 equ;
    equ.x = ecl.x;
    equ.y = ecl.y * cosObl - ecl.z * sinObl;
    equ.z = ecl.y * sinObl + ecl.z * cosObl;
    return equ;
}

// Rotation about the x-axis by −ε, and the spherical angles of the result.
EclipticCoords EquatorialToEcliptic(Vector3 pos, double obliquityDeg)
{
    EclipticCoords ecl;
    const double obliqRadians = obliquityDeg * kDegToRad;
    const double cosOb = cos(obliqRadians);
    const double sinOb = sin(obliqRadians);
    double xyproj;

    ecl.vec.x = +pos.x;
    ecl.vec.y = +pos.y * cosOb + pos.z * sinOb;
    ecl.vec.z = -pos.y * sinOb + pos.z * cosOb;

    xyproj = hypot(ecl.vec.x, ecl.vec.y);
    if (xyproj > 0.0)
    {
        ecl.elon = kRadToDeg * atan2(ecl.vec.y, ecl.vec.x);
        if (ecl.elon < 0.0) ecl.elon += 360.0;
    }
    else
        ecl.elon = 0.0;

    ecl.elat = kRadToDeg * atan2(ecl.vec.z, xyproj);
    return ecl;
}

} // namespace mdc
