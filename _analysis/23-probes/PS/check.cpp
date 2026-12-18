// Build this variant check against baseline 21337aa. The fitted Sun API
// no longer exposes mdc::GeometricSunEcliptic, which geom() needs.
#include "mdc.h"
#include "sun/solar_series.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <cmath>

extern "C" int check(int n, int stride, double *in, double *out){
    int checks=0;
    for(int i=0;i<n;++i,out+=3){
        double ut=in[i], sec=ut*86400+64;
        auto a=mdc::ApparentSunEcliptic(ut);
        out[0]=a.lonDeg*M_PI/180; out[1]=a.latDeg*M_PI/180; out[2]=a.distAu;
        if(i%stride==0 && mdc::TimeSupported(sec)){
            double l,d;
            if(mdcSunEcliptic(sec,&l,&d)!=0 || !std::isfinite(l+d)
               || std::abs(std::remainder(l-out[0],2*M_PI))>3e-11
               || std::abs(d-out[2]*149597870.7)>.01) return -1;
            out[0]=l;
            ++checks;
        }
    }
    return checks;
}
extern "C" void geom(int n,double *tt,double *out){
    for(int i=0;i<n;++i,out+=2){
        auto a=mdc::GeometricSunEcliptic(tt[i]);
        out[0]=a.lonDeg*M_PI/180; out[1]=a.latDeg*M_PI/180;
    }
}
extern "C" void times(int n,double *ut,double *tt){
    for(int i=0;i<n;++i) tt[i]=mdc::TerrestrialTimeDays(ut[i]);
}
