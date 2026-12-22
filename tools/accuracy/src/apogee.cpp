// Lunar apogee on the five-day DE441 grid and at the Horizons element epochs.
#include "common.h"
#include "astro/lunar_node.h"
#include "tests/goldens/apogee.h"

double element(double d) {
    // SOFA rotates the geometric DE441 pole and eccentricity vector to the ecliptic of date.
    Vec v, h, e;
    Vec r = state(9, tdb(d), &v);
    v = scale(v, 1/day);
    iauPxp(r.data(), v.data(), h.data());
    iauPxp(v.data(), h.data(), e.data());
    e = add(scale(e, 1/4.0350323562548013e5), -1/norm(r), r);
    auto axes = ecl(d);
    h = mul(axes, h);
    e = mul(axes, e);
    Vec n{-h[1], h[0], 0}, tangent;
    iauPxp(h.data(), n.data(), tangent.data());
    double w = atan2(iauPdp(e.data(), tangent.data())/norm(h), iauPdp(e.data(), n.data()));
    return atan2(n[1], n[0]) + w + M_PI + nut(d,true);
}

double meanApogee(double d) {
    double t = d / 36525;
    return iauFaf03(t)+iauFaom03(t)-iauFal03(t)+M_PI+nut(d,true);
}

void compare(const char* label, int kind, double d, double ref, double rate) {
    double a, r;
    ok(mdcMoonApogee(engine(d), kind, &a, &r));
    score(label, "lon", d, angle(a-ref)/sec);
    score(label, "rate", d, (r-rate)/sec);
}

// Rotate the mean apogee in a circular basis built from the ascending node
// and its in-plane perpendicular. The angles are SOFA's IERS arguments. The
// inclination is from Simon et al. (1994), p. 670, section 3.4(b.3).
Vec skyDirection(double d, int kind) {
    if (kind) {
        Vec v,h,e;
        Vec r=state(9,tdb(d),&v);
        v=scale(v,1/day);
        iauPxp(r.data(),v.data(),h.data());
        iauPxp(v.data(),h.data(),e.data());
        // Negative eccentricity vector from simultaneous DE441 states.
        Vec q=add(unit(r),-1/4.0350323562548013e5,e);
        auto axes=ecl(d);
        return mul(axes,q);
    }
    const double t=d/36525;
    const double node=iauFaom03(t);
    const double inclination=5.15668983*deg-.00008*sec*t;
    Vec n=xyz(node,0), pole=xyz(node-M_PI/2,M_PI/2-inclination), tangent;
    iauPxp(pole.data(),n.data(),tangent.data());
    const double arg=iauFaf03(t)-iauFal03(t)+M_PI;
    return add(scale(n,cos(arg)),sin(arg),tangent);
}

double projected(double d,int kind) {
    return lon(skyDirection(d,kind))+nut(d,true);
}

struct Result { double lon, lat, rate; };
Result compareDirection(const string& label, int kind, double d, Result ref) {
    Result got;
    ok(mdcMoonApogeeEcliptic(engine(d),kind,&got.lon,&got.lat,&got.rate));
    assert(got.lon>=0 && got.lon<2*M_PI && abs(got.lat)<=M_PI/2 && isfinite(got.rate));
    score(label,"lon",d,angle(got.lon-ref.lon)/sec);
    score(label,"lat",d,(got.lat-ref.lat)/sec);
    score(label,"sep",d,iauSeps(got.lon,got.lat,ref.lon,ref.lat)/sec);
    score(label,"rate",d,(got.rate-ref.rate)/sec);
    score(label,"sign",d,(got.rate<0)!=(ref.rate<0));
    return got;
}

void skyGrid(int kind) {
    constexpr double h=.01, small=.001;
    const string label=kind?"oscSky":"meanSky";
    double last=0,prev=0;
    for(double d=ceil(lo);d<hi;d+=5) {
        Vec v=skyDirection(d,kind);
        const double rate=angle(projected(d+h,kind)-projected(d-h,kind))/(2*h);
        const Result ref{lon(v)+nut(d,true),lat(v),rate};
        const auto got=compareDirection(label,kind,d,ref);
        if(d>ceil(lo)) {
            score(label,"turns",d,last*got.rate<0);
            score(label,"referenceTurns",d,prev*rate<0);
        }
        last=got.rate;
        prev=rate;
        double elem,elemRate;
        ok(mdcMoonApogee(engine(d),kind,&elem,&elemRate));
        score(label,"element",d,angle(got.lon-elem)/sec);
        score(label,"elementRate",d,(got.rate-elemRate)/sec);
        if(abs(rate)<60*sec) {
            score(label,"near",d,(got.rate<0)!=(rate<0));
            score(label,"nearError",d,(got.rate-rate)/sec);
        }
        // Keep the new rate on the production axes and measure how much
        // a tenfold reduction of the centred difference changes it.
        double l,r,unused;
        mdc::astro::ApogeeDirection(d-small,kind,l,unused);
        mdc::astro::ApogeeDirection(d+small,kind,r,unused);
        const double fine=angle(r-l)/(2*small);
        score(label,"step",d,(got.rate-fine)/sec);
        score(label,"stepSign",d,(got.rate<0)!=(fine<0));
    }
}

int main(int, char** argv) {
    init(argv[1]);
    static_assert(std::size(apogee::directions)==std::size(apogee::rows));
    for(size_t i=0;i<std::size(apogee::rows);i++) {
        const auto& p=apogee::directions[i];
        const double d=apogee::rows[i].jd-J;
        compareDirection("meanSkySample",0,d,{p.meanLon,p.meanLat,p.meanRate});
        compareDirection("oscSkySample",1,d,{p.oscLon,p.oscLat,p.oscRate});
    }
    skyGrid(0);
    skyGrid(1);
    for (const auto& row : apogee::rows) {
        compare("meanSample", 0, row.jd-J, row.mean, row.meanRate);
        compare("elements", 1, row.jd-J, row.osculating, row.osculatingRate);
    }
    for (double d=ceil(lo); d<hi; d+=5) {
        constexpr double h=.01;
        compare("mean", 0, d, meanApogee(d), angle(meanApogee(d+h)-meanApogee(d-h))/(2*h));
        compare("osc", 1, d, element(d), angle(element(d+h)-element(d-h))/(2*h));
    }
    report();
}
