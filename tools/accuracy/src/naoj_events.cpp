// The library's events for the NAOJ annual tables, enumerated independently of NAOJ from public
// position calls: Sun-planet longitude conjunctions (inferior or superior for Mercury and
// Venus), quadratures and oppositions on a daily bracket, Pluto conjunctions and oppositions
// (2009-2027, the standard edition's years), and the four lunar phases.
// Usage: naoj_events < rows "<year> <UT seconds at 1 January> <UT seconds at the next 1 January>"
//   (seconds from 2000-01-01 12:00); output rows "<year> <body> <kind> <UT seconds> <Delta T>",
//   body 0 Moon, 1-8 planets (3 unused), 9 Pluto; kind 0-3 conjunction, east quadrature,
//   opposition, west quadrature, 4/5 inferior/superior conjunction, 10-13 phases.
//   naoj_events check < rows "<body> <kind> <TT seconds>": separation in arcseconds and relative
//   rate in degrees per day at the printed instant, the refined offset in seconds and latitude.
// Only the time conversion uses internal code, as src/planets/mdc_planets.cpp does.
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>

constexpr double day = 86400, pi = 3.14159265358979323846;
constexpr double epoch = mdc::kEngineEpochToUtSeconds;

struct Position {
    double angle, planetKm, sunKm, latitude;
};

Position position(double t, int body) {
    double lon, lat, sun, p, s;
    if (mdcPlanetEcliptic(t, body, &lon, &lat, &p) || mdcSunEcliptic(t, &sun, &s)) {
        std::fprintf(stderr, "Position unavailable at t=%.6f for %d\n", t, body);
        std::abort();
    }
    return {lon - sun, p, s, lat};
}

void emit(int year, int body, int kind, double t) {
    const double ut = t - epoch;
    const double dt = mdc::DeltaTSeconds(ut / day);
    std::printf("%d %d %d %.9f %.9f\n", year, body, kind, ut, dt);
}

void planets(int year, int body, double start, double end) {
    double a = start, left = position(a, body).angle;
    while (a < end) {
        const double b = std::min(a + day, end);
        const double right = position(b, body).angle;
        assert(std::abs(std::remainder(right - left, 2*pi)) < pi/4);
        for (int k = 0; k < (body < 4 ? 1 : 4); ++k) {
            if (body == 9 && k % 2) continue;  // Standard edition: conjunction and opposition only.
            const double target = k * pi/2;
            auto error = [target](double angle) { return std::remainder(angle - target, 2*pi); };
            const double e = error(left), f = error(right);
            if ((e < 0) == (f < 0) || std::abs(e-f) > pi) continue;
            double lo = a, hi = b;
            while (hi-lo > 0.0001) {
                double m = (lo + hi)/2;
                if ((error(position(m,body).angle) < 0) == (e < 0)) lo = m;
                else hi = m;
            }
            const double t = (lo + hi)/2;
            const auto root = position(t,body);
            assert(std::abs(error(root.angle)) < 1e-8);
            int kind = k;
            if (body < 4) {
                const bool inferior = root.planetKm < root.sunKm;
                assert(inferior == (f < e));
                kind = inferior ? 4 : 5;
            }
            emit(year, body, kind, t);
        }
        a = b;
        left = right;
    }
}

// A second check starting from the printed TT instead of from the daily grid.
// Measure separation (arcsec from target), relative rate (deg/day) and the
// independently refined offset (seconds). Convert TT to engine time here only.
int check() {
    int body, kind;
    double stamp;
    while (std::scanf("%d %d %lf", &body, &kind, &stamp) == 3) {
        double ut = stamp;
        for (int i = 0; i < 4; ++i) ut = stamp - mdc::DeltaTSeconds(ut/day);
        const double start = ut + epoch;
        auto degrees = [=](double t) {
            double target = kind >= 4 ? 0 : kind * pi/2;
            return std::remainder(position(t, body).angle - target, 2*pi)*180/pi;
        };
        auto speed = [&](double t) { return (degrees(t+60) - degrees(t-60))/120; };
        double t = start;
        for (int i = 0; i < 4; ++i) t -= degrees(t)/speed(t);
        const double offset = (t-epoch-stamp) + mdc::DeltaTSeconds((t-epoch)/day);
        std::printf("%.7f %.7f %.7f %.7f\n", 3600*degrees(start), day*speed(start),
                    offset, position(start,body).latitude*180/pi);
    }
    return std::ferror(stdin) || std::ferror(stdout);
}

int main(int argc, char**) {
    if (argc > 1) return check();
    int year;
    double start, end;
    while (std::scanf("%d %lf %lf", &year, &start, &end) == 3) {
        start += epoch - 2*day;
        end += epoch + 2*day;
        for (int body : {1,2,4,5,6,7,8}) planets(year, body, start, end);
        if (2009 <= year && year <= 2027) planets(year, 9, start, end);
        MdcPhaseEvent phases[64];
        int n = 0;
        if (mdcPhasesInRange(start, end, phases, 64, &n) || n >= 64) return 1;
        for (int i = 0; i < n; ++i) {
            assert(std::isfinite(phases[i].when));
            if (i) assert(phases[i].kind == (phases[i-1].kind+1)%4);
            emit(year, 0, 10 + phases[i].kind, phases[i].when);
        }
    }
    return std::ferror(stdin) || std::ferror(stdout);
}
