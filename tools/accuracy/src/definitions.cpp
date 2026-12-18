// Definition checks with the same inputs: the USNO rise and set sample in tests/goldens, every
// octant boundary from the API against independent DE441 roots, and the house systems (Placidus
// by reverse semi-arc, Porphyry and Whole Sign by division) on a five-day grid at 11 latitudes.
// Usage: definitions <octant roots from octant_roots>
#include "common.h"
#include "math/nutation.h"
#include "tests/goldens/usno_riseset.h"
int main(int,char **argv){
    for(auto row:kUsnoRiseSet){
        double u,d;
        ok(iauCal2jd(row.year,row.month,row.day,&u,&d));
        d+=u-J;
        double h[4];
        ok(mdcSunRiseSet(d*day+64,row.lonDeg*deg,row.latDeg*deg,h,h+1));
        ok(mdcMoonRiseSet(d*day+64,row.lonDeg*deg,row.latDeg*deg,h+2,h+3));
        int j=0;
        for(int minute:{row.sunRise,row.sunSet,row.moonRise,row.moonSet}){
            double x=h[j++];
            assert((minute>=0)==isfinite(x));
            if(minute>=0)score("USNO","golden",d,x-64-d*day-60*minute);
        }
    }
    ifstream roots(argv[1]);
    double jd;int kind;
    double from=mdc::kMinSupportedTimeSeconds;
    while(roots>>jd>>kind){
        if(jd<J+lo || jd>J+hi)continue;
        int k;double a;
        ok(mdcNextOctantAfter(from,&a,&k));
        assert(k==kind && a>from);
        score("octant",k%2?"odd":"even",jd-J,(tt(a)-(jd-J))*day);
        from=a+60;
    }
    for(int i=0;i<365250;i++){
        double t=mdc::kMinSupportedTimeSeconds+(5*i+.23456)*day,d=tt(t);
        const double phi[]={0,35,-35,55,-55,65,-65,67,-67,80,-80};
        double f=phi[i%11]*deg,r,a,m,p,q,c[12],o;
        ok(mdcChartAngles(t,0,f,&r,&a,&m));
        mdc::PositionNutation(d,p,q);
        double e=iauObl06(J,d)+q*sec;
        ok(mdcAyanamsa(t,0,&o));
        int used;
        for(int sys:{0,1,2}){
            ok(mdcHouseCusps(t,0,f,sys,o,c,&used));
            if(sys==0&&abs(f)>=M_PI/2-e){
                assert(used==1);
                score("fallback","wrong",d,0);
                continue;
            }
            assert(used==sys);
            if(sys==2){
                double base=a-iauAnp(a-o)+floor(iauAnp(a-o)/(30*deg))*30*deg;
                for(int j=0;j<12;j++)score("Whole","cusp",d,angle(c[j]-base-j*30*deg)/sec);
                continue;
            }
            for(int j:{1,2,10,11}){
                if(sys==1){
                    int h=j>9?9:0;
                    double target=c[h]+(j-h)*iauAnp(c[(h+3)%12]-c[h])/3;
                    score("Porphyry","cusp",d,angle(c[j]-target)/sec);
                }else{
                    // Reverse Placidus, recovering meridian RA from the printed cusp.
                    double v[]={cos(c[j]),sin(c[j]),0};
                    double mat[3][3],w[3],ra,dec;
                    iauIr(mat);iauRx(-e,mat);iauRxp(mat,v,w);iauC2s(w,&ra,&dec);
                    double rise=acos(-tan(f)*tan(dec));
                    double mer=j>9?ra-(j-9)*rise/3:ra-M_PI+(3-j)*(M_PI-rise)/3;
                    score("Placidus","meridian",d,angle(mer-r)/sec);
                }
            }
        }
    }
    report();
}
