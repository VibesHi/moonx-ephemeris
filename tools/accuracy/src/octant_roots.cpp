// Every apparent 45-degree Moon-Sun elongation crossing (octant boundary) in DE441 + SOFA, in order:
// TT JD and boundary index 0..7. Starts a lunation before and ends a boundary after the supported
// interval for window checks.
// Usage: octant_roots <DE441 slice>
#include "reference.h"
#include <sofa.h>
#include <sofam.h>
#include <cmath>
#include <cstdio>
#include <stdexcept>

int main(int argc, char **argv) {
    reference::Chain de(argv[1]);
    auto angle = [&](double date) {
        auto epoch=de.at(date);
        return iauAnp(epoch.apparent(301).lon - epoch.apparent(10).lon);
    };
    double x=990500;
    int k=(int)std::floor(angle(x)/(DPI/4));
    double worst=0;
    while (x < 2816800) {
        k=(k+1)%8;
        double a=x, b=x+5, goal=k*(DPI/4);
        auto f=[&](double jd) { return iauAnpm(angle(jd)-goal); };
        double u=f(a), v=f(b);
        if (!(u<0 && v>0)) throw std::runtime_error("bad bracket");
        // Secant steps stay near the crossing. Verify convergence within original bracket.
        for(int i=0; ; ++i) {
            double c=b-v*(b-a)/(v-u);
            if (!(c>x && c<x+5 && i<10)) throw std::runtime_error("secant");
            double w=f(c);
            if (std::abs(w)<1e-10) {
                worst=std::fmax(worst,std::abs(w));
                std::printf("%.12f %d\n",c,k);
                x=c;
                break;
            }
            a=b; u=v; b=c; v=w;
        }
    }
    std::fprintf(stderr,"max absolute angle residual %.9g rad\n",worst);
}
