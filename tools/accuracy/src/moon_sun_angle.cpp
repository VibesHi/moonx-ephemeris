// Moon-Sun angle searches over the supported interval against DE441 + SOFA roots at TT.
// The walk asks for an angle 43.7 degrees further on each time and starts at the time it was just
// given, so it takes every multiple of 0.1 degrees in turn. Each root is solved on its own from a
// bracket of 32 seconds on either side. The previous search must return the same time, from the
// next event and from a day after the event.
// Usage: moon_sun_angle <DE441 slice>
// Rows of report() in common.h: "next" is library minus DE441 in seconds, "back" the previous
// search minus the next one. A lost event would leave a gap of a lunation in the walk.
#include "common.h"
#include "reference.h"
#include "mdc.h"

int main(int argc,char **argv){
    assert(argc==2);
    reference::Chain de(argv[1]);
    const double last=mdc::kMaxSupportedTimeSeconds;
    double from=mdc::kMinSupportedTimeSeconds,when=0;
    for(int i=0;;i++,from=when){
        const int tenths=i*437LL%3600;
        const double target=tenths*deg/10;
        ok(mdcNextMoonElongation(from,target,&when));
        if(when>last)break;
        assert(when>from && when<from+(i?5:30)*day);
        auto check=[&](double before){
            double back;
            ok(mdcMostRecentMoonElongation(before,target,&back));
            score("back","all",tt(when),back-when);
        };
        if(when+day<=last)check(when+day);
        double next;
        ok(mdcNextMoonElongation(when,target,&next));
        if(next<=last)check(next);

        auto f=[&](double d){
            auto at=de.at(J+d);
            return angle(at.apparent(301).lon-at.apparent(10).lon-target);
        };
        const double t=tt(when);
        double a=t-32/day,b=t+32/day,u=f(a),v=f(b);
        assert(u<0 && v>0);
        for(int n=0;;n++){
            const double c=b-v*(b-a)/(v-u),w=f(c);
            assert(n<8 && abs(c-t)<32/day);
            a=b;u=v;b=c;v=w;
            if(abs(w)<3e-10)break;   // 0.12 ms; one step of the Julian date is a third of that
        }
        score("next","all",t,(t-b)*day);
    }
    report();
}
