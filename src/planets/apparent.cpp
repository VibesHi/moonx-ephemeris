#include "apparent.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include "../math/nutation2000b.h"
#include "../moon/lunar_series.h"
#include "../sun/solar_series.h"
#include "ephemeris.h"
#include "planet_data.h"

#include <cmath>

namespace mdc::planets
{

namespace
{

constexpr double kPi = 3.14159265358979323846;
constexpr double kDegToRad = kPi / 180.0;
constexpr double kJ2000Jd = 2451545.0;
// DE441's constants (header.441, GROUP 1041): the astronomical unit and the Earth/Moon mass ratio.
constexpr double kAuKm = 149597870.7;
constexpr double kEarthMoonMassRatio = 81.3005682214972154;
// The speed of light, au/day (IAU 2009 defining constants), and the Sun's Schwarzschild radius,
// 2 GM / c^2, au — IAU SOFA's SRS, used by iauLd / iauAb.
constexpr double kSpeedOfLightAuPerDay = 173.1446326846693;
constexpr double kSunSchwarzschildAu = 1.97412574336e-8;
// SOFA's deflection limiter for the Sun as seen from the Earth (iauLdn's documentation: bm = 1,
// dl = 6e-6): it tapers the deflection to zero for a body almost exactly behind the Sun.
constexpr double kSunDeflectionLimiter = 6e-6;
// Light-time iterations: three reach far below a microarcsecond for every body.
constexpr int kLightTimeSteps = 3;

Vector3 Vec(double x, double y, double z)
{
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

Vector3 Sub(Vector3 a, Vector3 b)
{
    return Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

double Dot(Vector3 a, Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vector3 Cross(Vector3 a, Vector3 b)
{
    return Vec(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

Vector3 Scale(Vector3 a, double s)
{
    return Vec(a.x * s, a.y * s, a.z * s);
}

double Norm(Vector3 a)
{
    return std::sqrt(Dot(a, a));
}

// The inverse of a rotation (math/frames.h stores a matrix's columns as r0, r1, r2).
RotationMatrix Transpose(const RotationMatrix& r)
{
    RotationMatrix t;
    t.r0 = Vec(r.r0.x, r.r1.x, r.r2.x);
    t.r1 = Vec(r.r0.y, r.r1.y, r.r2.y);
    t.r2 = Vec(r.r0.z, r.r1.z, r.r2.z);
    return t;
}

// The frame of date at `tt`, computed once per position: the core's IAU 2006 precession and mean
// obliquity, with the FULL IAU 2000B nutation (math/nutation2000b.h) rather than the core's 5-term
// truncation. A station is where the longitude's rate changes sign, and the terms the truncation
// leaves out change the rate by up to ~0.05"/day: tens of minutes of an outer planet's station
// (_analysis/16 section 22.7).
struct Frame
{
    RotationMatrix precession; // EQJ -> EQM
    RotationMatrix nutation;   // EQM -> EQD
    EarthTilt tilt;
};

Frame FrameAt(double tt)
{
    Frame f;
    Nutation2000BFull(tt, f.tilt.dpsi, f.tilt.deps);
    f.tilt.mobl = MeanObliquityDeg(tt);
    f.tilt.tobl = f.tilt.mobl + f.tilt.deps / 3600.0;
    f.precession = PrecessionRot(tt, PrecessDir::From2000);
    f.nutation = NutationRot(f.tilt, PrecessDir::From2000);
    return f;
}

// The core Moon's geocentric position in EQJ, au: the lunar series' own mean ecliptic of date (with
// its DE441 correction), to the mean equator by the mean obliquity, then precessed back to J2000 —
// the same frames EclipticGeoMoon uses, without the nutation it would add and this would remove.
Vector3 MoonEqj(double tt, const Frame& f)
{
    const double centuries = tt / 36525.0;
    const LunarSeries m = CalcLunarSeries(centuries, LunarArgumentCorrection(centuries));
    Vector3 ecm;
    ecm.x = m.distAu * std::cos(m.latRad) * std::cos(m.lonRad);
    ecm.y = m.distAu * std::cos(m.latRad) * std::sin(m.lonRad);
    ecm.z = m.distAu * std::sin(m.latRad);
    return Rotate(Transpose(f.precession), EclipticToEquatorial(f.tilt.mobl, ecm));
}

// Half-step of the Moon's velocity by central difference, days. The truncation error is ~4e-6 of the
// velocity, and keeping the frame of `tt` for both points (the precession moves 50"/year) ~1e-9.
constexpr double kMoonVelocityHalfStepDays = 1.0 / 48.0;

// The Earth's barycentric position and velocity at `tt`, au and au/day, each lookup on the segment
// it would use at tt + shift (apparent.h). The velocity includes the Earth's monthly motion about the
// Earth-Moon barycentre (12 m/s): only 0.009" of aberration, but its rate would move a slow
// planet's station by up to ~100 s.
bool EarthState(double tt, double shift, const Frame& f, Vector3& pos, Vector3& vel)
{
    Vector3 emb, embVel;
    if (!BarycentricState(kEarthMoonBarycentre, tt + kJ2000Jd, tt + kJ2000Jd + shift, emb, embVel)) return false;
    const double share = 1.0 / (1.0 + kEarthMoonMassRatio);
    pos = Sub(emb, Scale(MoonEqj(tt, f), share));
    const Vector3 moonVel = Scale(Sub(MoonEqj(tt + kMoonVelocityHalfStepDays, f), MoonEqj(tt - kMoonVelocityHalfStepDays, f)),
                                  1.0 / (2.0 * kMoonVelocityHalfStepDays));
    vel = Sub(embVel, Scale(moonVel, share));
    return true;
}

// Light time: the body where it was one light time earlier, P(t - tau), seen from E(t). Returns the
// astrometric vector and the body's barycentric position at t - tau.
bool LightTime(int index, double tt, double shift, Vector3 earth, Vector3& astrometric, Vector3& body)
{
    double tau = 0.0;
    for (int i = 0; i < kLightTimeSteps; ++i)
    {
        const double jd = tt + kJ2000Jd - tau;
        if (!BarycentricOn(index, jd, jd + shift, body)) return false;
        astrometric = Sub(body, earth);
        tau = Norm(astrometric) / kSpeedOfLightAuPerDay;
    }
    return true;
}

} // namespace

bool Astrometric(int index, double tt, Vector3& out)
{
    return Astrometric(index, tt, tt, out);
}

bool Astrometric(int index, double tt, double anchorTt, Vector3& out)
{
    const Frame f = FrameAt(tt);
    Vector3 earth, vel, body;
    return EarthState(tt, anchorTt - tt, f, earth, vel) && LightTime(index, tt, anchorTt - tt, earth, out, body);
}

bool ApparentEcliptic(int index, double tt, Apparent& out)
{
    return ApparentEcliptic(index, tt, tt, out);
}

bool ApparentEcliptic(int index, double tt, double anchorTt, Apparent& out)
{
    const double shift = anchorTt - tt;
    const Frame f = FrameAt(tt);
    Vector3 earth, v, astrometric, body;
    if (!EarthState(tt, shift, f, earth, v) || !LightTime(index, tt, shift, earth, astrometric, body)) return false;
    const double dist = Norm(astrometric);

    // The Sun, for the deflection: the barycentric Earth minus the core's heliocentric Earth.
    const Vector3 sun = Sub(earth, EarthHeliocentricEqj(tt));

    // Light deflection by the Sun (IAU SOFA iauLd with bm = 1): p the body's direction from the
    // Earth, q from the Sun, e the Earth's from the Sun, em the Sun-Earth distance.
    const Vector3 p = Scale(astrometric, 1.0 / dist);
    const Vector3 sunToBody = Sub(body, sun), sunToEarth = Sub(earth, sun);
    const Vector3 q = Scale(sunToBody, 1.0 / Norm(sunToBody));
    const double em = Norm(sunToEarth);
    const Vector3 e = Scale(sunToEarth, 1.0 / em);
    const Vector3 qpe = Vec(q.x + e.x, q.y + e.y, q.z + e.z);
    const double w = kSunSchwarzschildAu / em / std::fmax(Dot(q, qpe), kSunDeflectionLimiter);
    const Vector3 peq = Cross(p, Cross(e, q));
    const Vector3 deflected = Vec(p.x + w * peq.x, p.y + w * peq.y, p.z + w * peq.z);

    // Annual aberration (IAU SOFA iauAb): the Earth's barycentric velocity in units of c.
    const Vector3 vc = Scale(v, 1.0 / kSpeedOfLightAuPerDay);
    const double bm1 = std::sqrt(1.0 - Dot(vc, vc));
    const double pdv = Dot(deflected, vc);
    const double w1 = 1.0 + pdv / (1.0 + bm1), w2 = kSunSchwarzschildAu / em;
    const Vector3 aberrated = Vec(deflected.x * bm1 + w1 * vc.x + w2 * (vc.x - pdv * deflected.x),
                                  deflected.y * bm1 + w1 * vc.y + w2 * (vc.y - pdv * deflected.y),
                                  deflected.z * bm1 + w1 * vc.z + w2 * (vc.z - pdv * deflected.z));

    // EQJ -> EQM -> EQD -> ECT.
    const Vector3 eqd = Rotate(f.nutation, Rotate(f.precession, aberrated));
    const EclipticCoords ect = EquatorialToEcliptic(eqd, f.tilt.tobl);
    double lon = ect.elon * kDegToRad;
    if (lon >= 2 * kPi) lon -= 2 * kPi;
    out.lonRad = lon;
    out.latRad = ect.elat * kDegToRad;
    out.distKm = dist * kAuKm;
    return true;
}

} // namespace mdc::planets
