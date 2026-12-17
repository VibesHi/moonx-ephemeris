// Compile only with the instrumented copy created by outliers.py.
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include "sun/solar_series.h"
#include "sofa.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

namespace probe {
using mdc::Vector3;
constexpr double pi = 3.14159265358979323846, deg = pi/180, arcsec = 3600/deg;
enum Mode { Stock, Off, Floor, Star };
Mode mode;
double qdot, bendArcsec, floorLimit;

Vector3 bend(Vector3 stock, Vector3 p, Vector3 q, Vector3 e, double em, double den) {
    if (mode == Off) return p;
    double P[]{p.x,p.y,p.z}, Q[]{q.x,q.y,q.z}, E[]{e.x,e.y,e.z}, out[3];
    const double limit = 1e-6/std::max(1.0, em*em);
    if (mode == Floor) {
        // Keep the planet's finite-distance direction. Change only the denominator floor.
        iauLd(1, P, Q, E, em, limit, out);
    } else if (mode == Star) {
        // Additional diagnostic: the actual distant-source function also replaces q by p.
        iauLdsun(P, E, em, out);
    } else {
        iauLd(1, P, Q, E, em, 6e-6, out);
        double lib[]{stock.x,stock.y,stock.z};
        for (int i=0; i<3; ++i) assert(std::abs(lib[i]-out[i]) < 2e-15);
        qdot = den;
        floorLimit = limit;
        bendArcsec = arcsec*iauSepp(P, lib);
        return stock;
    }
    return {out[0], out[1], out[2]};
}
} // namespace probe

#include "apparent-copy.cpp"

namespace probe {
struct Place {
    double lon, lat, sun, distance, sunDistance;
};
struct Event {
    int body, kind;
    double stamp;  // centre of NAOJ minute, in seconds since J2000 TT

    double engine(double offset) const {
        double ut = stamp + offset;
        for (int i=0; i<4; ++i) ut = stamp + (offset - mdc::DeltaTSeconds(ut/86400));
        return ut + mdc::kEngineEpochToUtSeconds;
    }
    Place at(double offset, Mode model) const {
        mode = model;
        const double t = engine(offset);
        Place a{};
        assert(!mdcPlanetEcliptic(t, body, &a.lon, &a.lat, &a.distance));
        assert(!mdcSunEcliptic(t, &a.sun, &a.sunDistance));
        return a;
    }
    double error(double offset, Mode model = Stock) const {
        const Place a = at(offset, model);
        const double angle = kind < 4 ? kind*pi/2 : 0;
        return std::remainder(a.lon-a.sun-angle, 2*pi)*arcsec;
    }
    double solve(Mode model) const {
        double lo = -3600, hi = 3600;
        const double left = error(lo,model), right = error(hi,model);
        assert(left*right < 0 && std::abs(left-right) < 3600);
        while (hi-lo > 0.00001) {
            double mid = (lo+hi)/2;
            if ((error(mid,model)<0) == (left<0)) lo=mid; else hi=mid;
        }
        const double x = (lo+hi)/2;
        assert(std::abs(error(x,model)) < 0.0001);
        return x;
    }
    void geometry(double offset) const {
        const double t = engine(offset);
        // Same engine-to-UT operation as SunPos, including its trip through centuries.
        const double c = mdc::kJulianCenturySeconds;
        const double ut = (t/c*c - mdc::kEngineEpochToUtSeconds)/86400;
        const auto sun = mdc::ApparentSunEcliptic(ut);
        const Place a = at(offset,Stock);
        const double bend = bendArcsec, den = qdot, limit = floorLimit;
        const Place off = at(offset,Off);
        double radius;
        assert(!mdcSunSemidiameter(t, &radius));
        assert(std::abs(std::remainder(a.sun-sun.lonDeg*deg, 2*pi)) < 1e-9);
        const double sep = iauSeps(a.lon, a.lat, a.sun, sun.latDeg*deg);
        const double delta = iauSeps(a.lon, a.lat, off.lon, off.lat);
        const double dl = std::remainder(a.lon-off.lon,2*pi);
        std::printf(" %.9f %.9f %.9f %.9f %.9f %.9f %.12g %.12g %d",
            arcsec*sep, arcsec*radius, bend, arcsec*delta, arcsec*dl,
            arcsec*(a.lat-off.lat), den, limit, int(a.distance > a.sunDistance));
    }
    void measure() const {
        const double base = solve(Stock), off = solve(Off), floor = solve(Floor), star = solve(Star);
        const double rate = (error(60)-error(-60))*24/120; // arcsec/s -> deg/day
        std::printf("%.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f",
            base, off, floor, star, rate, error(0), error(-30), error(30));
        geometry(base);
        geometry(0);
        std::puts("");
    }
};
} // namespace probe

int main() {
    probe::Event event{};
    while (std::scanf("%d %d %lf", &event.body, &event.kind, &event.stamp) == 3)
        event.measure();
    return std::ferror(stdin) || std::ferror(stdout);
}
