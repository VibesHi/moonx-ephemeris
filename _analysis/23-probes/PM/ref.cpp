#include "ref.hpp"
int main(int argc,char** argv){
    load(argv[1]);
    std::vector<V> train(days);
    parallel(days,[&](int i){
        double tt=start+i+.5;
        auto y=mdc::CalcLunarSeries(tt/36525.,mdc::LunarArgumentCorrection(tt/36525.));
        V goal=calc(tt,clockTdb(tt)).app;
        train[i]={wrap(goal[0]-y.lonRad*A),goal[1]-y.latRad*A,goal[2]-y.distAu*mdc::kKmPerAu};
    });
    save("train.bin",train);
    std::vector<Record> obs(days+2*extra+1);
    parallel(obs.size(),[&](int i){
        double tt=start+i-extra,p,b,n5,d=clockTdb(tt);
        Sky sky=calc(tt,d);
        iauNut06a(2451545.,tt,&p,&b);mdc::Nutation2000B(tt,n5,b);
        obs[i]={sky.geo,sky.app,sky.delta,d,p*A,n5};
    });
    save("daily.bin",obs);
}
