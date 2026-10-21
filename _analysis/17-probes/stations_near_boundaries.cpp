// Whole domain: every station's distance to the nearest sign boundary; how many are within 1', 1", 0.1".
#include "src/planets/planet_data.h"
#include "src/planets/stations.h"
#include "src/planets/apparent.h"
#include <cmath>
#include <cstdio>
using namespace mdc::planets;
int main() {
    const int idx[] = {kMercury, kVenus, kMars, kJupiter, kSaturn, kUranus, kNeptune, kPluto, kChiron};
    const char* nm[] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto", "Chiron"};
    for (int b = 0; b < 9; ++b) {
        const double t0 = b == 8 ? -146000.0 : -1462000.0, t1 = b == 8 ? 182600.0 : 365200.0;
        int n = 0, m1 = 0, s1 = 0, s01 = 0; double best = 1e9, bestT = 0;
        Station s{};
        for (double t = t0; NextStation(idx[b], t, s) && s.tt < t1; t = s.tt + 60.0 / 86400) {
            Apparent a{}; ApparentEcliptic(idx[b], s.tt, a);
            const double d = std::fabs(std::remainder(a.lonRad, M_PI / 6)) * 206264.806;
            ++n; if (d < 60) ++m1; if (d < 1) ++s1; if (d < 0.1) ++s01;
            if (d < best) { best = d; bestT = s.tt; }
        }
        std::printf("%-8s %6d stations: within 1' %4d, 1\" %3d, 0.1\" %2d; closest %.4f\" (JD %.2f)\n", nm[b], n, m1, s1, s01, best, bestT + 2451545.0);
    }
}
