// Sidereal time, obliquity, nutation and chart angles against IAU SOFA, plus helpers that read
// "time value" pairs on stdin for the almanac comparisons.
// Usage:
//   clocks                       daily SOFA comparison over the whole interval (stdout: era-binned
//                                rows: era, label, N, mean, RMS, worst, its UT, longitude, latitude;
//                                era 10 is the whole interval)
//   clocks seasons <DE441 slice> every Sun 15-degree crossing from the time on stdin: angle, UT
//                                seconds, Delta T, TT minus the DE441 root
//   clocks clock | c04 | delta | ayan | offset    library clocks at the stdin times
//   clocks tithi                 the tithi at each stdin time plus the second column, and its end
//   clocks observed              solve at observed Delta T: print, tithi, UT1 day bounds, Delta T and slope
//   clocks sun | moon <DE441 slice>               sidereal crossings with DE441 roots
#include <cassert>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include "mdc.h"
#include "mdc_astro.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include "math/nutation2000b.h"
#include "math/utils.h"
#include "moon/lunar_series.h"
#include "sun/solar_series.h"
#include "reference.h"
extern "C" {
#include "sofa.h"
}

constexpr double D=86400, J=2451545, rad=M_PI/180, as=3600/rad, sec=as/15;
double diff(double a,double b) { return iauAnpm(a-b); }

struct Stat {
    double sum=0,sq=0,worst=0,t=0,x=0,y=0;
    int n=0;
    void add(double v,double time,double lon=0,double lat=0) {
        assert(std::isfinite(v));
        if(!n || fabs(v)>fabs(worst)) {worst=v; t=time; x=lon; y=lat;}
        ++n; sum+=v; sq+=v*v;
    }
    void show(int i,const char *label) const {
        if(!n)return;
        int year,month,day;
        double f;
        assert(!iauJd2cal(J,(t-64)/D,&year,&month,&day,&f));
        int s=lround(f*D);
        printf("%d %s %d %.10g %.10g %.10g %04d-%02d-%02dT%02d:%02d:%02d %.6f %.6f\n",
               i,label,n,sum/n,sqrt(sq/n),worst,year,month,day,s/3600,s/60%60,s%60,x,y);
    }
};

// Equator of date. Orient the two intersection lines by east and HA=0.
struct Chart {double asc,mc; bool flipped;};
Chart sky(double theta,double lat,double eps) {
    double z[3],e[3],k[3],m[3],h[3],a[3],b[3],r[3][3];
    iauS2c(theta,lat,z);
    iauS2c(theta+M_PI/2,0,e);
    iauS2c(theta,0,h);
    iauS2c(-M_PI/2,M_PI/2-eps,k);
    iauPxp(z,k,a);
    iauPxp(e,k,m);
    iauIr(r); iauRx(eps,r);
    iauRxp(r,a,b);
    double asc=atan2(b[1],b[0])+(iauPdp(a,e)<0?M_PI:0);
    iauRxp(r,m,b);
    double mc=atan2(b[1],b[0])+(iauPdp(m,h)<0?M_PI:0);
    return {asc,mc,iauPdp(a,e)>0};
}
void sofa() {
    const char* labels[]={"GM82","LM82","GA06B","LA06B","82-06","B-A","mean","true",
        "tiltB-A","RAMC","MC","Asc","polar","MC-A","Asc-A","polar-A","GM06","LM06","GA06A","LA06A",
        "stable-A","day-GA","day-GM"};
    constexpr int n=sizeof(labels)/sizeof(*labels);
    Stat all[12][n];
    int flips=0,changes=0;
    // Exact API limits plus one instant per interior day, sweeping time of day.
    for(long i=0;i<=1826250;++i) {
        double t=mdc::kMinSupportedTimeSeconds+i*D+(i==1826250?0:(i*7919)%86400);
        const double ut=(t-64)/D, tt=mdc::TerrestrialTimeDays(ut);
        int y,m,d;double f;
        assert(!iauJd2cal(J,ut,&y,&m,&d,&f));
        int era=std::clamp((y+2000)/500,0,9);
        if(!i || i==1826250) fprintf(stderr,"edge %d-%02d-%02d %d\n",y,m,d,int(lround(f*D)));
        auto put=[&](int k,double v,double lon=0,double lat=0){
            all[era][k].add(v,t,lon,lat); all[10][k].add(v,t,lon,lat);
            if(y>=1500 && y<=2500) all[11][k].add(v,t,lon,lat);
        };
        // Exact noon and fractional day in separate parts for UT1.
        double ua=J+floor(ut),ub=((t-64)-floor(ut)*D)/D;
        double dp,de,eps,rb[3][3],rp[3][3],bp[3][3],rn[3][3],bpn[3][3];
        iauNut00b(J,tt,&dp,&de);
        iauPn06(J,tt,dp,de,&eps,rb,rp,bp,rn,bpn);
        double ob=iauObl06(J,tt);
        double gm=iauGmst82(ua,ub), modern=iauGmst06(ua,ub,J,tt);
        double ga=iauGst06(ua,ub,J,tt,bpn);
        double coarse=iauGst06(J,ut,J,tt,bpn);
        double ap,ae;
        iauPn06a(J,tt,&ap,&ae,&eps,rb,rp,bp,rn,bpn);
        double full=iauGst06(ua,ub,J,tt,bpn);
        if(i%10000==0) assert(full==iauGst06a(ua,ub,J,tt));
        double psi,dtilt,mean,tilt,g,a;
        assert(!mdcNutation(t,&psi,&dtilt,&mean,&tilt));
        assert(!mdcGmst(t,&g) && !mdcGast(t,&a));
        put(0,remainder(g-gm*sec,D)); put(2,remainder(a-ga*sec,D));
        put(4,diff(gm,modern)*sec); put(5,diff(ga,full)*sec);
        put(6,(mean-ob)*as); put(7,(tilt-(ob+de))*as); put(8,(de-ae)*as);
        put(16,remainder(g-modern*sec,D)); put(18,remainder(a-full*sec,D));
        put(21,remainder(a-coarse*sec,D));
        put(22,remainder(g-iauGmst82(J,ut)*sec,D));
        for(double lon : {-180., -78.4678, 0., 151.2093, 281.5322, 360.}) {
            double l,b;
            assert(!mdcLmst(t,lon*rad,&l) && !mdcLast(t,lon*rad,&b));
            assert(l>=0 && l<D && b>=0 && b<D);
            put(1,remainder(l-iauAnp(gm+lon*rad)*sec,D),lon);
            put(3,remainder(b-iauAnp(ga+lon*rad)*sec,D),lon);
            put(17,remainder(l-iauAnp(modern+lon*rad)*sec,D),lon);
            put(19,remainder(b-iauAnp(full+lon*rad)*sec,D),lon);
        }
        // Repeat the longitude cycle at all latitudes. Distinguish high latitudes.
        for(double lat : {-89.9,-70.,-66.56,-55.,-34.,0.,27.,51.,55.,66.56,70.,89.9}) {
            const double lons[]={-78.4678,0.,151.2093,281.5322,-180.,360.};
            double lon=lons[i%6],ra,asc,mc;
            assert(!mdcChartAngles(t,lon*rad,lat*rad,&ra,&asc,&mc));
            assert(asc>=0 && asc<2*M_PI && mc>=0 && mc<2*M_PI);
            auto ref=sky(ga+lon*rad,lat*rad,ob+de);
            auto mod=sky(full+lon*rad,lat*rad,ob+ae);
            int k=fabs(lat)>60;
            flips+=ref.flipped; changes+=ref.flipped!=mod.flipped;
            put(9,diff(ra,ga+lon*rad)*as,lon,lat);
            put(10,diff(mc,ref.mc)*as,lon,lat);
            put(11+k,diff(asc,ref.asc)*as,lon,lat);
            put(13,diff(mc,mod.mc)*as,lon,lat);
            put(14+k,diff(asc,mod.asc)*as,lon,lat);
            if(k && ref.flipped==mod.flipped) put(20,diff(asc,mod.asc)*as,lon,lat);
            if(ref.flipped!=mod.flipped)
                fprintf(stderr,"turn %d-%02d-%02d %d %.5f %.3f %.8f %.8f %.8f %.8f\n",
                        y,m,d,int(lround(f*D)),lon,lat,asc/rad,iauAnp(ref.asc)/rad,iauAnp(mod.asc)/rad,ra/rad);
        }
        if(i%100000==0) fprintf(stderr,"%ld\n",i);
    }
    for(int i=0;i<12;i++) for(int k=0;k<n;k++) all[i][k].show(i,labels[k]);
    fprintf(stderr,"flipped %d changed %d\n",flips,changes);
}
// Independent apparent (or instantaneous Moon) root. Input TT seconds from J2000.
double deRoot(const char* de441,double t,double target,int body,bool geometric,bool sidereal) {
    static reference::Chain chain(de441);
    auto gap=[&](double v){
        auto e=chain.at(J+v/D);
        auto place=geometric?e.geometricMoon():e.apparent(body);
        double origin=0;
        if(sidereal) {
            double a[16];
            iauP06e(J,v/D,a,a+1,a+2,a+3,a+4,a+5,a+6,a+7,a+8,a+9,a+10,a+11,a+12,a+13,a+14,a+15);
            origin=85885.53/as+a[12]+e.nutationLongitude();
        }
        return diff(place.lon-origin,target);
    };
    for(int i=0;i<5;i++){
        double dx=gap(t)*120/(gap(t+60)-gap(t-60));
        t-=dx;
        if(fabs(dx)<.0001) break;
    }
    assert(fabs(gap(t))*as<.0001);
    return t;
}
int main(int argc,char **argv) {
    if(argc==1) {sofa();return 0;}
    if(!strcmp(argv[1],"observed")){
        double printed,origin,limit,delta,slope;
        int n;
        while(scanf("%lf%d%lf%lf%lf%lf",&printed,&n,&origin,&limit,&delta,&slope)==6){
            double a=std::max(printed-7200,origin),b=std::min(printed+7200,limit);
            assert(a<b);
            auto gap=[&](double u){
                assert(origin<=u && u<=limit);
                double tt=(u-64+delta+slope*(u-origin))/D;
                return diff(mdc::MoonBeforeNutation(tt).lonRad-mdc::SunBeforeNutation(tt).lonRad,n*12*rad);
            };
            assert(gap(a)<0 && gap(b)>0);
            for(int i=0;i<48;i++){
                double mid=(a+b)/2;
                (gap(mid)<0?a:b)=mid;
            }
            printf("%.9f\n",b);
        }
        return 0;
    }
    const bool sidereal=!strcmp(argv[1],"sun") || !strcmp(argv[1],"moon");
    const bool seasons=!strcmp(argv[1],"seasons");
    if((sidereal || seasons) && (argc<3 || !*argv[2])) {
        fprintf(stderr,"usage: %s %s <DE441 file>\n",argv[0],argv[1]);
        return 1;
    }
    double t,x;
    while(scanf("%lf %lf",&t,&x)==2) {
        if(!strcmp(argv[1],"clock")){
            double g,a,l,b;
            assert(!mdcGmst(t,&g) && !mdcGast(t,&a));
            assert(!mdcLmst(t,x*rad,&l) && !mdcLast(t,x*rad,&b));
            double ut=(t-64)/D,tt=mdc::TerrestrialTimeDays(ut);
            printf("%.13f %.13f %.13f %.13f %.13f %.13f\n",g,l,a,b,
                   iauGmst06(J,ut,J,tt)*sec,iauGst06a(J,ut,J,tt)*sec);
        } else if(!strcmp(argv[1],"c04")){
            double ut=(t-64)/D,dat,f;
            int y,m,d;
            assert(!iauJd2cal(J,ut,&y,&m,&d,&f));
            assert(iauDat(y,m,d,f,&dat)>=0);
            double tt=ut+(dat+32.184)/D;
            double m0=iauGmst82(J+ut,0),m1=iauGmst82(J+ut,x/D);
            double a0=iauGst06a(J+ut,0,J,tt),a1=iauGst06a(J+ut,x/D,J,tt);
            double l0,l1,b0,b1;
            assert(!mdcLmst(t,151*rad,&l0) && !mdcLmst(t+x,151*rad,&l1));
            assert(!mdcLast(t,151*rad,&b0) && !mdcLast(t+x,151*rad,&b1));
            printf("%.10f %.10f %.10f %.10f %.10f",diff(m1,m0)*sec,diff(a1,a0)*sec,
                   remainder(l1-l0,D),remainder(b1-b0,D),mdc::DeltaTSeconds(ut+x/D)-(dat+32.184-x));
            for(double lat : {51.,70.}) {
                double r0,r1,h0,h1,c0,c1;
                assert(!mdcChartAngles(t,151*rad,lat*rad,&r0,&h0,&c0));
                assert(!mdcChartAngles(t+x,151*rad,lat*rad,&r1,&h1,&c1));
                printf(" %.9f %.9f",diff(h1,h0)*as,diff(c1,c0)*as);
            }
            printf(" %.10f\n",dat+32.184-x);
        } else if(!strcmp(argv[1],"delta")){
            printf("%.8f\n",mdc::DeltaTSeconds((t-64)/D));
        } else if(!strcmp(argv[1],"tithi")){
            int n;
            double start,end;
            assert(!mdcTithi(t+x,&n,&start,&end));
            printf("%d %.6f\n",n,end);
        } else if(!strcmp(argv[1],"ayan")){
            double a,p,q,m,b;
            assert(!mdcAyanamsa(t,0,&a) && !mdcNutation(t,&p,&q,&m,&b));
            printf("%.10f %.10f\n",a*as,(a-p)*as);
        } else if(sidereal){
            double w,lon,lat,km,a,p,q,m,b,dp,de;
            bool moon=!strcmp(argv[1],"moon");
            if(moon) assert(!mdcNextMoonLongitudeSidereal(t,0,x*rad,&w));
            else assert(!mdcNextSunLongitudeSidereal(t,0,x*rad,&w));
            assert(!mdcAyanamsa(w,0,&a) && !mdcNutation(w,&p,&q,&m,&b));
            auto gap=[&](double when){
                if(moon) assert(!mdcMoonEcliptic(when,&lon,&lat,&km));
                else assert(!mdcSunEcliptic(when,&lon,&km));
                double ay;
                assert(!mdcAyanamsa(when,0,&ay));
                return diff(lon-ay,x*rad);
            };
            double rate=(gap(w+60)-gap(w-60))/120;
            double error=gap(w)/rate;
            mdc::Nutation2000BFull(mdc::TerrestrialTimeDays((w-64)/D),dp,de);
            double tt=w-64+mdc::DeltaTSeconds((w-64)/D);
            double app=deRoot(argv[2],tt,x*rad,moon?301:10,false,true);
            double geo=moon?deRoot(argv[2],tt,x*rad,301,true,true):app;
            printf("%.8f %.7f %.7f %.7f %.7f %.7f\n",w,mdc::DeltaTSeconds((w-64)/D),error,
                   (dp/as-p)/rate,app-geo,tt-app);
        } else if(!strcmp(argv[1],"offset")){
            double tropical,target;
            assert(!mdcNextZodiacIngress(t,&tropical,&target));
            auto gap=[&](double when) {
                double lon,lat,km,ay;
                assert(!mdcMoonEcliptic(when,&lon,&lat,&km) && !mdcAyanamsa(when,0,&ay));
                return diff(lon-ay,target);
            };
            double lo=tropical,hi=tropical+3*D;
            double initial=gap(lo);
            assert(initial<0 && gap(hi)>0);
            while(hi-lo>1e-5){
                double mid=(lo+hi)/2;
                if(gap(mid)<0) lo=mid; else hi=mid;
            }
            double ay;
            assert(!mdcAyanamsa(tropical,0,&ay));
            printf("%.8f %.1f %.8f %.9f\n",tropical,target/rad,(hi+lo)/2,(initial+ay)*as);
        } else if(seasons){
            double lon,dist;
            assert(!mdcSunEcliptic(t,&lon,&dist));
            int angle=(int(lon/(rad*15))+1)*15%360;
            while(t<mdc::kMaxSupportedTimeSeconds){
                double w;
                assert(!mdcNextSunLongitude(t,angle*rad,&w));
                assert(w>t && std::isfinite(w));
                if(w>mdc::kMaxSupportedTimeSeconds)break;
                double delta=mdc::DeltaTSeconds((w-64)/D),tt=w-64+delta;
                printf("%d %.8f %.9f %.8f\n",angle,w-64,delta,tt-deRoot(argv[2],tt,angle*rad,10,false,false));
                t=w+60;
                angle=(angle+15)%360;
            }
        } else return 1;
    }
}
