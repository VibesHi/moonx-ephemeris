#include "ref.hpp"
#include "mdc.h"
int main(int argc,char** argv){
    load(argv[1]);
    // Run the two independent DE readers at an interior node of each Moon subinterval.
    std::vector<std::array<V,5>> rows;
    for(double jd=data.front()[0]+1.375;jd<data.back()[1];jd+=4){
        V mv,bv;double t=jd-2451545.;
        auto m=moon(t,&mv),b=emb(t,&bv);
        rows.push_back({m,mv,b,bv,sun(t)});
    }
    save("check.bin",rows);
    // Difference in the Sun on the DE phase roots. Sun = Moon minus phase.
    FILE* f=fopen("phase.bin","rb");assert(f);
    std::vector<double> sunTime;
    std::array<double,5> r;
    while(fread(&r,sizeof(r),1,f)){
        double l,d;
        assert(!mdcSunEcliptic(r[0],&l,&d));
        sunTime.push_back(wrap(l*A-r[4]+324000.*r[2])/r[3]);
    }
    fclose(f);save("sun.bin",sunTime);
}
