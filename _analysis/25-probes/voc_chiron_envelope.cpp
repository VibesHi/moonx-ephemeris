// Probe for _analysis/25 (void-of-course with caller-chosen bodies): does the one-root bracket of the
// solver (Moon minus body longitude rate within 9.563..16.753 deg/day, voc_existing_calls.cpp part 1)
// also hold for Chiron, the one body the planets module serves that part 1 left out? Same method: every
// 6 h over Chiron's whole span (1600-01-02 .. 2499-12-31), 1-minute central differences.
//
//   bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/25-probes/voc_chiron_envelope.cpp \
//       $MDC_SRCS -o "$TMPDIR/voc_chiron_envelope"'
//   "$TMPDIR/voc_chiron_envelope"
#include "src/mdc.h"
#include "src/mdc_planets.h"

#include <cmath>
#include <cstdio>

namespace
{
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180;
constexpr double kDay = 86400;
constexpr int kChiron = 2002060;

double EngineFromYear(int year) { return (year - 2000) * 365.2425 * kDay; }
} // namespace

int main()
{
    double minRel = 1e9, maxRel = -1e9, minChiron = 1e9, maxChiron = -1e9;
    long samples = 0, failures = 0;
    for (double t = EngineFromYear(1600) + 2 * kDay; t < EngineFromYear(2500) - 2 * kDay; t += 6 * 3600)
    {
        double m0 = 0, m1 = 0, c0 = 0, c1 = 0, lat = 0, d = 0;
        if (mdcMoonEcliptic(t - 60, &m0, &lat, &d) || mdcMoonEcliptic(t + 60, &m1, &lat, &d) ||
            mdcPlanetEcliptic(t - 60, kChiron, &c0, &lat, &d) || mdcPlanetEcliptic(t + 60, kChiron, &c1, &lat, &d))
        {
            ++failures;
            continue;
        }
        const double moonRate = std::remainder(m1 - m0, 2 * kPi) / 120 * kDay / kDeg;
        const double chironRate = std::remainder(c1 - c0, 2 * kPi) / 120 * kDay / kDeg;
        minRel = std::fmin(minRel, moonRate - chironRate);
        maxRel = std::fmax(maxRel, moonRate - chironRate);
        minChiron = std::fmin(minChiron, chironRate);
        maxChiron = std::fmax(maxChiron, chironRate);
        ++samples;
    }
    std::printf("Moon minus Chiron longitude rate, 1600..2500 every 6 h (%ld samples, %ld failed calls): "
                "min %.3f deg/day, max %.3f; Chiron's own rate %.4f .. %.4f deg/day\n",
                samples, failures, minRel, maxRel, minChiron, maxChiron);
    return 0;
}
