// Daily table of the slowly varying SOFA inputs of the reference chain, for interpolation by
// continuous_events: IAU 2006/2000A nutation in longitude and in obliquity (radians) and
// TDB - TT at the geocentre (seconds), at TT = J2000 + i - 1460978 days for i = 0 .. 1826593.
// Usage: daily_grid <DE441 slice> > daily_grid.bin   (binary doubles, three per day)
#include "reference.h"
#include <sofa.h>
#include <array>
#include <thread>
#include <vector>
#include <cassert>
#include <cstdio>
int main(int, char** argv) {
    reference::Chain chain(argv[1]);
    constexpr int n=1826578;
    std::vector<std::array<double,3>> out(n+16);
    auto run=[&](int k){
        for(int i=k;i<int(out.size());i+=5){
            const double tt=i-8-1460970.;
            auto e=chain.at(2451545.+tt);
            out[i]={e.nutationLongitude(),e.trueObliquity()-iauObl06(2451545.,tt),
                    iauDtdb(2451545.,tt,0,0,0,0)};
        }
    };
    std::thread a(run,0),b(run,1),c(run,2),d(run,3);
    run(4);a.join();b.join();c.join();d.join();
    assert(fwrite(out.data(),sizeof(out[0]),out.size(),stdout)==out.size());
}
