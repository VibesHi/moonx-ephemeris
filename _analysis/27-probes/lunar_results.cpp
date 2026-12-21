// Parent: emit public results on a fixed grid and near the parent's rises.
// Candidate: read the same inputs from the parent TSV on stdin (argument "replay").
#include "src/math/utils.h"
#include "tests/test_helpers.h"
#include <cassert>
#include <cstring>
#include <cmath>
#include <cstdio>

double sample(int group, double t, double x, double y) {
    double rise, set, civilRise, civilSet, nextRise, nextDay, start, end;
    int count, number;
    assert(mdcLunarDayNumber(t,x,y,&count) == 0);
    assert(mdcLunarDayBounds(t,x,y,&number,&start,&end) == 0);
    assert(count==number);
    assert(mdcNextLunarDayStart(t,x,y,&nextDay) == 0);
    assert(end==nextDay || (std::isnan(end) && std::isnan(nextDay)));
    assert(mdcMoonNextRise(t,x,y,&nextRise) == 0);
    assert(mdcMoonRiseSet(t,x,y,&rise,&set) == 0);
    assert(mdcMoonRiseSetWindow(t,t+82800,x,y,&civilRise,&civilSet) == 0);
    std::printf("%d\t%.17g\t%.17g\t%.17g\t%d\t%d\t%.17g\t%.17g\t%.17g\t%.17g\t%.17g\t%.17g\t%.17g\t%.17g\n",
                group,t,x,y,count,number,start,end,nextDay,nextRise,rise,set,civilRise,civilSet);
    return nextRise;
}

int main(int argc, char** argv) {
    if (argc==2 && !std::strcmp(argv[1],"replay")) {
        char line[1024];
        while (std::fgets(line,sizeof line,stdin)) {
            int g;
            double t,x,y;
            if (std::sscanf(line,"%d%lf%lf%lf",&g,&t,&x,&y)!=4) return 1;
            sample(g,t,x,y);
        }
        return !std::feof(stdin);
    }
    const auto nearRise=[](double t, double x, double y) {
        for (double u : {std::nextafter(t,t-1),t,std::nextafter(t,t+1),t-108000,t-86400,t-82800})
            sample(1,u,x,y);
    };
    const bool offset = argc==2 && !std::strcmp(argv[1],"offset");
    for(int i=0;i<5000;i++) {
        const double t=mdc::kMinSupportedTimeSeconds + 86400*(std::floor(365.25*i+(i*137)%355)+3.5);
        const double lon=((i*73)%360-180)*kDeg;
        for(int lat:{0,35,-35,55,-55,60,-60,64,-64,66,-66,68,-68,70,-70,78,-78,85,-85,90,-90}) {
            if(offset) {
                // Pick a different time inside the same day, off every scan grid.
                sample(3,t+(i*137)%3600+.125,lon,lat*kDeg);
                continue;
            }
            const double b=sample(0,t,lon,lat*kDeg);
            if(i%25==0 && std::isfinite(b)) nearRise(b,lon,lat*kDeg);
        }
    }
    if(offset) return 0;
    for(double t:{Eng(2000,11,2),26365661.867155574}) {
        const double b=sample(2,t,0,68*kDeg);
        nearRise(b,0,68*kDeg);
    }
}
