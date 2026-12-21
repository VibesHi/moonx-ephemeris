// Output ranges of the Moon and Sun: range, latitude, semidiameter and hourly motion on an hourly
// grid across the whole input interval (43,830,001 samples). No reference: these are extrema.
// Usage: ranges
#include "common.h"
#include "core.h"
#include "sun/solar_series.h"
struct Range {
    double low=1e30,high=-1e30,a=0,b=0,sum=0,sq=0;
    int n=0;
    void put(double x,double t) {
        if(x<low){low=x;a=t;}
        if(x>high){high=x;b=t;}
        sum+=x;sq+=x*x;++n;
    }
    void show(const char *label)const{
        printf("%s %d %.10g %.10g %.10g %.10g %.10f %.10f\n",label,n,sum/n,sqrt(sq/n),low,high,a,b);
    }
};
int main(){
    Range moon,sun,mb,sb,mr,sr,mm,sm,hour;
    double prevM=0,prevS=0,prevH=0;
    for(int i=0;i<=43830000;i++){
        double t=mdc::kMinSupportedTimeSeconds+i*3600.,l,b,r,a,d;
        ok(mdcMoonEcliptic(t,&l,&b,&r));
        ok(mdcSunEcliptic(t,&a,&d));
        auto solar=mdc::ApparentSunEcliptic((t-64)/day);
        moon.put(r,t);sun.put(d,t);mb.put(b/deg,t);sb.put(solar.latDeg,t);
        mm.put(asin(1737.4/r)/sec,t);sm.put(asin(695700/d)/sec,t);
        if(i){mr.put(angle(l-prevM)*24/deg,t);sr.put(angle(a-prevS)*24/deg,t);}
        double ra,dec,dist;
        ok(mdcMoonEquatorial(t,&ra,&dec,&dist));
        const double h=mdc::core::LocalMeridian(t,0)-ra;
        if(i)hour.put(angle(h-prevH)/deg,t);
        prevH=h;
        prevM=l;prevS=a;
    }
    moon.show("moonKm");sun.show("sunKm");mb.show("moonLat");sb.show("sunLat");
    mr.show("moonDegDay");sr.show("sunDegDay");mm.show("moonSD");sm.show("sunSD");
    hour.show("moonHourAngle");
}
