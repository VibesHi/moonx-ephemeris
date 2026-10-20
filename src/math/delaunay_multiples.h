#pragma once
#ifndef MDC_MATH_DELAUNAY_MULTIPLES_H
#define MDC_MATH_DELAUNAY_MULTIPLES_H

// INTERNAL. cos and sin of the integer multiples -4..+4 of the five Delaunay arguments
// (l, l', F, D, Omega), built once per evaluation by the angle-sum identity, so that a series term's
// cos/sin is a product of table entries instead of a trigonometric call — the technique
// moon/lunar_series.cpp uses (its co/si tables and AddThe). Both series that use it (math/nutation2000b.cpp, astro/sidereal.cpp) need multiples up to
// 4 only, which each table checks at compile time (MaxDelaunayMultiple).
//
// Against direct sin/cos of the summed argument the results agree to a few ulps (IAU 2000B vs SOFA
// stays at rounding level, tests/astro_tests.cpp); the cost is in docs/performance.md.
#include <array>
#include <cmath>
#include <cstddef>

namespace mdc
{

class DelaunayMultiples
{
    public:
    static constexpr int kMax = 4;

    explicit DelaunayMultiples(const std::array<double, 5>& args)
    {
        for (std::size_t k = 0; k < args.size(); ++k)
        {
            co_[kMax][k] = 1.0;
            si_[kMax][k] = 0.0;
            co_[kMax + 1][k] = std::cos(args[k]);
            si_[kMax + 1][k] = std::sin(args[k]);
            for (std::size_t m = kMax + 2; m < co_.size(); ++m) // (m)x = (m-1)x + x
            {
                co_[m][k] = co_[m - 1][k] * co_[kMax + 1][k] - si_[m - 1][k] * si_[kMax + 1][k];
                si_[m][k] = si_[m - 1][k] * co_[kMax + 1][k] + co_[m - 1][k] * si_[kMax + 1][k];
            }
            for (std::size_t m = 1; m <= kMax; ++m) // cosine even, sine odd
            {
                co_[kMax - m][k] = co_[kMax + m][k];
                si_[kMax - m][k] = -si_[kMax + m][k];
            }
        }
    }

    // cos and sin of n[0] l + n[1] l' + n[2] F + n[3] D + n[4] Omega (the first five entries of n).
    template <std::size_t N> void Of(const std::array<signed char, N>& n, double& c, double& s) const
    {
        static_assert(N >= 5, "a Delaunay multiplier row has at least five columns");
        c = 1.0;
        s = 0.0;
        for (std::size_t k = 0; k < 5; ++k)
        {
            if (n[k] == 0) continue;
            const int multiple = n[k] + kMax; // in [0, 2 kMax] by the tables' static_asserts
            const auto row = static_cast<std::size_t>(multiple);
            const double cn = c * co_[row][k] - s * si_[row][k];
            s = s * co_[row][k] + c * si_[row][k];
            c = cn;
        }
    }

    private:
    std::array<std::array<double, 5>, 2 * kMax + 1> co_{};
    std::array<std::array<double, 5>, 2 * kMax + 1> si_{};
};

// The largest |multiplier| in the Delaunay columns of a term table, for the tables' static_asserts.
template <typename Table> constexpr int MaxDelaunayMultiple(const Table& table)
{
    int mx = 0;
    for (const auto& term : table)
        for (std::size_t k = 0; k < 5; ++k)
        {
            const int v = term.n[k] < 0 ? -term.n[k] : term.n[k]; // std::abs is not constexpr in C++17
            if (v > mx) mx = v;
        }
    return mx;
}

} // namespace mdc

#endif
