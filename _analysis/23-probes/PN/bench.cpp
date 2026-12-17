#include "mdc.h"
#include "math/nutation.h"
#include "math/nutation2000b.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>

namespace {
double sink;
template<class F> void bench(F f) {
    using clock = std::chrono::steady_clock;
    constexpr double start = 820454464, day = 86400;
    constexpr int n = 20000;
    for (int i=0; i<n/10; ++i) {
        double v = f(start+i*13.*day);
        if (std::isfinite(v)) sink += v;
    }
    double best = 1e99;
    for (int rep=0; rep<7; ++rep) {
        const auto tic = clock::now();
        for (int i=0; i<n; ++i) {
            double v = f(start+i*27.321582*day/1000.);
            if (std::isfinite(v)) sink += v;
        }
        best = std::min(best, std::chrono::duration<double,std::nano>(clock::now()-tic).count()/n);
    }
    std::printf("%.2f,",best);
}
}
int main() {
    double a,b,c;
    int k;
    const double lon = 27.5590*mdc::kDegToRad, lat = 53.9006*mdc::kDegToRad;
    bench([&](double t) {
#ifdef PN_FULL
        mdc::Nutation2000BFull(t/86400.,a,b);
#else
        mdc::Nutation2000B(t/86400.,a,b);
#endif
        return a+b;
    });
    bench([&](double t){mdcSunEcliptic(t,&a,&b); return a;});
    bench([&](double t){mdcMoonEcliptic(t,&a,&b,&c); return a;});
    bench([&](double t){mdcNextPhaseAfter(t,&a,&k); return a;});
    bench([&](double t){mdcSunRiseSet(t,lon,lat,&a,&b); return a;});
    bench([&](double t){mdcMoonRiseSet(t,lon,lat,&a,&b); return a;});
    std::printf("%.17g\n",sink);
}
