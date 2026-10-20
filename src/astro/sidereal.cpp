#include "sidereal.h"
#include <array>
#include <cmath>
#include <cstddef>
#include "../math/nutation.h"
#include "../math/delaunay_multiples.h"
#include "../math/nutation2000b.h"

namespace mdc::astro
{

namespace
{

constexpr double kTwoPi = 6.283185307179586476925287;
constexpr double kArcsecToRad = 4.848136811095359935899141e-6;
constexpr double kArcsecPerTurn = 1296000.0;

// IERS Conventions 2010 Table 5.2d, the non-polynomial part of s + XY/2 (unit: microarcsecond):
// the power of t the term multiplies, C_s (sin) and C_c (cos) amplitudes, then the multipliers of
// l, l', F, D, Om, L_Me, L_Ve, L_E, L_Ma, L_J, L_Sa, L_U, L_Ne, p_A. Extracted mechanically.
// A constructor rather than an aggregate: see nutation2000b.cpp's Term. It also records `width`,
// the columns up to the row's last non-zero multiplier: 64 of the 66 rows use only the five Delaunay
// arguments and take their cos/sin from the DelaunayMultiples table; the other two are summed and
// evaluated directly.
struct Term
{
    constexpr Term(int jIn, double sIn, double cIn, std::array<signed char, 14> nIn)
        : j(jIn), s(sIn), c(cIn), n(nIn), width(static_cast<unsigned char>(Width(nIn)))
    {
    }

    static constexpr std::size_t Width(const std::array<signed char, 14>& m)
    {
        std::size_t w = m.size();
        while (w > 0 && m[w - 1] == 0)
            --w;
        return w;
    }

    int j;
    double s;
    double c;
    std::array<signed char, 14> n;
    unsigned char width; // fits the row's padding: no extra bytes
};

// clang-format off
constexpr std::array<Term, 66> kSTerms = {{
    {0, -2640.73, 0.39, { 0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 1
    {0, -63.53, 0.02, { 0,  0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 2
    {0, -11.75, -0.01, { 0,  0,  2, -2,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 3
    {0, -11.21, -0.01, { 0,  0,  2, -2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 4
    {0, 4.57, 0.00, { 0,  0,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 5
    {0, -2.02, 0.00, { 0,  0,  2,  0,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 6
    {0, -1.98, 0.00, { 0,  0,  2,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 7
    {0, 1.72, 0.00, { 0,  0,  0,  0,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 8
    {0, 1.41, 0.01, { 0,  1,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 9
    {0, 1.26, 0.01, { 0,  1,  0,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 10
    {0, 0.63, 0.00, { 1,  0,  0,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 11
    {0, 0.63, 0.00, { 1,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 12
    {0, -0.46, 0.00, { 0,  1,  2, -2,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 13
    {0, -0.45, 0.00, { 0,  1,  2, -2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 14
    {0, -0.36, 0.00, { 0,  0,  4, -4,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 15
    {0, 0.24, 0.12, { 0,  0,  1, -1,  1,  0, -8, 12,  0,  0,  0,  0,  0,  0}},  // 16
    {0, -0.32, 0.00, { 0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 17
    {0, -0.28, 0.00, { 0,  0,  2,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 18
    {0, -0.27, 0.00, { 1,  0,  2,  0,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 19
    {0, -0.26, 0.00, { 1,  0,  2,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 20
    {0, 0.21, 0.00, { 0,  0,  2, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 21
    {0, -0.19, 0.00, { 0,  1, -2,  2, -3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 22
    {0, -0.18, 0.00, { 0,  1, -2,  2, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 23
    {0, 0.10, -0.05, { 0,  0,  0,  0,  0,  0,  8, -13,  0,  0,  0,  0,  0, -1}},  // 24
    {0, -0.15, 0.00, { 0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 25
    {0, 0.14, 0.00, { 2,  0, -2,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 26
    {0, 0.14, 0.00, { 0,  1,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 27
    {0, -0.14, 0.00, { 1,  0,  0, -2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 28
    {0, -0.14, 0.00, { 1,  0,  0, -2, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 29
    {0, -0.13, 0.00, { 0,  0,  4, -2,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 30
    {0, 0.11, 0.00, { 0,  0,  2, -2,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 31
    {0, -0.11, 0.00, { 1,  0, -2,  0, -3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 32
    {0, -0.11, 0.00, { 1,  0, -2,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 33
    {1, -0.07, 3.57, { 0,  0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 34
    {1, 1.73, -0.03, { 0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 35
    {1, 0.00, 0.48, { 0,  0,  2, -2,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 36
    {2, 743.52, -0.17, { 0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 37
    {2, 56.91, 0.06, { 0,  0,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 38
    {2, 9.84, -0.01, { 0,  0,  2,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 39
    {2, -8.85, 0.01, { 0,  0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 40
    {2, -6.38, -0.05, { 0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 41
    {2, -3.07, 0.00, { 1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 42
    {2, 2.23, 0.00, { 0,  1,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 43
    {2, 1.67, 0.00, { 0,  0,  2,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 44
    {2, 1.30, 0.00, { 1,  0,  2,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 45
    {2, 0.93, 0.00, { 0,  1, -2,  2, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 46
    {2, 0.68, 0.00, { 1,  0,  0, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 47
    {2, -0.55, 0.00, { 0,  0,  2, -2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 48
    {2, 0.53, 0.00, { 1,  0, -2,  0, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 49
    {2, -0.27, 0.00, { 0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 50
    {2, -0.27, 0.00, { 1,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 51
    {2, -0.26, 0.00, { 1,  0, -2, -2, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 52
    {2, -0.25, 0.00, { 1,  0,  0,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 53
    {2, 0.22, 0.00, { 1,  0,  2,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 54
    {2, -0.21, 0.00, { 2,  0,  0, -2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 55
    {2, 0.20, 0.00, { 2,  0, -2,  0, -1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 56
    {2, 0.17, 0.00, { 0,  0,  2,  2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 57
    {2, 0.13, 0.00, { 2,  0,  2,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 58
    {2, -0.13, 0.00, { 2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 59
    {2, -0.12, 0.00, { 1,  0,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 60
    {2, -0.11, 0.00, { 0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 61
    {3, 0.30, -23.42, { 0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 62
    {3, -0.03, -1.46, { 0,  0,  2, -2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 63
    {3, -0.01, -0.25, { 0,  0,  2,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 64
    {3, 0.00, 0.23, { 0,  0,  0,  0,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 65
    {4, -0.26, -0.01, { 0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0}},  // 66
}};
// clang-format on
static_assert(MaxDelaunayMultiple(kSTerms) <= DelaunayMultiples::kMax, "multiples table too small");

// Fundamental arguments of the nutation theory: IERS 2010 eq. 5.43 (Delaunay, arcseconds, t in
// Julian centuries TDB) and eq. 5.44 (planetary mean longitudes and general precession, radians).
using Arguments = std::array<double, 14>;
Arguments FundamentalArguments(double t)
{
    Arguments a{};
    auto arc = [](double v) { return std::fmod(v, kArcsecPerTurn) * kArcsecToRad; };
    a[0] = arc(485868.249036 + t * (1717915923.2178 + t * (31.8792 + t * (0.051635 + t * -0.00024470))));
    a[1] = arc(1287104.793048 + t * (129596581.0481 + t * (-0.5532 + t * (0.000136 + t * -0.00001149))));
    a[2] = arc(335779.526232 + t * (1739527262.8478 + t * (-12.7512 + t * (-0.001037 + t * 0.00000417))));
    a[3] = arc(1072260.703692 + t * (1602961601.2090 + t * (-6.3706 + t * (0.006593 + t * -0.00003169))));
    a[4] = arc(450160.398036 + t * (-6962890.5431 + t * (7.4722 + t * (0.007702 + t * -0.00005939))));
    a[5] = std::fmod(4.402608842 + 2608.7903141574 * t, kTwoPi);
    a[6] = std::fmod(3.176146697 + 1021.3285546211 * t, kTwoPi);
    a[7] = std::fmod(1.753470314 + 628.3075849991 * t, kTwoPi);
    a[8] = std::fmod(6.203480913 + 334.0612426700 * t, kTwoPi);
    a[9] = std::fmod(0.599546497 + 52.9690962641 * t, kTwoPi);
    a[10] = std::fmod(0.874016757 + 21.3299104960 * t, kTwoPi);
    a[11] = std::fmod(5.481293872 + 7.4781598567 * t, kTwoPi);
    a[12] = std::fmod(5.311886287 + 3.8133035638 * t, kTwoPi);
    a[13] = (0.02438175 + 0.00000538691 * t) * t;
    return a;
}

// s + XY/2, radians: Table 5.2d polynomial part plus the series above.
double SPlusXYHalf(double t)
{
    const Arguments a = FundamentalArguments(t);
    const DelaunayMultiples mult({a[0], a[1], a[2], a[3], a[4]});
    std::array<double, 5> w{}; // microarcseconds, per power of t
    for (auto it = kSTerms.rbegin(); it != kSTerms.rend(); ++it)
    {
        double c, s;
        if (it->width <= 5)
            mult.Of(it->n, c, s);
        else // the two rows with planetary arguments
        {
            double arg = 0.0;
            for (std::size_t k = 0; k < it->width; ++k)
                arg += it->n[k] * a[k];
            c = std::cos(arg);
            s = std::sin(arg);
        }
        w[it->j] += it->s * s + it->c * c;
    }
    const double poly = 94.0 + t * (3808.65 + t * (-122.68 + t * (-72574.11 + t * (27.98 + t * 15.62))));
    const double series = w[0] + t * (w[1] + t * (w[2] + t * (w[3] + t * w[4])));
    return (poly + series) * 1.0e-6 * kArcsecToRad;
}

} // namespace

double EarthRotationAngle(double ut)
{
    // ERA = 2pi (0.7790572732640 + 1.00273781191135448 Tu), Tu = UT1 days from J2000.0 (IERS 2010
    // eq. 5.15). The whole-day part of 1.00273781191135448*Tu is a multiple of 2pi; splitting it off
    // first keeps the full double precision of the fractional rotation at the domain edges.
    const double r =
        std::fmod(kTwoPi * (std::fmod(ut, 1.0) + 0.7790572732640 + 0.00273781191135448 * ut), kTwoPi);
    return r < 0 ? r + kTwoPi : r;
}

double EquationOfOrigins(double tt)
{
    double dpsi, deps;
    Nutation2000BFull(tt, dpsi, deps);
    return EquationOfOrigins(tt, dpsi, deps);
}

double EquationOfOrigins(double tt, double dpsi, double deps)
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
    const double eps = mdc::MeanObliquityDeg(tt) * (kTwoPi / 360.0) + deps * kArcsecToRad;
    const double cg = std::cos(gb), sg = std::sin(gb), cp = std::cos(pb), sp = std::sin(pb);
    const double cs = std::cos(psi), ss = std::sin(psi), ce = std::cos(eps), se = std::sin(eps);
    // Upsilon (equinox, top row) and y (middle row) of the classical NPB matrix — W&C 2006 eqs. 13-14.
    const std::array<double, 3> u = {cs * cg + ss * cp * sg, cs * sg - ss * cp * cg, -ss * sp};
    const double k = ce * cs * cp + se * sp;
    const std::array<double, 3> y = {ce * ss * cg - k * sg, ce * ss * sg + k * cg, ce * cs * sp - se * cp};
    // n = CIP = Upsilon x y (bottom row), then Sigma — eq. 15.
    const double X = u[1] * y[2] - u[2] * y[1], Y = u[2] * y[0] - u[0] * y[2], Z = u[0] * y[1] - u[1] * y[0];
    const std::array<double, 3> sig = {1.0 - X * X / (1.0 + Z), -X * Y / (1.0 + Z), -X};
    const double s = SPlusXYHalf(t) - X * Y / 2.0;
    const double num = y[0] * sig[0] + y[1] * sig[1] + y[2] * sig[2];
    const double den = u[0] * sig[0] + u[1] * sig[1] + u[2] * sig[2];
    return s - std::atan2(num, den); // eq. 16
}

double Gast2006(double ut, double tt)
{
    double dpsi, deps;
    Nutation2000BFull(tt, dpsi, deps);
    return Gast2006(ut, tt, dpsi, deps);
}

double Gast2006(double ut, double tt, double dpsi, double deps)
{
    const double r = std::fmod(EarthRotationAngle(ut) - EquationOfOrigins(tt, dpsi, deps), kTwoPi); // eq. 17
    return r < 0 ? r + kTwoPi : r;
}

} // namespace mdc::astro
