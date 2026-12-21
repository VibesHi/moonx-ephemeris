// Sidereal sign changes over the whole interval against roots of the
// DE441 apparent longitude minus the independently evaluated moving origin.
// Usage: sidereal_signs <DE441 slice>
#include "common.h"
#include "reference.h"
#include "offset_reference.h"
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
            if(id==10) {
                const double before=min(w+day,mdc::kMaxSupportedTimeSeconds);
                double back;
                ok(mdcMostRecentSunLongitudeSidereal(before,0,k*30*deg,&back));
                assert(isfinite(back)&&back<before&&abs(back-w)<.01);
                score("previous","sun",r,(tt(back)-r)*day);
                score("direction","sun",r,(tt(back)-d)*day);
            }
            t=w+60;k=(k+1)%12;
        }
    }
    // Both directions for all annual solar models and the Fagan-Bradley Moon.
    for (int model : {1,2,3}) for (int id : {10,301}) {
        if(id==301 && model!=1) continue;
        const auto next=id==10?mdcNextSunLongitudeSidereal:mdcNextMoonLongitudeSidereal;
        const auto previous=id==10?mdcMostRecentSunLongitudeSidereal:mdcMostRecentMoonLongitudeSidereal;
        const string key=id==10?to_string(model):"faganMoon";
        auto pos=[&](double d) {
            const auto e=chain.at(J+d);
            return iauAnp(e.apparent(id).lon-e.nutationLongitude()-origin_ref::mean(d,model));
        };
        double t=mdc::kMinSupportedTimeSeconds;
        int k=(int(pos(lo)/(30*deg))+1)%12;
        while(t<mdc::kMaxSupportedTimeSeconds) {
            const double target=k*30*deg;
            double w,back;
            ok(next(t,model,target,&w));
            assert(isfinite(w)&&w>t);
            if(w>mdc::kMaxSupportedTimeSeconds) break;
            const double d=tt(w);
            const auto gap=[&](double u){return angle(pos(u)-target);};
            assert(gap(d-.01)<0 && gap(d+.01)>0);
            const double rate=(gap(d+.001)-gap(d-.001))/.002;
            double r=d-gap(d)/rate;
            r-=gap(r)/rate;
            assert(abs(gap(r)/rate)*day<.001);
            const double before=min(w+day,mdc::kMaxSupportedTimeSeconds);
            ok(previous(before,model,target,&back));
            assert(isfinite(back)&&back<before&&abs(back-w)<.01);
            score("forwardAnnual",key,r,(d-r)*day);
            score("backAnnual",key,r,(tt(back)-r)*day);
            score("directionsAnnual",key,r,(tt(back)-d)*day);
            t=w+60;
            k=(k+1)%12;
        }
    }
    report();
}
