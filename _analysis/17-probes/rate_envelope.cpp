// Largest |apparent longitude rate| per body over the whole data (Chiron: its span), sampled every 0.5 d.
#include "src/planets/planet_data.h"
#include "src/planets/stations.h"
#include <cmath>
#include <cstdio>
using namespace mdc::planets;
int main() {
    const int idx[] = {kMercury, kVenus, kMars, kJupiter, kSaturn, kUranus, kNeptune, kPluto, kChiron};
    const char* nm[] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto", "Chiron"};
    for (int b = 0; b < 9; ++b) {
        double worst = 0, at = 0;
        const double t0 = b == 8 ? -146000.0 : -1460000.0, t1 = b == 8 ? 182600.0 : 365000.0;
        for (double t = t0; t < t1; t += 0.5) {
            double r;
            if (!LongitudeRate(idx[b], t, r)) continue;
            if (std::fabs(r) > worst) { worst = std::fabs(r); at = t; }
        }
        std::printf("%-8s max |rate| %.5f deg/day at JD %.1f\n", nm[b], worst * 180 / M_PI, at + 2451545.0);
    }
}
