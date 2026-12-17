// Link the unmodified eclipse TU once, here, to inspect its private thresholds.
// Event discovery and the returned values always use the C entry points.
#include "mdc_astro.h"
#include "api_common.h"
#include "math/deltat.h"
#include <initializer_list>
#include <cassert>
#include <cstdio>

#ifdef INSPECT_SHADOW
#include "astro/eclipses.cpp"
namespace mdc::astro {
void plane(double t) {
    auto g=GeometryAt(t);
    auto u=SolarAxis(g);
    Vec n=Axpy({0,0,0},-1,u);
    double cz=Dot(n,g.pole), sz=sqrt(1-cz*cz);
    Vec north=Axpy(g.pole,-cz,n);
    Vec east={g.pole[1]*n[2]-g.pole[2]*n[1],g.pole[2]*n[0]-g.pole[0]*n[2],
              g.pole[0]*n[1]-g.pole[1]*n[0]};
    double a=kEarthEquatorialKm;
    printf(" %.12g %.12g %.12g %.12g %.12g 0 0",Dot(g.moon,east)/(sz*a),Dot(g.moon,north)/(sz*a),
           asin(cz),Dot(g.moon,n)/a,Norm(Axpy(g.sun,-1,g.moon))/a);
}
void diagnose(char body, double jd) {
    double start = (jd-2451545.)*86400 + kEngineEpochToUtSeconds;
    start -= DeltaTSeconds((start-kEngineEpochToUtSeconds)/86400.);
    auto distance = body=='S' ? SolarAxisDistance : LunarAxisDistance;
    double peak = Minimum(start-14400, start+14400, [&](double t){return distance(GeometryAt(t));});
    auto g = GeometryAt(peak);
    auto k = body=='S' ? SolarKind(peak) : LunarKind(g);
    printf("%c %.10f %d %.8f",body,TtOf(peak)+2451545.,int(k),distance(g)/kEarthEquatorialKm);
    if(body=='S'){
        auto sh = ShadowAt(g);
        double p = (1-sh.gamma)*kEarthEquatorialKm;
        double low=sh.umbraAtPlane;
        if(p>0) low=std::min(ShadowAt(GeometryAt(PathEnd(peak,peak-21600))).umbraAtPlane,
                             ShadowAt(GeometryAt(PathEnd(peak,peak+21600))).umbraAtPlane);
        printf(" %.8f %.8f %.8f %.8f",p+sh.penumbraAtPlane,p+fabs(sh.umbraAtPlane),low,sh.umbraAtSurface);
        for(double h : {0.,-3.,-1.5,1.5,3.,.75}) plane(peak+h*3600);
    }else{
        double d=Norm(g.moon), s=Norm(g.sun);
        double x=kDanjon*asin(kEarthEquatorialKm/d)+asin(kEarthEquatorialKm/s)-asin(distance(g)/d);
        double a=asin(kSunRadiusKm/s), b=asin(kMoonLunarK*kEarthEquatorialKm/d);
        printf(" %.8f %.8f %.8f 0",(x+a+b)*d,(x-a+b)*d,(x-a-b)*d);
    }
    puts("");
}
}
#endif

int main(int argc, char**) {
    using namespace mdc;
#ifdef INSPECT_SHADOW
    if(argc>1){
        char body;
        double jd;
        while(scanf(" %c%lf",&body,&jd)==2) astro::diagnose(body,jd);
        return 0;
    }
#endif
    for(char body : {'S','L'}){
        auto next = body=='S' ? mdcNextSolarEclipse : mdcNextLunarEclipse;
        double from=kMinSupportedTimeSeconds, peak, end;
        int kind, last;
        do {
            assert(next(from,&peak,&kind)==api::Ok() && peak>from && kind>=1 && kind<=5);
            double ut=(peak-kEngineEpochToUtSeconds)/86400.;
            printf("%c %.10f %c %.4f %.3f\n",body,TerrestrialTimeDays(ut)+2451545.,
                   "-NPATH"[kind],DeltaTSeconds(ut),peak);
            from=peak+60;
        } while(TimeSupported(from));
        assert(next(kMaxSupportedTimeSeconds,&end,&last)==api::Ok() && end==peak && last==kind);
        assert(next(kMaxSupportedTimeSeconds+1,&end,&last)!=api::Ok());
    }
}
