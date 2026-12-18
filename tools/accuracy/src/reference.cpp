#include "reference.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

namespace reference {
namespace {
// JPL header.441, groups 1041 and 1050. Block numbers here are zero-based.
constexpr int words = 1018;
constexpr double share = 1/(1+81.3005682214972154);  // Moon's share of the Earth-Moon mass
constexpr double au = DAU/1000, c = CMPS*DAYSEC/1000;  // km, km/day
struct Layout { int first, n, parts; };
constexpr Layout layout[] = {
    {3,14,4}, {171,10,2}, {231,13,2}, {309,11,1}, {342,8,1}, {366,7,1},
    {387,6,1}, {405,6,1}, {423,6,1}, {441,13,8}, {753,11,2}
};
Vec add(Vec a, double s, Vec b) {
    for (int i=0; i<3; ++i) a[i] += s*b[i];
    return a;
}
double dot(Vec a, Vec b) { return iauPdp(a.data(),b.data()); }
Vec unit(Vec v, double& r) {
    Vec u;
    iauPn(v.data(),&r,u.data());
    return u;
}
}

Chain::Chain(const char* slice) {
    int fd = open(slice,O_RDONLY);
    if (fd < 0) throw std::runtime_error("cannot open DE441");
    struct stat s{};
    if (fstat(fd,&s) || s.st_size <= 0 || s.st_size % (words*sizeof(double))) {
        close(fd);
        throw std::runtime_error("incomplete DE441 file");
    }
    void* map = mmap(nullptr,s.st_size,PROT_READ,MAP_PRIVATE,fd,0);
    close(fd);
    if (map == MAP_FAILED) throw std::runtime_error("cannot map DE441");
    data_ = static_cast<const double*>(map);
    count_ = s.st_size / (words*sizeof(double));
    for (std::size_t i=0; i<count_; ++i) {
        const double* r = data_ + i*words;
        if (r[0] != data_[0]+32*i || r[1]-r[0] != 32) {
            munmap(map,s.st_size);
            throw std::runtime_error("expected contiguous DE441 records without headers");
        }
    }
}
Chain::~Chain() { munmap(const_cast<double*>(data_),count_*words*sizeof(double)); }

// Keep light time and TDB-TT separate from the large JD even at record joins.
Vec Chain::state(int block, double jd, double offset, Vec* velocity) const {
    double i = std::floor(((jd-data_[0])+offset)/32);
    if (!(i>=-1 && i<=count_)) throw std::out_of_range("DE441 date");
    const double* r = data_ + words*std::size_t(std::clamp(i,0.,double(count_-1)));
    double t = (jd-r[0])+offset;
    if (t<0 && r>data_) { r -= words; t += 32; }
    if (t>32 && r<data_+(count_-1)*words) { r += words; t -= 32; }
    if (t<0 || t>32) throw std::out_of_range("DE441 date");
    auto [first,n,parts] = layout[block];
    const double dt = 32./parts;
    int part = std::min(int(t/dt),parts-1);
    const double* a = r + first-1 + part*3*n;
    double x = 2*(t-part*dt)/dt-1;
    Vec v{};
    for (int axis=0; axis<3; ++axis,a+=n) {
        // Clenshaw recurrence and its derivative with respect to x.
        double b=0, b2=0, d=0, d2=0;
        for (int k=n-1; k>0; --k) {
            if (velocity) {
                double next = 2*(b+x*d)-d2;
                d2=d; d=next;
            }
            double next = a[k]+2*x*b-b2;
            b2=b; b=next;
        }
        v[axis] = a[0]+x*b-b2;
        if (velocity) (*velocity)[axis] = (b+x*d-d2)*2/dt;
    }
    return v;
}

Epoch Chain::at(double jdTT) const { return Epoch(*this,jdTT); }
Place Chain::apparent(int body, double jdTT, Disk disk) const {
    return at(jdTT).apparent(body,disk);
}

Epoch::Epoch(const Chain& de, double jdTT) : de_(de), jd_(jdTT) {
    if (!std::isfinite(jd_)) throw std::out_of_range("invalid TT");
    offset_ = iauDtdb(jd_,0,0,0,0,0)/DAYSEC;  // geocentre
    Vec vm, vb;
    moon_ = de.state(9,jd_,offset_,&vm);
    earth_ = add(de.state(2,jd_,offset_,&vb),-share,moon_);
    vel_ = add(vb,-share,vm);
    for (double& v : vel_) v /= c;
    sun_ = de.state(10,jd_,offset_);
    double depsilon, mean, bias[3][3], prec[3][3], bp[3][3], nut[3][3];
    iauPn06a(DJ00,jd_-DJ00,&dpsi_,&depsilon,&mean,bias,prec,bp,nut,matrix_);
    eps_ = mean+depsilon;
}

Place Epoch::rotate(Vec ast, Vec app, double km, bool behind) const {
    double eq[3], ec[3], ra, dec, lon, lat;
    for (int i=0; i<3; ++i) {
        const double* r = matrix_[i];
        eq[i] = r[0]*app[0]+r[1]*app[1]+r[2]*app[2];
    }
    iauC2s(eq,&ra,&dec);
    double rot[3][3];
    iauIr(rot);
    iauRx(eps_,rot);
    iauRxp(rot,eq,ec);
    iauC2s(ec,&lon,&lat);
    return {iauAnp(lon),lat,km,iauAnp(ra),dec,ast,app,behind};
}

Place Epoch::geometricMoon() const {
    double km;
    Vec p = unit(moon_,km);
    return rotate(p,p,km,false);
}

Place Epoch::apparent(int body, Disk disk) const {
    if (body!=301 && body!=10 && !(body>=1 && body<=9 && body!=3))
        throw std::invalid_argument("unsupported NAIF body");
    double delay = 0;
    for (int i=0; i<12; ++i) {
        double t = offset_-delay;
        Vec target = body==301 ? add(de_.state(2,jd_,t),1-share,de_.state(9,jd_,t))
                              : de_.state(body==10 ? 10 : body-1,jd_,t);
        double km;
        Vec p = unit(add(target,-1,earth_),km);
        if (std::abs(km/c-delay) < 1e-14) return observe(p,km,disk,body==10);
        delay = km/c;
    }
    throw std::runtime_error("light time did not converge");
}

Place Epoch::observe(Vec p, double km, Disk disk, bool sun) const {
    Vec se = add(earth_,-1,sun_), natural = p, app, v = vel_;
    double em = iauPm(se.data());
    bool behind = false;
    if (!sun) {
        // Sun at closest approach along the finite incoming path (iauLd note 3).
        double along = std::clamp(-dot(se,p),0.,km);
        se = add(earth_,-1,de_.state(10,jd_,offset_-along/c));
        along = std::clamp(-dot(se,p),0.,km);
        Vec impact = add(se,along,p);
        behind = iauPm(impact.data()) < 695700 && along < km;
        if (!behind || disk==Disk::KeepBending) {
            double r, s;
            Vec e = unit(se,r), q = unit(add(se,km,p),s);
            iauLd(1,p.data(),q.data(),e.data(),r/au,6e-6,natural.data());
        }
    }
    iauAb(natural.data(),v.data(),em/au,std::sqrt(1-dot(v,v)),app.data());
    return rotate(p,app,km,behind);
}
}  // namespace reference
