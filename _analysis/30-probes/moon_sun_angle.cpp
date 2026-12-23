// Two properties of the Moon-Sun angle searches that their contract rests on.
// 1. How far an event can lie from the mean time of its lunation, for 120 angles over the supported
//    times. The search starts from the mean time and allows for 1.5 days.
// 2. How close to the present angle a target can be before rounding loses the nearest event.
//
// Build and run from the repository root:
//   . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/30-probes/moon_sun_angle.cpp $MDC_CORE_SRCS -o tests/.build/probe
//   tests/.build/probe
#include "src/mdc.h"
#include "src/math/utils.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <thread>
#include <vector>

constexpr double kTurn = 2 * 3.14159265358979323846, kDay = 86400;
constexpr double kMonth = 29.53058812 * kDay, kNewMoon = 454416;   // the mean lunation of src/core.cpp

struct Drift {
    double low = 0, high = 0;
    long n = 0;
};

Drift drift(int degrees) {
    Drift d;
    const double turn = degrees / 360., target = turn * kTurn;
    double from = mdc::kMinSupportedTimeSeconds, when = 0;
    while (!mdcNextMoonElongation(from, target, &when) && when <= mdc::kMaxSupportedTimeSeconds) {
        const double off = std::remainder(when - kNewMoon - turn * kMonth, kMonth);
        d.low = std::min(d.low, off);
        d.high = std::max(d.high, off);
        ++d.n;
        from = when;
    }
    return d;
}

int main() {
    std::vector<Drift> parts(120);
    std::vector<std::thread> threads;
    for (int k = 0; k < 8; ++k)
        threads.emplace_back([&, k] { for (int i = k; i < 120; i += 8) parts[i] = drift(3 * i); });
    for (auto& t : threads) t.join();
    Drift all;
    for (const Drift& d : parts) {
        all.low = std::min(all.low, d.low);
        all.high = std::max(all.high, d.high);
        all.n += d.n;
    }
    std::printf("event minus mean time: %.3f to %+.3f days, %ld events\n", all.low / kDay, all.high / kDay, all.n);

    const double first = mdc::kMinSupportedTimeSeconds + 60 * kDay, last = mdc::kMaxSupportedTimeSeconds - 60 * kDay;
    std::printf("target this far from the present angle: nearest event lost, of 100000 (next, previous)\n");
    for (double gap : {1e-8, 1e-9, 3e-10, 1e-10, 3e-11, 0.}) {
        int next = 0, previous = 0;
        for (int i = 0; i < 100000; ++i) {
            const double t = first + (last - first) * (i + .5) / 100000;
            double angle = 0, when = 0;
            (void)mdcElongation(t, &angle);
            (void)mdcNextMoonElongation(t, std::fmod(angle + gap, kTurn), &when);
            next += when - t > kDay;
            (void)mdcMostRecentMoonElongation(t, std::fmod(angle - gap + kTurn, kTurn), &when);
            previous += t - when > kDay;
        }
        std::printf("  %7.0e rad  %6d %6d\n", gap, next, previous);
    }
}
