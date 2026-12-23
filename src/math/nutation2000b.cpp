#include "nutation2000b.h"
#include "delaunay_multiples.h"
#include <array>
#include <cmath>
#include <cstdint>

namespace mdc
{

namespace
{

constexpr double kArcsecPerTurn = 1296000.0;
constexpr double kArcsecToRad = 4.848136811095359935899141e-6;

// One lunisolar term: multipliers of (l, l', F, D, Omega), then the amplitudes in units of 0.1 uas:
// psi sin, psi sin * t, psi cos, eps cos, eps cos * t, eps sin (McCarthy & Luzum 2003; NOVAS cls_t).
// The model gives every amplitude as a whole number of 0.1 uas, so they are stored as int32 (exact,
// and half the bytes of NOVAS's doubles). A constructor rather than an aggregate: brace-initialized
// aggregate rows trip clang-tidy's modernize-use-designated-initializers, whose fix is C++20.
struct Term
{
    constexpr Term(std::array<signed char, 5> nIn, std::array<std::int32_t, 6> cIn) : c(cIn), n(nIn)
    {
    }

    std::array<std::int32_t, 6> c;
    std::array<signed char, 5> n;
};

// clang-format off
constexpr std::array<Term, 77> kTerms = {{
    {{ 0,  0,  0,  0,  1}, {-172064161, -174666, 33386, 92052331, 9086, 15377}},
    {{ 0,  0,  2, -2,  2}, {-13170906, -1675, -13696, 5730336, -3015, -4587}},
    {{ 0,  0,  2,  0,  2}, {-2276413, -234, 2796, 978459, -485, 1374}},
    {{ 0,  0,  0,  0,  2}, {2074554, 207, -698, -897492, 470, -291}},
    {{ 0,  1,  0,  0,  0}, {1475877, -3633, 11817, 73871, -184, -1924}},
    {{ 0,  1,  2, -2,  2}, {-516821, 1226, -524, 224386, -677, -174}},
    {{ 1,  0,  0,  0,  0}, {711159, 73, -872, -6750, 0, 358}},
    {{ 0,  0,  2,  0,  1}, {-387298, -367, 380, 200728, 18, 318}},
    {{ 1,  0,  2,  0,  2}, {-301461, -36, 816, 129025, -63, 367}},
    {{ 0, -1,  2, -2,  2}, {215829, -494, 111, -95929, 299, 132}},
    {{ 0,  0,  2, -2,  1}, {128227, 137, 181, -68982, -9, 39}},
    {{-1,  0,  2,  0,  2}, {123457, 11, 19, -53311, 32, -4}},
    {{-1,  0,  0,  2,  0}, {156994, 10, -168, -1235, 0, 82}},
    {{ 1,  0,  0,  0,  1}, {63110, 63, 27, -33228, 0, -9}},
    {{-1,  0,  0,  0,  1}, {-57976, -63, -189, 31429, 0, -75}},
    {{-1,  0,  2,  2,  2}, {-59641, -11, 149, 25543, -11, 66}},
    {{ 1,  0,  2,  0,  1}, {-51613, -42, 129, 26366, 0, 78}},
    {{-2,  0,  2,  0,  1}, {45893, 50, 31, -24236, -10, 20}},
    {{ 0,  0,  0,  2,  0}, {63384, 11, -150, -1220, 0, 29}},
    {{ 0,  0,  2,  2,  2}, {-38571, -1, 158, 16452, -11, 68}},
    {{ 0, -2,  2, -2,  2}, {32481, 0, 0, -13870, 0, 0}},
    {{-2,  0,  0,  2,  0}, {-47722, 0, -18, 477, 0, -25}},
    {{ 2,  0,  2,  0,  2}, {-31046, -1, 131, 13238, -11, 59}},
    {{ 1,  0,  2, -2,  2}, {28593, 0, -1, -12338, 10, -3}},
    {{-1,  0,  2,  0,  1}, {20441, 21, 10, -10758, 0, -3}},
    {{ 2,  0,  0,  0,  0}, {29243, 0, -74, -609, 0, 13}},
    {{ 0,  0,  2,  0,  0}, {25887, 0, -66, -550, 0, 11}},
    {{ 0,  1,  0,  0,  1}, {-14053, -25, 79, 8551, -2, -45}},
    {{-1,  0,  0,  2,  1}, {15164, 10, 11, -8001, 0, -1}},
    {{ 0,  2,  2, -2,  2}, {-15794, 72, -16, 6850, -42, -5}},
    {{ 0,  0, -2,  2,  0}, {21783, 0, 13, -167, 0, 13}},
    {{ 1,  0,  0, -2,  1}, {-12873, -10, -37, 6953, 0, -14}},
    {{ 0, -1,  0,  0,  1}, {-12654, 11, 63, 6415, 0, 26}},
    {{-1,  0,  2,  2,  1}, {-10204, 0, 25, 5222, 0, 15}},
    {{ 0,  2,  0,  0,  0}, {16707, -85, -10, 168, -1, 10}},
    {{ 1,  0,  2,  2,  2}, {-7691, 0, 44, 3268, 0, 19}},
    {{-2,  0,  2,  0,  0}, {-11024, 0, -14, 104, 0, 2}},
    {{ 0,  1,  2,  0,  2}, {7566, -21, -11, -3250, 0, -5}},
    {{ 0,  0,  2,  2,  1}, {-6637, -11, 25, 3353, 0, 14}},
    {{ 0, -1,  2,  0,  2}, {-7141, 21, 8, 3070, 0, 4}},
    {{ 0,  0,  0,  2,  1}, {-6302, -11, 2, 3272, 0, 4}},
    {{ 1,  0,  2, -2,  1}, {5800, 10, 2, -3045, 0, -1}},
    {{ 2,  0,  2, -2,  2}, {6443, 0, -7, -2768, 0, -4}},
    {{-2,  0,  0,  2,  1}, {-5774, -11, -15, 3041, 0, -5}},
    {{ 2,  0,  2,  0,  1}, {-5350, 0, 21, 2695, 0, 12}},
    {{ 0, -1,  2, -2,  1}, {-4752, -11, -3, 2719, 0, -3}},
    {{ 0,  0,  0, -2,  1}, {-4940, -11, -21, 2720, 0, -9}},
    {{-1, -1,  0,  2,  0}, {7350, 0, -8, -51, 0, 4}},
    {{ 2,  0,  0, -2,  1}, {4065, 0, 6, -2206, 0, 1}},
    {{ 1,  0,  0,  2,  0}, {6579, 0, -24, -199, 0, 2}},
    {{ 0,  1,  2, -2,  1}, {3579, 0, 5, -1900, 0, 1}},
    {{ 1, -1,  0,  0,  0}, {4725, 0, -6, -41, 0, 3}},
    {{-2,  0,  2,  0,  2}, {-3075, 0, -2, 1313, 0, -1}},
    {{ 3,  0,  2,  0,  2}, {-2904, 0, 15, 1233, 0, 7}},
    {{ 0, -1,  0,  2,  0}, {4348, 0, -10, -81, 0, 2}},
    {{ 1, -1,  2,  0,  2}, {-2878, 0, 8, 1232, 0, 4}},
    {{ 0,  0,  0,  1,  0}, {-4230, 0, 5, -20, 0, -2}},
    {{-1, -1,  2,  2,  2}, {-2819, 0, 7, 1207, 0, 3}},
    {{-1,  0,  2,  0,  0}, {-4056, 0, 5, 40, 0, -2}},
    {{ 0, -1,  2,  2,  2}, {-2647, 0, 11, 1129, 0, 5}},
    {{-2,  0,  0,  0,  1}, {-2294, 0, -10, 1266, 0, -4}},
    {{ 1,  1,  2,  0,  2}, {2481, 0, -7, -1062, 0, -3}},
    {{ 2,  0,  0,  0,  1}, {2179, 0, -2, -1129, 0, -2}},
    {{-1,  1,  0,  1,  0}, {3276, 0, 1, -9, 0, 0}},
    {{ 1,  1,  0,  0,  0}, {-3389, 0, 5, 35, 0, -2}},
    {{ 1,  0,  2,  0,  0}, {3339, 0, -13, -107, 0, 1}},
    {{-1,  0,  2, -2,  1}, {-1987, 0, -6, 1073, 0, -2}},
    {{ 1,  0,  0,  0,  2}, {-1981, 0, 0, 854, 0, 0}},
    {{-1,  0,  0,  1,  0}, {4026, 0, -353, -553, 0, -139}},
    {{ 0,  0,  2,  1,  2}, {1660, 0, -5, -710, 0, -2}},
    {{-1,  0,  2,  4,  2}, {-1521, 0, 9, 647, 0, 4}},
    {{-1,  1,  0,  1,  1}, {1314, 0, 0, -700, 0, 0}},
    {{ 0, -2,  2, -2,  1}, {-1283, 0, 0, 672, 0, 0}},
    {{ 1,  0,  2,  2,  1}, {-1331, 0, 8, 663, 0, 4}},
    {{-2,  0,  2,  2,  2}, {1383, 0, -2, -594, 0, -2}},
    {{-1,  0,  0,  0,  2}, {1405, 0, 4, -610, 0, 2}},
    {{ 1,  1,  2, -2,  2}, {1290, 0, 0, -556, 0, 0}},
}};
// clang-format on
static_assert(MaxDelaunayMultiple(kTerms) <= DelaunayMultiples::kMax, "multiples table too small");

} // namespace

// NOLINTNEXTLINE(misc-use-internal-linkage) -- declared in nutation.h and used by the other modules
void PositionNutation(double tt, double& dpsiArcsec, double& depsArcsec)
{
#include "terms.inc"
    const double t = tt / 36525.0;
    // IERS 2010 section 5.7.2. Reduce the arguments before forming multiples.
    const auto angle = [](double x) {
        return (x - kArcsecPerTurn * std::nearbyint(x / kArcsecPerTurn)) * kArcsecToRad;
    };
    const double el = angle(485868.249036 + t*(1717915923.2178 + t*(31.8792 + t*(.051635 - .00024470*t))));
    const double elp = angle(1287104.79305 + t*(129596581.0481 + t*(-.5532 + t*(.000136 - .00001149*t))));
    const double f = angle(335779.526232 + t*(1739527262.8478 + t*(-12.7512 + t*(-.001037 + .00000417*t))));
    const double d = angle(1072260.70369 + t*(1602961601.2090 + t*(-6.3706 + t*(.006593 - .00003169*t))));
    const double om = angle(450160.398036 + t*(-6962890.5431 + t*(7.4722 + t*(.007702 - .00005939*t))));
    // Each required angle is the difference of two of these short sums.
    struct Wave { double c, s; };
    const auto wave = [](double x) { return Wave{std::cos(x), std::sin(x)}; };
    std::array<Wave, 6 + sizeof steps / sizeof steps[0]> z = {
        Wave{1, 0}, wave(el), wave(elp), wave(f + om), wave(d), wave(om),
    };
    const auto difference = [&](const unsigned char* pair) {
        const auto a = z[pair[0]], b = z[pair[1]];
        return Wave{a.c * b.c + a.s * b.s, a.s * b.c - a.c * b.s};
    };
    int j = 6;
    for (const auto& step : steps) z[j++] = difference(step);
    double dp = 0.0, de = 0.0;
    for (int i = kPositionTerms; i-- > 0;)
    {
        const Term& k = kTerms[i];
        const auto [c, s] = difference(pairs[i]);
        dp += (k.c[0] + k.c[1] * t) * s + k.c[2] * c;
        de += (k.c[3] + k.c[4] * t) * c + k.c[5] * s;
    }
    const double j2 = -2.7774e-6 * t;
    dpsiArcsec = (dp * 1.0e-7 - .000135) * (1.0 + .4697e-6 + j2);
    depsArcsec = (de * 1.0e-7 + .000388) * (1.0 + j2);
}

void Nutation2000BFull(double tt, double& dpsiArcsec, double& depsArcsec)
{
    const double t = tt / 36525.0;
    // Delaunay arguments, Simon et al. (1994), as IAU 2000B evaluates them (linear terms only).
    const double el = std::fmod(485868.249036 + t * 1717915923.2178, kArcsecPerTurn) * kArcsecToRad;
    const double elp = std::fmod(1287104.79305 + t * 129596581.0481, kArcsecPerTurn) * kArcsecToRad;
    const double f = std::fmod(335779.526232 + t * 1739527262.8478, kArcsecPerTurn) * kArcsecToRad;
    const double d = std::fmod(1072260.70369 + t * 1602961601.2090, kArcsecPerTurn) * kArcsecToRad;
    const double om = std::fmod(450160.398036 - t * 6962890.5431, kArcsecPerTurn) * kArcsecToRad;
    const DelaunayMultiples mult({el, elp, f, d, om});
    double dp = 0.0, de = 0.0;
    // Sum the terms in reverse table order, as SOFA's iauNut00b does.
    for (auto it = kTerms.rbegin(); it != kTerms.rend(); ++it)
    {
        const Term& k = *it;
        double c, s;
        mult.Of(k.n, c, s);
        dp += (k.c[0] + k.c[1] * t) * s + k.c[2] * c;
        de += (k.c[3] + k.c[4] * t) * c + k.c[5] * s;
    }
    // 0.1 uas -> arcsec, plus the model's fixed planetary bias (arcsec).
    dpsiArcsec = dp * 1.0e-7 - 0.000135;
    depsArcsec = de * 1.0e-7 + 0.000388;
}

} // namespace mdc
