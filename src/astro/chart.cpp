#include "chart.h"
#include <array>
#include <cmath>
#include <cstddef>

namespace mdc::astro
{

namespace
{

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 6.283185307179586476925287;
constexpr double kSign = kPi / 6; // 30 deg

// The Placidus search stops at an exact root, when the bracket width or step size is at most
// kTolerance radians of longitude, or after kMaxIterations iterations.
constexpr double kTolerance = 1e-14;
constexpr int kMaxIterations = 100;

double Wrap(double r) // [0, 2pi)
{
    double w = std::fmod(r, kTwoPi);
    if (w < 0) w += kTwoPi;
    return w >= kTwoPi ? 0.0 : w;
}

// Right ascension and declination of the ecliptic point at longitude lam (latitude 0).
void EquatorialOf(double lam, double eps, double& ra, double& dec)
{
    ra = std::atan2(std::sin(lam) * std::cos(eps), std::cos(lam));
    dec = std::asin(std::sin(lam) * std::sin(eps));
}

// Semi-diurnal arc: the hour angle at which declination dec sets at latitude lat.
double SemiDiurnalArc(double dec, double lat)
{
    const double x = -std::tan(lat) * std::tan(dec);
    return std::acos(x < -1.0 ? -1.0 : (x > 1.0 ? 1.0 : x));
}

// The longitude start + u, u in [0, len], at which ratio(longitude) == f, where ratio(start) - f and
// ratio(start + len) - f have opposite signs. Illinois (modified regula falsi): keeps the bracket,
// superlinear; the midpoint when the secant leaves the bracket.
template <typename Ratio> double SolveOnArc(double start, double len, double f, Ratio ratio)
{
    double a = 0.0, b = len;
    double fa = ratio(start) - f, fb = ratio(start + len) - f;
    double m = 0.5 * (a + b);
    int side = 0;
    for (int it = 0; it < kMaxIterations && (b - a) > kTolerance; ++it)
    {
        double next = b - fb * (b - a) / (fb - fa);
        if (!(next > a && next < b)) next = 0.5 * (a + b);
        const double fm = ratio(start + next) - f;
        const bool settled = std::fabs(next - m) <= kTolerance || fm == 0.0;
        m = next;
        if (settled) break;
        if ((fm < 0.0) == (fa < 0.0))
        {
            a = m;
            fa = fm;
            if (side == +1) fb *= 0.5;
            side = +1;
        }
        else
        {
            b = m;
            fb = fm;
            if (side == -1) fa *= 0.5;
            side = -1;
        }
    }
    return Wrap(start + m);
}

} // namespace

double LotOfFortune(double asc, double moon, double sun, double altitude, int& isDay)
{
    isDay = altitude >= 0 ? 1 : 0;
    return Wrap(asc + (isDay ? moon-sun : sun-moon));
}

double MidheavenLongitude(double ramc, double eps)
{
    return Wrap(std::atan2(std::sin(ramc), std::cos(ramc) * std::cos(eps)));
}

double AscendantLongitude(double ramc, double eps, double lat)
{
    // In equatorial coordinates of date: zenith z = (cos lat cos ramc, cos lat sin ramc, sin lat),
    // ecliptic pole k = (0, -sin eps, cos eps), east point e = (-sin ramc, cos ramc, 0). The planes
    // meet along d = k x z; in ecliptic coordinates d = (-(sin ramc cos eps cos lat + sin eps sin lat),
    // cos lat cos ramc, 0), and d.e = cos lat cos eps + sin lat sin eps sin ramc. If the planes
    // coincide (d = 0), use Midheaven + pi/2 for the Ascendant. Otherwise choose d when d.e >= 0
    // and -d when d.e < 0.
    const double sr = std::sin(ramc), cr = std::cos(ramc);
    const double se = std::sin(eps), ce = std::cos(eps);
    const double sl = std::sin(lat), cl = std::cos(lat);
    const double x = -(sr * ce * cl + se * sl), y = cl * cr;
    if (x == 0.0 && y == 0.0) return Wrap(MidheavenLongitude(ramc, eps) + kPi / 2);
    const double east = cl * ce + sl * se * sr;
    return east >= 0.0 ? Wrap(std::atan2(y, x)) : Wrap(std::atan2(-y, -x));
}

HouseSystem HouseCusps(HouseSystem system, double ramc, double eps, double lat, double signOrigin,
                       std::array<double, 12>& cusps)
{
    const double asc = AscendantLongitude(ramc, eps, lat);
    if (system == HouseSystem::WholeSign)
    {
        // Signs indexed mod 12 from the origin, so a tropical chart's cusps are exact multiples of
        // 30 deg (summing 30 deg steps past 360 would leave cusps at 2pi - 1 ulp).
        const double rising = std::floor(Wrap(asc - signOrigin) / kSign); // 0..11
        for (std::size_t i = 0; i < cusps.size(); ++i)
            cusps[i] = Wrap(signOrigin + kSign * std::fmod(rising + static_cast<double>(i), 12.0));
        return system;
    }

    const double mc = MidheavenLongitude(ramc, eps);
    const double ic = Wrap(mc + kPi);
    const double upper = Wrap(asc - mc); // MC -> Ascendant
    const double lower = Wrap(ic - asc); // Ascendant -> IC
    const HouseSystem used =
        (system == HouseSystem::Placidus && std::fabs(lat) >= kPi / 2 - eps) ? HouseSystem::Porphyry : system;

    std::array<double, 6> half{};
    if (used == HouseSystem::Placidus)
    {
        // Above the horizon: a point's hour-angle distance east of the meridian as a fraction of its
        // semi-diurnal arc, 0 at the MC and 1 at the Ascendant. Below: its hour-angle distance from the
        // lower meridian as a fraction of its semi-nocturnal arc, 0 at the IC and 1 at the Ascendant.
        const auto above = [&](double lam)
        {
            double ra, dec;
            EquatorialOf(lam, eps, ra, dec);
            return std::remainder(ra - ramc, kTwoPi) / SemiDiurnalArc(dec, lat);
        };
        const auto below = [&](double lam)
        {
            double ra, dec;
            EquatorialOf(lam, eps, ra, dec);
            return std::remainder(ramc + kPi - ra, kTwoPi) / (kPi - SemiDiurnalArc(dec, lat));
        };
        const double c11 = SolveOnArc(mc, upper, 1.0 / 3.0, above);
        const double c12 = SolveOnArc(mc, upper, 2.0 / 3.0, above);
        const double c2 = SolveOnArc(asc, lower, 2.0 / 3.0, below);
        const double c3 = SolveOnArc(asc, lower, 1.0 / 3.0, below);
        half = {asc, c2, c3, ic, Wrap(c11 + kPi), Wrap(c12 + kPi)};
    }
    else
    {
        half = {asc, Wrap(asc + lower / 3), Wrap(asc + 2 * lower / 3),
                ic,  Wrap(ic + upper / 3),  Wrap(ic + 2 * upper / 3)};
    }
    for (std::size_t i = 0; i < half.size(); ++i)
    {
        cusps[i] = half[i];
        cusps[i + 6] = Wrap(half[i] + kPi);
    }
    cusps[9] = mc; // the Midheaven itself, not IC + pi rounded twice
    return used;
}

} // namespace mdc::astro
