// How the local maximum of a solar eclipse moves near the edge of the partial eclipse, where C1 and
// C4 appear, and near the edge of the central path, where C2 and C3 appear. Every solar eclipse of
// 2010-2029 is sampled along twelve meridians. Each edge is bisected in latitude down to adjacent
// doubles, then walked inward in steps of a quarter of a metre for thirty metres.
#include "mdc_astro.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <thread>
#include <vector>

constexpr double kDeg = 3.14159265358979323846 / 180, kStep = .25 / 111200;  // degrees of latitude

struct Change {
    long n = 0;
    double square = 0, worst = 0;
    void add(double x) { ++n; square += x * x; worst = std::fmax(worst, std::fabs(x)); }
    void merge(const Change& o) { n += o.n; square += o.square; worst = std::fmax(worst, o.worst); }
};
struct Edges {
    Change crossing[2], first[2], later[2];  // outer edge, inner edge
};

MdcSolarLocal at(double peak, double lon, double lat) {
    MdcSolarLocal s;
    assert(!mdcSolarEclipseLocal(peak, lon * kDeg, lat * kDeg, &s));
    assert(std::isnan(s.c1) || (s.c1 <= s.maximum && s.maximum <= s.c4));
    assert(std::isnan(s.c2) || (s.c2 <= s.maximum && s.maximum <= s.c3));
    return s;
}
bool has(const MdcSolarLocal& s, int inner) { return std::isfinite(inner ? s.c2 : s.c1); }

void walk(double peak, double lon, double out, double in, int inner, Edges& e) {
    for (double m; m = (in + out) / 2, m != in && m != out;) (has(at(peak, lon, m), inner) ? in : out) = m;
    const double side = in > out ? 1 : -1;
    auto before = at(peak, lon, in);
    if (inner) e.crossing[1].add(before.maximum - at(peak, lon, out).maximum);
    for (int i = 1; i <= 120; ++i) {
        const auto now = at(peak, lon, in + side * i * kStep);
        if (!has(now, inner)) break;
        (i == 1 ? e.first : e.later)[inner].add(now.maximum - before.maximum);
        before = now;
    }
}

int main() {
    std::vector<double> peaks;
    int kind;
    for (double t = 10 * 31557600., peak; !mdcNextSolarEclipse(t, &peak, &kind) && peak < 30 * 31557600.; t = peak + 60)
        peaks.push_back(peak);
    constexpr int kThreads = 8;
    std::vector<Edges> found(kThreads);
    std::vector<std::thread> threads;
    for (int k = 0; k < kThreads; ++k)
        threads.emplace_back([&, k] {
            for (std::size_t job = k; job < 12 * peaks.size(); job += kThreads) {
                const double peak = peaks[job / 12], lon = -180. + 30 * (job % 12);
                auto last = at(peak, lon, -89.9);
                for (double lat = -89.65; lat < 90; lat += .25) {
                    const auto next = at(peak, lon, lat);
                    for (int inner : {0, 1})
                        if (has(last, inner) != has(next, inner))
                            walk(peak, lon, has(next, inner) ? lat - .25 : lat, has(next, inner) ? lat : lat - .25,
                                 inner, found[k]);
                    last = next;
                }
            }
        });
    for (auto& t : threads) t.join();
    Edges all;
    for (const auto& e : found)
        for (int i : {0, 1}) {
            all.crossing[i].merge(e.crossing[i]);
            all.first[i].merge(e.first[i]);
            all.later[i].merge(e.later[i]);
        }
    const auto print = [](const char* name, const Change& c) {
        std::printf("%s %ld %.12g %.12g\n", name, c.n, std::sqrt(c.square / c.n), c.worst);
    };
    std::printf("eclipses %zu 0 0\n", peaks.size());
    print("outerFirst", all.first[0]);
    print("outerLater", all.later[0]);
    print("innerCrossing", all.crossing[1]);
    print("innerFirst", all.first[1]);
    print("innerLater", all.later[1]);
}
