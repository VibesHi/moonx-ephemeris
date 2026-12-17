// Compare with Horizons OBSERVER, 1,20,45. Q45 -> mean ecliptic + dpsi
// uses a different SOFA path from refchain's true-equator rotation.
#include "refchain.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <sofa.h>
#include <sofam.h>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace refchain;
static double sep(Vec a, Vec b) { return iauSepp(a.data(),b.data())/DMAS2R; }
static double diff(double a, double b) { return iauAnpm(a-b)/DMAS2R; }

void compare(const Chain& de, int id, double jd, double a, double d, double au,
             double ra, double dec) {
    auto epoch = de.at(jd);
    Vec ast, app;
    iauS2c(a*DD2R,d*DD2R,ast.data());
    iauS2c(ra*DD2R,dec*DD2R,app.data());
    double km=au*DAU/1000., l,b,psi,eps;
    iauEqec06(DJ00,jd-DJ00,ra*DD2R,dec*DD2R,&l,&b);
    iauNut06a(DJ00,jd-DJ00,&psi,&eps);
    l=iauAnp(l+psi);
    auto h = id==2002060 ? epoch.observe(ast,km,Disk::Horizons) : epoch.apparent(id);
    auto full = h.behindSun ? epoch.observe(h.astrometric,h.distKm,Disk::KeepBending) : h;
    auto straight = epoch.observe(h.astrometric,h.distKm,Disk::Horizons,true);
    auto sun = epoch.apparent(10);
    // jd, Q1 separation, Q45 separation, dlon, dlat, dr(m), keep-bend sep,
    // straight-ray sep, astrometric solar elongation (degrees), occulted
    std::printf("%.9f %.10g %.10g %.10g %.10g %.10g %.10g %.10g %.10g %d",
        jd, sep(h.astrometric,ast), sep(h.apparent,app), diff(h.lon,l), diff(h.lat,b),
        (h.distKm-km)*1000,sep(full.apparent,app),sep(straight.apparent,app),
        sep(h.astrometric,sun.astrometric)/3600000, int(h.behindSun));
    if (id==2002060) {
        double tt=jd-DJ00, ut=tt;
        for (int i=0;i<4;++i) ut-=mdc::TerrestrialTimeDays(ut)-tt;
        double t=ut*DAYSEC+mdc::kEngineEpochToUtSeconds;
        double lon,lat,r;
        if (std::abs(mdc::TerrestrialTimeDays((t-mdc::kEngineEpochToUtSeconds)/DAYSEC)-tt)>1e-9 ||
            mdcPlanetEcliptic(t,id,&lon,&lat,&r)) throw std::runtime_error("Chiron TT or call");
        double psiB;
        iauNut00b(DJ00,jd-DJ00,&psiB,&eps);
        std::printf(" %.10g %.10g %.10g %.10g %.10g %.10g",diff(lon,l),diff(lat,b),r-km,
                    diff(lon,full.lon),diff(lat,full.lat),diff(lon,full.lon+psiB-psi));
    }
    std::puts("");
}

int main(int argc, char** argv) {
    if (argc!=4) return 1;
    Chain de(argv[1]);
    int id=std::stoi(argv[2]);
    std::ifstream in(argv[3]);
    std::string line;
    bool data=false;
    while (std::getline(in,line)) {
        if (line.find("$$EOE")==0 && data) return 0;
        if (data) {
            double jd,a,d,r,v,ra,dec;
            for (auto& ch : line) if (ch==',') ch=' ';
            std::istringstream row(line);
            if (!(row>>jd>>a>>d>>r>>v>>ra>>dec)) throw std::runtime_error("missing Horizons value");
            compare(de,id,jd,a,d,r,ra,dec);
        }
        if (line.find("$$SOE")==0) data=true;
    }
    throw std::runtime_error("missing Horizons table");
}
