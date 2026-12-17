#include "moon/lunar_series.h"
#include "math/utils.h"
#include <cstdio>
#include <cmath>
using namespace mdc;
int main(){
    auto eval=[](double t){return CalcLunarSeries(t,LunarArgumentCorrection(t));};
    for(int i=0;i<1826250;i++){
        double t=(i+.5)/36525.-40;
        auto y=eval(t),z=eval(t-y.distAu*kKmPerAu/(86400.*299792.458*36525.));
        double angles[]={remainder(z.lonRad-y.lonRad,2*M_PI)*648000/M_PI,(z.latRad-y.latRad)*648000/M_PI};
        fwrite(angles,sizeof(angles),1,stdout);
    }
}
