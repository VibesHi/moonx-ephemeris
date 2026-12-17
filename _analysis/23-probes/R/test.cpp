// Standalone offline checks. The values in rows are Horizons quantities
// 20 and 45, extracted from the cached modern tables listed in R-chain.md.
#include "refchain.h"
#include <sofa.h>
#include <sofam.h>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <stdexcept>
using namespace refchain;
int main(int argc, char** argv) {
    if (argc!=2) return 1;
    Chain de(argv[1]);
    struct Row { int id; double jd,au,ra,dec; };
    Row rows[] = {
        {301,2451540.5,0.00254331969251,169.175416099,8.520393498},
        {10,2451540.5,0.98340871852365,276.302280541,-23.312616501},
        {4,2451540.5,1.82531336905700,327.161271302,-14.422298358},
        {5,2451540.5,4.55209697015858,23.739654528,8.520313551},
        {5,2467620.5,6.17876709326748,285.782712608,-22.720758053}
    };
    for (auto r : rows) {
        auto p=de.apparent(r.id,r.jd);
        assert(std::abs(p.distKm-r.au*DAU/1000)<0.002);
        double lon,lat,psi,eps;
        iauEqec06(DJ00,r.jd-DJ00,r.ra*DD2R,r.dec*DD2R,&lon,&lat);
        iauNut06a(DJ00,r.jd-DJ00,&psi,&eps);
        assert(iauSeps(p.lon,p.lat,lon+psi,lat)<0.1*DMAS2R);
        assert(p.behindSun==(r.jd==2467620.5));
        if (p.behindSun)
            assert(std::abs(iauAnpm(p.lon-de.apparent(r.id,r.jd,Disk::KeepBending).lon))>DAS2R);
    }
    // Exercise the same shared-epoch call pattern as a phase solver.
    auto phase=[&](double jd) {
        auto at=de.at(jd);
        return iauAnpm(at.apparent(301).lon-at.apparent(10).lon);
    };
    double a=2451550,b=2451551;
    assert(phase(a)<0 && phase(b)>0);
    while ((b-a)*DAYSEC>0.0002) {
        double m=(a+b)/2;
        if (phase(m)<0) a=m; else b=m;
    }
    assert(std::abs(phase((a+b)/2))<0.1*DMAS2R);
    auto at=de.at(DJ00);
    assert(at.geometricMoon().lon>at.apparent(301).lon);
    try { de.apparent(3,DJ00); assert(false); } catch (const std::invalid_argument&) {}
    try { de.apparent(9,979984.51); assert(false); } catch (const std::out_of_range&) {}
    std::printf("Passed. Phase root bracket TT JD %.10f .. %.10f\n",a,b);
}
