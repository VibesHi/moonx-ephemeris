// Sidereal (Lahiri) sign changes of the Sun and Moon over the whole interval against roots of the
// DE441 apparent longitude minus the moving Lahiri origin (23 deg 51 min 25.53 sec + SOFA pA).
// Usage: sidereal_signs <DE441 slice>
#include "common.h"
#include "reference.h"
int main(int,char** argv){
    reference::Chain chain(argv[1]);
    for(int id:{10,301}){
        auto pos=[&](double d){
            auto e=chain.at(J+d);
            double p[16];
            iauP06e(J,d,p,p+1,p+2,p+3,p+4,p+5,p+6,p+7,p+8,p+9,p+10,p+11,p+12,p+13,p+14,p+15);
            return iauAnp(e.apparent(id).lon-e.nutationLongitude()-85885.53*sec-p[12]);
        };
        double t=mdc::kMinSupportedTimeSeconds;
        int k=(int(pos(lo)/(30*deg))+1)%12;
        while(t<mdc::kMaxSupportedTimeSeconds){
            double w;
            ok((id==10?mdcNextSunLongitudeSidereal:mdcNextMoonLongitudeSidereal)(t,0,k*30*deg,&w));
            assert(isfinite(w)&&w>t);
            if(w>mdc::kMaxSupportedTimeSeconds)break;
            double d=tt(w);
            auto gap=[&](double u){return angle(pos(u)-k*30*deg);};
            double rate=(gap(d+.001)-gap(d-.001))/.002;
            assert(rate>0);
            double r=d-gap(d)/rate;
            r-=gap(r)/rate;
            assert(abs(gap(r)/rate)*day<.001);
            score("sidereal",to_string(id),r,(d-r)*day);
            t=w+60;k=(k+1)%12;
        }
    }
    report();
}
