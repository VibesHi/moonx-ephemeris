// Era-binned statistics for the sky and new-moon sweeps. Eras: 0 before -1000, 1 before 0,
// 2 before 1000, 3 before 1700, 4 before 1900, 5 before 2101, 6 the rest (1 January, Gregorian).
// Rows: era, key, N, sum, sum of squares, signed worst, its TT JD, site, auxiliary value.
#pragma once
#include "mdc.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using std::string;

inline void require(bool valid, const char* message) {
    if (!valid) throw std::runtime_error(message);
}
inline void ok(int status) { require(status==0,"API error"); }
inline double toTT(double t) { return DJ00+mdc::TerrestrialTimeDays((t-64)/DAYSEC); }
inline double engine(double jd) {
    double sec=(jd-DJ00)*DAYSEC, u=sec;
    for(int i=0;i<5;i++) u=sec-mdc::DeltaTSeconds(u/DAYSEC);
    require(std::abs(toTT(u+64)-jd)*DAYSEC<.001,"unreachable TT");
    return u+64;
}
inline double jdJan(int year) {
    double a,b;
    ok(iauCal2jd(year,1,1,&a,&b));
    return a+b;
}
struct Statistic {
    long n=0;
    double sum=0,square=0,peak=0,jd=0,aux=0;
    string site;
    void add(double date, double x, const string& which, double extra) {
        require(std::isfinite(x),"nonfinite difference");
        if (!n || std::abs(x)>std::abs(peak)) { peak=x; jd=date; site=which; aux=extra; }
        ++n; sum+=x; square+=x*x;
    }
};
struct Book {
    std::map<string,Statistic> bins[7];
    double ends[6]={jdJan(-1000),jdJan(0),jdJan(1000),jdJan(1700),jdJan(1900),jdJan(2101)};
    int era;
    double date;
    string site;
    void at(double jd) {
        date=jd;
        era=std::upper_bound(ends,ends+6,jd)-ends;
        site="-";
    }
    void put(const string& key,double x,double extra=0) {
        bins[era][key].add(date,x,site,extra);
    }
    void save() {
        for(int i=0;i<7;i++)
            for(auto& row:bins[i]) {
                auto& s=row.second;
                std::printf("%d %s %ld %.17g %.17g %.17g %.12f %s %.12g\n",i,row.first.c_str(),
                    s.n,s.sum,s.square,s.peak,s.jd,s.site.c_str(),s.aux);
            }
    }
};
