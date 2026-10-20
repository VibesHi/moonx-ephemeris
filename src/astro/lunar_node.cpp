#include "lunar_node.h"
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

} // namespace

double MeanNodeLongitude(double tt)
{
    const double t = tt / 36525.0;
    const double arcsec =
        std::fmod(450160.398036 + t * (-6962890.5431 + t * (7.4722 + t * (0.007702 + t * -0.00005939))),
                  kArcsecPerTurn);
    const double r = arcsec * kArcsecToRad;
    return r < 0 ? r + kTwoPi : r;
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
