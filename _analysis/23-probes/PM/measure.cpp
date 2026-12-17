#include "mdc.h"
#include "math/deltat.h"
#include "math/utils.h"
#include "moon/lunar_series.h"
#include <cassert>
#include <cmath>
#include <chrono>
#include <array>
#include <vector>
#include <cstdio>
#include <string>
#include <thread>
#include <algorithm>
constexpr double start=-1461000., A=648000/M_PI;
constexpr int days=1826250;
template<class T> auto read(const char* name){
    FILE* f=fopen(name,"rb");assert(f);
    fseek(f,0,SEEK_END);
    size_t size=ftell(f);
    rewind(f);
    std::vector<T> rows(size/sizeof(T)); assert(size%sizeof(T)==0);
    assert(fread(rows.data(),sizeof(T),rows.size(),f)==rows.size());fclose(f);
    return rows;
}
std::string prefix;
template<class T> void save(std::string suffix,const std::vector<T>& rows){
    FILE* f=fopen((prefix+suffix).c_str(),"wb"); assert(f);
    assert(fwrite(rows.data(),sizeof(T),rows.size(),f)==rows.size());fclose(f);
}
using V=std::array<double,3>;
struct Record{V geo,app;double delta,tdb,nut,n5;};
struct Event{double t,tt,kind,rate,lon;};
double wrap(double a){return remainder(a,1296000.);}
void positions(){
    const auto obs=read<Record>("daily.bin");
    std::vector<V> out(days+1);
    double maxApi=0;
    for(int i=0;i<=days;i++){
        double tt=start+i;
        auto& r=obs[i+10];
        auto y=mdc::EclipticGeoMoon(tt);
        double l=y.lonDeg*3600,b=y.latDeg*3600,d=y.distAu*mdc::kKmPerAu;
        out[i]={wrap(l-r.app[0]-r.nut),b-r.app[1],d-r.app[2]};
        if(i>0 && i%10==0){
            double u=tt;
            for(int j=0;j<4;j++)u=tt-mdc::DeltaTSeconds(u)/86400;
            double L,B,D;
            assert(!mdcMoonEcliptic(86400*u+64,&L,&B,&D));
            maxApi=std::max({maxApi,fabs(wrap(l-L*A)),fabs(b-B*A),fabs(d-D)});
        }
    }
    printf("maxApi %.9g\n",maxApi);assert(maxApi<.0002);
    save(".pos",out);
}
void phases(){
    const auto ev=read<Event>("phase.bin");
    std::vector<std::array<double,2>> out;
    for(auto& q:ev){
        double t,l,b,d;int k;
        assert(!mdcNextPhaseAfter(std::max(start*86400.,q.t-43200.),&t,&k));
        assert(k==int(q.kind)%4 && fabs(t-q.t)<20000);
        assert(!mdcMoonEcliptic(q.t,&l,&b,&d));
        out.push_back({t-q.t,-wrap(l*A-q.lon)/q.rate});
    }
    save(".ph",out);
}
void signs(){
    const auto ev=read<Event>("sign.bin");
    std::vector<double> out;
    for(auto& q:ev){
        double t,bd;
        assert(!mdcNextZodiacIngress(std::max(start*86400.,q.t-43200.),&t,&bd));
        assert(fabs(wrap(bd*A-q.kind*108000))<.001 && fabs(t-q.t)<20000);
        out.push_back(t-q.t);
    }
    save(".sg",out);
}
void rises(){
    const auto ev=read<Event>("rise.bin");
    std::vector<double> out;
    for(auto& q:ev){
        double t;
        assert(!mdcMoonNextRise(std::max(start*86400.,q.t-7200.),0,M_PI/4,&t));
        assert(fabs(t-q.t)<3600);
        out.push_back(t-q.t);
    }
    save(".rs",out);
}
void bench(){
    double sink=0,a,b,c;
    auto run=[&](int n,double step){
        for(int i=0;i<n;i++){
            mdcMoonEcliptic(820454464.+i*step,&a,&b,&c);
            if(a==a)sink+=a;
        }
    };
    run(2000,13.*86400.);
    for(int i=0;i<7;i++){
        auto t=std::chrono::steady_clock::now();
        run(20000,27.321582*86400./1000.);
        printf("%.4f ",std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count()/20000.);
    }
    printf("%.8f\n",sink);
}
int main(int argc,char** argv){
    if(argc==1){bench();return 0;}
    prefix=argv[1];
    if(argc==3){positions();return 0;}
    std::thread a(positions),b(signs),c(phases);
    rises();a.join();b.join();c.join();
}
