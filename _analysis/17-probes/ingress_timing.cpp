// Cost per call of NextZodiacIngress: 3 000 starts per body over 1600-2500, the minimum of 3 runs each.
#include "src/planets/planet_data.h"
#include "src/planets/stations.h"
#include <chrono>
#include <cmath>
#include <cstdio>
using namespace mdc::planets;
int main() {
    const int idx[] = {kMercury, kVenus, kMars, kJupiter, kSaturn, kUranus, kNeptune, kPluto, kChiron};
    const char* nm[] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto", "Chiron"};
    for (int b = 0; b < 9; ++b) {
        double worst = 0, sum = 0; int n = 0;
        for (int i = 0; i < 3000; ++i) {
            const double t = -146000.0 + i * 109.567; // days from J2000
            Ingress g{};
            bool ok = false;
            double us = 1e99;
            for (int rep = 0; rep < 3; ++rep) {
                auto t0 = std::chrono::steady_clock::now();
                ok = NextZodiacIngress(idx[b], t, g);
                us = std::fmin(us, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count());
            }
            if (ok) { sum += us; ++n; if (us > worst) worst = us; }
        }
        std::printf("%-8s mean %7.1f us  worst %8.1f us  (%d calls)\n", nm[b], sum / n, worst, n);
    }
}
