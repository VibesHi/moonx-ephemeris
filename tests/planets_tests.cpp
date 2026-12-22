// PLANETS module (mdc_planets.h) against JPL and NAOJ:
//   - the packed series against raw DE441 positions (goldens/de441_planets.h, tools/planets/gen_planets.py);
//   - apparent places (1962-2026) and astrometric places (JD 990600.5 .. 2816237.5 TT, every 29th
//     row of each body's table) against JPL Horizons
//     (goldens/horizons_planets.h, tests/gen_horizons_planets.py);
//   - stations and retrograde cycles against the same solvers run on exact DE441
//     (goldens/de441_stations.h, tools/planets/gen_stations.cpp with tools/planets/ephemeris_raw.cpp);
//   - right-ascension stations against NAOJ's almanac;
//   - the API contract.
// Bands are the measured values rounded up; they may only tighten.
#include "testing.h"
#include "test_helpers.h"
#include "goldens/de441_ingress.h"
#include "goldens/de441_planets.h"
#include "goldens/de441_stations.h"
#include "goldens/horizons_chiron.h"
#include "goldens/horizons_aspects.h"
#include "goldens/horizons_asteroids.h"
#include "goldens/horizons_ingress.h"
#include "goldens/horizons_planets.h"
#include "goldens/horizons_stations.h"
#include "../src/math/deltat.h"
#include "../src/math/frames.h"
#include "../src/math/nutation.h"
#include "../src/math/utils.h"
#include "../src/mdc_planets.h"
#include "../src/mdc_astro.h"
#include "../src/planets/apparent.h"
#include "../src/planets/ephemeris.h"
#include "../src/planets/planet_data.h"
#include "../src/planets/stations.h"

#include <array>
#include <cmath>
#include <limits>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;
constexpr double kAuKm = 149597870.7;
// The generator's budget (tools/planets/gen_planets.py): 0.5" at each body's minimum geocentric distance,
// tightened for the slow bodies whose stations need it.
constexpr std::array<double, 9> kDminAu = {0.55, 0.26, 0.26, 0.37, 3.9, 7.9, 17.2, 28.7, 28.5};
constexpr std::array<double, 9> kTimingScale = {1.0, 1.0, 1.0, 1.0, 0.25, 0.2, 0.1, 0.1, 0.1};
constexpr std::array<int, 9> kNaif = {1, 2, 0, 4, 5, 6, 7, 8, 9}; // series -> NAIF code (0: not published)

double EngineOfTt(double tt) {
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * 86400.0 + mdc::kEngineEpochToUtSeconds;
}

double TtOf(double t) {
    return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}

int SeriesOfNaif(int body) {
    for (int i = 0; i < 9; ++i)
        if (kNaif[i] == body) return i;
    return -1;
}

} // namespace

TEST_CASE("exact_moon_aspects_match_horizons_in_both_directions", "[planets][moon-aspects]") {
    for (auto search : {mdcMostRecentMoonAspect, mdcNextMoonAspect}) {
        int n[2] = {};
        double squares[2] = {};
        for (const auto& r : horizons_aspects::events) {
            CAPTURE(r.body, r.jdTt, r.angleDeg);
            const double tt = r.jdTt - 2451545.;
            const double start = EngineOfTt(tt) + (search == mdcNextMoonAspect ? -3600 : 3600);
            const double angle = (r.angleDeg > 180 ? 360-r.angleDeg : r.angleDeg) * kDeg;
            double when;
            int b, a;
            REQUIRE(search(start, &r.body, 1, &angle, 1, &when, &b, &a) == 0);
            CHECK(b == 0);
            CHECK(a == 0);
            if (search == mdcNextMoonAspect) {
                double back;
                REQUIRE(mdcMostRecentMoonAspect(EngineOfTt(tt)+3600, &r.body, 1, &angle, 1, &back, &b, &a) == 0);
                CHECK(back == when);
            }
            const double delta = (TtOf(when)-tt)*86400;
            const int chiron = r.body == 2002060;
            CHECK(std::abs(delta) <= (chiron ? 3.07 : 0.97));
            ++n[chiron];
            squares[chiron] += delta*delta;
        }
        REQUIRE(n[0] == 2258);
        REQUIRE(n[1] == 258);
        CHECK(std::sqrt(squares[0]/n[0]) <= 0.260);
        CHECK(std::sqrt(squares[1]/n[1]) <= 0.311);
    }
}

TEST_CASE("exact_moon_aspects_compete_and_resume_strictly", "[planets][moon-aspects]") {
    const int bodies[] = {10, 1, 5, 6, 2002060};
    const double angles[] = {0, 0.7, kPi/2, kPi};
    for (double t : {Eng(1700, 3, 5), Eng(2000, 1, 1), Eng(2026, 5, 1), Eng(2499, 1, 1)}) {
        for (auto search : {mdcMostRecentMoonAspect, mdcNextMoonAspect}) {
            double when, first, back;
            int b, a, i, j;
            REQUIRE(search(t, bodies, 5, angles, 4, &when, &b, &a) == 0);
            CHECK_THAT(b, InRange(0, 4));
            CHECK_THAT(a, InRange(0, 3));
            for (int body : bodies) {
                for (double angle : angles) {
                    REQUIRE(search(t, &body, 1, &angle, 1, &first, &i, &j) == 0);
                    CHECK(std::abs(first-t) >= std::abs(when-t)-0.0001);
                }
            }
            auto reverse = search == mdcNextMoonAspect ? mdcMostRecentMoonAspect : mdcNextMoonAspect;
            REQUIRE(search(when, bodies, 5, angles, 4, &first, &i, &j) == 0);
            CHECK((search == mdcNextMoonAspect ? t < when && when < first : t > when && when > first));
            REQUIRE(reverse(first, bodies, 5, angles, 4, &back, &i, &j) == 0);
            CHECK(back == when);
            CHECK(i == b);
            CHECK(j == a);
        }
    }
    // Two quadratures less than a second apart. Advancing by a fixed offset would skip one.
    const int pair[] = {6, 5};
    double t, next;
    int b, a;
    REQUIRE(mdcNextMoonAspect(-5920555900., pair, 2, angles+2, 1, &t, &b, &a) == 0);
    CHECK(b == 0);
    REQUIRE(mdcNextMoonAspect(t, pair, 2, angles+2, 1, &next, &b, &a) == 0);
    CHECK(b == 1);
    CHECK((t < next && next < t+1));
    double previous;
    REQUIRE(mdcMostRecentMoonAspect(next, pair, 2, angles+2, 1, &previous, &b, &a) == 0);
    CHECK(b == 0);
    CHECK(previous == t);
    const int repeated[] = {10, 10};
    const double duplicate[] = {kPi, kPi};
    REQUIRE(mdcMostRecentMoonAspect(0, repeated, 2, duplicate, 2, &t, &b, &a) == 0);
    CHECK(b == 0);
    CHECK(a == 0);
}

TEST_CASE("moon_sun_conjunction_and_opposition_are_strict_in_both_directions",
          "[planets][moon-aspects][continuation]") {
    const int sun = 10;
    const double angles[] = {0, kPi};
    double from = Eng(2024, 1, 1);
    for (int step = 0; step < 48; ++step) {
        CAPTURE(step, from);
        int b, a, i, j;
        double when, back;
        REQUIRE(mdcNextMoonAspect(from, &sun, 1, angles, 2, &when, &b, &a) == 0);
        REQUIRE(when > from);
        REQUIRE(mdcNextMoonAspect(std::nextafter(when, from), &sun, 1, angles, 2, &back, &i, &j) == 0);
        CHECK(back == when);
        CHECK(j == a);
        REQUIRE(mdcMostRecentMoonAspect(std::nextafter(when, when+1), &sun, 1, angles, 2, &back, &i, &j) == 0);
        CHECK(back == when);
        CHECK(j == a);
        REQUIRE(mdcMostRecentMoonAspect(when, &sun, 1, angles, 2, &back, &i, &j) == 0);
        CHECK(j == 1-a);
        if (step) CHECK(back == from);
        from = when;
    }
}

TEST_CASE("two_targets_in_one_second_can_both_be_reached", "[planets][moon-aspects][continuation]") {
    const int sun = 10;
    for (double base : {Eng(1700, 1, 1), 0., Eng(2026, 1, 1)}) {
        double angles[2];
        for (int j = 0; j < 2; ++j) {
            double moon, other, lat, distance;
            const double t = base + (j ? .25 : .75);
            REQUIRE(mdcMoonEcliptic(t, &moon, &lat, &distance) == 0);
            REQUIRE(mdcSunEcliptic(t, &other, &distance) == 0);
            angles[j] = std::abs(std::remainder(moon-other, 2*kPi));
        }
        double first, second, back;
        int i, j;
        REQUIRE(mdcNextMoonAspect(base, &sun, 1, angles, 2, &first, &i, &j) == 0);
        CHECK(j == 1);
        REQUIRE(mdcNextMoonAspect(first, &sun, 1, angles, 2, &second, &i, &j) == 0);
        CHECK(j == 0);
        REQUIRE((base < first && first < second && second < base+1));
        REQUIRE(mdcMostRecentMoonAspect(base+1, &sun, 1, angles, 2, &back, &i, &j) == 0);
        REQUIRE(back == second);
        CHECK(j == 0);
        REQUIRE(mdcMostRecentMoonAspect(second, &sun, 1, angles, 2, &back, &i, &j) == 0);
        CHECK(back == first);
        CHECK(j == 1);
    }
}

TEST_CASE("resuming_at_an_opposition_skips_both_signs_of_pi", "[planets][moon-aspects][continuation]") {
    // At some oppositions, subtracting +pi and -pi rounds the same gap differently.
    const double angles[] = {kPi, kPi};
    for (const int body : {10, 4, 6, 8, 2000001, 2000004}) {
        for (auto search : {mdcNextMoonAspect, mdcMostRecentMoonAspect}) {
            const bool forward = search == mdcNextMoonAspect;
            double t = forward ? 1679829.2462591585 : 934920682.39027965;
            for (int j = 0; j < 48; ++j) {
                CAPTURE(t, body, forward);
                double w;
                int b, a;
                REQUIRE(search(t, &body, 1, angles, 2, &w, &b, &a) == 0);
                REQUIRE(a == 0);
                REQUIRE(b == 0);
                const double span = (forward ? w-t : t-w) / 86400;
                REQUIRE(span > 0);
                if (j) REQUIRE(span > 20);
                REQUIRE(span < 40);
                t = w;
            }
        }
    }
}

TEST_CASE("custom_moon_aspects_resume_across_engine_zero", "[planets][moon-aspects][continuation]") {
    const int sun = 10;
    double moonLon, sunLon, lat, distance;
    REQUIRE(mdcMoonEcliptic(0, &moonLon, &lat, &distance) == 0);
    REQUIRE(mdcSunEcliptic(0, &sunLon, &distance) == 0);
    const double angle = std::abs(std::remainder(moonLon-sunLon, 2*kPi));
    for (double from : {0., 3600.}) {
        int i, j;
        double t, earlier, back;
        REQUIRE(mdcMostRecentMoonAspect(from, &sun, 1, &angle, 1, &t, &i, &j) == 0);
        REQUIRE(std::abs(t) < 1e-6);
        REQUIRE(mdcMostRecentMoonAspect(t, &sun, 1, &angle, 1, &earlier, &i, &j) == 0);
        CHECK(earlier < -86400);
        REQUIRE(mdcNextMoonAspect(earlier, &sun, 1, &angle, 1, &back, &i, &j) == 0);
        CHECK(back == t);
    }
}

TEST_CASE("moon_aspect_search_includes_both_domain_endpoints", "[planets][moon-aspects]") {
    for (const int body : {10, 1, 2, 4, 5, 6, 7, 8, 9}) {
        for (double end : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
            double moon, other, lat, distance, t;
            REQUIRE(mdcMoonEcliptic(end, &moon, &lat, &distance) == 0);
            if (body == 10) REQUIRE(mdcSunEcliptic(end, &other, &distance) == 0);
            else REQUIRE(mdcPlanetEcliptic(end, body, &other, &lat, &distance) == 0);
            const double angle = std::abs(std::remainder(moon-other, 2*kPi));
            const auto search = end < 0 ? mdcMostRecentMoonAspect : mdcNextMoonAspect;
            int i, j;
            for (double from : {std::nextafter(end, 0.), end + (end < 0 ? 10 : -10)}) {
                CAPTURE(body, end, from);
                REQUIRE(search(from, &body, 1, &angle, 1, &t, &i, &j) == 0);
                CHECK(t == end);
                CHECK(search(t, &body, 1, &angle, 1, &t, &i, &j) == 5);
            }
        }
    }
}

TEST_CASE("moon_aspect_uses_the_covered_part_of_a_second", "[planets][moon-aspects]") {
    for (int body : {2000001, 2000002, 2000003, 2000004, 2002060}) {
        for (int year : {1600, 2500}) {
            CAPTURE(body, year);
            const double step = year == 1600 ? 86400 : -86400;
            double in = Eng(year,1,1) + step, out = Eng(year,1,1) - step;
            double other, moon, lat, dist;
            // Locate the usable edge, including the body's light time.
            REQUIRE(mdcPlanetEcliptic(in, body, &other, &lat, &dist) == 0);
            REQUIRE(mdcPlanetEcliptic(out, body, &other, &lat, &dist) == 5);
            while (std::nextafter(in, out) != out) {
                const double t = (in+out)/2;
                if (mdcPlanetEcliptic(t, body, &other, &lat, &dist) == 0) in = t;
                else out = t;
            }
            const double target = (in + (step > 0 ? std::ceil(in) : std::floor(in)))/2;
            REQUIRE(mdcPlanetEcliptic(target, body, &other, &lat, &dist) == 0);
            REQUIRE(mdcMoonEcliptic(target, &moon, &lat, &dist) == 0);
            const double angle = std::abs(std::remainder(moon-other, 2*kPi));
            int i, j;
            double a, b;
            REQUIRE(mdcNextMoonAspect(step > 0 ? in : in-1, &body, 1, &angle, 1, &a, &i, &j) == 0);
            REQUIRE(mdcMostRecentMoonAspect(step > 0 ? in+1 : in, &body, 1, &angle, 1, &b, &i, &j) == 0);
            CHECK(a == b);
            CHECK(std::floor(a) == std::floor(target));
            const double x=step>0 ? in : in-1, y=step>0 ? in+1 : in;
            int has;
            double start,exit;
            REQUIRE(mdcMoonVoidOfCourseInSign(x,y,&body,1,&angle,1,&start,&exit,&has,&i,&j)==0);
            CHECK((has==1 && start==a && exit==y && i==0 && j==0));
            const int both[]={10,body};
            CHECK(mdcMoonVoidOfCourseInSign(x-1,y+1,both,2,&angle,1,&start,&exit,&has,&i,&j)==5);
        }
    }
}

TEST_CASE("moon_aspect_counts_repeated_tt_once_at_the_earlier_time", "[planets][moon-aspects]") {
    const int sun = 10;
    for (int year : {-500, 500, 1600, 1700, 1800, 1900, 2005, 2050}) {
        CAPTURE(year);
        const double t = ((year-2000)*365.24217+14)*86400 + mdc::kEngineEpochToUtSeconds;
        const auto angleAt = [&](double u) {
            double moon, other, lat, distance;
            REQUIRE(mdcMoonEcliptic(u, &moon, &lat, &distance) == 0);
            REQUIRE(mdcSunEcliptic(u, &other, &distance) == 0);
            return std::abs(std::remainder(moon-other, 2*kPi));
        };
        const double angle = year == 2005 ? 1.0161608469930101 : (angleAt(t-.0001)+angleAt(t+.0001))/2;
        const auto find = [&](auto search, double start) {
            int i, j;
            double w;
            REQUIRE(search(start, &sun, 1, &angle, 1, &w, &i, &j) == 0);
            return w;
        };
        const double first = find(mdcNextMoonAspect, t-100);
        REQUIRE((t-1 < first && first < t));
        CHECK(find(mdcMostRecentMoonAspect, t+100) == first);
        CHECK(find(mdcMostRecentMoonAspect, t+.0001) == first);
        const double next = find(mdcNextMoonAspect, first);
        CHECK(next > t+86400);
        CHECK(find(mdcNextMoonAspect, t+.0001) == next);
        CHECK(find(mdcMostRecentMoonAspect, next) == first);
        CHECK(find(mdcMostRecentMoonAspect, first) < t-86400);
        int has,i,j;
        double x,y;
        REQUIRE(mdcMoonVoidOfCourseInSign(t-1,t+1,&sun,1,&angle,1,&x,&y,&has,&i,&j)==0);
        CHECK((x==first && has==1));
        REQUIRE(mdcMoonVoidOfCourseInSign(t,t+1,&sun,1,&angle,1,&x,&y,&has,&i,&j)==0);
        CHECK((x==t && has==0));
    }
}

TEST_CASE("void_intervals_use_only_contacts_inside_the_selected_stay", "[planets][void]") {
    const int bodies[]={10,1,2,4,5,6,7,8,9};
    const double angles[]={0,kPi/3,kPi/2,2*kPi/3,kPi};
    for (double t : {Eng(2002,8,5,16),Eng(2001,7,2,12),Eng(2026,4,26,12),Eng(2032,6,27)}) {
        int k,has,i,j,bi,ai;
        double a,b,x,y,w;
        const bool sky=t==Eng(2001,7,2,12) || t==Eng(2032,6,27);
        REQUIRE(mdcMoonSignBounds(t,sky?2:0,0,&k,&a,&b)==0);
        REQUIRE(mdcMoonVoidOfCourseInSign(a,b,bodies,9,angles,5,&x,&y,&has,&i,&j)==0);
        REQUIRE(mdcMostRecentMoonAspect(b,bodies,9,angles,5,&w,&bi,&ai)==0);
        CHECK(y==b);
        if (t<Eng(2003,1,1)) {
            CHECK(w<a);
            CHECK((has==0 && x==a && i==-1 && j==-1));
        } else {
            CHECK((has==1 && x==w && i==bi && j==ai));
            if (sky) {
                CHECK((b-x>0 && b-x<1 && i==6 && j==3));
            } else {
                REQUIRE(k==5);
                REQUIRE(mdcMoonVoidOfCourseInSign(a,a+10,bodies,9,angles,5,&x,&y,&has,&i,&j)==0);
                CHECK((has==1 && i==6 && j==2 && x>a+3 && x<a+4));
            }
        }
    }
}

TEST_CASE("void_starts_at_the_last_of_all_contacts_in_a_stay", "[planets][void]") {
    // With nine angles a stay usually has many contacts. Walk them one by one with the forward
    // aspect search, and compare the last with the start of the void interval.
    const int bodies[]={10,1,2,4,5,6,7,8,9};
    double angles[9];
    const int degrees[]={0,30,45,60,90,120,135,150,180};
    for (int i=0;i<9;++i) angles[i]=degrees[i]*kDeg;
    int several=0, contacts=0;
    double t=Eng(2026,1,1);
    for (int stay=0;stay<40;++stay) {
        int k,has,i,j,count=0,lastBody=-1,lastAngle=-1;
        double entry,exit,start,end,last=0;
        REQUIRE(mdcMoonSignBounds(t,MDC_ZODIAC_TROPICAL,0,&k,&entry,&exit)==0);
        for (double w=entry;;) {
            REQUIRE(mdcNextMoonAspect(w,bodies,9,angles,9,&w,&i,&j)==0);
            if (w>=exit) break;
            last=w;
            lastBody=i;
            lastAngle=j;
            ++count;
        }
        CAPTURE(k,entry,exit,count);
        REQUIRE(mdcMoonVoidOfCourseInSign(entry,exit,bodies,9,angles,9,&start,&end,&has,&i,&j)==0);
        CHECK(end==exit);
        CHECK(has==(count>0));
        CHECK(start==(count ? last : entry));
        CHECK((i==lastBody && j==lastAngle));
        several+=count>1;
        contacts+=count;
        t=exit;
    }
    INFO(contacts);
    CHECK(several==40);
}

TEST_CASE("void_bounds_include_entry_exclude_exit_and_preserve_ties", "[planets][void]") {
    const int bodies[]={10,10};
    for (double target : {0.,.37,kPi}) {
        const double angles[]={target,target};
        double root,x,y;
        int i,j,has;
        REQUIRE(mdcNextMoonAspect(0,bodies,2,angles,2,&root,&i,&j)==0);
        const double stop=std::nextafter(root,root+1);
        REQUIRE(mdcMoonVoidOfCourseInSign(root-1,root,bodies,2,angles,2,&x,&y,&has,&i,&j)==0);
        CHECK((has==0 && x==root-1 && y==root && i==-1 && j==-1));
        for (double first : {root,root-1}) {
            REQUIRE(mdcMoonVoidOfCourseInSign(first,stop,bodies,2,angles,2,&x,&y,&has,&i,&j)==0);
            CHECK((has==1 && x==root && y==stop && i==0 && j==0));
        }
    }
}

TEST_CASE("void_arguments_and_union_of_adjacent_windows", "[planets][void]") {
    int bodies[]={1,10};
    double angles[]={0,1.3};
    int has,i,j;
    double x,y;
    const auto run=[&](double a,double b) {
        return mdcMoonVoidOfCourseInSign(a,b,bodies,2,angles,2,&x,&y,&has,&i,&j);
    };
    for (int n=0;n<200;++n) {
        const double a=n*86400.,b=a+86400,c=b+86400;
        REQUIRE(run(a,c)==0);
        const double x0=x;
        const int h0=has,i0=i,j0=j;
        REQUIRE(run(b,c)==0);
        if (!has) REQUIRE(run(a,b)==0);
        CHECK((h0==has && i0==i && j0==j && x0==x));
    }
    CHECK(run(0,0)==5);
    CHECK(run(1,0)==5);
    CHECK(run(std::nan(""),1)==5);
    CHECK(run(0,std::nan(""))==5);
    CHECK(run(0,mdc::kMaxSupportedTimeSeconds+1)==5);
    CHECK(run(mdc::kMinSupportedTimeSeconds-1,0)==5);
    for (int n=0;n<9;++n) {
        CHECK(mdcMoonVoidOfCourseInSign(0,1,n==0?nullptr:bodies,n==1?0:2,
            n==2?nullptr:angles,n==3?0:2,n==4?nullptr:&x,n==5?nullptr:&y,
            n==6?nullptr:&has,n==7?nullptr:&i,n==8?nullptr:&j)==5);
    }
    for (double bad : {-1.,4.,std::nan("")}) {
        angles[1]=bad;
        CHECK(run(0,86400)==5);
    }
    angles[1]=1.3;
    bodies[1]=3;
    CHECK(run(0,86400)==5);
}

TEST_CASE("a_tropical_sign_can_have_no_major_moon_aspect", "[planets][moon-aspects]") {
    const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
    const double angles[] = {0, 60*kDeg, 90*kDeg, 120*kDeg, kPi};
    double start, end, boundary, last, next;
    int b, a;
    REQUIRE(mdcNextZodiacIngress(81820000, &start, &boundary) == 0);
    REQUIRE(mdcNextZodiacIngress(start+60, &end, &boundary) == 0);
    REQUIRE(mdcMostRecentMoonAspect(end, bodies, 9, angles, 5, &last, &b, &a) == 0);
    REQUIRE(mdcNextMoonAspect(start, bodies, 9, angles, 5, &next, &b, &a) == 0);
    CHECK(last < start);
    CHECK(next > end);
}

TEST_CASE("planets_packed_series_reproduce_de441", "[planets]") {
    std::array<double, 9> worst{};
    std::array<int, 9> n{};
    for (const auto& r : de441_planets::kRows) {
        mdc::Vector3 p;
        REQUIRE(mdc::planets::Barycentric(r.series, r.jdTdb, p));
        const double d = std::sqrt((p.x - r.x) * (p.x - r.x) + (p.y - r.y) * (p.y - r.y) + (p.z - r.z) * (p.z - r.z));
        worst[r.series] = std::fmax(worst[r.series], d);
        ++n[r.series];
    }
    for (int i = 0; i < 9; ++i) {
        WARN(Str("series %d: n %d, worst %.3e au = %.3f\" at %.2f au", i, n[i], worst[i],
                 worst[i] / kDminAu[i] * kArcsecPerRad, kDminAu[i]));
        CHECK(n[i] > 100);
        CHECK(worst[i] <= 0.5 / kArcsecPerRad * kDminAu[i] * kTimingScale[i]); // the generator's tolerance
    }
}

TEST_CASE("planets_apparent_places_match_horizons", "[planets]") {
    // Compare apparent ecliptic positions of date, 1962-2026. Horizons adjusts its IAU 1976/1980
    // frame to the observed pole. The library uses IAU 2006 bias and precession with position nutation.
    // For solar elongation below 0.3 deg, track the largest absolute residual in either angle
    // separately: the library keeps SOFA's solar deflection even behind the disc (docs/api.md),
    // so these rows have their own limit. For the other rows, check RMS and worst angular residuals in arcsec and RMS
    // distance error in km.
    struct Band {
        int body;
        double lonRms, lonWorst, latRms, latWorst, distRmsKm;
    };
    const Band bands[] = {{1, 0.06, 0.17, 0.035, 0.075, 25},   {2, 0.065, 0.4, 0.035, 0.1, 15},
                          {4, 0.06, 0.17, 0.035, 0.07, 20},    {5, 0.055, 0.12, 0.035, 0.05, 70},
                          {6, 0.055, 0.11, 0.035, 0.055, 100}, {7, 0.058, 0.076, 0.033, 0.052, 180},
                          {8, 0.05, 0.065, 0.035, 0.051, 155}, {9, 0.055, 0.08, 0.034, 0.05, 140}};
    for (const Band& b : bands) {
        double sl = 0, sb = 0, sd = 0, wl = 0, wb = 0, wSun = 0;
        long n = 0, nearSun = 0;
        for (const auto& r : horizons_planets::kApparent) {
            if (r.body != b.body) continue;
            mdc::planets::Apparent a{};
            REQUIRE(mdc::planets::ApparentEcliptic(SeriesOfNaif(b.body), r.jdTt - 2451545.0, a));
            const double dl = std::remainder(a.lonRad - r.aDeg / 180.0 * M_PI, 2 * M_PI) * kArcsecPerRad *
                              std::cos(r.bDeg / 180.0 * M_PI);
            const double db = (a.latRad - r.bDeg / 180.0 * M_PI) * kArcsecPerRad;
            double sunLon = 0, sunKm = 0;
            REQUIRE(mdcSunEcliptic(EngineOfTt(r.jdTt - 2451545.0), &sunLon, &sunKm) == 0);
            const double elong =
                std::acos(std::cos(r.bDeg / 180.0 * M_PI) * std::cos(r.aDeg / 180.0 * M_PI - sunLon)) * 180.0 / M_PI;
            if (elong < 0.3) {
                wSun = std::fmax(wSun, std::fmax(std::fabs(dl), std::fabs(db)));
                ++nearSun;
                continue;
            }
            sl += dl * dl;
            sb += db * db;
            sd += (a.distKm - r.distAu * kAuKm) * (a.distKm - r.distAu * kAuKm);
            wl = std::fmax(wl, std::fabs(dl));
            wb = std::fmax(wb, std::fabs(db));
            ++n;
        }
        const double lonRms = std::sqrt(sl / n), latRms = std::sqrt(sb / n), distRms = std::sqrt(sd / n);
        WARN(Str("body %d: n %ld, lon RMS %.3f\" worst %.3f\", lat RMS %.3f\" worst %.3f\", dist RMS %.1f km; "
                 "behind the Sun's disk %ld, worst %.3f\"",
                 b.body, n, lonRms, wl, latRms, wb, distRms, nearSun, wSun));
        CHECK(n > 200);
        CHECK(lonRms <= b.lonRms);
        CHECK(wl <= b.lonWorst);
        CHECK(latRms <= b.latRms);
        CHECK(wb <= b.latWorst);
        CHECK(distRms <= b.distRmsKm);
        CHECK(wSun <= 2.0);
    }
}

TEST_CASE("planets_astrometric_places_match_horizons", "[planets]") {
    // The Horizons request spans JD 990600.5 .. 2816700.5 TT at 97-day intervals. Starting with
    // the first row for each body, the generator takes every 29th row through JD 2816237.5 TT.
    // Compare ICRF directions with light time only, without a frame-of-date rotation.
    // Check RMS and worst angular separation in arcsec and RMS distance error in km.
    struct Band {
        int body;
        double rms, worst, distRmsKm;
    };
    const Band bands[] = {{1, 0.03, 0.15, 20},   {2, 0.04, 0.25, 15},  {4, 0.025, 0.15, 20}, {5, 0.02, 0.1, 65},
                          {6, 0.011, 0.075, 72}, {7, 0.006, 0.02, 120}, {8, 0.005, 0.011, 145}, {9, 0.0025, 0.011, 77}};
    for (const Band& b : bands) {
        double s = 0, sd = 0, worst = 0;
        long n = 0;
        for (const auto& r : horizons_planets::kAstrometric) {
            if (r.body != b.body) continue;
            mdc::Vector3 v;
            REQUIRE(mdc::planets::Astrometric(SeriesOfNaif(b.body), r.jdTt - 2451545.0, v));
            const double dist = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            const double ra = r.aDeg / 180.0 * M_PI, dec = r.bDeg / 180.0 * M_PI;
            const mdc::Vector3 u{std::cos(dec) * std::cos(ra), std::cos(dec) * std::sin(ra), std::sin(dec)};
            const double cx = v.y * u.z - v.z * u.y, cy = v.z * u.x - v.x * u.z, cz = v.x * u.y - v.y * u.x;
            const double sep =
                std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), v.x * u.x + v.y * u.y + v.z * u.z) * kArcsecPerRad;
            s += sep * sep;
            sd += (dist - r.distAu) * (dist - r.distAu) * kAuKm * kAuKm;
            worst = std::fmax(worst, sep);
            ++n;
        }
        const double rms = std::sqrt(s / n), distRms = std::sqrt(sd / n);
        WARN(Str("body %d: n %ld, RMS %.3f\" worst %.3f\", dist RMS %.1f km", b.body, n, rms, worst, distRms));
        CHECK(n > 500);
        CHECK(rms <= b.rms);
        CHECK(worst <= b.worst);
        CHECK(distRms <= b.distRmsKm);
    }
}

TEST_CASE("planets_stations_match_exact_de441", "[planets]") {
    // Look up one station per DE441 reference and compare its kind and time. For each body, start
    // one day before the first reference and restart one day before the next reference after a gap
    // of more than 1000 days. Otherwise search from 60 s after the last station returned.
    for (int series = 0; series < 9; ++series) {
        if (kNaif[series] == 0) continue;
        double worst = 0;
        int n = 0;
        double t = 0, previous = -1e300;
        for (const auto& g : de441_stations::kStations) {
            if (g.series != series) continue;
            if (g.jdTt - previous > 1000.0) t = EngineOfTt(g.jdTt - 1.0 - 2451545.0); // a window's first station
            previous = g.jdTt;
            double when = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(t, kNaif[series], &when, &kind) == 0);
            CHECK(kind == g.kind);
            worst = std::fmax(worst, std::fabs((TtOf(when) + 2451545.0 - g.jdTt) * 86400.0));
            t = when + 60.0;
            ++n;
        }
        WARN(Str("series %d: %d stations, worst |dt| %.1f s", series, n, worst));
        CHECK(n > 30);
        CHECK(worst <= 60.0);
    }
}

TEST_CASE("planets_stations_match_horizons", "[planets]") {
    // Compare station kinds and times with reversals fitted to JPL Horizons' hourly apparent
    // longitudes, 2019-2026 (tests/gen_horizons_stations.py). Over this span Horizons' frame
    // follows the measured pole, so this checks the longitude rate that times a slow planet's
    // station. Worst |dt| per body, seconds.
    struct Band {
        int body;
        double worst;
    };
    const Band bands[] = {{1, 6}, {2, 9}, {4, 11}, {5, 15}, {6, 12}, {7, 17}, {8, 25}, {9, 40}};
    for (const Band& b : bands) {
        double worst = 0, sum = 0;
        int n = 0;
        for (const auto& h : horizons_stations::kStations) {
            if (h.body != b.body) continue;
            double when = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(EngineOfTt(h.jdTt - 2.0 - 2451545.0), b.body, &when, &kind) == 0);
            CHECK(kind == h.kind);
            const double dt = (TtOf(when) + 2451545.0 - h.jdTt) * 86400.0;
            worst = std::fmax(worst, std::fabs(dt));
            sum += dt * dt;
            ++n;
        }
        WARN(Str("body %d: %d stations, RMS %.1f s, worst %.1f s", b.body, n, std::sqrt(sum / n), worst));
        CHECK(n >= 6);
        CHECK(worst <= b.worst);
    }
}

namespace {

// The published definition of a cycle (mdc_planets.h), checked through the public API: the longitude
// at each station is the one stored, the pre-shadow starts where the planet reaches lonStationDirect,
// the post-shadow ends where it passes lonStationRetrograde, and the rate has the right sign at each
// station's side. The solver refines shadow crossings to a 1 s bracket.
void CheckCycleDefinition(int body, const MdcRetrogradeCycle& c) {
    const auto lonAt = [body](double t) {
        double lon = 0, lat = 0, dist = 0;
        REQUIRE(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 0);
        return lon;
    };
    const auto arcsec = [](double a, double b) { return std::fabs(std::remainder(a - b, 2 * M_PI)) * kArcsecPerRad; };
    CHECK(arcsec(lonAt(c.stationRetrograde), c.lonStationRetrograde) < 1e-5); // allow for rounding
    CHECK(arcsec(lonAt(c.stationDirect), c.lonStationDirect) < 1e-5);
    CHECK(arcsec(lonAt(c.shadowStart), c.lonStationDirect) < 0.1);
    CHECK(arcsec(lonAt(c.shadowEnd), c.lonStationRetrograde) < 0.1);
    double before = 0, after = 0;
    REQUIRE(mdcPlanetLongitudeRate(c.stationRetrograde - 3600.0, body, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(c.stationRetrograde + 3600.0, body, &after) == 0);
    CHECK((before > 0 && after < 0));
    REQUIRE(mdcPlanetLongitudeRate(c.stationDirect - 3600.0, body, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(c.stationDirect + 3600.0, body, &after) == 0);
    CHECK((before < 0 && after > 0));
}

} // namespace

TEST_CASE("asteroid_positions_and_searches_against_horizons", "[planets][asteroids]") {
    // Per-body limits are the full six-hour maxima rounded up (docs/accuracy.md).
    constexpr double limits[4][5] = {
        {2.94, 1.98, 69, 32, 787}, {2.07, 1.68, 66, 28, 698},
        {3.10, 2.05, 72, 30, 1546}, {3.53, 2.14, 64, 21, 1492}
    };
    // The largest differences occur at a few dates only, so the RMS of each body is limited too, at
    // the value measured on these 900 dates rounded up.
    constexpr double rms[4][3] = {{.739, .033, 10.8}, {.737, .034, 10.2}, {.739, .033, 11.0}, {.745, .070, 10.8}};
    double squares[4][3] = {};
    int count[4] = {};
    for (const auto& r : asteroids::positions) {
        CAPTURE(r.body, r.jd);
        const int k = r.body-2000001;
        double l, b, d;
        REQUIRE(mdcPlanetEcliptic(EngineOfTt(r.jd-2451545), r.body, &l, &b, &d) == 0);
        const double error[3] = {std::remainder(l-r.lon*kDeg, 2*kPi)*kArcsecPerRad, (b-r.lat*kDeg)*kArcsecPerRad,
                                 d-r.au*kAuKm};
        for (int j = 0; j < 3; ++j) {
            CHECK(std::abs(error[j]) < limits[k][j]);
            squares[k][j] += error[j]*error[j];
        }
        ++count[k];
    }
    for (int k = 0; k < 4; ++k) {
        const auto root = [&](int j) { return std::sqrt(squares[k][j]/count[k]); };
        WARN(Str("%d: n %d, RMS longitude %.3f\", latitude %.3f\", distance %.1f km", 2000001+k, count[k], root(0),
                 root(1), root(2)));
        for (int j = 0; j < 3; ++j) CHECK(root(j) < rms[k][j]);
    }
    // Start once and enumerate the full lists, including the final partial scan
    // step of Ceres and Juno in 2499. A missed or duplicate event shifts the list.
    for (int body = 2000001; body <= 2000004; ++body) {
        const auto& limit = limits[body-2000001];
        const double start = EngineOfTt(2305448.5-2451545);
        double from = start, t;
        int kind, retro;
        for (const auto& s : asteroids::stations) if (s.body == body) {
            CAPTURE(body, s.jd);
            REQUIRE(mdcNextPlanetStation(from, body, &t, &kind) == 0);
            REQUIRE(kind == s.kind);
            REQUIRE(std::abs(TtOf(t)+2451545-s.jd)*86400 < limit[3]);
            from = t+60;
        }
        CHECK(mdcNextPlanetStation(from, body, &t, &kind) == 5);
        from = start;
        for (const auto& s : asteroids::ingresses) if (s.body == body) {
            CAPTURE(body, s.jd);
            REQUIRE(mdcNextPlanetZodiacIngress(from, body, &t, &kind, &retro) == 0);
            REQUIRE(kind == s.sign);
            REQUIRE(retro == s.retro);
            REQUIRE(std::abs(TtOf(t)+2451545-s.jd)*86400 < limit[4]);
            from = t+60;
        }
        CHECK(mdcNextPlanetZodiacIngress(from, body, &t, &kind, &retro) == 5);
    }
}

TEST_CASE("asteroid_cycles_aspects_and_limits", "[planets][asteroids]") {
    const double start = EngineOfTt(2305447.5-2451545), end = EngineOfTt(2634166.5-2451545);
    for (int body = 2000001; body <= 2000004; ++body) {
        CAPTURE(body);
        MdcRetrogradeCycle cycle{};
        double a, b, c;
        int i, j;
        const double target = 0;
        for (double t : {start-86400, start, end+86400}) {
            CHECK(mdcPlanetEcliptic(t, body, &a, &b, &c) == 5);
            CHECK(mdcPlanetLongitudeRate(t, body, &a) == 5);
            CHECK(mdcNextPlanetStation(t, body, &a, &i) == 5);
            CHECK(mdcNextRetrogradeCycle(t, body, &cycle) == 5);
            CHECK(mdcNextPlanetZodiacIngress(t, body, &a, &i, &j) == 5);
            CHECK(mdcNextMoonAspect(t, &body, 1, &target, 1, &a, &i, &j) == 5);
            CHECK(mdcMostRecentMoonAspect(t, &body, 1, &target, 1, &a, &i, &j) == 5);
        }
        REQUIRE(mdcPlanetEcliptic(start+86400, body, &a, &b, &c) == 0);
        REQUIRE(mdcPlanetEcliptic(end-86400, body, &a, &b, &c) == 0);
        REQUIRE(mdcNextRetrogradeCycle(Eng(2026,1,1), body, &cycle) == 0);
        CheckCycleDefinition(body, cycle);
        REQUIRE(mdcNextMoonAspect(0, &body, 1, &target, 1, &a, &i, &j) == 0);
        REQUIRE(mdcMostRecentMoonAspect(a+60, &body, 1, &target, 1, &b, &i, &j) == 0);
        CHECK(std::abs(a-b) < .0001);
        double l, d;
        REQUIRE(mdcMoonEcliptic(a, &b, &c, &d) == 0);
        REQUIRE(mdcPlanetEcliptic(a, body, &l, &c, &d) == 0);
        CHECK(std::abs(std::remainder(l-b, 2*kPi)) < 1e-9);
    }
}

TEST_CASE("moon_aspect_search_stops_at_the_end_of_small_body_data", "[planets][asteroids][moon-aspects]") {
    // Inside the data the search succeeds. When the next aspect would lie beyond them it returns 5,
    // also when the list contains the Sun, whose data go on.
    const double end = EngineOfTt(2634166.5-2451545);
    const double angles[] = {0, kPi/3, kPi/2, 2*kPi/3, kPi};
    for (int body : {2000001, 2000002, 2000003, 2000004, 2002060}) {
        CAPTURE(body);
        const int both[] = {10, body};
        double t = end-15*86400, w;
        int i, j, found = 0;
        while (mdcNextMoonAspect(t, &body, 1, angles, 5, &w, &i, &j) == 0) {
            REQUIRE((w > t && w <= end));
            t = w;
            ++found;
        }
        CHECK(found > 0);
        CHECK(mdcNextMoonAspect(t, &body, 1, angles, 5, &w, &i, &j) == 5);
        CHECK(mdcNextMoonAspect(end-60, both, 2, angles, 5, &w, &i, &j) == 5);
        CHECK(mdcNextMoonAspect(end-60, both, 1, angles, 5, &w, &i, &j) == 0);
    }
}

TEST_CASE("planets_retrograde_cycles_match_exact_de441", "[planets]") {
    for (const auto& g : de441_stations::kCycles) {
        MdcRetrogradeCycle c{};
        REQUIRE(mdcNextRetrogradeCycle(EngineOfTt(g.retro - 2451545.0 - 10.0), kNaif[g.series], &c) == 0);
        INFO(Str("series %d, retrograde station JD %.5f", g.series, g.retro));
        CHECK(std::fabs((TtOf(c.stationRetrograde) + 2451545.0 - g.retro) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.stationDirect) + 2451545.0 - g.direct) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.shadowStart) + 2451545.0 - g.start) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.shadowEnd) + 2451545.0 - g.end) * 86400.0) <= 60.0);
        CHECK(std::fabs(std::remainder(c.lonStationRetrograde - g.lonRetro, 2 * M_PI)) * kArcsecPerRad <= 0.5);
        CHECK(std::fabs(std::remainder(c.lonStationDirect - g.lonDirect, 2 * M_PI)) * kArcsecPerRad <= 0.5);
        // Order, and the shadow arc is the retrograde arc.
        CHECK(c.shadowStart < c.stationRetrograde);
        CHECK(c.stationRetrograde < c.stationDirect);
        CHECK(c.stationDirect < c.shadowEnd);
        CHECK(std::remainder(c.lonStationRetrograde - c.lonStationDirect, 2 * M_PI) > 0);
        CheckCycleDefinition(kNaif[g.series], c);
    }
}

TEST_CASE("planets_right_ascension_stations_match_naoj", "[planets]") {
    // NAOJ defines stations by right ascension. Rotate Mercury's apparent position to the equator
    // of date and find where the rate changes sign. Compare with the 2026 almanac times rounded
    // to the minute in UT, using NAOJ's 69 s for Delta-T. The limit covers the minute rounding
    // plus margin.
    // National Astronomical Observatory of Japan, Ephemeris Computation Office
    // (eco.mtk.nao.ac.jp/koyomi), (c) NAOJ, free to re-use with that credit.
    const auto ra = [](const mdc::planets::Apparent& a, double tt) {
        const mdc::Vector3 ect{std::cos(a.latRad) * std::cos(a.lonRad), std::cos(a.latRad) * std::sin(a.lonRad),
                               std::sin(a.latRad)};
        double dpsi = 0, deps = 0; // the module's frame: the position nutation (apparent.h)
        mdc::PositionNutation(tt, dpsi, deps);
        const mdc::Vector3 eqd = mdc::EclipticToEquatorial(mdc::MeanObliquityDeg(tt) + deps / 3600.0, ect);
        return std::atan2(eqd.y, eqd.x);
    };
    const auto rate = [&](double tt) {
        const double h = 1.0 / 24.0;
        mdc::planets::Apparent before{}, after{};
        REQUIRE(mdc::planets::ApparentEclipticPair(mdc::planets::kMercury, tt - h, tt + h, tt, before, after));
        return std::remainder(ra(after, tt + h) - ra(before, tt - h), 2 * M_PI) / (2 * h);
    };
    struct Naoj {
        int day; // JD at 0h UT, minus 2461000.5
        int hour, minute;
    };
    const Naoj naoj[] = {{96, 16, 46}, {118, 19, 46}, {220, 1, 58}, {244, 17, 14}, {337, 11, 49}, {357, 9, 15}};
    for (const Naoj& s : naoj) {
        const double tt = 2461000.5 + s.day + (s.hour + s.minute / 60.0) / 24.0 + 69.0 / 86400.0 - 2451545.0;
        double a = tt - 1, b = tt + 1, fa = rate(a);
        REQUIRE((fa > 0) != (rate(b) > 0));
        for (int i = 0; i < 40; ++i) {
            const double c = 0.5 * (a + b), fc = rate(c);
            if ((fc > 0) == (fa > 0)) {
                a = c;
                fa = fc;
            } else {
                b = c;
            }
        }
        const double dt = (0.5 * (a + b) - tt) * 86400.0;
        INFO(Str("NAOJ JD %.5f TT: ours %+.1f s", tt + 2451545.0, dt));
        CHECK(std::fabs(dt) <= 45.0);
    }
}

// --- Sign changes.

namespace {

// The boundary a sign change crosses, radians: the entered sign's start when direct, its end when retrograde.
double BoundaryOf(int sign, int retrograde) {
    return ((sign + retrograde) % 12) * (M_PI / 6);
}

// Every sign change of `body` in [t0, t1) (engine seconds), enumerated as the API documents.
struct Crossing {
    double when;
    int sign, retrograde;
};
std::vector<Crossing> Ingresses(int body, double t0, double t1) {
    std::vector<Crossing> out;
    Crossing c{};
    for (double t = t0; mdcNextPlanetZodiacIngress(t, body, &c.when, &c.sign, &c.retrograde) == 0 && c.when < t1;
         t = c.when + 60.0)
        out.push_back(c);
    return out;
}

} // namespace

TEST_CASE("planets_zodiac_ingress_matches_horizons", "[planets]") {
    // Check the count, signs and directions against crossings detected in JPL Horizons' hourly
    // apparent longitudes for Mercury through Pluto and Chiron, 1990-01-01 to 2050-01-01 TT
    // (end excluded). The generator tests/gen_horizons_ingress.py fits each crossing time and rate.
    // Multiply (Horizons time - API time) by the fitted rate and subtract the modelled frame
    // offset in arcsec. Until Horizons' Earth-orientation predictions end (kEopPredictionEndJd) the
    // IAU 2006 equinox sits a constant 0.047" from Horizons'. After that date Horizons' frozen frame
    // lets two known errors return: IAU 1976 precession, 0.29965"/century fast (IERS Conventions),
    // and IAU 1980 nutation's 18.6-year term, the IAU 2000A - 1980 difference
    // -0.0068161" sin(Omega) + 0.0033386" cos(Omega) (SOFA).
    // The longitude residual can include both interpolation and solver errors.
    struct Band {
        int body;
        double rms, worst;
    };
    // The worst-case bands also allow the solver's own +-0.5 s (half its 1 s bracket) at the body's
    // top speed: another build may stop elsewhere in the bracket.
    constexpr Band kBands[] = {{1, 0.030, 0.16},   {2, 0.032, 0.24},  {4, 0.025, 0.15},
                               {5, 0.022, 0.06},   {6, 0.018, 0.065}, {7, 0.006, 0.012},
                               {8, 0.007, 0.014},  {9, 0.0085, 0.018}, {2002060, 0.0042, 0.012}};
    const auto nutation = [](double jd) { // IAU 2000A - IAU 1980 in longitude, the Omega term, arcsec
        const double om = (125.04455501 - 1934.1361849 * (jd - 2451545.0) / 36525.0) * M_PI / 180;
        return -0.0068161 * std::sin(om) + 0.0033386 * std::cos(om);
    };
    const double knee = horizons_ingress::kEopPredictionEndJd;
    const auto frame = [&](double jd) { // ours - Horizons, arcsec
        if (jd <= knee) return 0.047;
        return 0.047 - 0.29965 / 36525.0 * (jd - knee) + nutation(jd) - nutation(knee);
    };
    const double t0 = EngineOfTt(2447892.5 - 2451545.0), t1 = EngineOfTt(2469807.5 - 2451545.0);
    for (const Band& b : kBands) {
        INFO(Str("body %d", b.body));
        const std::vector<Crossing> ours = Ingresses(b.body, t0, t1);
        size_t n = 0;
        double sum2 = 0, worst = 0;
        for (const auto& h : horizons_ingress::kIngresses) {
            if (h.body != b.body) continue;
            REQUIRE(n < ours.size());
            const Crossing& c = ours[n++];
            CHECK(c.sign == h.sign);
            CHECK(c.retrograde == h.retrograde);
            const double r = (h.jdTt - (TtOf(c.when) + 2451545.0)) * h.rateArcsecPerDay - frame(h.jdTt);
            sum2 += r * r;
            worst = std::fmax(worst, std::fabs(r));
        }
        CHECK(n == ours.size());
        const double rms = std::sqrt(sum2 / n);
        WARN(Str("body %d: %zu sign changes, longitude residual RMS %.4f\", worst %.4f\"", b.body, n, rms, worst));
        CHECK(rms <= b.rms);
        CHECK(worst <= b.worst);
    }
}

TEST_CASE("planets_zodiac_ingress_matches_exact_de441", "[planets]") {
    // Every sign change in the golden windows (the eleven station windows, -1999..+2999, and the two
    // near-boundary stations), enumerated through the API, against the same solver
    // on exact DE441 (tools/planets/gen_ingresses.cpp): the same crossings, signs and directions. The
    // time difference can be large near a station, where longitude changes slowly. Multiply it by
    // the reference rate to compare longitudes in arcsec. The residual includes the effects of
    // compression and the solver's finite time resolution.
    struct Band {
        int series;
        double rmsArcsec, worstArcsec;
    };
    constexpr Band kBands[] = {{0, 0.035, 0.22}, {1, 0.038, 0.43}, {3, 0.023, 0.13}, {4, 0.017, 0.081},
                               {5, 0.0095, 0.05}, {6, 0.0055, 0.017}, {7, 0.004, 0.0085}, {8, 0.004, 0.011}};
    for (const Band& b : kBands) {
        INFO(Str("series %d", b.series));
        size_t n = 0, golden = 0;
        double sum2 = 0, worst = 0;
        for (const auto& w : de441_ingress::kWindows) {
            const std::vector<Crossing> ours =
                Ingresses(kNaif[b.series], EngineOfTt(w[0] - 2451545.0), EngineOfTt(w[1] - 2451545.0));
            size_t i = 0;
            for (const auto& g : de441_ingress::kIngresses) {
                if (g.series != b.series || g.jdTt < w[0] || g.jdTt >= w[1]) continue;
                ++golden;
                REQUIRE(i < ours.size());
                const Crossing& c = ours[i++];
                CHECK(c.sign == g.sign);
                CHECK(c.retrograde == g.retrograde);
                const double dl = (TtOf(c.when) + 2451545.0 - g.jdTt) * g.rateArcsecPerDay;
                sum2 += dl * dl;
                worst = std::fmax(worst, std::fabs(dl));
            }
            CHECK(i == ours.size());
            n += ours.size();
        }
        CHECK(n == golden);
        const double rms = std::sqrt(sum2 / n);
        WARN(Str("series %d: %zu sign changes, dt x rate RMS %.4f\", worst %.4f\"", b.series, n, rms, worst));
        CHECK(rms <= b.rmsArcsec);
        CHECK(worst <= b.worstArcsec);
    }
}

TEST_CASE("planets_zodiac_ingress_named_cases", "[planets]") {
    const auto at = [](int y, unsigned m, unsigned d) { // 0h TT of a Gregorian date
        return EngineOfTt(static_cast<double>(DaysFromCivil(y, m, d)) + 2440587.5 - 2451545.0);
    };
    const auto stationsBetween = [](int body, double a, double b) {
        int n = 0;
        double when = 0;
        int kind = 0;
        for (double t = a; mdcNextPlanetStation(t, body, &when, &kind) == 0 && when < b; t = when + 60.0)
            ++n;
        return n;
    };
    SECTION("Mercury 2025: a triple crossing of 0 deg Aries, a station between each two") {
        const std::vector<Crossing> c = Ingresses(1, at(2025, 2, 20), at(2025, 4, 30));
        REQUIRE(c.size() == 3);
        CHECK((c[0].sign == 0 && c[0].retrograde == 0)); // into Aries
        CHECK((c[1].sign == 11 && c[1].retrograde == 1)); // back into Pisces
        CHECK((c[2].sign == 0 && c[2].retrograde == 0)); // into Aries again
        CHECK(stationsBetween(1, c[0].when, c[1].when) == 1);
        CHECK(stationsBetween(1, c[1].when, c[2].when) == 1);
    }
    SECTION("Pluto 2023-2024: five crossings of 0 deg Aquarius") {
        const std::vector<Crossing> c = Ingresses(9, at(2023, 1, 1), at(2025, 1, 1));
        REQUIRE(c.size() == 5);
        for (size_t i = 0; i < c.size(); ++i) {
            CHECK(c[i].retrograde == static_cast<int>(i % 2));
            CHECK(c[i].sign == (i % 2 ? 9 : 10)); // Capricorn when retrograde, Aquarius when direct
            CHECK(BoundaryOf(c[i].sign, c[i].retrograde) == 10 * (M_PI / 6));
            if (i > 0) CHECK(stationsBetween(9, c[i - 1].when, c[i].when) == 1);
        }
    }
    SECTION("Saturn turns just past 0 deg Pisces in 2905 and crosses twice within a day") {
        const std::vector<Crossing> c = Ingresses(6, at(2905, 5, 1), at(2905, 7, 1));
        REQUIRE(c.size() == 2);
        CHECK((c[0].sign == 11 && c[0].retrograde == 0));
        CHECK((c[1].sign == 10 && c[1].retrograde == 1));
        CHECK(c[1].when - c[0].when < 86400.0);
        double when = 0, lon = 0, lat = 0, dist = 0;
        int kind = 0;
        REQUIRE(mdcNextPlanetStation(c[0].when, 6, &when, &kind) == 0);
        CHECK(when < c[1].when);
        REQUIRE(mdcPlanetEcliptic(when, 6, &lon, &lat, &dist) == 0);
        const double past = std::remainder(lon - 11 * (M_PI / 6), 2 * M_PI) * kArcsecPerRad;
        INFO(Str("station %.4f\" past the boundary", past));
        CHECK((past > 0.1 && past < 0.5));
    }
    SECTION("Pluto 1823, Chiron 2028, Mercury 2001: a station short of a boundary crosses nothing") {
        struct Miss {
            int body, year;
            unsigned month;
        };
        for (const Miss& m : {Miss{9, 1823, 12}, Miss{2002060, 2028, 1}, Miss{1, 2001, 6}}) {
            INFO(Str("body %d, %d-%02d", m.body, m.year, m.month));
            double when = 0, lon = 0, lat = 0, dist = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(at(m.year, m.month, 1) - 30 * 86400.0, m.body, &when, &kind) == 0);
            REQUIRE(mdcPlanetEcliptic(when, m.body, &lon, &lat, &dist) == 0);
            const double gap = std::fabs(std::remainder(lon, M_PI / 6)) * kArcsecPerRad;
            CHECK(gap < 150.0);
            Crossing c{};
            REQUIRE(mdcNextPlanetZodiacIngress(when - 10 * 86400.0, m.body, &c.when, &c.sign, &c.retrograde) == 0);
            CHECK(std::fabs(c.when - when) > 10 * 86400.0); // no crossing near the station
        }
    }
}

TEST_CASE("planets_zodiac_ingress_from_a_longitude_on_the_rounded_boundary", "[planets]") {
    // At these starts the longitude can round to the same double as a multiple of 30 deg.
    // A fused multiply-add can change the last bits of the distance to the boundary. In either
    // case the search must return a crossing strictly after the start.
    struct Case {
        double from;
        int body;
    };
    for (const Case& k : {Case{6505130551.1787758, 5}, Case{-108095679922.95404, 9}, Case{-98876416501.376312, 9}}) {
        INFO(Str("body %d from %.17g", k.body, k.from));
        double when = 0;
        int sign = 0, retro = 0;
        REQUIRE(mdcNextPlanetZodiacIngress(k.from, k.body, &when, &sign, &retro) == 0);
        CHECK(when > k.from);
    }
}

TEST_CASE("planets_zodiac_ingress_from_either_side_of_a_boundary", "[planets]") {
    // Bisect Mercury's 2025 entry into Aries to find adjacent representable TT instants where the
    // signed offset from 0 deg goes from negative to nonnegative. From the first, expect this
    // crossing within 1 s. From the second, expect the next crossing back into Pisces.
    namespace p = mdc::planets;
    p::Ingress first{};
    REQUIRE(p::NextZodiacIngress(p::kMercury, 2460730.5 - 2451545.0, first)); // from 2025-02-24 TT
    REQUIRE((first.sign == 0 && !first.retrograde));
    const auto offset = [](double tt) {
        p::Apparent a{};
        REQUIRE(p::ApparentEcliptic(p::kMercury, tt, a));
        return std::remainder(a.lonRad, 2 * M_PI); // signed distance from 0 deg
    };
    double lo = first.tt - 1.0 / 86400.0, hi = first.tt + 1.0 / 86400.0;
    REQUIRE(offset(lo) < 0);
    REQUIRE(offset(hi) >= 0);
    while (std::nextafter(lo, hi) < hi) {
        const double mid = 0.5 * (lo + hi);
        if (mid <= lo || mid >= hi) break;
        (offset(mid) < 0 ? lo : hi) = mid;
    }
    INFO(Str("before %.3g rad, after %.3g rad", offset(lo), offset(hi)));
    p::Ingress next{};
    REQUIRE(p::NextZodiacIngress(p::kMercury, lo, next));
    CHECK(std::fabs(next.tt - lo) * 86400.0 <= 1.0); // this crossing
    CHECK((next.sign == 0 && !next.retrograde));
    REQUIRE(p::NextZodiacIngress(p::kMercury, hi, next));
    CHECK(next.tt - hi > 20.0); // back into Pisces
    CHECK((next.sign == 11 && next.retrograde));
}

TEST_CASE("planets_api_contract", "[planets]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0; // 2026-10
    double lon = 0, lat = 0, dist = 0, rate = 0, when = 0;
    int kind = 0;
    MdcRetrogradeCycle c{};
    for (int body : {1, 2, 4, 5, 6, 7, 8, 9}) {
        INFO(Str("body %d", body));
        REQUIRE(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 0);
        CHECK(lon >= 0);
        CHECK(lon < 2 * M_PI);
        CHECK(std::fabs(lat) < 0.31);
        CHECK(dist > 0.2 * kAuKm);
        REQUIRE(mdcPlanetLongitudeRate(t, body, &rate) == 0);
        CHECK(std::fabs(rate) < 0.05);
        REQUIRE(mdcNextPlanetStation(t, body, &when, &kind) == 0);
        CHECK(when > t);
        CHECK((kind == 1 || kind == 2));
        double before = 0, after = 0;
        REQUIRE(mdcPlanetLongitudeRate(when - 86400.0, body, &before) == 0);
        REQUIRE(mdcPlanetLongitudeRate(when + 86400.0, body, &after) == 0);
        CHECK((kind == 1 ? before > 0 && after < 0 : before < 0 && after > 0));
        double next = 0;
        int kind2 = 0;
        REQUIRE(mdcNextPlanetStation(when + 60.0, body, &next, &kind2) == 0);
        CHECK(next > when + 60.0);
        CHECK(kind2 != kind); // stations alternate
        REQUIRE(mdcNextRetrogradeCycle(t, body, &c) == 0);
        CHECK(c.stationRetrograde > t);
        // A sign change: strictly after, the longitude crosses the boundary in the stated direction, and
        // the next one starts from the sign this one entered.
        int sign = 0, retro = 0;
        REQUIRE(mdcNextPlanetZodiacIngress(t, body, &when, &sign, &retro) == 0);
        CHECK(when > t);
        CHECK((sign >= 0 && sign < 12));
        CHECK((retro == 0 || retro == 1));
        double lonBefore = 0, lonAfter = 0;
        REQUIRE(mdcPlanetEcliptic(when - 600.0, body, &lonBefore, &lat, &dist) == 0);
        REQUIRE(mdcPlanetEcliptic(when + 600.0, body, &lonAfter, &lat, &dist) == 0);
        const double boundary = BoundaryOf(sign, retro);
        const double side = retro ? -1.0 : 1.0;
        CHECK(side * std::remainder(lonBefore - boundary, 2 * M_PI) < 0);
        CHECK(side * std::remainder(lonAfter - boundary, 2 * M_PI) > 0);
        CHECK(static_cast<int>(std::floor(lonAfter / (M_PI / 6))) == sign);
        REQUIRE(mdcPlanetLongitudeRate(when, body, &rate) == 0);
        CHECK((retro == 1) == (rate < 0));
        double nextIngress = 0;
        int sign2 = 0, retro2 = 0;
        REQUIRE(mdcNextPlanetZodiacIngress(when + 60.0, body, &nextIngress, &sign2, &retro2) == 0);
        CHECK(nextIngress > when + 60.0);
        CHECK((retro2 ? (sign2 + 1) % 12 : (sign2 + 11) % 12) == sign); // it leaves the sign just entered
        // Invalid input.
        CHECK(mdcNextPlanetZodiacIngress(nan, body, &when, &sign, &retro) == 5);
        CHECK(mdcNextPlanetZodiacIngress(t, body, nullptr, &sign, &retro) == 5);
        CHECK(mdcNextPlanetZodiacIngress(t, body, &when, nullptr, &retro) == 5);
        CHECK(mdcNextPlanetZodiacIngress(t, body, &when, &sign, nullptr) == 5);
        CHECK(mdcNextPlanetZodiacIngress(mdc::kMinSupportedTimeSeconds, body, &when, &sign, &retro) == 0);
        CHECK(mdcNextPlanetZodiacIngress(mdc::kMaxSupportedTimeSeconds - 1.0, body, &when, &sign, &retro) == 5);
        // From the instant just returned the answer may be that crossing again (strictly after), never
        // ArgumentRange.
        REQUIRE(mdcNextPlanetZodiacIngress(nextIngress, body, &when, &sign, &retro) == 0);
        CHECK(when > nextIngress);
        CHECK(mdcPlanetEcliptic(nan, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(1e30, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, nullptr, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, &lon, nullptr, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, &lon, &lat, nullptr) == 5);
        CHECK(mdcPlanetLongitudeRate(t, body, nullptr) == 5);
        CHECK(mdcNextPlanetStation(t, body, nullptr, &kind) == 5);
        CHECK(mdcNextPlanetStation(t, body, &when, nullptr) == 5);
        CHECK(mdcNextRetrogradeCycle(t, body, nullptr) == 5);
        CHECK(mdcNextPlanetStation(std::numeric_limits<double>::infinity(), body, &when, &kind) == 5);
        // The data covers the whole supported domain, light time and the rate's half-step included; a
        // station past its end is ArgumentRange.
        for (double edge : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
            CHECK(mdcPlanetEcliptic(edge, body, &lon, &lat, &dist) == 0);
            CHECK(mdcPlanetLongitudeRate(edge, body, &rate) == 0);
        }
        CHECK(mdcPlanetEcliptic(mdc::kMinSupportedTimeSeconds - 1.0, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(mdc::kMaxSupportedTimeSeconds + 1.0, body, &lon, &lat, &dist) == 5);
        CHECK(mdcNextPlanetStation(mdc::kMinSupportedTimeSeconds, body, &when, &kind) == 0);
        CHECK(mdcNextPlanetStation(mdc::kMaxSupportedTimeSeconds - 1.0, body, &when, &kind) == 5);
    }
    for (int body : {-1, 0, 3, 10, 199, 301, 399}) {
        CHECK(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetLongitudeRate(t, body, &rate) == 5);
        CHECK(mdcNextPlanetStation(t, body, &when, &kind) == 5);
        CHECK(mdcNextRetrogradeCycle(t, body, &c) == 5);
        int sign = 0, retro = 0;
        CHECK(mdcNextPlanetZodiacIngress(t, body, &when, &sign, &retro) == 5);
    }
}

// --- Chiron: JPL's small-body solution over its integration span, 1600-2500.

namespace {

constexpr double kChironDminAu = 7.4;

double Separation(const mdc::Vector3& v, double raDeg, double decDeg) {
    const double ra = raDeg / 180.0 * M_PI, dec = decDeg / 180.0 * M_PI;
    const mdc::Vector3 u{std::cos(dec) * std::cos(ra), std::cos(dec) * std::sin(ra), std::sin(dec)};
    const double cx = v.y * u.z - v.z * u.y, cy = v.z * u.x - v.x * u.z, cz = v.x * u.y - v.y * u.x;
    return std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), v.x * u.x + v.y * u.y + v.z * u.z) * kArcsecPerRad;
}

} // namespace

TEST_CASE("chiron_packed_series_reproduce_horizons", "[planets]") {
    // The series against its own source, Horizons' daily vectors, at 400 of the days.
    double worst = 0;
    for (const auto& v : horizons_chiron::kVectors) {
        mdc::Vector3 p;
        REQUIRE(mdc::planets::Barycentric(mdc::planets::kChiron, v.jdTdb, p));
        worst = std::fmax(worst, std::sqrt((p.x - v.x) * (p.x - v.x) + (p.y - v.y) * (p.y - v.y) + (p.z - v.z) * (p.z - v.z)));
    }
    WARN(Str("worst %.3e au = %.4f\" at %.1f au", worst, worst / kChironDminAu * kArcsecPerRad, kChironDminAu));
    CHECK(worst <= 0.005 / kArcsecPerRad * kChironDminAu); // the generator's tolerance
}

TEST_CASE("chiron_places_match_horizons", "[planets]") {
    // Compare astrometric ICRF positions over 1600-2500 (light time only) and apparent ecliptic
    // positions of date over 1962-2026 in the same frames as the planet comparisons.
    double s = 0, sd = 0, worst = 0;
    long n = 0;
    for (const auto& r : horizons_chiron::kAstrometric) {
        mdc::Vector3 v;
        REQUIRE(mdc::planets::Astrometric(mdc::planets::kChiron, r.jdTt - 2451545.0, v));
        const double sep = Separation(v, r.aDeg, r.bDeg);
        const double dist = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        s += sep * sep;
        sd += (dist - r.distAu) * (dist - r.distAu) * kAuKm * kAuKm;
        worst = std::fmax(worst, sep);
        ++n;
    }
    WARN(Str("astrometric: n %ld, RMS %.4f\" worst %.4f\", distance RMS %.1f km", n, std::sqrt(s / n), worst,
             std::sqrt(sd / n)));
    CHECK(n > 800);
    CHECK(std::sqrt(s / n) <= 0.013);
    CHECK(worst <= 0.06);
    CHECK(std::sqrt(sd / n) <= 30.0);
    double sl = 0, sb = 0, wl = 0, wb = 0;
    n = 0;
    for (const auto& r : horizons_chiron::kApparent) {
        mdc::planets::Apparent a{};
        REQUIRE(mdc::planets::ApparentEcliptic(mdc::planets::kChiron, r.jdTt - 2451545.0, a));
        const double dl = std::remainder(a.lonRad - r.aDeg / 180.0 * M_PI, 2 * M_PI) * kArcsecPerRad *
                          std::cos(r.bDeg / 180.0 * M_PI);
        const double db = (a.latRad - r.bDeg / 180.0 * M_PI) * kArcsecPerRad;
        sl += dl * dl;
        sb += db * db;
        wl = std::fmax(wl, std::fabs(dl));
        wb = std::fmax(wb, std::fabs(db));
        ++n;
    }
    WARN(Str("apparent: n %ld, lon RMS %.4f\" worst %.4f\", lat RMS %.4f\" worst %.4f\"", n, std::sqrt(sl / n), wl,
             std::sqrt(sb / n), wb));
    CHECK(n > 600);
    CHECK(std::sqrt(sl / n) <= 0.05);
    CHECK(wl <= 0.06);
    CHECK(std::sqrt(sb / n) <= 0.03);
    CHECK(wb <= 0.05);
}

TEST_CASE("chiron_stations_match_horizons", "[planets]") {
    // Stations timed from Horizons' hourly apparent longitudes in three windows: 1600-1607, 2019-2026,
    // 2492-2499 (tests/gen_horizons_chiron.py).
    double worst = 0, sum = 0;
    int n = 0;
    for (const auto& h : horizons_chiron::kStations) {
        double when = 0;
        int kind = 0;
        REQUIRE(mdcNextPlanetStation(EngineOfTt(h.jdTt - 2.0 - 2451545.0), 2002060, &when, &kind) == 0);
        CHECK(kind == h.kind);
        const double dt = (TtOf(when) + 2451545.0 - h.jdTt) * 86400.0;
        worst = std::fmax(worst, std::fabs(dt));
        sum += dt * dt;
        ++n;
    }
    WARN(Str("%d stations, RMS %.1f s, worst %.1f s", n, std::sqrt(sum / n), worst));
    CHECK(n >= 40);
    CHECK(worst <= 30.0);
}

TEST_CASE("chiron_api_contract", "[planets]") {
    constexpr int kChironNaif = 2002060;
    const double t = 26.8 * 365.25 * 86400.0; // 2026-10
    double lon = 0, lat = 0, dist = 0, rate = 0, when = 0;
    int kind = 0;
    REQUIRE(mdcPlanetEcliptic(t, kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(dist > 7.0 * kAuKm);
    REQUIRE(mdcPlanetLongitudeRate(t, kChironNaif, &rate) == 0);
    REQUIRE(mdcNextPlanetStation(t, kChironNaif, &when, &kind) == 0);
    double before = 0, after = 0;
    REQUIRE(mdcPlanetLongitudeRate(when - 86400.0, kChironNaif, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(when + 86400.0, kChironNaif, &after) == 0);
    CHECK((kind == 1 ? before > 0 && after < 0 : before < 0 && after > 0));
    MdcRetrogradeCycle c{};
    REQUIRE(mdcNextRetrogradeCycle(t, kChironNaif, &c) == 0);
    CHECK(c.stationRetrograde > t);
    CHECK(c.shadowStart < c.stationRetrograde);
    CHECK(c.stationRetrograde < c.stationDirect);
    CHECK(c.stationDirect < c.shadowEnd);
    CheckCycleDefinition(kChironNaif, c);
    // JPL's integration span, 1600-01-01 .. 2500-01-01 TDB: a day inside works, a day outside is
    // ArgumentRange, and so is a station search that would run past the end.
    const double start = 2305447.5 - 2451545.0, end = 2634166.5 - 2451545.0;
    CHECK(mdcPlanetEcliptic(EngineOfTt(start + 1.0), kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(mdcPlanetEcliptic(EngineOfTt(end - 1.0), kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(mdcPlanetEcliptic(EngineOfTt(start - 1.0), kChironNaif, &lon, &lat, &dist) == 5);
    CHECK(mdcPlanetEcliptic(EngineOfTt(end + 1.0), kChironNaif, &lon, &lat, &dist) == 5);
    CHECK(mdcPlanetLongitudeRate(EngineOfTt(start - 1.0), kChironNaif, &rate) == 5);
    CHECK(mdcNextPlanetStation(EngineOfTt(end - 1.0), kChironNaif, &when, &kind) == 5);
    CHECK(mdcNextRetrogradeCycle(EngineOfTt(end - 30.0), kChironNaif, &c) == 5);
    int sign = 0, retro = 0;
    CHECK(mdcNextPlanetZodiacIngress(EngineOfTt(start - 1.0), kChironNaif, &when, &sign, &retro) == 5);
    CHECK(mdcNextPlanetZodiacIngress(EngineOfTt(start), kChironNaif, &when, &sign, &retro) == 5); // light time
    CHECK(mdcNextPlanetZodiacIngress(EngineOfTt(start + 1.0), kChironNaif, &when, &sign, &retro) == 0);
    CHECK(mdcNextPlanetZodiacIngress(EngineOfTt(end - 1.0), kChironNaif, &when, &sign, &retro) == 5);
}
