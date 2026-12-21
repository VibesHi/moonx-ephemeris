// Diagnostic outside the mean table. Build with the candidate and SOFA as in the release notes.
// Inputs: Primer p. 143 column 3, rows 23-37. The scans are identified in tools/ayanamsa/README.md.
// These entries follow the B2000 endpoint. They are never used by the library.
#include "tools/accuracy/src/offset_reference.h"
#include "src/astro/ayanamsa.h"
#include "src/mdc_astro.h"
#include "tests/test_helpers.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

struct Stats {
    int n = 0;
    double sum = 0, worst = 0;
    void put(double d) {
        ++n;
        sum += d*d;
        worst = std::max(worst, std::abs(d));
    }
    void show(const char* item) const {
        std::printf("%s: %d RMS %.9f max %.9f arcseconds\n", item,n,std::sqrt(sum/n),worst);
    }
};

int main() {
    // All are 5 degrees within Pisces. In 2001 read 15.01.0 as 15 minutes 1.0 seconds.
    constexpr int extra[15][2] = {{15,1},{14,11},{13,20},{12,26},{11,31},
        {10,35},{9,40},{8,44},{7,49},{6,56},{6,4},{5,15},{4,27},{3,41},{2,56}};
    Stats anchor,mean,trueOffset,yearMean[2],yearTrue[2];
    double lastMean=0,lastTrue=0;
    for (int year=1800;year<=2015;++year) {
        const double tt=origin_ref::besselian(year);
        assert(iauEpb(DJ00,tt)==year);
        const int group=year>2000;
        const double printed=group ? 25*3600-60*extra[year-2001][0]-extra[year-2001][1]
                                   : origin_ref::fagan(year)/DAS2R;
        const double from1950=24*3600+2*60+31.36+
            (origin_ref::precession(tt)-origin_ref::precession(origin_ref::besselian(1950)))/DAS2R;
        const double continuation=origin_ref::mean(tt,1)/DAS2R;
        assert(std::abs(mdc::astro::AnnualMeanArcsec(tt,1)-continuation)<1e-8);
        double psi,eps;
        iauNut06a(DJ00,tt,&psi,&eps);
        if (group) {
            mean.put(continuation-printed);
            trueOffset.put(continuation+psi/DAS2R-printed);
        } else {
            anchor.put(from1950-printed);
        }
        const double d=from1950-printed, e=d+psi/DAS2R;
        if (year!=1800 && year!=2001) {
            yearMean[group].put(d-lastMean);
            yearTrue[group].put(e-lastTrue);
        }
        lastMean=d;
        lastTrue=e;
    }
    anchor.show("B1950 anchor versus Table III");
    mean.show("B2001-2015 mean");
    trueOffset.show("B2001-2015 with nutation");
    for (int group : {0,1}) {
        yearMean[group].show("annual step, precession");
        yearTrue[group].show("annual step, precession and nutation");
    }
    double v;
    assert(mdcAyanamsa(Eng(1963,1,1),1,&v)==0);
    std::printf("1963-01-01 0 h UT offset %.9f minus p. 16 %.9f arcseconds\n",v/DAS2R,v/DAS2R-(24*3600+13*60+10.38));
}
