// Every perigee and apogee of the supported interval against JPL DE441.
// The reference finds them on its own: the range rate r.v/|r| of the geometric Moon from the centre
// of the Earth is sampled every two days and each change of sign refined in TT. Both lists must
// have the same events in the same order.
// Usage: moon_apsides <DE441 slice>
// Rows: kind (0 perigee, 1 apogee), library and DE441 time (TT days from J2000), library and DE441
// distance (km). The previous search must repeat the time, kind and distance of the next one, from the
// following event and from a day after the event.
#include "common.h"
#include "mdc.h"

double rangeRate(double d,double *km=nullptr){
    Vec v;
    Vec r=state(9,tdb(d),&v);
    if(km)*km=norm(r);
    return iauPdp(r.data(),v.data());
}

int main(int argc,char **argv){
    assert(argc==2);
    init(argv[1]);
    struct Event{double t,km;int kind;};
    vector<Event> ours,reference;
    const double first=mdc::kMinSupportedTimeSeconds,last=mdc::kMaxSupportedTimeSeconds;
    for(double t=first;;){
        Event e;
        ok(mdcNextMoonApsis(t,&e.t,&e.kind,&e.km));
        if(isnan(e.t))break;
        ours.push_back(e);
        t=e.t;
    }
    for(size_t i=0;i<ours.size();i++)
        for(double before:{i+1<ours.size()?ours[i+1].t:last,min(ours[i].t+day,last)}){
            Event e;
            ok(mdcMostRecentMoonApsis(before,&e.t,&e.kind,&e.km));
            assert(e.t==ours[i].t && e.kind==ours[i].kind && e.km==ours[i].km);
        }

    double u=rangeRate(lo);
    for(double a=lo;a<hi;){
        const double b=min(a+2,hi),v=rangeRate(b);
        if((u<0)!=(v<0)){
            double l=a,r=b;
            while((r-l)*day>.0001){
                const double m=(l+r)/2;
                ((rangeRate(m)<0)==(u<0)?l:r)=m;
            }
            Event e{(l+r)/2,0,u>0};
            rangeRate(e.t,&e.km);
            reference.push_back(e);
        }
        a=b;
        u=v;
    }
    assert(ours.size()==reference.size());
    for(size_t i=0;i<ours.size();i++){
        assert(ours[i].kind==reference[i].kind);
        printf("%d %.12f %.12f %.6f %.6f\n",ours[i].kind,tt(ours[i].t),reference[i].t,ours[i].km,reference[i].km);
    }
}
