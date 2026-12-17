#include "mdc_astro.h"
#include "mdc.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <cmath>
#include <algorithm>
extern "C" int crossings(int n,double *ut,double *sign,double *out) {
    for(int i=0;i<n;++i){
        double start=std::min((ut[i]-14)*86400+64,mdc::kMaxSupportedTimeSeconds);
        double target=sign[i]*M_PI/6,when;
        if(mdcNextSunLongitude(start,target,&when)!=0 || !std::isfinite(when))return i;
        double u=(when-64)/86400;
        out[3*i]=mdc::TerrestrialTimeDays(u);
        out[3*i+1]=u;
        out[3*i+2]=0;
        if(mdc::TimeSupported(when)){
            double l,d;
            if(mdcSunEcliptic(when,&l,&d)!=0)return i;
            out[3*i+2]=std::remainder(l-target,2*M_PI);
        }
    }
    return n;
}
