// Approach every Horizons-derived aspect from both sides in engine time, then compare in TT.
#include "tests/goldens/horizons_aspects.h"
#include "zodiac_reference.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

// The membership and signed relative-longitude scans use independent
// DE441 and SOFA places. A missed last aspect can move the void start
// by days, so count identity and presence separately from timing.
constexpr int bodies[]={10,1,2,4,5,6,7,8,9};
const double rules[]={0,60*deg,90*deg,120*deg,M_PI};
struct Contact { double d; int body,rule; };

vector<Contact> contacts(const reference::Chain& de,double first,double last) {
    auto samples=[&](double d) {
        auto epoch=de.at(J+d);
        double moon=epoch.apparent(301).lon;
        array<double,9> out{};
        for(int i=0;i<9;++i) out[i]=moon-epoch.apparent(bodies[i]).lon;
        return out;
    };
    vector<Contact> list;
    auto low=samples(first);
    for(double a=first;a<last;) {
        const double b=min(last,a+.25);
        auto high=samples(b);
        for(int i=0;i<9;++i) {
            assert(angle(high[i]-low[i])>0 && angle(high[i]-low[i])<6*deg);
            for(int j=0;j<5;++j) for(int sense : {1,-1}) {
                if(sense<0 && (j==0 || j==4)) continue;
                const double target=sense*rules[j];
                if(angle(low[i]-target)>=0 || angle(high[i]-target)<0) continue;
                double left=a,right=b;
                while((right-left)*day>.001) {
                    const double mid=(left+right)/2;
                    auto at=de.at(J+mid);
                    const double f=angle(at.apparent(301).lon-at.apparent(bodies[i]).lon-target);
                    (f<0?left:right)=mid;
                }
                const double d=(left+right)/2;
                list.push_back({d,i,j});
                double start,end;
                int has,body,rule;
                ok(mdcMoonVoidOfCourseInSign(engine(d)-600,engine(d)+600,bodies+i,1,rules+j,1,
                                             &start,&end,&has,&body,&rule));
                assert(has==1 && body==0 && rule==0);
                score("contacts","time",d,(tt(start)-d)*day);
            }
        }
        low=high;
        a=b;
    }
    sort(list.begin(),list.end(),[](Contact a,Contact b){return a.d<b.d;});
    return list;
}

void stays(const reference::Chain& de,double first,double last) {
    const auto list=contacts(de,first,last);
    for(const auto& z:systems) {
        const auto sign=[&](double d) {
            const auto epoch=de.at(J+d);
            return z.sign(d,epoch.apparent(301).lon,epoch.nutationLongitude());
        };
        double entry=0;
        bool have=false;
        int k=sign(first);
        size_t index=0;
        for(double a=first;a<last;) {
            const double b=min(last,a+.25);
            const int next=sign(b);
            if(k!=next) {
                assert(next==(k+1)%z.count());
                double left=a,right=b;
                while((right-left)*day>.001) {
                    const double mid=(left+right)/2;
                    (sign(mid)==k?left:right)=mid;
                }
                const double exit=(left+right)/2;
                if(have) {
                    double x,y,start,end;
                    int got,has,body,rule;
                    ok(mdcMoonSignBounds(engine((entry+exit)/2),z.system,z.model,&got,&x,&y));
                    assert(got==k);
                    ok(mdcMoonVoidOfCourseInSign(x,y,bodies,9,rules,5,&start,&end,&has,&body,&rule));
                    assert(x<=start && start<end && end==y);
                    assert(has || (start==x && body==-1 && rule==-1));
                    while(index<list.size() && list[index].d<exit) ++index;
                    const bool match=index && list[index-1].d>=entry;
                    const double ref=match?list[index-1].d:entry;
                    const bool same=has==int(match) && (!match ||
                                    (body==list[index-1].body && rule==list[index-1].rule));
                    score(z.name,"empty",entry,!match);
                    score(z.name,"emptyLib",entry,!has);
                    score(z.name,"presence",entry,has!=int(match));
                    score(z.name,"different",entry,!same);
                    const double delta=(tt(start)-ref)*day;
                    const double finish=(tt(end)-exit)*day;
                    score(z.name,"start",entry,delta);
                    score(z.name,"end",entry,finish);
                    score(z.name,"duration",entry,finish-delta);
                    if(same) score(z.name,"matched",entry,delta);
                    if(!same) std::fprintf(stderr,
                        "%s TT %.12f reference %d %d library %d %d start delta %.8f s\n",
                        z.name.c_str(),J+entry,match?list[index-1].body:-1,match?list[index-1].rule:-1,
                        body,rule,delta);
                }
                k=next;
                entry=exit;
                have=true;
            }
            a=b;
        }
    }
}

int main(int argc,char** argv) {
    if(argc==3) {
        setup(argv[2]);
        reference::Chain de(argv[1]);
        for(int c=-40;c<10;++c) {
            const double first=c*36525.+70*365.25;
            stays(de,first,first+32);
        }
        stays(de,origin_ref::january(2000),origin_ref::january(2050));
        report();
        return 0;
    }
    if(argc!=1) return 2;
    for (const auto& row : horizons_aspects::events) {
        double tt = row.jdTt - 2451545., ut = tt;
        for (int i = 0; i < 4; ++i) ut -= mdc::TerrestrialTimeDays(ut) - tt;
        const double t = ut * 86400 + mdc::kEngineEpochToUtSeconds;
        const double angle = std::min(row.angleDeg, 360-row.angleDeg) * (std::acos(-1.)/180);
        int b, a;
        double next, prev;
        assert(!mdcNextMoonAspect(t-3600, &row.body, 1, &angle, 1, &next, &b, &a));
        assert(!mdcMostRecentMoonAspect(t+3600, &row.body, 1, &angle, 1, &prev, &b, &a));
        double start,end;
        int has;
        ok(mdcMoonVoidOfCourseInSign(t-3600,t+3600,&row.body,1,&angle,1,&start,&end,&has,&b,&a));
        assert(has==1 && b==0 && a==0 && start==next && start==prev && end==t+3600);
        auto residual = [tt](double event) {
            return (mdc::TerrestrialTimeDays((event-mdc::kEngineEpochToUtSeconds)/86400) - tt) * 86400;
        };
        std::printf("%d %d %.10f %.8f %.8f\n", row.body, row.angleDeg, row.jdTt, residual(next), residual(prev));
    }
}
