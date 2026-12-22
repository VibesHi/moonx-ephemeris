// How far 3.5.0's local solar maximum lies outside C2-C3, and how far inside the path that happens.
// Same eclipses and meridians as tools/accuracy/src/solar_edges.cpp. Link with the 3.5.0 objects:
//   clang++ -std=c++17 -O2 -IV350/src maximum_outside.cpp <3.5.0 objects> -o maximum_outside
#include "mdc_astro.h"
#include <cmath>
#include <cstdio>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    constexpr double deg = 3.14159265358979323846 / 180, metre = 1 / 111200.;
    std::vector<double> peaks;
    int kind;
    for (double t = 10 * 31557600., p; !mdcNextSolarEclipse(t, &p, &kind) && p < 30 * 31557600.; t = p + 60)
        peaks.push_back(p);
    std::mutex lock;
    long edges = 0, outside = 0;
    double seconds = 0, reach = 0, square = 0;
    std::vector<std::thread> threads;
    for (int k = 0; k < 8; ++k)
        threads.emplace_back([&, k] {
            for (std::size_t job = k; job < 12 * peaks.size(); job += 8) {
                const double peak = peaks[job / 12], lon = (-180. + 30 * (job % 12)) * deg;
                const auto at = [&](double lat) {
                    MdcSolarLocal s;
                    mdcSolarEclipseLocal(peak, lon, lat * deg, &s);
                    return s;
                };
                // Seconds by which maximum misses the central phase. Zero inside it.
                const auto miss = [](const MdcSolarLocal& s) { return std::fmax(0, std::fmax(s.c2 - s.maximum, s.maximum - s.c3)); };
                auto last = at(-89.9);
                for (double lat = -89.65; lat < 90; lat += .25) {
                    const auto next = at(lat);
                    if (std::isfinite(last.c2) != std::isfinite(next.c2)) {
                        double in = std::isfinite(next.c2) ? lat : lat - .25, out = std::isfinite(next.c2) ? lat - .25 : lat;
                        const double side = in > out ? 1 : -1;
                        for (double m; m = (in + out) / 2, m != in && m != out;) (std::isfinite(at(m).c2) ? in : out) = m;
                        const double at0 = miss(at(in));
                        double low = 0, high = 1000;
                        if (at0 > 0) while (high - low > .01) {
                            const double m = (low + high) / 2;
                            (miss(at(in + side * m * metre)) > 0 ? low : high) = m;
                        }
                        const std::lock_guard<std::mutex> hold(lock);
                        ++edges;
                        outside += at0 > 0;
                        square += at0 * at0;
                        seconds = std::fmax(seconds, at0);
                        reach = std::fmax(reach, low);
                    }
                    last = next;
                }
            }
        });
    for (auto& t : threads) t.join();
    std::printf("%zu eclipses, %ld central edges, maximum outside C2-C3 at %ld, RMS %.4f s, worst %.4f s, up to %.2f m inside\n",
                peaks.size(), edges, outside, std::sqrt(square / edges), seconds, reach);
}
