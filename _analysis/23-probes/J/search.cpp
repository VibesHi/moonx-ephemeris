#include "mdc.h"
#include "mdc_astro.h"
#include <chrono>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <algorithm>
double sink=0;
template<class F> void bench(const char* label,F f){
    using clock=std::chrono::steady_clock;
    constexpr int n=2000;
    double best=1.e99;
    for(int rep=-1;rep<5;rep++){
        auto tic=clock::now();
        for(int i=0;i<n;++i){
            double t=820454464+i*13.*86400.;
            double v=f(t);
            assert(std::isfinite(v));sink+=v;
        }
        if(rep>=0)best=std::min(best,std::chrono::duration<double,std::nano>(clock::now()-tic).count()/n);
    }
    printf("%s %.2f\n",label,best);
}
int main(){
    double a,b;
    int k;
    constexpr double lon=27.5590*.017453292519943295,lat=53.9006*.017453292519943295;
    bench("MostRecentNewMoon",[&](double t){assert(!mdcMostRecentNewMoon(t,&a));return a;});
    bench("NextOctantAfter",[&](double t){assert(!mdcNextOctantAfter(t,&a,&k));return a;});
    bench("NextZodiacIngress",[&](double t){assert(!mdcNextZodiacIngress(t,&a,&b));return a;});
    bench("NextMoonLongitude",[&](double t){assert(!mdcNextMoonLongitude(t,0,&a));return a;});
    bench("NextSunLongitude",[&](double t){assert(!mdcNextSunLongitude(t,0,&a));return a;});
    bench("NextMoonLongitudeSidereal",[&](double t){assert(!mdcNextMoonLongitudeSidereal(t,0,0,&a));return a;});
    bench("NextSunLongitudeSidereal",[&](double t){assert(!mdcNextSunLongitudeSidereal(t,0,0,&a));return a;});
    bench("NextMoonZodiacConstellation",[&](double t){assert(!mdcNextMoonZodiacConstellation(t,&a,&k));return a;});
    bench("NextSunZodiacConstellation",[&](double t){assert(!mdcNextSunZodiacConstellation(t,&a,&k));return a;});
    bench("MoonNextRise",[&](double t){assert(!mdcMoonNextRise(t,lon,lat,&a));return a;});
    bench("NextLunarDayStart",[&](double t){assert(!mdcNextLunarDayStart(t,lon,lat,&a));return a;});
    bench("NextLunarEclipse",[&](double t){assert(!mdcNextLunarEclipse(t,&a,&k));return a;});
    bench("NextSolarEclipse",[&](double t){assert(!mdcNextSolarEclipse(t,&a,&k));return a;});
    fprintf(stderr,"%.9g\n",sink);
}
