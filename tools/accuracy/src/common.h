// Shared pieces of the planet, node and frame sweeps: a second, self-contained DE441 reader with
// velocities, Chiron's reconstructed path from JPL Horizons, an apparent-place reduction with
// IAU 2006/2000A or 2000B nutation, and era-binned statistics.
#pragma once
#include "mdc_planets.h"
#include "mdc_astro.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <sofa.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
using namespace std;

constexpr double J=2451545, day=86400, deg=M_PI/180, sec=deg/3600;
constexpr double au=149597870.7, light=299792.458*day;
constexpr int chiron=2002060;
// Days from J2000 TT for a library time; and the library time of a TT date.
double tt(double t){ return mdc::TerrestrialTimeDays((t-64)/day); }
double engine(double d){
    double u=d;
    for(int i=0;i<5;i++) u=d-mdc::DeltaTSeconds(u)/day;
    return u*day+64;
}
const double lo=tt(mdc::kMinSupportedTimeSeconds), hi=tt(mdc::kMaxSupportedTimeSeconds);
double angle(double a){return remainder(a,2*M_PI);}
void ok(int status){assert(!status);}

// Statistics keyed by "label item era", with "*" for all eras and "all" for all items.
// Eras: A < -1000, B < 0, C < 1000, D < 1600, E < 1900, F < 2101, G < 2500, H the rest.
struct Stat{
    int n=0; double sum=0,sq=0,peak=0,date=0;
    void put(double d,double v){
        assert(isfinite(v));
        if(!n || abs(v)>abs(peak)) peak=v,date=d;
        ++n; sum+=v; sq+=v*v;
    }
};
map<string,Stat> stats;
string era(double d){
    int y,m,a;double f;
    ok(iauJd2cal(J,d,&y,&m,&a,&f));
    return y< -1000?"A":y<0?"B":y<1000?"C":y<1600?"D":y<1900?"E":y<2101?"F":y<2500?"G":"H";
}
void score(string label,string item,double d,double v){
    string e=era(d);
    for(auto g:{e,string("*")}){
        stats[label+" "+item+" "+g].put(d,v);
        if(item!="all")stats[label+" all "+g].put(d,v);
    }
}
// One row per key: key, N, mean, RMS, signed worst, its date and TT JD.
void report(){
    for(auto &[key,s]:stats){
        int y,m,a;double f;
        ok(iauJd2cal(J,s.date,&y,&m,&a,&f));
        printf("%s %d %.10g %.10g %.10g %04d-%02d-%02d %.10f\n",key.c_str(),s.n,s.sum/s.n,sqrt(s.sq/s.n),s.peak,y,m,a,s.date+J);
    }
}
using Vec=array<double,3>;
struct Mat{double r[3][3];};
Vec mul(Mat &m, Vec v){Vec w;iauRxp(m.r,v.data(),w.data());return w;}
Vec inv(Mat &m, Vec v){Vec w;iauTrxp(m.r,v.data(),w.data());return w;}
Vec add(Vec a,double s,Vec b){for(int i=0;i<3;i++)a[i]+=s*b[i];return a;}
Vec scale(Vec a,double s){for(auto &x:a)x*=s;return a;}
double norm(Vec v){return iauPm(v.data());}
Vec unit(Vec v){return scale(v,1/norm(v));}
Vec xyz(double r,double d){Vec v;iauS2c(r,d,v.data());return v;}
double lon(Vec v){return atan2(v[1],v[0]);}
double lat(Vec v){return atan2(v[2],hypot(v[0],v[1]));}
double nut(double t,bool full){
    double p,e;
    (full?iauNut06a:iauNut00b)(J,t,&p,&e);
    return p;
}
Mat ecl(double t){Mat m;iauEcm06(J,t,m.r);return m;}

// DE441 reader with dates relative to J2000 throughout (the layout of JPL's header.441).
const double *rec;
void init(const string &slice){
    int fd=open(slice.c_str(),O_RDONLY);
    assert(fd>=0 && lseek(fd,0,SEEK_END)==470340432);
    rec=(const double*)mmap(nullptr,470340432,PROT_READ,MAP_PRIVATE,fd,0);
    close(fd);
    assert(rec!=MAP_FAILED && rec[0]==979984.5);
}
Vec state(int b,double d,Vec* velocity=nullptr,double offset=0){
    static constexpr int layout[][3]={{3,14,4},{171,10,2},{231,13,2},{309,11,1},{342,8,1},{366,7,1},
        {387,6,1},{405,6,1},{423,6,1},{441,13,8},{753,11,2}};
    auto [first,n,count]=layout[b];
    int i=floor(((d-(rec[0]-J))+offset)/32);
    if(d-((rec[0]-J)+32*i)+offset<0)--i;
    if(d-((rec[0]-J)+32*(i+1))+offset>=0)++i;
    assert(i>=0 && i<57753);
    const double *r=rec+1018*i;
    double u=(d-(r[0]-J)+offset)*count/32;
    int k=min(count-1,int(floor(u)));
    assert(k>=0 && k<count);
    double x=2*(u-k)-1,T[14]={1,x},D[14]={0,1};
    for(int j=2;j<n;j++){
        T[j]=2*x*T[j-1]-T[j-2];
        D[j]=2*(T[j-1]+x*D[j-1])-D[j-2];
    }
    Vec v;
    for(int a=0;a<3;a++){
        auto c=r+first-1+(3*k+a)*n;
        double s=0,w=0;
        for(int j=n-1;j>=0;j--){s+=T[j]*c[j];if(velocity)w+=D[j]*c[j];}
        v[a]=s;
        if(velocity)(*velocity)[a]=w*count/16;
    }
    return v;
}
double tdb(double d){return d+iauDtdb(J,d,0,0,0,0)/day;}
Vec earth(double t,Vec* v=nullptr,double offset=0){
    Vec m,b;
    Vec moon=state(9,t,&m,offset),emb=state(2,t,&b,offset);
    double s=-1/82.3005682214972154;
    if(v)*v=add(b,s,m);
    return add(emb,s,moon);
}
// Chiron's barycentric emission positions, reconstructed from the Horizons astrometric direction
// and range (quantities 1 and 20) with the DE441 Earth. Interpolate this slow barycentric path,
// never a geocentric angle with a 27-day lunar term.
vector<pair<double,Vec>> cx;
void readChiron(const string &file){
    ifstream f(file);
    string l;
    while(getline(f,l) && l.find("$$SOE")==string::npos){}
    while(getline(f,l) && l.find("$$EOE")==string::npos){
        replace(l.begin(),l.end(),',',' ');
        istringstream row(l);
        double jd,r,d,dist;
        row>>jd>>r>>d>>dist;assert(row);
        double u=tdb(jd-J),km=dist*au;
        cx.push_back({u-km/light,add(earth(u),km,xyz(r*deg,d*deg))});
    }
    assert(cx.size()==65744);
}
// Eight-point Lagrange interpolation of the emission positions (stride 2 skips every other row).
Vec interp(double t,int stride=1){
    int i=clamp(int(floor((t-cx.front().first)/5))-3*stride,0,int(cx.size())-1-7*stride);
    Vec out{};
    for(int j=i;j<=i+7*stride;j+=stride){
        double w=1;
        for(int k=i;k<=i+7*stride;k+=stride)if(j!=k)w*=(t-cx[k].first)/(cx[j].first-cx[k].first);
        out=add(out,w,cx[j].second);
    }
    return out;
}
// Apparent place at TT d (days from J2000): five light-time iterations, finite-distance solar
// deflection (iauLd), aberration (iauAb), then the mean ecliptic of date (iauEcm06). The caller
// adds the nutation in longitude of its choice.
struct Sky{
    double d,t; Mat m;
    Vec v,e,s;
    Sky(double d):d(d),t(iauDtdb(J,d,0,0,0,0)/day),m(ecl(d)),e(earth(d,&v,t)),s(state(10,d,nullptr,t)){
        v=scale(v,1/light);
    }
    // Longitude, latitude and retarded range in km. elong receives the elongation from the Sun.
    Vec coordinates(int body,double *elong=nullptr,int stride=1){
        double lt=0;Vec ray;
        for(int j=0;j<5;j++){
            Vec p=body==chiron?interp(d+(t-lt),stride):state(body==10?10:body-1,d,nullptr,t-lt);
            ray=add(p,-1,e);
            lt=norm(ray)/light;
        }
        Vec p=unit(ray),se=add(e,-1,s),natural=p,app;
        double em=norm(se)/au;
        if(body!=10){
            double along=clamp(-iauPdp(se.data(),p.data()),0.,norm(ray));
            Vec h=add(e,-1,state(10,d,nullptr,t-along/light)),a=unit(h),q=unit(add(h,1,ray));
            if(elong)*elong=M_PI-iauSepp(p.data(),a.data());
            iauLd(1,p.data(),q.data(),a.data(),norm(h)/au,6e-6,natural.data());
        }
        iauAb(natural.data(),v.data(),em,sqrt(1-iauPdp(v.data(),v.data())),app.data());
        auto p0=mul(m,app);
        return {lon(p0),lat(p0),norm(ray)};
    }
    // Longitude only; the Moon (301) is geometric.
    double position(int body,double *elong=nullptr,int stride=1){
        if(body==301)return lon(mul(m,state(9,d,nullptr,t)));
        return coordinates(body,elong,stride)[0];
    }
};
// Five-point derivative of an angle with step h.
template<class F> double deriv(F f,double d,double h){
    return (8*angle(f(d+h)-f(d-h))-angle(f(d+2*h)-f(d-2*h)))/(12*h);
}
