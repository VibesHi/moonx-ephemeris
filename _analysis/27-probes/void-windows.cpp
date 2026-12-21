// Run with the previous and candidate shared objects. Compare the old
// strict searches, then partition each bounded result at a midpoint.
#include "src/mdc_planets.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <dlfcn.h>
#include <initializer_list>
struct Event {double t; int body,rule;};
int main(int argc,char** argv) {
    if(argc!=3) return 2;
    void* a=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    void* b=dlopen(argv[2],RTLD_NOW|RTLD_LOCAL);
    assert(a && b);
    auto bounded=(decltype(&mdcMoonVoidOfCourseInSign))dlsym(b,"mdcMoonVoidOfCourseInSign");
    assert(bounded);
    constexpr double pi=3.14159265358979323846;
    const int bodies[]={10,1,2,4,5,6,7,8,9};
    const double angles[]={0,pi/3,pi/2,2*pi/3,pi};
    int calls=0,empty=0,moved=0,windows=0;
    for(int dir:{-1,1}) {
        const auto label=dir<0?"mdcMostRecentMoonAspect":"mdcNextMoonAspect";
        auto old=(decltype(&mdcNextMoonAspect))dlsym(a,label);
        auto now=(decltype(&mdcNextMoonAspect))dlsym(b,label);
        assert(old && now && old!=now);
        for(int i=0;i<5000;++i) {
            double t=(i-4000)*31557600.+150*86400.;
            Event x,y;
            assert(!old(t,bodies,9,angles,5,&x.t,&x.body,&x.rule));
            assert(!now(t,bodies,9,angles,5,&y.t,&y.body,&y.rule));
            moved+=(x.t!=y.t || x.body!=y.body || x.rule!=y.rule);
            ++calls;
            if(dir>0) continue;
            const auto part=[&](double l,double r) {
                Event v;
                double end;
                int has;
                assert(!bounded(l,r,bodies,9,angles,5,&v.t,&end,&has,&v.body,&v.rule));
                assert(v.t>=l && v.t<r && end==r && has==(v.body>=0));
                if(!has) assert(v.t==l && v.body==-1 && v.rule==-1);
                return v;
            };
            for(double width:{.01,3600.,172800.,10*86400.}) {
                double l=t-width,m=(l+t)/2;
                Event full=part(l,t),p=part(l,m),q=part(m,t);
                Event winner=q.body>=0?q:p;
                assert(full.t==winner.t && full.body==winner.body && full.rule==winner.rule);
                assert((x.t<l)==(full.body<0));
                if(x.t>=l) assert(x.t==full.t && x.body==full.body && x.rule==full.rule);
                ++windows;
                empty+=full.body<0;
            }
        }
    }
    printf("strict calls %d changes %d partitioned windows %d empty %d\n",calls,moved,windows,empty);
    assert(!moved);
}
