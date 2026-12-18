// The lunar day at 68 deg N, 0 deg E at 12:00 UT on 2000-10-20 in the independent DE441 sky, the
// case tests/moonday_zodiac_tests.cpp pins: the preceding new moon, every moonrise and moonset
// since, the passages above or below the horizon shorter than one hour, and the day number
// (one plus the rises since the new moon). Same grid and thresholds as local_events.
// Usage: lunar_day_case <DE441 slice>
#include "local_grid.h"
#include <string>
int main(int,char **argv){
    reference::Chain de(argv[1]);
    const double query=293*D+64;  // engine seconds of 2000-10-20 12:00 UT
    Grid g(query,10800,de,true);
    g.fill(-34*D,D);
    auto roots=[](auto fn,int body,double step){
        FILE* file=tmpfile();
        assert(file);
        scan(file,'S',body,-33*D,0,step,fn);
        rewind(file);
        vector<pair<double,char>> out;
        char what; double t; int b;
        while(fscanf(file," S %d %c %lf",&b,&what,&t)==3)out.push_back({t,what});
        fclose(file);
        return out;
    };
    auto stamp=[&](double t){
        char text[32];
        double u=(query-64+t)/D+2451545;  // UT JD
        int a,b,c,d,e; double f;
        iauJd2cal(u,0,&a,&b,&c,&f);
        f*=24; d=int(f); f=(f-d)*60; e=int(f); f=(f-e)*60;
        snprintf(text,sizeof text,"%04d-%02d-%02d %02d:%02d:%05.2f",a,b,c,d,e,f);
        return std::string(text);
    };
    auto resets=roots([&](double t){return g.get(t)[0];},2,D);
    assert(!resets.empty());
    const double start=resets.back().first;
    Site site(g,0,68);
    auto events=roots([&](double t){return site.height(t,0);},0,3600);
    printf("new moon %s UT\n",stamp(start).c_str());
    int rises=0;
    double last=start;
    char previous=0;
    for(auto [t,what]:events){
        if(t<start)continue;
        rises+=what=='r';
        printf("%s %s UT",what=='r'?"rise":"set ",stamp(t).c_str());
        if(previous && t-last<3600)
            printf("  after %.2f min %s the horizon",(t-last)/60,what=='s'?"above":"below");
        printf("\n");
        last=t; previous=what;
    }
    printf("rises since the new moon %d, lunar day %d at 2000-10-20 12:00 UT\n",rises,rises+1);
}
