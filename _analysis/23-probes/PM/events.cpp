#include "ref.hpp"
#include "math/transform.h"
#include "math/frames.h"
using namespace mdc;
std::vector<Record> obs(days+2*extra+1);
struct Event{double t,tt,kind,rate,lon;};
std::vector<Event> events[3];
struct Query{double tt,lon,phase,rise,ha;};
Query query(double t,bool solar){
    double tt=TerrestrialTimeDays((t-64)/86400.);
    int k=int(floor(tt-start)); double u=tt-start-k;
    double d=0,n=0;
    for(int j=-4;j<=5;j++){
        double l=1;
        for(int i=-4;i<=5;i++)if(i!=j)l*=(u-i)/(j-i);
        auto& r=obs[k+extra+j];d+=l*r.tdb;n+=l*r.nut;
    }
    auto y=calc(tt,d,solar);
    double L=y.app[0]+n,r=y.app[2],ra,dec;
    double tcent=t/kJulianCenturySeconds;
    e2q(L/A,y.app[1]/A,EclipticInclination(tcent),ra,dec);
    double h=remainder(GlobalStellarTime(tcent)*2*M_PI/86400.-ra,2*M_PI);
    double a=asin((sin(dec)+cos(dec)*cos(h))/sqrt(2.));
    double rise=a-asin(6378./r)*cos(a)+34*60/A+asin(1737.4/r);
    return {tt,L,wrap(y.app[0]-y.sunlon),rise*A,h};
}
void roots(int what){
    const double day=86400., step=what==2 ? day/4 : day;
    const double size=what==0?324000:108000;
    auto angle=[=](Query q){return what==0?q.phase:q.lon;};
    auto p=query(start*day,what==0);
    for(double a=start*day; a<endDay*day; a+=step){
        double b=a+step;
        auto q=query(b,what==0);
        double h=round((angle(p)+size*.5)/size)*size;
        auto f=[&](Query r){return what==2?r.rise:wrap(angle(r)-h);};
        double x=f(p),y=f(q);
        if(what!=2)assert(wrap(angle(q)-angle(p))>0 && wrap(angle(q)-angle(p))<size);
        p=q;
        if(!(x<0 && y>=0))continue;
        double l=a,t=b;
        for(int j=0;j<14 && fabs(y)>0.0004;j++){
            double next=t-y*(t-l)/(y-x);
            l=t;x=y;t=next;q=query(t,what==0);y=f(q);
        }
        assert(fabs(y)<.001 && t>=a && t<=b && (what!=2 || q.ha<0));
        double rate=what==0?(f(query(t+10,true))-f(query(t-10,true)))/20:0;
        events[what].push_back({t,q.tt,fmod(h/size+12,12),rate,q.lon});
    }
}
int main(int argc,char** argv){
    load(argv[1]);
    FILE* f=fopen("daily.bin","rb");assert(f&&fread(obs.data(),sizeof(Record),obs.size(),f)==obs.size());fclose(f);
    std::thread a(roots,0),b(roots,1),c(roots,2);
    using B=std::array<V,8>;
    std::vector<B> budget(days+1);
    for(int i=0;i<=days;i++){
        double t=start+i;
        Record r=obs[i+extra];
        auto m=moon(t+r.tdb/86400.);
        Vector3 v{m[0],m[1],m[2]};
        auto e=EquatorialToEcliptic(Nutate(Precess(v,t,PrecessDir::From2000),t,PrecessDir::From2000),EarthTiltAt(t).tobl);
        auto y=[&](LunarArgumentOffsets o){
            auto l=CalcLunarSeries(t/36525.,o);return V{l.lonRad*A,l.latRad*A,l.distAu*kKmPerAu};
        };
        auto diff=[](V u,V v){u=u-v;u[0]=wrap(u[0]);return u;};
        V raw=y({}),fit=y(LunarArgumentCorrection(t/36525.)),old{e.elon*3600-r.n5,e.elat*3600,r.geo[2]};
        budget[i]={diff(raw,r.geo),diff(fit,raw),diff(fit,r.geo),diff(r.app,r.geo),V{r.n5-r.nut,0,0},
                   diff(fit,old),diff(old,r.geo),V{r.nut,r.tdb,r.delta}};
    }
    save("budget.bin",budget);
    a.join();b.join();c.join();
    for(int i=0;i<3;i++){
        printf("%d %zu\n",i,events[i].size());
        double maxNut=0,maxTdb=0;
        for(size_t j=0;j<events[i].size();j+=100){
            auto ev=events[i][j];double dp,de;iauNut06a(2451545.,ev.tt,&dp,&de);
            auto chk=calc(ev.tt,clockTdb(ev.tt));
            maxNut=std::max(maxNut,fabs(wrap(chk.app[0]+dp*A-ev.lon)));
            maxTdb=std::max(maxTdb,fabs(clockTdb(ev.tt)));
        }
        printf("direct angle check %.9g arcsec, tdb abs %.9g s\n",maxNut,maxTdb);
        save(i==0?"phase.bin":i==1?"sign.bin":"rise.bin",events[i]);
    }
}
