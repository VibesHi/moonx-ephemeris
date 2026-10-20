#include "aspects.h"
#include <cmath>
#include "../mdc_astro.h"

namespace mdc::astro
{

namespace
{

constexpr double kTwoPi = 6.283185307179586476925287;
// Allowance in the orb test and in comparing two rules, radians (~2e-7"): longitudes and rules
// converted from degrees, and the separation's subtraction, carry a few ulps, which must not turn an
// exactly-on-the-edge separation or an exact tie into its opposite.
constexpr double kEdge = 1e-12;

} // namespace

int FindAspects(const double* lon, int count, const MdcAspectRule* rules, int ruleCount, MdcAspect* out,
                int capacity)
{
    int found = 0;
    for (int a = 0; a < count; ++a)
        for (int b = a + 1; b < count; ++b)
        {
            const double separation = std::fabs(std::remainder(lon[a] - lon[b], kTwoPi)); // [0, pi]
            int best = -1;
            double bestOff = 0;
            for (int k = 0; k < ruleCount; ++k)
            {
                const double off = separation - rules[k].angleRad;
                if (std::fabs(off) <= rules[k].orbRad + kEdge &&
                    (best < 0 || std::fabs(off) < std::fabs(bestOff) - kEdge))
                {
                    best = k;
                    bestOff = off;
                }
            }
            if (best < 0) continue;
            if (found < capacity)
            {
                out[found].a = a;
                out[found].b = b;
                out[found].rule = best;
                out[found].orbRad = bestOff;
            }
            ++found;
        }
    return found;
}

} // namespace mdc::astro
