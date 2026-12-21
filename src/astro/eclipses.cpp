#include "eclipses.h"
#include <array>
#include <cmath>
#include <cstddef>
#include "../mdc_astro.h"
#include "../core.h"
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
constexpr double kEarthE2 = kEarthFlattening * (2.0 - kEarthFlattening);
constexpr double kSunRadiusKm = 959.63 / 206264.80624709636 * kAuKm; // 959.63" at 1 au
constexpr double kMoonLunarK = 0.2725076;     // Moon radius / Earth radius, the IAU 1982 value (NASA's lunar canon uses 0.2724880)
constexpr double kMoonPenumbralK = 0.2724880; // NASA's solar canon, penumbral contacts
constexpr double kMoonUmbralK = 0.272281;     // NASA's solar canon, umbral contacts
constexpr double kDanjon = 1.01;              // NASA's lunar shadow enlargement (Danjon)

// Mean lunations: Meeus, Astronomical Algorithms (2nd ed.) eq. 49.1 — mean new moon k = 0 at JDE
// 2451550.09766, mean synodic month 29.530588861 d, plus its T^2, T^3, T^4 terms (T = k / 1236.85
// centuries). Search for greatest eclipse in a window centred on the mean syzygy.
constexpr double kMeanNewMoonTt = 2451550.09766 - 2451545.0; // TT days from J2000.0
constexpr double kSynodicDays = 29.530588861;
constexpr double kWindowDays = 1.0; // half-width of the search window
// Skip a lunation if the Moon's absolute ecliptic latitude at mean syzygy exceeds this limit.
constexpr double kLatitudeLimitRad = 2.6 * 3.14159265358979323846 / 180.0;
constexpr int kMaxLunations = 30;     // eclipse seasons come about every 5.9 lunations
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

// Geocentric Moon and Sun positions in km. When needPole is true, the positions and the celestial
// pole use the true ecliptic and equinox of date. The peak search measures distances on mean
// ecliptic axes of date and ignores the pole.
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
    for (const double h : {120.0, 45.0, 30.0})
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
// less the library's Delta-T evaluated once at that TT.
double MeanSyzygySec(double k, double half)
{
    const double lunation = k + half, t = lunation / 1236.85;
    const double tt = kMeanNewMoonTt + lunation * kSynodicDays +
                      t * t * (0.00015437 + t * (-0.000000150 + t * 0.00000000073));
    return (tt - DeltaTSeconds(tt) / 86400.0) * 86400.0 + kEngineEpochToUtSeconds;
}

struct Magnitudes
{
    double penumbral, umbral;
};

Magnitudes LunarMagnitudes(const Geometry& g)
{
    const double dm = Norm(g.moon), ds = Norm(g.sun);
    const double piMoon = std::asin(kEarthEquatorialKm / dm), piSun = std::asin(kEarthEquatorialKm / ds);
    const double sSun = std::asin(kSunRadiusKm / ds),
                 sMoon = std::asin(kMoonLunarK * kEarthEquatorialKm / dm);
    const double delta = std::asin(LunarAxisDistance(g) / dm); // the Moon's centre from the axis, as seen
    const double umbra = kDanjon * piMoon - sSun + piSun, penumbra = kDanjon * piMoon + sSun + piSun;
    const double umbral = (umbra - delta + sMoon) / (2 * sMoon),
                 penumbral = (penumbra - delta + sMoon) / (2 * sMoon);
    return {penumbral, umbral};
}

EclipseKind LunarKind(const Geometry& g)
{
    const auto m = LunarMagnitudes(g);
    if (!(m.penumbral > 0)) return EclipseKind::None;
    if (!(m.umbral > 0)) return EclipseKind::Penumbral;
    return m.umbral >= 1 ? EclipseKind::Total : EclipseKind::Partial;
}

// Find a limb tangency on either side of maximum. The margin is positive
// inside the phase. Keep a bracket for grazing contacts too.
template <typename Margin> double Contact(double inside, double outside, Margin margin)
{
    while (std::fabs(outside - inside) > 0.0001)
    {
        const double t = (outside + inside) / 2;
        (margin(t) > 0 ? inside : outside) = t;
    }
    return (outside + inside) / 2;
}

void LunarContacts(double peak, double Magnitudes::*field, double threshold, double& first, double& last)
{
    const auto margin = [=](double t) {
        return LunarMagnitudes(GeometryAt(t, false)).*field - threshold;
    };
    constexpr double span = 6 * 3600.0;
    first = Contact(peak, peak - span, margin);
    last = Contact(peak, peak + span, margin);
}

// In the fundamental plane through Earth's centre normal to the shadow axis.
// Distances in km, z positive sunward. The umbral radius is negative beyond the apex.
struct SolarShadow
{
    Vec offset, pole; // projections of the Moon and the unit polar axis
    double sinDec;
    double gamma; // normalized axis offset in the projected ellipse (1 at the limb)
    double penumbraAtPlane, umbraAtPlane, tanF1, tanF2;
    double umbraAtLimb, umbraAtSurface;
};

SolarShadow ShadowAt(const Geometry& g)
{
    const Vec d = Axpy(g.sun, -1.0, g.moon);
    const double sm = Norm(d);
    const Vec u = {d[0] / sm, d[1] / sm, d[2] / sm};
    const double z = Dot(g.moon, u);
    const double a = kEarthEquatorialKm;
    const double sinF1 = (kSunRadiusKm + kMoonPenumbralK * a) / sm,
                 sinF2 = (kSunRadiusKm - kMoonUmbralK * a) / sm;
    const double cosF1 = std::sqrt(1 - sinF1 * sinF1), cosF2 = std::sqrt(1 - sinF2 * sinF2);
    SolarShadow sh{};
    sh.tanF1 = sinF1 / cosF1;
    sh.tanF2 = sinF2 / cosF2;
    sh.penumbraAtPlane = (kMoonPenumbralK * a + z * sinF1) / cosF1;
    sh.umbraAtPlane = (kMoonUmbralK * a - z * sinF2) / cosF2;
    sh.offset = Axpy(g.moon, -z, u);
    sh.sinDec = Dot(g.pole, u);
    sh.pole = Axpy(g.pole, -sh.sinDec, u);

    // Intersect offset + z*u with the ellipsoid. The roots coincide at z0
    // on the projected limb, which can lie above or below the fundamental plane.
    const double b2 = 1.0 - kEarthE2 * Dot(sh.pole, sh.pole);
    const double y = Dot(sh.offset, sh.pole);
    const double z0 = -kEarthE2 * y * sh.sinDec / b2;
    sh.gamma = std::sqrt(Dot(sh.offset, sh.offset) + kEarthE2 * y * y / b2) / a;
    sh.umbraAtLimb = sh.umbraAtPlane + z0 * sh.tanF2;
    sh.umbraAtSurface = sh.umbraAtLimb;
    if (sh.gamma < 1.0)
        sh.umbraAtSurface += a * sh.tanF2 * std::sqrt((1 - sh.gamma * sh.gamma) * (1 - kEarthE2) / b2);
    return sh;
}

// For a cone of radius b + c*z, the reach in each unit plane direction n is
// b plus the ellipsoid's support in direction n + c*u. Minimize the excess
// over dot(n, offset). At the minimum n is parallel to offset plus the polar
// correction below. Start with the spherical normal and iterate (e² < .007).
double Overlap(const SolarShadow& sh, EclipseKind kind)
{
    const double sign = kind == EclipseKind::Total ? 1.0 : -1.0;
    const double b = kind == EclipseKind::Partial ? sh.penumbraAtPlane : sign * sh.umbraAtPlane;
    const double c = kind == EclipseKind::Partial ? -sh.tanF1 : sign * sh.tanF2;
    Vec n{};
    double correction = 0, h = 0;
    for (int i = 0; i < 3; ++i)
    {
        n = Axpy(sh.offset, correction, sh.pole);
        const double length = Norm(n);
        for (double& component : n) component /= length;
        const double w = Dot(n, sh.pole) + c * sh.sinDec;
        h = std::sqrt(1.0 + c * c - kEarthE2 * w * w);
        correction = kEarthEquatorialKm * kEarthE2 * w / h;
    }
    return b + kEarthEquatorialKm * h - Dot(n, sh.offset);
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
        // Compare the sunward intersection at greatest eclipse with the two
        // tangencies. A change of sign along the central path gives a hybrid.
        const std::array<double, 2> ends = {PathEnd(peakSec, peakSec - 0.25 * 86400.0),
                                            PathEnd(peakSec, peakSec + 0.25 * 86400.0)};
        const bool totalMid = sh.umbraAtSurface > 0;
        bool sameEverywhere = true;
        for (const double t : ends)
            sameEverywhere = sameEverywhere && ((ShadowAt(GeometryAt(t)).umbraAtLimb > 0) == totalMid);
        if (!sameEverywhere) return EclipseKind::Hybrid;
        return totalMid ? EclipseKind::Total : EclipseKind::Annular;
    }
    for (const auto kind : {EclipseKind::Total, EclipseKind::Annular, EclipseKind::Partial})
    {
        const double mid = Overlap(sh, kind);
        if (mid > 0) return kind;
        // At a graze the best contact can be seconds away from minimum axis
        // distance. Within one equator-to-pole radius difference, refine the
        // time with a local parabola and test the actual cone at its vertex.
        if (mid < -a * kEarthFlattening) continue;
        constexpr double h = 36.0;
        const auto margin = [&](double dt) { return Overlap(ShadowAt(GeometryAt(peakSec + dt)), kind); };
        const double left = margin(-h), right = margin(h);
        const double curvature = left + right - 2 * mid;
        if (curvature < 0 && margin(0.5 * h * (left - right) / curvature) > 0) return kind;
    }
    return EclipseKind::None;
}

// Angular radii and centre separation at a sea-level site. Rotate the
// WGS84 station from equatorial into the true ecliptic axes of Geometry.
struct Discs
{
    double sun, moon, innerMoon, separation;
};

Discs DiscsAt(double t, double lon, double lat)
{
    const auto g = GeometryAt(t);
    const double s = std::sin(lat), c = std::cos(lat);
    const double n = kEarthEquatorialKm / std::sqrt(1 - kEarthE2 * s * s);
    const double angle = core::LocalMeridian(t, lon);
    const double y = n * c * std::sin(angle), z = n * (1 - kEarthE2) * s;
    const Vec site = {n * c * std::cos(angle), y * g.pole[2] + z * g.pole[1],
                      z * g.pole[2] - y * g.pole[1]};
    const Vec m = Axpy(g.moon, -1, site), v = Axpy(g.sun, -1, site);
    const double dm = Norm(m), ds = Norm(v);
    // Chord length avoids loss of precision near concentricity.
    const double chord = Norm(Axpy(m, -dm / ds, v)) / dm;
    return {std::asin(kSunRadiusKm / ds), std::asin(kMoonPenumbralK * kEarthEquatorialKm / dm),
            std::asin(kMoonUmbralK * kEarthEquatorialKm / dm), 2 * std::asin(chord / 2)};
}

// Sum the two circular segments, scaling lengths by the solar radius.
double Obscuration(const Discs& p)
{
    const double r = p.moon / p.sun, d = p.separation / p.sun;
    if (d >= 1 + r) return 0;
    if (d <= std::fabs(1 - r)) return std::fmin(1.0, r * r);
    const double x = (1 + d * d - r * r) / (2 * d);
    const double y = std::sqrt(std::fmax(0.0, 1 - x * x));
    const double area = std::atan2(y, x) + r * r * std::atan2(y, d - x) - d * y;
    return std::fmin(1.0, std::fmax(0.0, area / (180 * Deg())));
}

// At a contact, a few milliseconds of bias in the three-point parabola
// can switch the maximum from closest approach to deepest overlap.
// Check the side of the contact with a centred five-point derivative
// of squared separation. This cancels the cubic term without shortening
// the arc so much that position noise dominates.
double CheckContactSide(double t, double first, double last, double lon, double lat)
{
    if (std::fabs(t - first) >= 1 && std::fabs(t - last) >= 1) return t;
    constexpr double h = 16;
    const auto square = [&](double u) {
        const double r = DiscsAt(u, lon, lat).separation;
        return r * r;
    };
    const double l2 = square(t - 2*h), l = square(t - h), c = square(t);
    const double r = square(t + h), r2 = square(t + 2*h);
    const double curvature = 16 * (l + r) - (l2 + r2) - 30 * c;
    if (!(curvature > 0)) return t;
    const double check = t + h * (8 * (l - r) - (l2 - r2)) / curvature;
    const auto inside = [&](double u) { return first <= u && u <= last; };
    // Keep the ordinary minimum when both estimates select the same rule.
    return inside(t) == inside(check) ? t : check;
}

// The varying radii can shift the maximum overlap a little from closest
// approach. Check the vertex of the local margin parabola at a graze.
template <typename Margin>
bool SolarContacts(double closest, Margin margin, double lon, double lat,
                   double& first, double& last, double& maximum)
{
    double t = closest;
    const double m = margin(t);
    if (m < 0)
    {
        if (m < -kArcsecToRad) return false;
        constexpr double h = 2;
        const double left = margin(t - h), right = margin(t + h);
        const double curvature = left + right - 2 * m;
        if (!(curvature < 0)) return false;
        t += 0.5 * h * (left - right) / curvature;
        if (margin(t) < 0) return false;
    }
    constexpr double span = 6 * 3600.0;
    first = Contact(t, t - span, margin);
    last = Contact(t, t + span, margin);
    closest = CheckContactSide(closest, first, last, lon, lat);
    maximum = closest;
    if (closest < first || closest > last)
    {
        // The centres came closest outside this phase. Maximize its depth
        // between the contacts, keeping the known interior sample at a graze.
        double a = first, b = last;
        while (b - a > 0.0001)
        {
            const double third = (b - a) / 3;
            if (margin(a + third) < margin(b - third)) a += third;
            else b -= third;
        }
        const double mid = (a + b) / 2;
        maximum = margin(t) > margin(mid) ? t : mid;
    }
    return true;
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
                 EclipseKind::None); // No eclipse found after fromSec within the lunation limit.
}

} // namespace

Eclipse NextLunarEclipse(double fromSec)
{
    return NextEclipse(fromSec, 0.5, LunarAxisDistance, LunarKindAt);
}

bool LunarDetails(double peak, MdcLunarEclipse& out)
{
    const auto e = NextLunarEclipse(peak - 3601);
    if (!(std::fabs(e.peakSec - peak) <= 3600)) return false;
    const auto g = GeometryAt(e.peakSec);
    const auto m = LunarMagnitudes(g);
    const Vec offset = Axpy(g.moon, -Dot(g.moon, g.sun) / Dot(g.sun, g.sun), g.sun);
    out.gamma = std::copysign(Norm(offset) / kEarthEquatorialKm, Dot(offset, g.pole));
    out.penumbralMagnitude = m.penumbral;
    out.umbralMagnitude = m.umbral;
    out.greatest = e.peakSec;
    LunarContacts(e.peakSec, &Magnitudes::penumbral, 0, out.p1, out.p4);
    out.u1 = out.u2 = out.u3 = out.u4 = std::nan("");
    if (m.umbral > 0) LunarContacts(e.peakSec, &Magnitudes::umbral, 0, out.u1, out.u4);
    if (m.umbral >= 1) LunarContacts(e.peakSec, &Magnitudes::umbral, 1, out.u2, out.u3);
    return true;
}

bool SolarLocal(double peak, double lonRad, double latRad, MdcSolarLocal& out)
{
    const auto e = NextSolarEclipse(peak - 3601);
    if (!(std::fabs(e.peakSec - peak) <= 3600)) return false;
    const auto at = [=](double t) { return DiscsAt(t, lonRad, latRad); };
    constexpr double span = 6 * 3600.0;
    const double t = Minimum(e.peakSec - span, e.peakSec + span, [&](double u) { return at(u).separation; });
    const auto outer = [&](double u) {
        const auto d = at(u);
        return d.moon + d.sun - d.separation;
    };
    const auto inner = [&](double u) {
        const auto d = at(u);
        return std::fabs(d.innerMoon - d.sun) - d.separation;
    };
    out = {};
    out.c1 = out.c2 = out.maximum = out.c3 = out.c4 = std::nan("");
    if (SolarContacts(t, outer, lonRad, latRad, out.c1, out.c4, out.maximum))
    {
        // An existing inner phase takes precedence. A miss leaves the outer maximum intact.
        SolarContacts(t, inner, lonRad, latRad, out.c2, out.c3, out.maximum);
        const auto d = at(out.maximum);
        out.magnitude = std::fmax(0.0, (d.moon + d.sun - d.separation) / (2 * d.sun));
        out.obscuration = Obscuration(d);
    }
    const std::array<double, 5> times = {out.c1, out.c2, out.maximum, out.c3, out.c4};
    for (std::size_t i = 0; i < times.size(); ++i)
    {
        const double u = times[i];
        out.altitude[i] = out.azimuth[i] = std::nan("");
        if (!std::isfinite(u)) continue;
        core::SunHorizontalAt(u, lonRad, latRad, out.altitude[i], out.azimuth[i]);
        if (core::SunAboveHorizon(u, lonRad, latRad)) out.visibleMask |= 1 << i;
    }
    return true;
}

Eclipse NextSolarEclipse(double fromSec)
{
    return NextEclipse(fromSec, 0.0, SolarAxisDistance, SolarKind);
}

} // namespace mdc::astro
