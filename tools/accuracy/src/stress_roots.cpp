// Shared library for lunar_day_stress.py: the full library plus independent new-moon and moonrise
// roots for one block of local days. The Moon's range here is the retarded light-time range
// (the published stress figures used this convention; local_events uses the geometric range).
#include "local_grid.h"

// Write "W 2 n <s>" new moons, then for each latitude "site <deg>" and its "S 0 r|s <s>" moonrises
// and moonsets, seconds from epoch (library time), over the block and 34 days on either side.
extern "C" void lists(const char* slice,const char* file,double epoch,int days,
                      double lon,int count,const double* lat) {
    reference::Chain de(slice);
    FILE* out=fopen(file,"w");
    assert(out);
    double lo=-34*D,hi=(days+34)*D,step=7200.;
    Grid g(epoch,10800.,de,false);
    g.fill(lo-D,hi+D);
    scan(out,'W',2,lo,hi,D,[&](double t){return g.get(t)[0];});
    for (int j=0;j<count;++j) {
        Site site(g,lon,lat[j]);
        fprintf(out,"site %.9f\n",lat[j]);
        scan(out,'S',0,lo,hi,step,[&](double t){return site.height(t,0);});
    }
    fclose(out);
}
