// Independent moving mean origins for DE441 sign searches. Use the
// printed rows with the documented misprint resolved, and SOFA for
// calendar conversion and general precession. d is in TT days from J2000.
#pragma once
#include "tests/goldens/annual_ayanamsa.h"
#include <cassert>
#include <stdexcept>
#include <sofa.h>
#include <sofam.h>

namespace origin_ref {
inline double precession(double d) {
    double p[16];
    iauP06e(DJ00,d,p,p+1,p+2,p+3,p+4,p+5,p+6,p+7,p+8,p+9,p+10,p+11,p+12,p+13,p+14,p+15);
    return p[12];
}
inline double january(int year) {
    double a,b;
    const int status=iauCal2jd(year,1,1,&a,&b);
    assert(status==0);
    return (a-DJ00)+b;
}
inline double annual(int year,int model) {
    for(const auto& row:annual_ayanamsa::rows) {
        if(row.model==model && row.year==year) {
            const int minutes=(model==3 && year==1932)?27:row.minutes;
            return 3600*row.degrees+60*minutes+row.seconds;
        }
    }
    throw std::runtime_error("missing annual ayanamsa");
}
inline double besselian(double year) {
    double a,b;
    iauEpb2jd(year,&a,&b);
    return (a-DJ00)+b;
}
inline double fagan(int y) {
    const auto& row=annual_ayanamsa::fagan[y-1800];
    assert(row.year==y);
    return (108000.-(3600*row.degrees+60*row.minutes+row.tenthsOfSecond/10.))*DAS2R;
}
inline double mean(double d,int model) {
    if(model==0) return 85885.53*DAS2R+precession(d);
    if(model==1) {
        const double epoch=iauEpb(DJ00,d);
        if(epoch<1800 || epoch>=2000) {
            const int edge=epoch<1800?1800:2000;
            return fagan(edge)+precession(d)-precession(besselian(edge));
        }
        const int y=int(epoch);
        const double a=besselian(y),b=besselian(y+1);
        return ((b-d)*fagan(y)+(d-a)*fagan(y+1))/(b-a);
    }
    assert(model==2 || model==3);
    const int first=model==2?1840:1880,last=model==2?2001:2000;
    if(model==2 && d<january(first))
        return annual(first,model)*DAS2R+precession(d)-precession(january(first));
    int y,m,dayOfMonth;
    double f;
    const int status=iauJd2cal(DJ00,d,&y,&m,&dayOfMonth,&f);
    assert(status==0);
    const double start=january(y);
    const double part=(d-start)/(january(y+1)-start);
    if(y<first || y>=last) {
        const int edge=y<first?first:last;
        const double motion=model==2?50.2388475:151./3;
        return (annual(edge,model)+motion*((y-edge)+part))*DAS2R;
    }
    return ((1-part)*annual(y,model)+part*annual(y+1,model))*DAS2R;
}
} // namespace origin_ref
