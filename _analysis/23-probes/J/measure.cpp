#include "core.h"
#include "mdc.h"
#include "mdc_astro.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include "math/utils.h"
#include "sun/solar_series.h"
#include "astro/constellations.h"
#include "astro/ayanamsa.h"
#include "planets/apparent.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>
#include <thread>
using namespace mdc;
constexpr double pi=3.14159265358979323846,as=648000/pi,day=86400,phi=pi/4;
using Ref=std::array<double,27>;
using Output=std::array<double,42>;
template<class T> void save(const std::string& path,const std::vector<T>& rows){
    FILE* f=fopen(path.c_str(),"wb");assert(f&&fwrite(rows.data(),sizeof(T),rows.size(),f)==rows.size());fclose(f);
}
template<class T> std::vector<T> load(const std::string& path){
    FILE* f=fopen(path.c_str(),"rb");assert(f);
    fseek(f,0,SEEK_END);std::vector<T> rows(ftell(f)/sizeof(T));rewind(f);
    assert(fread(rows.data(),sizeof(T),rows.size(),f)==rows.size());fclose(f);return rows;
}
template<class F> void parallel(int n,F f){
    std::vector<std::thread> v;
    for(int k=0;k<6;k++)v.emplace_back([=,&f]{for(int i=k*n/6;i<(k+1)*n/6;i++)f(i);});
    for(auto& t:v)t.join();
}
double delta(double a,double b){return std::remainder(a-b,2*pi)*as;}
double timeTT(double t){return TerrestrialTimeDays((t-64)/day);}
void daily(){
    auto ref=load<Ref>("ref");
    std::vector<Output> out(ref.size()-16);
    parallel(int(out.size()),[&](int i){
        const auto& r=ref[i+8];auto& row=out[i];
        double tt=i-1460970.,ut=tt,l,b,d;
        for(int j=0;j<5;j++)ut=tt-DeltaTSeconds(ut)/day;
        double t=ut*day+64;
        bool valid=TimeSupported(t);
        const auto s=ApparentSunEcliptic(ut);
        if(valid){assert(!mdcSunEcliptic(t,&l,&d));}
        else {core::SunEclipticAt(t,l,d);d*=149597870.7;}
        row[0]=delta(l,r[0]);row[1]=s.latDeg*3600-r[1]*as;row[2]=d-r[2];
        if(valid){assert(!mdcMoonEcliptic(t,&l,&b,&d));}
        else{core::MoonEclipticAt(t,l,b,d);d*=384400;}
        row[3]=delta(l,r[3]);row[4]=delta(b,r[4]);row[5]=d-r[5];
        auto tilt=EarthTiltAt(tt);
        row[6]=tilt.dpsi-r[6]*as;row[7]=tilt.deps-r[7]*as;
        double p;
#ifdef TODAY
        p=r[25];
#else
        p=tilt.dpsi/as;
#endif
        auto f=astro::MeanEclipticToB1875(tt);
        if(valid){
            double e,h,g;assert(!mdcNutation(t,&l,&e,&h,&g));
            assert(fabs(delta(l,r[25]))<1e-6&&fabs(delta(e,r[26]))<1e-6);
            assert(!mdcAyanamsa(t,0,&l));assert(!mdcZodiacConstellationStarts(t,row.data()+9));
        }else{
            l=astro::LahiriMeanArcsec(tt)/as+p;
            astro::ZodiacStartsMean(f,row.data()+9);
            for(int j=9;j<22;j++)row[j]+=p;
        }
        row[8]=(l-r[6])*as-astro::LahiriMeanArcsec(tt);
        for(int j=0;j<2;j++){
            int id=astro::ConstellationOfMeanEcliptic(f,r[3*j]-p,r[3*j+1]);
            if(valid){int k;assert(!mdcConstellation(t,r[3*j],r[3*j+1],&k)&&id==k);}
            row[22+j]=id;
        }
        int j=0;
        for(int id:{1,2,4,5,6,7,8,9}){
            if(valid){assert(!mdcPlanetEcliptic(t,id,&l,&b,&d));}
            else {
                planets::Apparent a{};assert(planets::ApparentEcliptic(id-1,tt,a));
                l=a.lonRad;b=a.latRad;
            }
            row[24+j]=delta(l,r[9+j]);row[25+j]=delta(b,r[10+j]);j+=2;
        }
        row[40]=(timeTT(t)-tt)*day;
        row[41]=DeltaTSeconds(ut);
    });
    save("positions",out);
}
struct Event {double t,tt,slot,rate;};
using Result=std::array<double,5>;
void events(int k){
    auto ev=load<Event>("events"+std::to_string(k));
    std::vector<Result> out(ev.size());
    parallel(int(ev.size()),[&](int i){
        Event r=ev[i];
        double t=0,b=0;
        int kind=-1;
        double from=r.t-(k==2?14*day:k<3?day/2:7200.);
        bool ok=TimeSupported(from);
        double aim=r.slot*pi/(k==0?2:6);
        if(k==0){
            if(ok){assert(!mdcNextPhaseAfter(from,&t,&kind));}else core::NextPhaseAfter(from,t,kind);
            assert(kind==r.slot);
        }else if(k==1){
            if(ok){assert(!mdcNextZodiacIngress(from,&t,&b));}else t=core::NextZodiacIngress(from,b);
            assert(fabs(delta(b,aim))<1e-6);
        }else if(k==2){
            from=std::min(from,kMaxSupportedTimeSeconds);ok=true;
            assert(!mdcNextSunLongitude(from,aim,&t));
        }else{
            double rise,set;
            if(ok){
                auto rs=k==3?mdcMoonRiseSet:mdcSunRiseSet;
                assert(!rs(from,0,phi,&rise,&set));
            }else (k==3?core::MoonRiseSetInWindow:core::SunRiseSetInWindow)(from,0,phi,rise,set);
            t=r.slot?set:rise;
        }
        if(!(fabs(t-r.t)<500)){
            fprintf(stderr,"bad event %d %d %.8g %.8g %.8f\n",k,i,t,r.slot,r.tt);abort();
        }
        double x,y,d;
        if(k==0)x=delta(core::ElongationAt(t),aim);
        if(k==1){core::MoonEclipticAt(t,x,y,d);x=delta(x,aim);}
        if(k==2){core::SunEclipticAt(t,x,d);x=delta(x,aim);}
        if(k==3){core::MoonHorizontalAt(t,0,phi,x,y);x=(x+core::MoonSemidiameterAt(t))*as+2040;}
        if(k==4){core::SunHorizontalAt(t,0,phi,x,y);x=x*as+3000;}
        double dt=(timeTT(t)-r.tt)*day;
        out[i]={dt,x/r.rate,dt-(t-r.t),double(ok),t};
    });
    save("answer"+std::to_string(k),out);
}
#ifndef J_AUX
int main(){
    daily();
    for(int k=0;k<5;k++)events(k);
}
#endif
