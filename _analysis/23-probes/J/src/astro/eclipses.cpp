#include "eclipses.h"
#include <array>
#include <cmath>
#include "../math/deltat.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "../moon/lunar_series.h"
#include "../sun/solar_series.h"

namespace mdc::astro
{

namespace
{

using Vec = std::array<double, 3>;

constexpr double kAuKm = 149597870.7;
constexpr double kEarthEquatorialKm = 6378.137; // NASA's canons (WGS-84 / IERS)
constexpr double kEarthFlattening = 1.0 / 298.257223563;
constexpr double kSunRadiusKm = 959.63 / 206264.80624709636 * kAuKm; // 959.63" at 1 au
constexpr double kMoonLunarK = 0.2725076;     // Moon radius / Earth radius, the IAU 1982 value (NASA's lunar canon uses 0.2724880)
constexpr double kMoonPenumbralK = 0.2724880; // NASA's solar canon, penumbral contacts
constexpr double kMoonUmbralK = 0.272281;     // NASA's solar canon, umbral contacts
constexpr double kDanjon = 1.01;              // NASA's lunar shadow enlargement (Danjon)

// Mean lunations: Meeus, Astronomical Algorithms (2nd ed.) eq. 49.1 — mean new moon k = 0 at JDE
// 2451550.09766, mean synodic month 29.530588861 d, plus its T^2, T^3, T^4 terms (T = k / 1236.85
// centuries; 0.22 d at -2000). Only a search seed: the true syzygy is within ~14 h of it, inside the
// +-1 d window searched below.
constexpr double kMeanNewMoonTt = 2451550.09766 - 2451545.0; // TT days from J2000.0
constexpr double kSynodicDays = 29.530588861;
constexpr double kWindowDays = 1.0;
// A candidate is examined only if the Moon is this close to the ecliptic at the mean syzygy: the
// eclipse limits are ~1.6 deg (lunar penumbral, solar partial), and the Moon's latitude moves by
// <= 0.7 deg over the <= 14 h between mean and true syzygy.
constexpr double kLatitudeLimitRad = 2.6 * 3.14159265358979323846 / 180.0;
constexpr int kMaxLunations = 30;     // eclipse seasons recur every ~5.9 lunations
constexpr double kToleranceSec = .001; // peak correction and path endpoint bracket

double Dot(const Vec& p, const Vec& q)
{
    return p[0] * q[0] + p[1] * q[1] + p[2] * q[2];
}

Vec Axpy(const Vec& p, double s, const Vec& q) // p + s q
{
    return {p[0] + s * q[0], p[1] + s * q[1], p[2] + s * q[2]};
}

double Norm(const Vec& p)
{
    return std::sqrt(Dot(p, p));
}

// Geocentric Moon and Sun, km, and the celestial pole, in the true ecliptic and equinox of date.
struct Geometry
{
    Vec moon, sun, pole;
};

double TtOf(double tSec)
{
    return TerrestrialTimeDays((tSec - kEngineEpochToUtSeconds) / 86400.0);
}

Geometry GeometryAt(double tSec, bool needPole = true)
{
    const double ut = (tSec - kEngineEpochToUtSeconds) / 86400.0;
    const double tt = TerrestrialTimeDays(ut);
    const auto m = MoonBeforeNutation(tt);
    const auto s = SunBeforeNutation(tt);
    // The peak uses only distances, invariant to a common rotation in longitude.
    const auto tilt = needPole ? EarthTiltAt(tt) : EarthTilt{};
    const double dp = tilt.dpsi * kArcsecToRad;
    const double lm = m.lonRad + dp, bm = m.latRad, dm = m.distAu * kKmPerAu;
    const double ls = s.lonRad + dp, bs = s.latRad, ds = s.radiusAu * kAuKm;
    const double eps = tilt.tobl * Deg();
    Geometry g{};
    g.moon = {dm * std::cos(bm) * std::cos(lm), dm * std::cos(bm) * std::sin(lm), dm * std::sin(bm)};
    g.sun = {ds * std::cos(bs) * std::cos(ls), ds * std::cos(bs) * std::sin(ls), ds * std::sin(bs)};
    g.pole = {0.0, std::sin(eps), std::cos(eps)};
    return g;
}

// Perpendicular distance of point q from the line through o along unit u.
double AxisDistance(const Vec& o, const Vec& u, const Vec& q)
{
    const Vec w = Axpy(q, -1.0, o);
    return Norm(Axpy(w, -Dot(w, u), u));
}

// Lunar: the Moon's centre from the axis of the Earth's shadow (through the Earth's centre, away from
// the Sun). Solar: the Earth's centre from the Moon's shadow axis (from the Sun through the Moon).
double LunarAxisDistance(const Geometry& g)
{
    const double ds = Norm(g.sun);
    const Vec u = {-g.sun[0] / ds, -g.sun[1] / ds, -g.sun[2] / ds};
    return AxisDistance({0, 0, 0}, u, g.moon);
}

Vec SolarAxis(const Geometry& g)
{
    const Vec d = Axpy(g.moon, -1.0, g.sun);
    const double n = Norm(d);
    return {d[0] / n, d[1] / n, d[2] / n};
}

double SolarAxisDistance(const Geometry& g)
{
    return AxisDistance(g.moon, SolarAxis(g), {0, 0, 0});
}

// Bracket by golden section. Polish on squared axis distance, nearly quadratic
// near minimum. Sample over tens of seconds to suppress last-bit position noise.
template <typename F> double Minimum(double a, double b, F f)
{
    constexpr double kR = 0.6180339887498949;
    double c = b - kR * (b - a), d = a + kR * (b - a);
    double fc = f(c), fd = f(d);
    while (b - a > 120.0)
    {
        if (fc < fd)
        {
            b = d;
            d = c;
            fd = fc;
            c = b - kR * (b - a);
            fc = f(c);
        }
        else
        {
            a = c;
            c = d;
            fc = fd;
            d = a + kR * (b - a);
            fd = f(d);
        }
    }
    const auto square = [&](double t) { const double d0 = f(t); return d0 * d0; };
    double t = 0.5 * (a + b);
    for (double h : {120.0, 45.0, 30.0})
    {
        const double left = square(t - h), centre = square(t), right = square(t + h);
        const double curvature = right + left - 2 * centre;
        if (!(curvature > 0)) break;
        const double step = 0.5 * h * (left - right) / curvature;
        t = std::fmax(a, std::fmin(b, t + step));
        if (h < 120 && std::fabs(step) < kToleranceSec) break;
    }
    return t;
}

// Engine seconds of the mean syzygy of lunation k (new moon, or full moon with half = 0.5): its TT,
// less the library's Delta-T (the +-1 d window absorbs the residual of this one-step inversion).
double MeanSyzygySec(double k, double half)
{
    const double lunation = k + half, t = lunation / 1236.85;
    const double tt = kMeanNewMoonTt + lunation * kSynodicDays +
                      t * t * (0.00015437 + t * (-0.000000150 + t * 0.00000000073));
    return (tt - DeltaTSeconds(tt) / 86400.0) * 86400.0 + kEngineEpochToUtSeconds;
}

EclipseKind LunarKind(const Geometry& g)
{
    const double dm = Norm(g.moon), ds = Norm(g.sun);
    const double piMoon = std::asin(kEarthEquatorialKm / dm), piSun = std::asin(kEarthEquatorialKm / ds);
    const double sSun = std::asin(kSunRadiusKm / ds),
                 sMoon = std::asin(kMoonLunarK * kEarthEquatorialKm / dm);
    const double delta = std::asin(LunarAxisDistance(g) / dm); // the Moon's centre from the axis, as seen
    const double umbra = kDanjon * piMoon - sSun + piSun, penumbra = kDanjon * piMoon + sSun + piSun;
    const double umbral = (umbra - delta + sMoon) / (2 * sMoon),
                 penumbral = (penumbra - delta + sMoon) / (2 * sMoon);
    if (!(penumbral > 0)) return EclipseKind::None;
    if (!(umbral > 0)) return EclipseKind::Penumbral;
    return umbral >= 1 ? EclipseKind::Total : EclipseKind::Partial;
}

// The Moon's shadow against the Earth, in the space where the ellipsoid is a sphere of the equatorial
// radius a (stretched along the pole); the cones (Sun 959.63" at 1 au; Moon k = 0.2724880 penumbral,
// 0.272281 umbral) follow the stretched Moon. Radii in km; the umbral one negative for an antumbra.
struct SolarShadow
{
    double gamma;          // the axis's distance from the Earth's centre, units of a
    double umbraAtPlane;   // umbral radius at the fundamental plane (the path's ends, at the limb)
    double umbraAtSurface; // umbral radius where the axis meets the surface (gamma < 1 only)
    double penumbraAtPlane;
};

SolarShadow ShadowAt(const Geometry& g)
{
    const double stretch = 1.0 / (1.0 - kEarthFlattening) - 1.0;
    const Vec m = Axpy(g.moon, stretch * Dot(g.moon, g.pole), g.pole);
    const Vec s = Axpy(g.sun, stretch * Dot(g.sun, g.pole), g.pole);
    const Vec d = Axpy(m, -1.0, s);
    const double sm = Norm(d);
    const Vec u = {d[0] / sm, d[1] / sm, d[2] / sm};
    const double a = kEarthEquatorialKm;
    const double sinF1 = (kSunRadiusKm + kMoonPenumbralK * a) / sm,
                 sinF2 = (kSunRadiusKm - kMoonUmbralK * a) / sm;
    const double cosF1 = std::sqrt(1 - sinF1 * sinF1), cosF2 = std::sqrt(1 - sinF2 * sinF2);
    const auto umbra = [&](double lam) { return kMoonUmbralK * a / cosF2 - lam * sinF2 / cosF2; };
    SolarShadow sh{};
    sh.gamma = AxisDistance(m, u, {0, 0, 0}) / a;
    const double toPlane = -Dot(m, u); // from the Moon along the axis to the fundamental plane
    sh.umbraAtPlane = umbra(toPlane);
    sh.umbraAtSurface =
        sh.gamma < 1.0 ? umbra(toPlane - a * std::sqrt(1.0 - sh.gamma * sh.gamma)) : sh.umbraAtPlane;
    sh.penumbraAtPlane = kMoonPenumbralK * a / cosF1 + toPlane * sinF1 / cosF1;
    return sh;
}

// The instant between `inside` (gamma < 1) and `outside` (gamma >= 1) at which the axis grazes the
// limb: an end of the central path.
double PathEnd(double inside, double outside)
{
    for (int i = 0; i < 40 && std::fabs(outside - inside) > kToleranceSec; ++i)
    {
        const double mid = 0.5 * (inside + outside);
        (ShadowAt(GeometryAt(mid)).gamma < 1.0 ? inside : outside) = mid;
    }
    return 0.5 * (inside + outside);
}

EclipseKind SolarKind(double peakSec)
{
    const SolarShadow sh = ShadowAt(GeometryAt(peakSec));
    const double a = kEarthEquatorialKm;
    if (sh.gamma < 1.0)
    {
        // Central: total where the umbral cone still has a radius at the surface under the axis, annular
        // where it has closed before it. Hybrid when that differs along the path — tested at greatest
        // eclipse and at both ends, where the axis grazes the limb (the shadow axis leaves the Earth
        // within a few hours: +-6 h brackets each end).
        const std::array<double, 2> ends = {PathEnd(peakSec, peakSec - 0.25 * 86400.0),
                                            PathEnd(peakSec, peakSec + 0.25 * 86400.0)};
        const bool totalMid = sh.umbraAtSurface > 0;
        bool sameEverywhere = true;
        for (const double t : ends)
            sameEverywhere = sameEverywhere && ((ShadowAt(GeometryAt(t)).umbraAtPlane > 0) == totalMid);
        if (!sameEverywhere) return EclipseKind::Hybrid;
        return totalMid ? EclipseKind::Total : EclipseKind::Annular;
    }
    // Non-central: part of the umbral (antumbral) cone, or only the penumbra, touches the Earth.
    if (sh.gamma < 1.0 + std::fabs(sh.umbraAtPlane) / a)
        return sh.umbraAtPlane > 0 ? EclipseKind::Total : EclipseKind::Annular;
    return sh.gamma < 1.0 + sh.penumbraAtPlane / a ? EclipseKind::Partial : EclipseKind::None;
}

EclipseKind LunarKindAt(double peakSec)
{
    return LunarKind(GeometryAt(peakSec));
}

Eclipse Found(double peakSec, EclipseKind kind)
{
    Eclipse e{};
    e.peakSec = peakSec;
    e.kind = kind;
    return e;
}

template <typename Distance, typename Kind>
Eclipse NextEclipse(double fromSec, double half, Distance distance, Kind kind)
{
    const double tt = TtOf(fromSec);
    const double k0 = std::floor((tt - kMeanNewMoonTt) / kSynodicDays - half) - 1.0;
    for (int i = 0; i < kMaxLunations; ++i)
    {
        const double seed = MeanSyzygySec(k0 + i, half);
        if (seed + kWindowDays * 86400.0 <= fromSec) continue;
        if (std::fabs(MoonBeforeNutation(TtOf(seed)).latRad) > kLatitudeLimitRad) continue;
        const double peak = Minimum(seed - kWindowDays * 86400.0, seed + kWindowDays * 86400.0,
                                    [&](double t) { return distance(GeometryAt(t, false)); });
        if (!(peak > fromSec)) continue;
        const EclipseKind k = kind(peak);
        if (k != EclipseKind::None) return Found(peak, k);
    }
    return Found(std::nan(""),
                 EclipseKind::None); // never observed: eclipse seasons recur every ~5.9 lunations
}

} // namespace

Eclipse NextLunarEclipse(double fromSec)
{
    return NextEclipse(fromSec, 0.5, LunarAxisDistance, LunarKindAt);
}

Eclipse NextSolarEclipse(double fromSec)
{
    return NextEclipse(fromSec, 0.0, SolarAxisDistance, SolarKind);
}

} // namespace mdc::astro
