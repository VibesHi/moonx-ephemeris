// Lunar apogee on the five-day DE441 grid and at the Horizons element epochs.
#include "common.h"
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
    return iauFaf03(t)+iauFaom03(t)-iauFal03(t)+.2766*t*sec+M_PI+nut(d,true);
}

void compare(const char* label, int kind, double d, double ref, double rate) {
    double a, r;
    ok(mdcMoonApogee(engine(d), kind, &a, &r));
    score(label, "lon", d, angle(a-ref)/sec);
    score(label, "rate", d, (r-rate)/sec);
}

int main(int, char** argv) {
    init(argv[1]);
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
