#include "../R/refchain.h"
#include <sofa.h>
#include <array>
#include <thread>
#include <vector>
#include <cassert>
#include <cstdio>
int main(int, char** argv) {
    refchain::Chain chain(argv[1]);
    constexpr int n=1826578;
    std::vector<std::array<double,27>> out(n+16);
    auto run=[&](int k){
        for(int i=k;i<int(out.size());i+=5){
            const double tt=i-8-1460970.;
            auto e=chain.at(2451545.+tt);
            auto s=e.apparent(10), m=e.apparent(301);
            auto& row=out[i];
            row={s.lon,s.lat,s.distKm,m.lon,m.lat,e.geometricMoon().distKm,
                 e.nutationLongitude(),e.trueObliquity()-iauObl06(2451545.,tt),
                 iauDtdb(2451545.,tt,0,0,0,0)};
            int j=9;
            for (int id:{1,2,4,5,6,7,8,9}) {
                auto p=e.apparent(id,refchain::Disk::KeepBending);
                row[j++]=p.lon;row[j++]=p.lat;
            }
            double d;
            iauNut00b(2451545.,tt,&row[25],&d);
            row[26]=d;
        }
    };
    std::thread a(run,0),b(run,1),c(run,2),d(run,3);
    run(4);a.join();b.join();c.join();d.join();
    assert(fwrite(out.data(),sizeof(out[0]),out.size(),stdout)==out.size());
}
