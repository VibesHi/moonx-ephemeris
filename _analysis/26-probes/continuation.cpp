// Link separately against each library. No positions from another implementation.
#include "tests/test_helpers.h"
#include "src/mdc_planets.h"
#include <cassert>
#include <cmath>

void Tithis(int begin, int stop) {
    double t = Eng(begin, 1, 1), lastStart = 0;
    int count = 0, repeated = 0, wrongStart = 0, differentBound = 0;
    while (t < Eng(stop, 1, 1)) {
        int k, next;
        double a, b, x, y;
        assert(!mdcTithi(t, &k, &a, &b) && a <= t && t < b);
        assert(a >= lastStart - 1 || !count);
        lastStart = a;
        ++count;
        assert(!mdcTithi(a, &next, &x, &y));
        wrongStart += next != k;
        assert(!mdcTithi(b, &next, &x, &y));
        repeated += next == k;
        differentBound += b != x;
        assert(next == k || next == k % 30 + 1);
        t = b;
    }
    std::printf("tithi [%d,%d) steps %d repeats %d wrong at start %d nonjoining %d\n",
                begin, stop, count, repeated, wrongStart, differentBound);
}

void Aspects(int dir) {
    const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
    const double angles[] = {0, kPi/3, kPi/2, 2*kPi/3, kPi};
    auto search = dir > 0 ? mdcNextMoonAspect : mdcMostRecentMoonAspect;
    double t = Eng(dir > 0 ? 2000 : 2050, 1, 1);
    const double end = Eng(dir > 0 ? 2050 : 2000, 1, 1);
    int lastBody = -1, lastAngle = -1, n = 0, duplicates = 0;
    while (dir*(end-t) > 0) {
        double w;
        int b, a;
        assert(!search(t, bodies, 9, angles, 5, &w, &b, &a) && dir*(w-t) > 0);
        ++n;
        if (b == lastBody && a == lastAngle && std::abs(w-t) < .01) {
            assert(a == 4);
            ++duplicates;
        }
        lastBody = b;
        lastAngle = a;
        t = w;
    }
    std::printf("aspects 2000 to 2050 direction %+d calls %d repeats %d\n", dir, n, duplicates);
}

int main() {
    int a, b, c;
    assert(!mdcVersion(&a, &b, &c));
    std::printf("%d.%d.%d\n", a, b, c);
    Tithis(2020, 2030);
    Aspects(1);
    Aspects(-1);
    if (b == 6) Tithis(-1999, 3000);
}
