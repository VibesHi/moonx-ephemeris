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

// Bias and precession from ICRF. The first two rows also give the equinox
// and intermediate y-axis for the equation of the origins in astro.
RotationMatrix BiasPrecession(double tt, double dpsi, double deps)
{
    const double t = tt / 36525.0;
    // IAU 2006 Fukushima-Williams angles (IERS 2010 eq. 5.40), arcseconds -> radians; the nutation
    // is added to psi-bar and eps_A (IERS 2010 / Wallace & Capitaine 2006 section 2.1).
    const double gb =
        (-0.052928 +
         t * (10.556378 + t * (0.4932044 + t * (-0.00031238 + t * (-0.000002788 + t * 0.0000000260))))) *
        kArcsecToRad;
    const double pb =
        (84381.412819 +
         t * (-46.811016 + t * (0.0511268 + t * (0.00053289 + t * (-0.000000440 + t * -0.0000000176))))) *
        kArcsecToRad;
    const double psi =
        (-0.041775 +
         t * (5038.481484 + t * (1.5584175 + t * (-0.00018522 + t * (-0.000026452 + t * -0.0000000148)))) +
         dpsi) *
        kArcsecToRad;
    const double eps = mdc::MeanObliquityDeg(tt) * kDegToRad + deps * kArcsecToRad;
    const double cg = std::cos(gb), sg = std::sin(gb), cp = std::cos(pb), sp = std::sin(pb);
    const double cs = std::cos(psi), ss = std::sin(psi), ce = std::cos(eps), se = std::sin(eps);
    // Upsilon (equinox, top row) and y (middle row) of the classical NPB matrix — W&C 2006 eqs. 13-14.
    const Vector3 u = {cs * cg + ss * cp * sg, cs * sg - ss * cp * cg, -ss * sp};
    const double k = ce * cs * cp + se * sp;
    const Vector3 y = {ce * ss * cg - k * sg, ce * ss * sg + k * cg, ce * cs * sp - se * cp};
    const Vector3 z = {u.y * y.z - u.z * y.y, u.z * y.x - u.x * y.z, u.x * y.y - u.y * y.x};
    return {{u.x, y.x, z.x}, {u.y, y.y, z.y}, {u.z, y.z, z.z}};
}

static RotationMatrix Transposed(const RotationMatrix& a)
{
    return {{a.r0.x, a.r1.x, a.r2.x}, {a.r0.y, a.r1.y, a.r2.y}, {a.r0.z, a.r1.z, a.r2.z}};
}

RotationMatrix PrecessionRot(double tt, PrecessDir dir)
{
    // Remove the bias at J2000 because the input is already EQJ.
    const auto a = BiasPrecession(tt, 0, 0);
    const auto b = Transposed(BiasPrecession(0, 0, 0));
    const RotationMatrix p = {Rotate(a, b.r0), Rotate(a, b.r1), Rotate(a, b.r2)};
    return dir == PrecessDir::From2000 ? p : Transposed(p);
}

// Nutation matrix: the classical composition R1(−ε_true)·R3(−Δψ)·R1(ε_mean), expanded, on the
// position angles (math/nutation.h). NutationRot converts the angles to radians for sin and cos.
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
