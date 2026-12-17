#include "sofa.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include "math/utils.h"
#include "moon/lunar_series.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <array>
#include <thread>
#include <algorithm>
constexpr double start=-1461000, endDay=365250, C=299792.458*86400, A=648000/M_PI, au=149597870.7;
constexpr int days=int(endDay-start), extra=10;
inline double wrap(double x){return remainder(x,1296000.);}
using V=std::array<double,3>;
V operator+(V a,V b){for(int i=0;i<3;i++) a[i]+=b[i];return a;}
V operator-(V a,V b){for(int i=0;i<3;i++) a[i]-=b[i];return a;}
V operator*(V a,double k){for(double& x:a)x*=k;return a;}
double length(V a){return sqrt(iauPdp(a.data(),a.data()));}
std::vector<std::array<double,1018>> data;
void load(const char* path){
    FILE* f=fopen(path,"rb"); assert(f);
    std::array<double,1018> r;
    data.reserve(57753);
    while(fread(&r,sizeof r,1,f)){
        assert(r[1]-r[0]==32 && (data.empty()||data.back()[1]==r[0]));
        data.push_back(r);
    }
    fclose(f);
}
// The 3 GROUP 1050 blocks needed here, same convention as tools/planets/de441.py.
// Independent variable is days from J2000 to retain precision for short light paths.
template<int first,int n,int span>
V vec(double t,V* deriv=nullptr){
    double u=t-(data[0][0]-2451545.);
    int k=int(u/32); assert(k>=0 && k<int(data.size()));
    u-=k*32; int j=int(u/span);
    const double* c=data[k].data()+first-1+j*3*n;
    double x=(u-j*span)*2./span-1, a=1,b=x, da=0,db=1;
    V p{},v{};
    for(int i=0;i<3;i++){p[i]=c[i*n]+x*c[i*n+1];v[i]=c[i*n+1];}
    for(int h=2;h<n;h++){
        double z=2*x*b-a, dz=2*(b+x*db)-da;
        for(int i=0;i<3;i++){p[i]+=z*c[i*n+h]; if(deriv)v[i]+=dz*c[i*n+h];}
        a=b;b=z;da=db;db=dz;
    }
    if(deriv)*deriv=v*(2./span);
    return p;
}
V moon(double t,V* v=nullptr){return vec<441,13,4>(t,v);}
V emb(double t,V* v=nullptr){return vec<231,13,16>(t,v);}
V sun(double t){return vec<753,11,16>(t);}
struct Sky{V geo,app;double sunlon,delta;};
Sky calc(double tt,double tdbSec,bool wantSun=false){
    double t=tt+tdbSec/86400., mat[3][3];
    iauEcm06(2451545.,tt,mat);
    auto sphere=[&](V v){
        double r[3],l,b;iauRxp(mat,v.data(),r);iauC2s(r,&l,&b);
        return V{iauAnp(l)*A,b*A,length(v)};
    };
    constexpr double share=1./82.3005682214972154;
    V vm,vb,gm=moon(t,&vm),e=emb(t,&vb)-gm*share,vel=(vb-vm*share)*(1./C);
    double s=length(sun(t)-e)/au, bm=sqrt(1.-iauPdp(vel.data(),vel.data()));
    auto proper=[&](V v){
        V out,u=v*(1./length(v));iauAb(u.data(),vel.data(),s,bm,out.data());return sphere(out);
    };
    V m=gm;
    for(int i=0;i<3;i++){
        double emission=t-length(m)/C;
        m=(emb(emission)-e)+moon(emission)*(1.-share);
    }
    V app=proper(m); app[2]=length(gm);
    double sl=0;
    if(wantSun){
        V q=sun(t)-e;
        for(int i=0;i<2;i++)q=sun(t-length(q)/C)-e;
        sl=proper(q)[0];
    }
    return {sphere(gm),app,sl,length(m)-length(gm)};
}
double clockTdb(double tt){return iauDtdb(2451545.,tt,0,0,0,0);}
template<class F> void parallel(int n,F f){
    std::vector<std::thread> workers;
    for(int j=0;j<3;j++)workers.emplace_back([&,j](){for(int i=j*n/3;i<(j+1)*n/3;i++)f(i);});
    for(auto& w:workers)w.join();
}
template<class T> void save(const char* name,const std::vector<T>& rows){
    FILE* f=fopen(name,"wb"); assert(f);
    assert(fwrite(rows.data(),sizeof(T),rows.size(),f)==rows.size());fclose(f);
}
struct Record{V geo,app;double delta,tdb,nut,n5;};
