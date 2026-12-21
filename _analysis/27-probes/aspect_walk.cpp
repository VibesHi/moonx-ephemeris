// Compile against each revision with -std=c++17 -O2 -I. and the shipping sources.
// Each row identifies the same crossing by time, body and angle in both directions.
#include "src/mdc_planets.h"
#include "tests/test_helpers.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

struct Event {
    double time;
    int body, angle;
};

std::vector<Event> Walk(bool forward) {
    const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
    const double angles[] = {0, kPi/3, kPi/2, 2*kPi/3, kPi};
    auto search = forward ? mdcNextMoonAspect : mdcMostRecentMoonAspect;
    const double first = Eng(2000,1,1), stop = Eng(2050,1,1);
    std::vector<Event> events;
    double from = forward ? first : stop;
    for (;;) {
        double t;
        int b, a;
        const int status = search(from, bodies, 9, angles, 5, &t, &b, &a);
        assert(!status && (forward ? t > from : t < from));
        if (t <= first || t >= stop) break;
        events.push_back({t, bodies[b], a});
        from = t;
    }
    if (!forward) std::reverse(events.begin(), events.end());
    return events;
}

int main() {
    const auto next = Walk(true), previous = Walk(false);
    assert(next.size() == previous.size());
    for (std::size_t i = 0; i < next.size(); ++i) {
        const auto& a = next[i];
        const auto& b = previous[i];
        assert(a.body == b.body && a.angle == b.angle && std::abs(a.time-b.time) < 1);
        std::printf("%.17g\t%.17g\t%d\t%d\n", a.time, b.time, a.body, a.angle);
    }
}
