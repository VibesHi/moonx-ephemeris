#include "lunar_node.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include "../moon/lunar_series.h"
#include <array>
#include <cmath>

namespace mdc::astro
{

namespace
{

constexpr double kTwoPi = 6.283185307179586476925287;
constexpr double kArcsecPerTurn = 1296000.0;
constexpr double kArcsecToRad = 4.848136811095359935899141e-6;

std::array<double, 3> Cross(const std::array<double, 3>& p, const std::array<double, 3>& q)
{
    return {p[1] * q[2] - p[2] * q[1], p[2] * q[0] - p[0] * q[2], p[0] * q[1] - p[1] * q[0]};
}

Vector3 GeometricMoon(double tt)
{
    // At first order the Earth's motion during light time cancels annual aberration.
    // Advance the apparent direction by one lunar light time for the Moon's own
    // motion. Keep the geometric reception range. Use fixed axes for differences.
    const double r = MoonBeforeNutation(tt).distAu * kKmPerAu;
    const auto m = MoonBeforeNutation(tt + r / 299792.458 / 86400);
    const double xy = r * std::cos(m.latRad);
    const Vector3 ecl{xy * std::cos(m.lonRad), xy * std::sin(m.lonRad), r * std::sin(m.latRad)};
    return Precess(EclipticToEquatorial(MeanObliquityDeg(tt), ecl), tt, PrecessDir::Into2000);
}

// Geocentric Moon Keplerian GM in the Horizons element tables, km^3/s^2.
constexpr double kMoonOrbitGm = 4.0350323562548013e5;

struct LunarState
{
    Vector3 position;
    Vector3 velocity;
};

LunarState GeometricState(double tt)
{
    // Fourth-order centred velocity. Rotate both vectors into the same ecliptic of date.
    constexpr double step = 0.1, scale = 1 / (12 * step * 86400);
    const auto l = GeometricMoon(tt-step), r = GeometricMoon(tt+step);
    const auto ll = GeometricMoon(tt-2*step), rr = GeometricMoon(tt+2*step);
    const Vector3 velocity{scale * (8*(r.x-l.x) - (rr.x-ll.x)),
                           scale * (8*(r.y-l.y) - (rr.y-ll.y)),
                           scale * (8*(r.z-l.z) - (rr.z-ll.z))};
    const double eps = MeanObliquityDeg(tt);
    const auto ofDate = [=](Vector3 q) {
        return EclipticToEquatorial(-eps, Precess(q, tt, PrecessDir::From2000));
    };
    return {ofDate(GeometricMoon(tt)), ofDate(velocity)};
}

double OsculatingPerigee(double tt)
{
    const auto [p, v] = GeometricState(tt);
    const auto h = Cross({p.x, p.y, p.z}, {v.x, v.y, v.z});
    const double h2 = h[0]*h[0] + h[1]*h[1] + h[2]*h[2], length = std::sqrt(h2);
    const double radius = std::sqrt(p.x*p.x + p.y*p.y + p.z*p.z);
    // The eccentricity vector gives true anomaly f via e sin f and e cos f, both scaled by GM*r.
    const double f = std::atan2((p.x * v.x + p.y * v.y + p.z * v.z) * length, h2 - kMoonOrbitGm * radius);
    const double node = std::atan2(h[0], -h[1]);
    const double u = std::atan2(p.z*length, p.y*h[0] - p.x*h[1]); // argument of latitude
    return node + u - f;
}

double MeanPerigee(double tt)
{
    // Simon et al. (1994), p. 670, section 3.4(b.3), on the mean ecliptic and equinox of date.
    // Section (b.2) gives the same elements for a precession rate of 5029.0966" per century. (b.3)
    // uses 5028.8200", the closer to the 5028.796195" of the IAU 2006 precession used here, and its
    // node is the polynomial of MeanNodeLongitude.
    const double t = tt / 36525.;
    return 83.35324312 * kDegToRad +
           t * (14648449.0869 + t * (-37.1582 + t * (-0.044970 + t * 0.00018948))) * kArcsecToRad;
}

} // namespace

double ApogeeLongitude(double tt, int kind)
{
    double psi, eps;
    PositionNutation(tt, psi, eps);
    const double perigee = kind == 0 ? MeanPerigee(tt) : OsculatingPerigee(tt);
    return perigee + kTwoPi / 2 + psi * kArcsecToRad;
}

double MeanNodeLongitude(double tt)
{
    const double t = tt / 36525.0;
    const double arcsec =
        std::fmod(450160.398036 + t * (-6962890.5431 + t * (7.4722 + t * (0.007702 + t * -0.00005939))),
                  kArcsecPerTurn);
    const double r = arcsec * kArcsecToRad;
    return r < 0 ? r + kTwoPi : r;
}

void ApogeeDirection(double tt, int kind, double& longitude, double& latitude)
{
    double psi, eps;
    PositionNutation(tt, psi, eps);
    if (kind == 0)
    {
        // Inclination, node and perigee from Simon et al. (1994), p. 670, section 3.4(b.3).
        const double t = tt / 36525.;
        const double node = MeanNodeLongitude(tt);
        const double inc = 5.15668983 * kDegToRad - .00008 * t * kArcsecToRad;
        const double u = MeanPerigee(tt) + kTwoPi / 2 - node;
        longitude = node + std::atan2(std::cos(inc) * std::sin(u), std::cos(u));
        latitude = std::asin(std::sin(inc) * std::sin(u));
    }
    else
    {
        const auto [p, v] = GeometricState(tt);
        const auto h = Cross({p.x, p.y, p.z}, {v.x, v.y, v.z});
        const auto vh = Cross({v.x, v.y, v.z}, h);
        // Apogee is opposite the eccentricity vector.
        const double r = std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
        if (!(r > 0) || (h[0] == 0 && h[1] == 0 && h[2] == 0))
        {
            longitude = latitude = std::nan("");
            return;
        }
        const double x = p.x / r - vh[0] / kMoonOrbitGm;
        const double y = p.y / r - vh[1] / kMoonOrbitGm;
        const double z = p.z / r - vh[2] / kMoonOrbitGm;
        const double xy = std::hypot(x, y);
        if (!(xy > 0))
        {
            longitude = latitude = std::nan("");
            return;
        }
        longitude = std::atan2(y, x);
        latitude = std::atan2(z, xy);
    }
    longitude += psi * kArcsecToRad;
}

double MeanNodeRate(double tt)
{
    const double t = tt / 36525.0;
    const double perCentury = -6962890.5431 + t * (2 * 7.4722 + t * (3 * 0.007702 + t * 4 * -0.00005939));
    return perCentury * kArcsecToRad / 36525.0;
}

void OsculatingNode(const std::array<double, 3>& r, const std::array<double, 3>& v,
                    const std::array<double, 3>& a, double& lonRad, double& rate)
{
    // The ascending node points along k x h = (-h_y, h_x, 0): longitude atan2(h_x, -h_y), and its
    // derivative with dh/dt = r x a.
    const std::array<double, 3> h = Cross(r, v);
    const std::array<double, 3> dh = Cross(r, a);
    const double l = std::atan2(h[0], -h[1]);
    lonRad = l < 0 ? l + kTwoPi : l;
    rate = (h[0] * dh[1] - h[1] * dh[0]) / (h[0] * h[0] + h[1] * h[1]);
}

} // namespace mdc::astro
