// What 3.6.0 changes against 3.5.0 in the Moon aspect searches and in mdcTithi.
// Build one shared library per version with `clang++ -std=c++17 -O2 -shared -fPIC -Isrc $MDC_SRCS`,
// then run: release_diff OLD.dylib NEW.dylib
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <random>
#include <vector>

constexpr double kPi = 3.14159265358979323846;
constexpr double kMin = -126230400000., kMax = 31557600000.;
using Aspect = int (*)(double, const int*, int, const double*, int, double*, int*, int*);
using Tithi = int (*)(double, int*, double*, double*);

struct Library {
    Aspect next, last;
    Tithi tithi;
    explicit Library(const char* path) {
        void* h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
        if (!h) { std::puts(dlerror()); std::exit(1); }
        next = reinterpret_cast<Aspect>(dlsym(h, "mdcNextMoonAspect"));
        last = reinterpret_cast<Aspect>(dlsym(h, "mdcMostRecentMoonAspect"));
        tithi = reinterpret_cast<Tithi>(dlsym(h, "mdcTithi"));
    }
};
struct Event { double t; int body, angle; };
const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
const double angles[] = {0, kPi/3, kPi/2, 2*kPi/3, kPi};

std::vector<Event> walk(Aspect f, double from, double to) {
    std::vector<Event> out;
    for (double t = from;;) {
        Event e;
        if (f(t, bodies, 9, angles, 5, &e.t, &e.body, &e.angle)) break;
        if (to > from ? e.t >= to : e.t < to) break;
        out.push_back(e);
        t = e.t;
    }
    if (to < from) std::reverse(out.begin(), out.end());
    return out;
}
// Consecutive returns of one aspect less than a minute apart are one event.
std::vector<Event> distinct(const std::vector<Event>& v, bool keepLast, long& repeats) {
    std::vector<Event> out;
    repeats = 0;
    for (const Event& e : v) {
        if (!out.empty() && e.body == out.back().body && e.angle == out.back().angle && e.t - out.back().t < 60) {
            ++repeats;
            if (keepLast) out.back() = e;
        } else out.push_back(e);
    }
    return out;
}
void differences(const char* name, const std::vector<Event>& a, const std::vector<Event>& b) {
    long changed = 0, other = 0;
    double worst = 0;
    for (std::size_t i = 0; i < std::min(a.size(), b.size()); ++i) {
        if (a[i].body != b[i].body || a[i].angle != b[i].angle) ++other;
        if (a[i].t != b[i].t) ++changed;
        worst = std::max(worst, std::fabs(a[i].t - b[i].t));
    }
    std::printf("%s: %zu and %zu events, %ld times differ, by up to %.3f us, %ld in another order\n", name, a.size(),
                b.size(), changed, 1e6 * worst, other);
}

int main(int, char** argv) {
    const Library old(argv[1]), now(argv[2]);
    const double from = -86400 / 2. + 64, to = from + 50 * 365.25 * 86400;   // 2000-01-01 to 2050-01-01
    long r;
    const auto of = distinct(walk(old.next, from, to), false, r);
    std::printf("3.5.0 forward, repeated events: %ld\n", r);
    const auto ob = distinct(walk(old.last, to, from), true, r);
    std::printf("3.5.0 backward, repeated events: %ld\n", r);
    const auto nf = distinct(walk(now.next, from, to), false, r);
    std::printf("3.6.0 forward, repeated events: %ld\n", r);
    const auto nb = distinct(walk(now.last, to, from), true, r);
    std::printf("3.6.0 backward, repeated events: %ld\n", r);
    differences("3.5.0 forward against backward", of, ob);
    differences("3.6.0 forward against backward", nf, nb);
    differences("forward, 3.5.0 against 3.6.0", of, nf);
    differences("backward, 3.5.0 against 3.6.0", ob, nb);

    // Every tithi of the supported range: does 3.5.0, asked at its own end, move on?
    long n = 0, stuck = 0;
    double worst = 0, s, e, a, b, c, d;
    int j, k;
    for (double t = kMin + 86400; t < kMax - 2 * 86400; t = e + 40000) {
        now.tithi(t, &k, &s, &e);
        old.tithi((s + e) / 2, &j, &a, &b);
        old.tithi(b, &j, &c, &d);
        stuck += j == k;
        ++n;
    }
    std::printf("tithis %ld: 3.5.0 asked at an end repeats %ld\n", n, stuck);
    // 3.5.0's bounds depended a little on the time asked about.
    std::mt19937_64 g(5);
    std::uniform_real_distribution<double> u(kMin + 86400, kMax - 86400);
    for (n = 0; n < 4000000; ++n) {
        const double t = u(g);
        now.tithi(t, &k, &s, &e);
        old.tithi(t, &j, &a, &b);
        if (j != k) std::printf("another tithi at %.17g\n", t);
        worst = std::max({worst, std::fabs(a - s), std::fabs(b - e)});
    }
    std::printf("bounds at %ld random times differ by up to %.3f us\n", n, 1e6 * worst);
}
