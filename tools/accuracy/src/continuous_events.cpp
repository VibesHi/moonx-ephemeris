// Continuous reference event lists at 45 deg N, 0 deg longitude over the whole interval: new moons
// (and the other phase boundaries), sunrise and sunset, moonrise and moonset, solved on the DE441 +
// SOFA chain with the daily SOFA inputs from daily_grid interpolated (ten-point Lagrange).
// Usage: continuous_events <DE441 slice> <daily_grid.bin> <output directory>
// Writes events0 (phases), events3 (moonrise/set) and events4 (sunrise/set) there: binary records
// of library time, TT days from J2000, slot (phase index, or 0 rise and 1 set) and rate.
#include "math/deltat.h"
#include <sofa.h>
#include <cassert>
#include <thread>
#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <string>
using Row = std::array<double,3>;
constexpr double first=-1460970.5,last=365607.5,day=86400.,as=206264.80624709636;
std::vector<Row> grid(1826578+16);
thread_local double psi,eps,tdb,mat[3][3];
void interpolate(double tt,bool direct) {
    if(direct) {
        iauNut06a(2451545.,tt,&psi,&eps);
        tdb=iauDtdb(2451545.,tt,0,0,0,0);
        return;
    }
    const int k=int(floor(tt));
    const double u=tt-k;
    psi=eps=tdb=0;
    for(int j=-4;j<=5;j++){
        double l=1;
        for(int i=-4;i<=5;i++)if(i!=j)l*=(u-i)/(j-i);
        const auto& r=grid.at(k+1460970+8+j);
        psi+=l*r[0]; eps+=l*r[1]; tdb+=l*r[2];
    }
}
void frame(double jd,double tt,double* dp,double* de,double* m,double a[][3],double b[][3],
           double c[][3],double d[][3],double e[][3]) {
    *dp=psi;*de=eps;
    iauPn06(jd,tt,psi,eps,m,a,b,c,d,e);
    iauCr(e,mat);
}
#define iauDtdb(...) tdb
#define iauPn06a frame
#include "reference.cpp"
#undef iauDtdb
#undef iauPn06a
double engine(double tt){
    double ut=tt;
    for(int i=0;i<5;i++)ut=tt-mdc::DeltaTSeconds(ut)/day;
    return ut*day+64;
}
double timeTT(double t){return mdc::TerrestrialTimeDays((t-64)/day);}
struct Event {double t,tt,slot,rate;};
std::string folder;
void scan(const reference::Chain& de,int what){
    // phase, Moon 30, Sun 30, moonrise/set, sunrise/set
    const bool odd=what==5,horizon=what==3||what==4,moon=what==1 || what==3;
    auto angle=[&](double t,bool direct=false){
        const double ut=(t-64)/day,tt=timeTT(t);
        interpolate(tt,direct);
        auto e=de.at(2451545.+tt);
        auto v=e.apparent(moon||what==0||odd?301:10);
        if(what==0||odd)return iauAnp(v.lon-e.apparent(10).lon-(odd?162000/as:0))*as;
        if(!horizon)return v.lon*as;
        const double st=iauGst06(2451545.,ut,2451545.,tt,mat);
        const double alt=asin((sin(v.dec)+cos(v.dec)*cos(st-v.ra))/sqrt(2.));
        if(!moon)return alt*as+3000.;
        double r=e.geometricMoon().distKm;
        return (alt-asin(6378./r)*cos(alt)+asin(1737.4/r))*as+2040.;
    };
    double step=horizon?day/4:day,unit=(what==0||odd)?324000:108000;
    double a=engine(first),stop=engine(last),prev=angle(a),check=0,limit=0;
    std::vector<Event> ev;
    while(a<stop){
        double b=std::min(stop,a+step),next=angle(b);
        double h=std::floor(prev/unit+1)*unit;
        auto gap=[&](double z){return horizon?z:std::remainder(z-h,1296000.);};
        double x=gap(prev),y=gap(next);
        if(!horizon)assert(y>x&&y-x<unit);
        if((x<0 && y>=0)||(horizon&&x>0&&y<=0)){
            int slot=horizon?(x<0?0:1):int(h/unit)%((what==0||odd)?4:12);
            double t=b,l=a,lo=a,hi=b;
            for(int j=0;j<50&&fabs(y)>(horizon?.0005:what==2?.000002:.000028);j++){
                double z=t-y*(t-l)/(y-x);
                if(!(z>=lo&&z<=hi))z=(lo+hi)*.5;
                l=t;x=y;t=z;y=gap(angle(t));
                if((y<0)==(gap(prev)<0))lo=t;else hi=t;
            }
            if(!(fabs(y)<(horizon?.001:.00003)&&t>=a&&t<=b)){
                fprintf(stderr,"failure %d %.9f %.9f %.9g\n",what,a,t,y);abort();
            }
            double rate=(gap(angle(t+5))-y)/5;
            if(ev.size()%100==0)check=std::max(check,fabs(gap(angle(t,true))/rate));
            limit=std::max(limit,fabs(y/rate));
            ev.push_back({t,timeTT(t),double(slot),rate});
        }
        a=b;prev=next;
    }
    std::string name=folder+"/events"+std::to_string(what);
    FILE* f=fopen(name.c_str(),"wb");assert(f&&fwrite(ev.data(),sizeof(Event),ev.size(),f)==ev.size());fclose(f);
    printf("%d %zu all %.9gs direct %.9gs\n",what,ev.size(),limit,check);fflush(stdout);
}
int main(int argc,char** argv){
    assert(argc==4);
    FILE* f=fopen(argv[2],"rb");assert(f&&fread(grid.data(),sizeof(Row),grid.size(),f)==grid.size());fclose(f);
    folder=argv[3];
    reference::Chain de(argv[1]);
    std::vector<std::thread> jobs;
    for(int j:{0,3,4})jobs.emplace_back(scan,std::cref(de),j);
    for(auto& th:jobs)th.join();
}
