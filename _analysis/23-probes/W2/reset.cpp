// Check selection invariance using the public calls. Track the grid seed as in
// core.cpp:443-459 without changing the solver or calling a private function.
#include "stats.h"
const double period=29.53058812*86400,anchor=454416.;
double indexOf(double time) { return std::floor((time-anchor)/period); }
double recent(double q) {
    double x;
    ok(mdcMostRecentNewMoon(q,&x));
    return x;
}
int main(int argc,char **argv) {
    Book stats;
    std::ifstream input(string(argv[1])+"/roots.txt");
    double jd;
    int k;
    while(input>>jd>>k) {
        double base=engine(jd);
        if(k!=0 || !mdc::TimeSupported(base)) continue;
        stats.at(jd);
        double stamp=recent(base+DAYSEC),alt=recent(stamp+.01);
        double g=indexOf(base+DAYSEC),h=indexOf(stamp);
        double seed=anchor+g*period;
        // Which of the mean grid's neighbouring seeds names this event?
        double step=std::round((stamp-seed)/period);
        double s1=seed+step*period;
        double s2=(anchor+h*period)+(g+step-h)*period;
        stats.put("B.seed",s2-s1);
        stats.put("B.move",alt-stamp);
        stats.put("B.changed",s1!=s2);
        require((s1!=s2 || stamp==alt) && (alt>stamp)==(recent(stamp)<stamp-86400),"seed analysis");
        if (!mdc::TimeSupported(base+14*DAYSEC)) continue;
        double mid=recent(base+14*DAYSEC);
        stats.put("B.mid",mid-stamp);
        stats.put("B.midWrong",recent(mid)<mid-86400);
    }
    stats.save();
    for (double t:{mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds}) {
        std::ifstream events(string(argv[1])+"/roots.txt");
        double last=0;
        while (events>>jd>>k && jd<=toTT(t)) if (k==0) last=jd;
        require(last!=0,"no earlier event");
        double age,x=recent(t);
        ok(mdcMoonAge(t,&age));
        require(age==(t-x)/DAYSEC && std::abs(x-engine(last))<60,"endpoint");
        std::fprintf(stderr,"JD TT %.10f new %.10f offset %.7f s age %.8f days\n",
                     toTT(t),last,x-engine(last),age);
    }
    double q=15837659,stamp=recent(q),x=recent(stamp),age;
    ok(mdcMoonAge(stamp,&age));
    std::fprintf(stderr,"q=%.17g recent=%.17g recent(recent)=%.17g age=%.17g next=%.17g recent(next)=%.17g\n",
                 q,stamp,x,age,std::nextafter(stamp,INFINITY),recent(std::nextafter(stamp,INFINITY)));
}
