#include "apparent.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include "../moon/lunar_series.h"
#include "../sun/solar_series.h"
#include "ephemeris.h"
#include "planet_data.h"

#include <array>
#include <cmath>
#include <limits>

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
// The speed of light, au/day: 86 400 s over the light time for 1 au, 499.0047838061 s (IERS
// Conventions 2003 Table 1.1, DE405's au). With DE441's au above it
// would be 173.1446326742, 6e-11 apart: under a microsecond of light time, no visible effect.
// The Sun's Schwarzschild radius, 2 GM / c^2, au — IAU SOFA's SRS, used by iauLd / iauAb.
constexpr double kSpeedOfLightAuPerDay = 173.1446326846693;
constexpr double kSunSchwarzschildAu = 1.97412574336e-8;
// SOFA's deflection limiter for the Sun as seen from the Earth (iauLdn's documentation: bm = 1,
// dl = 6e-6): it tapers the deflection to zero for a body almost exactly behind the Sun.
constexpr double kSunDeflectionLimiter = 6e-6;
// Light-time iterations: after three the remaining error is ~(v/c)^2 of the light time, a few
// microarcseconds at most (the inner planets).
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

// The IAU 2006 frame bias, GCRS (ICRF axes) -> mean equator and equinox of J2000, the frame the P03
// precession starts from: B = R1(-eta0) R2(xi0) R3(da0), IERS Conventions 2010 eq. 5.21 (SOFA
// iauBi00, iauBp06), xi0 = -0.0166170", eta0 = -0.0068192", da0 = -0.0146". DE441 is in the ICRF, the
// core's series in the dynamical J2000 frame, so the core's Moon and Earth are carried to the ICRF
// by B transposed. The angles are under 1e-7 rad: cos = 1 - a^2/2 and sin = a are exact to 1e-21.
using Mat3 = std::array<std::array<double, 3>, 3>;

constexpr Mat3 Mul(const Mat3& a, const Mat3& b)
{
    Mat3 c{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 3; ++k)
                c[i][j] += a[i][k] * b[k][j];
    return c;
}

constexpr double kArcsec = 4.848136811095359935899141e-6;
constexpr double kXi0 = -0.0166170 * kArcsec, kEta0 = -0.0068192 * kArcsec, kDa0 = -0.0146 * kArcsec;
// SOFA's rotation matrices (iauRx, iauRy, iauRz: the frame rotated by the angle).
constexpr Mat3 kRz = {{{1 - kDa0 * kDa0 / 2, kDa0, 0}, {-kDa0, 1 - kDa0 * kDa0 / 2, 0}, {0, 0, 1}}};
constexpr Mat3 kRy = {{{1 - kXi0 * kXi0 / 2, 0, -kXi0}, {0, 1, 0}, {kXi0, 0, 1 - kXi0 * kXi0 / 2}}};
constexpr Mat3 kRx = {{{1, 0, 0}, {0, 1 - kEta0 * kEta0 / 2, -kEta0}, {0, kEta0, 1 - kEta0 * kEta0 / 2}}};
constexpr Mat3 kFrameBias = Mul(kRx, Mul(kRy, kRz));

Vector3 Bias(Vector3 v)
{
    const Mat3& b = kFrameBias;
    return Vec(b[0][0] * v.x + b[0][1] * v.y + b[0][2] * v.z, b[1][0] * v.x + b[1][1] * v.y + b[1][2] * v.z,
               b[2][0] * v.x + b[2][1] * v.y + b[2][2] * v.z);
}

Vector3 Unbias(Vector3 v)
{
    const Mat3& b = kFrameBias;
    return Vec(b[0][0] * v.x + b[1][0] * v.y + b[2][0] * v.z, b[0][1] * v.x + b[1][1] * v.y + b[2][1] * v.z,
               b[0][2] * v.x + b[1][2] * v.y + b[2][2] * v.z);
}

// The common true ecliptic of date, with the position model evaluated once.
struct Frame
{
    RotationMatrix precession; // EQJ -> EQM
    RotationMatrix nutation;   // EQM -> EQD
    EarthTilt tilt;
};

Frame FrameAt(double tt)
{
    Frame f;
    f.tilt = EarthTiltAt(tt);
    f.precession = PrecessionRot(tt, PrecessDir::From2000);
    f.nutation = NutationRot(f.tilt, PrecessDir::From2000);
    return f;
}

// The core Moon's geocentric position in the ICRF, au: the lunar series' own mean ecliptic of date
// (with its DE441 correction), to the mean equator by the mean obliquity, precessed back to J2000 —
// the same frames EclipticGeoMoon uses, without the nutation it would add and this would remove —
// then unbiased.
Vector3 MoonIcrf(double tt, const Frame& f)
{
    const double centuries = tt / 36525.0;
    const LunarSeries m = CalcLunarSeries(centuries, LunarArgumentCorrection(centuries));
    Vector3 ecm;
    ecm.x = m.distAu * std::cos(m.latRad) * std::cos(m.lonRad);
    ecm.y = m.distAu * std::cos(m.latRad) * std::sin(m.lonRad);
    ecm.z = m.distAu * std::sin(m.latRad);
    return Unbias(Rotate(Transpose(f.precession), EclipticToEquatorial(f.tilt.mobl, ecm)));
}

// Annual aberration (IAU SOFA iauAb, without its final normalization): p a unit direction, vc the
// Earth's barycentric velocity in units of c, em the Sun-Earth distance in au.
Vector3 Aberrate(Vector3 p, Vector3 vc, double em)
{
    const double bm1 = std::sqrt(1.0 - Dot(vc, vc));
    const double pdv = Dot(p, vc);
    const double w1 = 1.0 + pdv / (1.0 + bm1), w2 = kSunSchwarzschildAu / em;
    return Vec(p.x * bm1 + w1 * vc.x + w2 * (vc.x - pdv * p.x),
               p.y * bm1 + w1 * vc.y + w2 * (vc.y - pdv * p.y),
               p.z * bm1 + w1 * vc.z + w2 * (vc.z - pdv * p.z));
}

// Steps that remove the aberration from the Sun's direction: each leaves about v/c (1e-4) of the
// previous error, so after two less than a microarcsecond of the 20" remains.
constexpr int kUnaberrateSteps = 2;

// The Sun's position from the Earth's centre in the ICRF, au, for the light deflection. The core's
// apparent Sun (fitted to DE441 on the mean ecliptic of date, sun/solar_series.h) is taken to the ICRF
// the way MoonIcrf takes the Moon, and its aberration is removed by inverting Aberrate. Against DE441's
// geometric Sun the result is within 0.013" RMS in direction and 7 km RMS in distance over
// -2000...+3000; the distance difference is the Sun's own motion during the light time.
Vector3 SunFromEarthIcrf(double tt, const Frame& f, Vector3 vc)
{
    const SolarSeries s = SunBeforeNutation(tt);
    Vector3 ecm;
    ecm.x = std::cos(s.latRad) * std::cos(s.lonRad);
    ecm.y = std::cos(s.latRad) * std::sin(s.lonRad);
    ecm.z = std::sin(s.latRad);
    const Vector3 seen = Unbias(Rotate(Transpose(f.precession), EclipticToEquatorial(f.tilt.mobl, ecm)));
    Vector3 u = seen;
    for (int i = 0; i < kUnaberrateSteps; ++i)
    {
        const Vector3 a = Aberrate(u, vc, s.radiusAu);
        const double an = Norm(a);
        const Vector3 next = Vec(u.x + seen.x - a.x / an, u.y + seen.y - a.y / an, u.z + seen.z - a.z / an);
        u = Scale(next, 1.0 / Norm(next));
    }
    return Scale(u, s.radiusAu);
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
    pos = Sub(emb, Scale(MoonIcrf(tt, f), share));
    const Vector3 moonVel = Scale(Sub(MoonIcrf(tt + kMoonVelocityHalfStepDays, f), MoonIcrf(tt - kMoonVelocityHalfStepDays, f)),
                                  1.0 / (2.0 * kMoonVelocityHalfStepDays));
    vel = Sub(embVel, Scale(moonVel, share));
    return true;
}

// Light time: the body where it was one light time earlier, P(t - tau), seen from E(t). Returns the
// astrometric vector and the body's barycentric position at t - tau. If `segmentJd` is finite every
// body lookup is on its segment; otherwise each is on the segment of its own epoch plus `shift`, and
// the last one's is returned in `segmentJd` — so the second point of a derivative can reuse the
// first's (their light times differ by up to ~1 s, which near a join would pick two segments).
bool LightTime(int index, double tt, double shift, Vector3 earth, Vector3& astrometric, Vector3& body,
               double& segmentJd)
{
    const bool fixed = std::isfinite(segmentJd);
    double tau = 0.0;
    for (int i = 0; i < kLightTimeSteps; ++i)
    {
        const double jd = tt + kJ2000Jd - tau;
        const double segment = fixed ? segmentJd : jd + shift;
        if (!BarycentricOn(index, jd, segment, body)) return false;
        if (!fixed) segmentJd = segment;
        astrometric = Sub(body, earth);
        tau = Norm(astrometric) / kSpeedOfLightAuPerDay;
    }
    return true;
}

// The apparent place at `tt`, every Earth lookup on the segment of tt + shift, the body's as
// LightTime documents.
bool Evaluate(int index, double tt, double shift, double& bodySegmentJd, Apparent& out)
{
    const Frame f = FrameAt(tt);
    Vector3 earth, v, astrometric, body;
    if (!EarthState(tt, shift, f, earth, v) || !LightTime(index, tt, shift, earth, astrometric, body, bodySegmentJd))
        return false;
    const double dist = Norm(astrometric);

    // The Earth's barycentric velocity in units of c, for the aberration; and the Sun, for the deflection.
    const Vector3 vc = Scale(v, 1.0 / kSpeedOfLightAuPerDay);
    const Vector3 sunFromEarth = SunFromEarthIcrf(tt, f, vc);
    const Vector3 sun = Vec(earth.x + sunFromEarth.x, earth.y + sunFromEarth.y, earth.z + sunFromEarth.z);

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

    const Vector3 aberrated = Aberrate(deflected, vc, em);

    // GCRS -> EQJ (frame bias) -> EQM -> EQD -> ECT.
    const Vector3 eqd = Rotate(f.nutation, Rotate(f.precession, Bias(aberrated)));
    const EclipticCoords ect = EquatorialToEcliptic(eqd, f.tilt.tobl);
    double lon = ect.elon * kDegToRad;
    if (lon >= 2 * kPi) lon -= 2 * kPi;
    out.lonRad = lon;
    out.latRad = ect.elat * kDegToRad;
    out.distKm = dist * kAuKm;
    return true;
}

} // namespace

bool Astrometric(int index, double tt, Vector3& out)
{
    const Frame f = FrameAt(tt);
    Vector3 earth, vel, body;
    double segmentJd = std::numeric_limits<double>::quiet_NaN();
    return EarthState(tt, 0.0, f, earth, vel) && LightTime(index, tt, 0.0, earth, out, body, segmentJd);
}

bool SunFromEarth(double tt, Vector3& out)
{
    const Frame f = FrameAt(tt);
    Vector3 earth, vel;
    if (!EarthState(tt, 0.0, f, earth, vel)) return false;
    out = SunFromEarthIcrf(tt, f, Scale(vel, 1.0 / kSpeedOfLightAuPerDay));
    return true;
}

bool ApparentEcliptic(int index, double tt, Apparent& out)
{
    double segmentJd = std::numeric_limits<double>::quiet_NaN();
    return Evaluate(index, tt, 0.0, segmentJd, out);
}

bool ApparentEclipticPair(int index, double ttA, double ttB, double anchorTt, Apparent& a, Apparent& b)
{
    double segmentJd = std::numeric_limits<double>::quiet_NaN();
    return Evaluate(index, ttA, anchorTt - ttA, segmentJd, a) && Evaluate(index, ttB, anchorTt - ttB, segmentJd, b);
}

} // namespace mdc::planets
