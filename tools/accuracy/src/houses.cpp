// Placidus cusps from the routine behind mdcHouseCusps, with a printed table's frame supplied
// directly: fixed obliquity 23 deg 27 min 15 sec and the printed local sidereal time.
// Reads "sidereal seconds, latitude degrees" lines; prints cusps 10, 11, 12, 1, 2, 3 in degrees.
#include "astro/chart.h"
#include "mdc_astro.h"
#include <algorithm>
#include <array>
#include <stdexcept>
#include <string>
#include <utility>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace {
constexpr double pi=3.14159265358979323846, tau=2*pi;
struct Sweep {
    long arrays=0, fallback=0, rejected=0, checks=0, errors=0;
    void sample(double t,double lon,double lat,int system,double origin) {
        double c[12];
        int used;
        if(mdcHouseCusps(t,lon,lat,system,origin,c,&used)) throw std::runtime_error("cusp lookup");
        ++arrays;
        fallback+=used!=system;
        // Order (angle, original house number) independently. Validate
        // the labels around the sorted circle before assigning points.
        std::array<std::pair<double,int>,12> sorted{};
        for(int i=0;i<12;++i) sorted[i]={c[i],i+1};
        std::sort(sorted.begin(),sorted.end());
        for(int i=0;i<12;++i) {
            auto a=sorted[i],b=sorted[(i+1)%12];
            if(!(a.first>=0 && a.first<tau) || a.first==b.first || b.second!=a.second%12+1) {
                ++rejected;
                int out;
                if(mdcHouseOfLongitude(0,c,&out)!=5) throw std::runtime_error("ambiguous array accepted");
                return;
            }
        }
        const auto check=[&](double x) {
            int expected=sorted.back().second,got;
            for(auto p:sorted) if(p.first<=x) expected=p.second;
            ++checks;
            if(mdcHouseOfLongitude(x,c,&got) || got!=expected) ++errors;
        };
        for(int i=0;i<12;++i) {
            const double a=sorted[i].first,b=sorted[(i+1)%12].first;
            check(a);
            check(std::nextafter(a,-1.));
            check(std::nextafter(a,7.));
            const double mid=a+((b<a?b+tau:b)-a)/2;
            check(mid>=tau?mid-tau:mid);
        }
    }
};

int partition() {
    Sweep rows[2][3];
    for(int i=0;i<=50000;++i) {
        const double t=(i-40000)*3155760.;
        const double lon=std::remainder(i*137.5,360.)*(pi/180);
        const double lat=std::asin(2*((i*181)%50001)/50000.-1);
        for(int k:{0,1,2}) rows[0][k].sample(t,lon,lat,k,lon);
    }
    for(int i=0;i<=500;++i) {
        const double t=(i-400)*315576000.;
        double r,a,m,d,e,o,ob;
        if(mdcChartAngles(t,0,0,&r,&a,&m) || mdcNutation(t,&d,&e,&o,&ob)) return 2;
        for(int s:{-1,1}) for(double ab:{pi/2,80*pi/180,70*pi/180}) {
            const double lat=ab*s;
            const double h=std::asin(-std::cos(lat)*std::cos(ob)/(std::sin(lat)*std::sin(ob)));
            for(double angle:{h,pi-h}) for(double delta:{-.0001,-1e-14,0.,1e-14,.0001}) {
                const double lon=std::remainder(angle-r+delta,tau);
                for(int k:{0,1,2}) rows[1][k].sample(t,lon,lat,k,0);
            }
        }
    }
    for(int i:{0,1}) for(int k:{0,1,2}) {
        const auto& g=rows[i][k];
        std::cout << i << ' ' << k << ' ' << g.arrays << ' ' << g.fallback << ' ' << g.rejected
                  << ' ' << g.checks << ' ' << g.errors << '\n';
        if(g.errors) return 3;
    }
    return 0;
}
} // namespace

int main(int argc,char** argv)
{
    if(argc==2 && std::string(argv[1])=="partition") return partition();
    if(argc!=1) return 2;
    using namespace mdc::astro;
    constexpr double rad = 3.14159265358979323846 / 180;
    constexpr double eps = (23 + 27.0 / 60 + 15.0 / 3600) * rad;
    std::cout << std::setprecision(17);
    double seconds, latitude;
    while (std::cin >> seconds >> latitude)
    {
        std::array<double, 12> cusps{};
        if (HouseCusps(HouseSystem::Placidus, seconds * rad / 240, eps, latitude * rad, 0, cusps)
            != HouseSystem::Placidus)
            return 1;
        for (int h : {10, 11, 12, 1, 2, 3})
        {
            double degrees = cusps[h - 1] / rad;
            if (!std::isfinite(degrees) || degrees < 0 || degrees >= 360) return 2;
            std::cout << degrees << (h == 3 ? '\n' : ' ');
        }
    }
    return std::cin.eof() ? 0 : 3;
}
