// Run with the parent and candidate shared objects, in that order.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <dlfcn.h>
#include <initializer_list>
#include <limits>
#include "src/mdc_astro.h"

constexpr double pi=3.14159265358979323846, tau=2*pi;

struct Counts {
    int n=0, changed=0, signs=0, offsets=0, farthest=0;
    double distance=0, maxOffset=0, sameSign=0;
    void put(int steps,double away,int s,int k,double x,double y) {
        ++n;
        if(s==k && x==y) return;
        ++changed;
        signs+=s!=k;
        offsets+=x!=y;
        distance=std::fmax(distance,away);
        if(steps>farthest) farthest=steps;
        maxOffset=std::fmax(maxOffset,std::abs(x-y));
        if(s==k) sameSign=std::fmax(sameSign,std::abs(x-y));
    }
    void show(const char* title) const {
        std::printf("%s: %d changed %d signs %d offsets %d max steps %d max rad %.12g max offset %.12g same-sign %.12g\n",
                    title,n,changed,signs,offsets,farthest,distance,maxOffset,sameSign);
    }
};
int main(int argc,char** argv) {
    if(argc!=3) return 2;
    void* a=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    void* b=dlopen(argv[2],RTLD_NOW|RTLD_LOCAL);
    assert(a && b);
    auto old=(decltype(&mdcZodiacConstellation))dlsym(a,"mdcZodiacConstellation");
    auto now=(decltype(&mdcZodiacConstellation))dlsym(b,"mdcZodiacConstellation");
    auto oldEdges=(decltype(&mdcZodiacConstellationStarts))dlsym(a,"mdcZodiacConstellationStarts");
    auto newEdges=(decltype(&mdcZodiacConstellationStarts))dlsym(b,"mdcZodiacConstellationStarts");
    auto position=(decltype(&mdcZodiacPosition))dlsym(b,"mdcZodiacPosition");
    assert(old && now && old!=now && oldEdges && newEdges && position);
    Counts before,exact,after,near,negative,extended,control,whole;
    int starts=0;
    for(int i=0;i<=50000;++i) {
        const double t=(i-40000)*3155760.;
        double edges[13],other[13];
        assert(!oldEdges(t,edges) && !newEdges(t,other));
        for(int k=0;k<13;++k) {
            assert(edges[k]==other[k]);
            ++starts;
            const auto test=[&](double x,int expected,Counts& group,int step,double distance) {
                int s,j,h;
                double u,v,y,w;
                assert(!old(t,x,&s,&u) && !now(t,x,&j,&v));
                assert(!position(t,x,2,0,&h,&y,&w));
                assert(h==j && y==v && v>=0 && v<w);
                if (expected>=0) assert(j==expected && (step==0 ? v==0 : v>0));
                group.put(step,distance,s,j,u,v);
                whole.put(step,distance,s,j,u,v);
            };
            for(double start : {edges[k],edges[k]-tau}) {
                if(start < -pi) continue;
                test(start,k,start<0 ? negative : exact,0,0);
                for(double direction : {-4.,7.}) {
                    double x=start;
                    for(int step=1;step<=8;++step) {
                        x=std::nextafter(x,direction);
                        if(x < -pi || x>tau) break;
                        if(step!=1 && step!=2 && step!=4 && step!=8) continue;
                        const bool prev=direction<0;
                        test(x,prev?(k+12)%13:k,start<0?negative:step==1?(prev?before:after):near,step,std::abs(x-start));
                    }
                    // The spacing of doubles close to zero can be much
                    // smaller than the spacing near one complete turn.
                    const double tick=std::nextafter(start,direction)-start;
                    for(int step=16;step<=16777216;step*=2) {
                        x=start+step*tick;
                        if(x < -pi || x>tau) break;
                        test(x,direction<0?(k+12)%13:k,extended,step,std::abs(x-start));
                        if(std::abs(x-start)>1e-14) break;
                    }
                }
            }
            const double x=((i*397+k*31)%1080)*tau/720-pi;
            double distance=tau;
            for(double z:edges) distance=std::fmin(distance,std::abs(std::remainder(x-z,tau)));
            test(x,-1,control,0,distance);
        }
    }
    printf("starts identical %d\n",starts);
    exact.show("exact"); before.show("one below"); after.show("one above"); near.show("2 4 8");
    negative.show("signed"); extended.show("extended"); control.show("control"); whole.show("total");
    return 0;
}
