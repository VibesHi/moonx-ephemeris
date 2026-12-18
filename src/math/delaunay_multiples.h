#pragma once
#ifndef MDC_MATH_DELAUNAY_MULTIPLES_H
#define MDC_MATH_DELAUNAY_MULTIPLES_H

// Internal. The tables store the cosine and sine of integer multiples -4..+4 of the five
// Delaunay arguments (l, l', F, D, Omega). The constructor uses angle-sum identities
// to build the tables once per evaluation. For a series term, Of() combines entries
// using the same identities, as AddThe does in moon/lunar_series.cpp.
//
// Both math/nutation2000b.cpp and astro/sidereal.cpp use MaxDelaunayMultiple to check
// the multiplier range at compile time. See tests/astro_tests.cpp for comparisons of
// the final nutation and apparent sidereal time results with SOFA.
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
