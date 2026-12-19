// Tithi end times: the library's apparent Moon-minus-Sun longitude (mdcElongation) against the three
// end times printed in the Indian Astronomical Ephemeris 2022 (Positional Astronomy Centre, IMD):
//   p. 382, Pausha 12 (2 Jan 2022): K 30 ends 24 h 03.5 min IST
//   p. 388, Chaitra 1 (22 Mar 2022): K 4 ends 6 h 24.6 min IST, K 5 ends 28 h 22.2 min IST
// (scans: codex-research/sources/pages/iae-p382.jpg, iae-p388.jpg). IAE prints 0.1 min = 6 s, so each
// printed time carries +-3 s. IST = UT + 5 h 30 min; hours past 24 continue into the next civil day.
// Tithi k ends when the unwrapped Moon-Sun longitude difference reaches 12 deg * k (k = 1..30);
// K n (Krishna) is k = 15 + n, K 30 is k = 30 (Amavasya).
// Also prints the elongation rate, to turn an angular difference into seconds.
// Build (repo root, bash): . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/25-probes/tithi_vs_iae.cpp $MDC_CORE_SRCS -o tests/.build/tithi_vs_iae
#include "src/mdc.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
namespace
{
constexpr double kPi = 3.14159265358979323846, kUnixAtEngineZero = 946727936.0;
double wrapPm(double x) { x = std::fmod(x + kPi, 2 * kPi); if (x < 0) x += 2 * kPi; return x - kPi; }
double gap(double t, double targetRad)
{
    double e = 0;
    mdcElongation(t, &e);
    return wrapPm(e - targetRad);
}
double crossing(double guess, double targetRad)
{
    double a = guess - 6 * 3600.0, b = guess + 6 * 3600.0;
    for (int i = 0; i < 80; ++i)
    {
        const double m = 0.5 * (a + b);
        (gap(m, targetRad) < 0 ? a : b) = m;
    }
    return 0.5 * (a + b);
}
} // namespace
int main(int argc, char** argv)
{
    // args: label tithi_index unix_seconds_UT_printed
    for (int i = 1; i + 2 < argc; i += 3)
    {
        const int k = std::atoi(argv[i + 1]);
        const double printed = std::atof(argv[i + 2]) - kUnixAtEngineZero;
        const double target = 12.0 * k * kPi / 180.0;
        const double ours = crossing(printed, target);
        double e1 = 0, e2 = 0;
        mdcElongation(ours - 60, &e1);
        mdcElongation(ours + 60, &e2);
        const double rateArcsecPerSec = wrapPm(e2 - e1) * 648000.0 / kPi / 120.0;
        std::printf("%-10s k=%2d (%5.1f deg)  IAE %.1f s  ours - IAE = %+6.1f s   elongation rate %.3f arcsec/s -> 20.5 arcsec = %.0f s\n",
                    argv[i], k, 12.0 * k, std::atof(argv[i + 2]), ours - printed, rateArcsecPerSec, 20.5 / rateArcsecPerSec);
    }
}
