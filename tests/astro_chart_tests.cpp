// Check the Ascendant, Midheaven and house cusps against their geometric definitions
// (src/astro/chart.h) on a sample of chart frames. Test the public functions mdcChartAngles
// and mdcHouseCusps separately.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/astro/chart.h"
#include "../src/astro/sidereal.h"
#include "../src/math/deltat.h"
#include "../src/math/nutation.h"
#include "../src/math/nutation2000b.h"
#include "goldens/swe_houses.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <limits>
#include <string>
#include <utility>

TEST_CASE("lot_of_fortune_owns_zero_altitude_and_reverses_at_night", "[astro][fortune]") {
    int day;
    for (double h : {-1e-14,-0.,0.,1e-14}) {
        CAPTURE(h);
        const double a = mdc::astro::LotOfFortune(5.5,2.,1.,h,day);
        CHECK(day==(h>=0 ? 1:0));
        CHECK(a==(h>=0 ? 6.5-2*kPi : 4.5));
        CHECK(mdc::astro::LotOfFortune(0.,2.,2.,h,day)==0);
        CHECK(mdc::astro::LotOfFortune(0.,kPi,0.,h,day)==kPi);
    }
}

TEST_CASE("fortune_reproduces_the_example_of_paulus", "[astro][fortune]") {
    // Chapter 23, a day birth: Sun 28 Pisces, Moon 28 Aquarius, Ascendant 11 Leo. The arc from the
    // Sun to the Moon is 330 degrees and the lot is 11 Cancer. The arc the other way, which he uses
    // at night and for the second lot, gives 11 Virgo.
    const double sun = (330+28)*kDeg, moon = (300+28)*kDeg, ascendant = (120+11)*kDeg;
    int day;
    CHECK(std::abs(mdc::astro::LotOfFortune(ascendant, moon, sun, .1, day)/kDeg - (90+11)) < 1e-12);
    CHECK(day == 1);
    CHECK(std::abs(mdc::astro::LotOfFortune(ascendant, moon, sun, -.1, day)/kDeg - (150+11)) < 1e-12);
    CHECK(day == 0);
}

TEST_CASE("fortune_uses_airless_solar_centre_and_eastern_chart_axis", "[astro][fortune]") {
    bool daylight=false,night=false;
    const auto check=[&](double t,double lon,double lat) {
        double x,a,h,m,b,r,u,s,alt,az,p;
        int day;
        REQUIRE(mdcParsFortunae(t,lon,lat,&x,&day)==0);
        REQUIRE(mdcSunHorizontal(t,lon,lat,&alt,&az)==0);
        REQUIRE(mdcChartAngles(t,lon,lat,&r,&a,&h)==0);
        REQUIRE(mdcMoonEcliptic(t,&m,&b,&u)==0);
        REQUIRE(mdcSunEcliptic(t,&s,&p)==0);
        CHECK(day==(alt>=0 ? 1:0));
        CHECK((x>=0 && x<2*kPi));
        const double arc=day ? m-s : s-m;
        CHECK(std::abs(std::remainder(x-a-arc,2*kPi))<2e-15);
        daylight |= day==1;
        night |= day==0;
        return day;
    };
    for (double t : {Eng(1700,1,1),0.,Eng(2026,6,21),Eng(2026,12,21)}) {
        for (double phi : {-kPi/2,-1.3,0.,.9,1.3,kPi/2}) {
            for(double lon : {-kPi,0.,1.,2*kPi}) check(t,lon,phi);
        }
        double rise,set;
        REQUIRE(mdcSunAltitudeCrossings(t,0,.7,0,&rise,&set)==0);
        REQUIRE((std::isfinite(rise) && std::isfinite(set)));
        CHECK(check(rise-1,0,.7)==0);
        CHECK(check(rise+1,0,.7)==1);
        CHECK(check(set-1,0,.7)==1);
        CHECK(check(set+1,0,.7)==0);
    }
    // At 80 N the eastern end of the intersection changes twice per
    // rotation. Bracket both switches and check the same chart rule.
    const double phi=80*kDeg;
    double r,a,m,d,e,ob,eps;
    REQUIRE(mdcChartAngles(0,0,phi,&r,&a,&m)==0);
    REQUIRE(mdcNutation(0,&d,&e,&ob,&eps)==0);
    const double h=std::asin(-std::cos(phi)*std::cos(eps)/(std::sin(phi)*std::sin(eps)));
    for (double theta : {h,kPi-h}) {
        double before,after;
        const double lon=std::remainder(theta-r,2*kPi);
        check(0,lon-.0001,phi);
        check(0,lon+.0001,phi);
        REQUIRE(mdcChartAngles(0,lon-.0001,phi,&a,&before,&m)==0);
        REQUIRE(mdcChartAngles(0,lon+.0001,phi,&a,&after,&m)==0);
        CHECK(std::abs(std::remainder(after-before,2*kPi))>3.);
    }
    CHECK((daylight && night));
    double x;
    int day;
    CHECK(mdcParsFortunae(0,0,0,nullptr,&day)==5);
    CHECK(mdcParsFortunae(0,0,0,&x,nullptr)==5);
    for (double bad : {1e20,-1e20,std::nan("")}) {
        CHECK(mdcParsFortunae(bad,0,0,&x,&day)==5);
        CHECK(mdcParsFortunae(0,bad,0,&x,&day)==5);
        CHECK(mdcParsFortunae(0,0,bad,&x,&day)==5);
    }
}

TEST_CASE("house_assignment_follows_each_cusp_and_the_zero_wrap", "[astro][houses]") {
    std::array<double,12> c{};
    int house;
    for (int shift=0;shift<12;++shift) {
        for (int i=0;i<12;++i) c[i]=((i+shift)%12)*kPi/6;
        for (int i=0;i<12;++i) {
            CAPTURE(shift,i);
            REQUIRE(mdcHouseOfLongitude(c[i],c.data(),&house)==0);
            CHECK(house==i+1);
            REQUIRE(mdcHouseOfLongitude(std::nextafter(c[i],-1.),c.data(),&house)==0);
            CHECK(house==(i+11)%12+1);
            REQUIRE(mdcHouseOfLongitude(std::nextafter(c[i],7.),c.data(),&house)==0);
            CHECK(house==i+1);
        }
        REQUIRE(mdcHouseOfLongitude(2*kPi,c.data(),&house)==0);
        CHECK(house==(12-shift)%12+1);
        REQUIRE(mdcHouseOfLongitude(-kPi,c.data(),&house)==0);
        CHECK(house==(18-shift)%12+1);
    }
}

TEST_CASE("house_assignment_rejects_bad_arrays_and_accepts_narrow_arcs", "[astro][houses]") {
    int h;
    std::array<double,12> c{};
    for (int i=0;i<12;++i) c[i]=i*kPi/6;
    CHECK(mdcHouseOfLongitude(0,nullptr,&h)==5);
    CHECK(mdcHouseOfLongitude(0,c.data(),nullptr)==5);
    for (double bad : {-4.,7.,std::nan(""),std::numeric_limits<double>::infinity()}) {
        CHECK(mdcHouseOfLongitude(bad,c.data(),&h)==5);
        for (int i : {0,5,11}) {
            auto copy=c;
            copy[i]=bad;
            CHECK(mdcHouseOfLongitude(0,copy.data(),&h)==5);
        }
    }
    for (int i=0;i<12;++i) {
        auto copy=c;
        copy[i]=copy[(i+1)%12];
        CHECK(mdcHouseOfLongitude(0,copy.data(),&h)==5);
        copy=c;
        std::swap(copy[i],copy[(i+1)%12]);
        CHECK(mdcHouseOfLongitude(0,copy.data(),&h)==5);
    }
    c[11]=2*kPi;
    CHECK(mdcHouseOfLongitude(.1,c.data(),&h)==5);
    c[11]=std::nextafter(2*kPi,0.);
    REQUIRE(mdcHouseOfLongitude(c[11],c.data(),&h)==0);
    CHECK(h==12);
    c[11]=-.125;
    REQUIRE(mdcHouseOfLongitude(-.125,c.data(),&h)==0);
    CHECK(h==12);
    REQUIRE(mdcHouseOfLongitude(-.25,c.data(),&h)==0);
    CHECK(h==11);
    c[10]=std::nextafter(c[11],-1.);
    REQUIRE(mdcHouseOfLongitude(c[10],c.data(),&h)==0);
    CHECK(h==11);
    REQUIRE(mdcHouseOfLongitude(c[11],c.data(),&h)==0);
    CHECK(h==12);
    c[10]=2*kPi-.125;
    CHECK(mdcHouseOfLongitude(c[11],c.data(),&h)==5);
}

TEST_CASE("house_assignment_matches_a_signed_longitude_partition", "[astro][houses]") {
    // Keep an independent cut at -pi. Sort in this frame so the two
    // sides of a negative cusp never need an added turn for comparison.
    for (int sys : {0,1,2}) for (double lat : {-1.4,-.1,.9,1.4}) {
        int used,house;
        double c[12];
        REQUIRE(mdcHouseCusps(0,.71,lat,sys,.28,c,&used)==0);
        std::array<std::pair<double,int>,12> ordered{};
        for (int i=0;i<12;++i) {
            if (c[i]>=kPi) c[i]-=2*kPi;
            ordered[i]={c[i],i+1};
        }
        std::sort(ordered.begin(),ordered.end());
        for (double v : c) for (double x : {std::nextafter(v,-4.),v,std::nextafter(v,4.)}) {
            int expected=ordered.back().second;
            for (auto chord : ordered) if (chord.first<=x) expected=chord.second;
            REQUIRE(mdcHouseOfLongitude(x,c,&house)==0);
            CHECK(house==expected);
        }
    }
}

TEST_CASE("house_assignment_preserves_the_system_used", "[astro][houses]") {
    for(int sys : {0,1,2}) for(double lat : {-80*kDeg,0.,51*kDeg,80*kDeg}) {
        int used,h;
        double c[12];
        REQUIRE(mdcHouseCusps(0,.71,lat,sys,.28,c,&used)==0);
        CHECK(used==(sys==0 && std::abs(lat)>70*kDeg ? 1 : sys));
        for(int k=0;k<12;++k) {
            REQUIRE(mdcHouseOfLongitude(c[k],c,&h)==0);
            CHECK(h==k+1);
        }
    }
}

namespace {
constexpr double kTwoPi = 2 * kPi; // kPi, kDeg: test_helpers.h
using mdc::astro::HouseSystem;

double Wrap(double r) {
    double w = std::fmod(r, kTwoPi);
    return w < 0 ? w + kTwoPi : w;
}
double Diff(double a, double b) { // a - b in [-pi, pi]
    return std::remainder(a - b, kTwoPi);
}

struct Equatorial {
    double ra, dec;
};
Equatorial OfEcliptic(double lam, double eps) {
    return {std::atan2(std::sin(lam) * std::cos(eps), std::cos(lam)),
            std::asin(std::sin(lam) * std::sin(eps))};
}
// Altitude sine and hour angle of the ecliptic point lam for the frame.
double SinAltitude(double lam, double ramc, double eps, double lat) {
    const Equatorial q = OfEcliptic(lam, eps);
    return std::sin(lat) * std::sin(q.dec) + std::cos(lat) * std::cos(q.dec) * std::cos(ramc - q.ra);
}
double HourAngle(double lam, double ramc, double eps) {
    return Diff(ramc, OfEcliptic(lam, eps).ra);
}
double SemiDiurnalArc(double dec, double lat) {
    return std::acos(std::fmax(-1.0, std::fmin(1.0, -std::tan(lat) * std::tan(dec))));
}

// For each of three obliquities, sample latitude at the caller's step, including both poles. The
// obliquities are the IAU 2006 mean obliquity at -2000, J2000 and +3000, the supported domain's
// ends and epoch.
// At each latitude, sample the right ascension of the meridian (RAMC) in 7.3 deg steps
// from 0 up to but excluding 360 deg.
const double kEps[] = {23.925 * kDeg, 23.4393 * kDeg, 23.310 * kDeg};
template <typename F> void ForFrames(double latStepDeg, F f) {
    for (double eps : kEps)
        for (int i = 0;; ++i) {
            const double latDeg = std::fmin(-90.0 + i * latStepDeg, 90.0);
            for (double ramcDeg = 0.0; ramcDeg < 360.0; ramcDeg += 7.3)
                f(ramcDeg * kDeg, eps, latDeg * kDeg);
            if (latDeg >= 90.0) break;
        }
}

// Each sweep records the frame with the largest error or the first rule violation.
struct Sweep {
    double worst = 0;
    std::string where;
    int frames = 0, violations = 0;
    void Measure(double v, double ramc, double eps, double lat) {
        ++frames;
        if (v > worst || where.empty()) {
            worst = std::fmax(worst, v);
            where = Str("ramc %.2f deg, eps %.4f deg, lat %.2f deg", ramc / kDeg, eps / kDeg, lat / kDeg);
        }
    }
    void Require(bool ok, double ramc, double eps, double lat) {
        if (ok) return;
        if (violations++ == 0)
            where = Str("first violation at ramc %.2f deg, eps %.4f deg, lat %.2f deg", ramc / kDeg,
                        eps / kDeg, lat / kDeg);
    }
};
} // namespace

TEST_CASE("astro_midheaven_is_the_ecliptic_point_on_the_upper_meridian", "[astro]") {
    // The Midheaven lies on the upper meridian, where the hour angle is zero.
    Sweep hour, range;
    ForFrames(15.0, [&](double ramc, double eps, double lat) {
        const double mc = mdc::astro::MidheavenLongitude(ramc, eps);
        hour.Measure(std::fabs(HourAngle(mc, ramc, eps)), ramc, eps, lat);
        range.Require(mc >= 0.0 && mc < kTwoPi, ramc, eps, lat);
    });
    INFO(hour.where);
    CHECK(hour.worst < 1e-14);
    INFO(range.where);
    CHECK(range.violations == 0);
}

TEST_CASE("astro_ascendant_is_the_ecliptic_point_rising_on_the_eastern_horizon", "[astro]") {
    // At every latitude the Ascendant lies on the horizon (altitude 0) on its eastern, rising
    // half (hour angle in (-pi, 0)), so (Asc - MC) mod 2pi is in (0, pi); an exact pole also
    // allows pi.
    Sweep alt, east, closedForm;
    int polarFlips = 0;
    ForFrames(0.7, [&](double ramc, double eps, double lat) {
        const double asc = mdc::astro::AscendantLongitude(ramc, eps, lat);
        const double mc = mdc::astro::MidheavenLongitude(ramc, eps);
        alt.Measure(std::fabs(SinAltitude(asc, ramc, eps, lat)), ramc, eps, lat);
        // At a pole the meridian is degenerate. When the MC lies on the horizon,
        // the Ascendant can be exactly pi away.
        const bool pole = std::fabs(lat) == kPi / 2;
        east.Require(HourAngle(asc, ramc, eps) < 1e-12 && Wrap(asc - mc) > 0.0 &&
                         (Wrap(asc - mc) < kPi || (pole && Wrap(asc - mc) <= kPi)),
                     ramc, eps, lat);
        // Outside the polar circles this is the textbook closed form
        // tan(Asc) = -cos(RAMC) / (sin(RAMC) cos(eps) + tan(lat) sin(eps)); inside them the closed
        // form's root is the Descendant for part of each day, and the definition picks the other.
        const double closed = Wrap(
            std::atan2(std::cos(ramc), -(std::sin(ramc) * std::cos(eps) + std::tan(lat) * std::sin(eps))));
        if (std::fabs(lat) < kPi / 2 - eps - 1e-9)
            closedForm.Measure(std::fabs(Diff(asc, closed)), ramc, eps, lat);
        else if (std::fabs(Diff(asc, closed)) > 1.0)
            ++polarFlips;
    });
    WARN(Str(
        "Ascendant: sin(altitude) <= %.2e over %d frames; agrees with the closed form to %.2e outside the "
        "polar circles; %d polar frames where the closed form gives the Descendant",
        alt.worst, alt.frames, closedForm.worst, polarFlips));
    INFO(alt.where);
    CHECK(alt.worst < 1e-12);
    INFO(east.where);
    CHECK(east.violations == 0);
    INFO(closedForm.where);
    CHECK(closedForm.worst < 1e-12);
    CHECK(polarFlips > 0); // the grid does reach the regime the definition exists for
}

TEST_CASE("astro_placidus_cusps_trisect_their_semi_arcs", "[astro]") {
    // Placidus cusps 11 and 12 lie 1/3 and 2/3 of their semi-diurnal arcs east of the meridian.
    // Cusps 2 and 3 have covered 2/3 and 1/3 of their semi-nocturnal arcs since the lower meridian.
    // Cusps 1 and 10 coincide with the Ascendant and Midheaven. The twelve cusps follow one
    // another in order around the circle, with opposite cusps pi apart.
    Sweep fraction, structure;
    ForFrames(0.5, [&](double ramc, double eps, double lat) {
        if (std::fabs(lat) >= kPi / 2 - eps) return; // Placidus is undefined there (fallback test)
        std::array<double, 12> c{};
        const HouseSystem used = mdc::astro::HouseCusps(HouseSystem::Placidus, ramc, eps, lat, 0.0, c);
        const auto above = [&](double lam) {
            const Equatorial q = OfEcliptic(lam, eps);
            return -HourAngle(lam, ramc, eps) / SemiDiurnalArc(q.dec, lat);
        };
        const auto below = [&](double lam) {
            const Equatorial q = OfEcliptic(lam, eps);
            return Diff(ramc + kPi, q.ra) / (kPi - SemiDiurnalArc(q.dec, lat));
        };
        fraction.Measure(
            std::fmax(std::fmax(std::fabs(above(c[10]) - 1.0 / 3.0), std::fabs(above(c[11]) - 2.0 / 3.0)),
                      std::fmax(std::fabs(below(c[1]) - 2.0 / 3.0), std::fabs(below(c[2]) - 1.0 / 3.0))),
            ramc, eps, lat);
        bool ok = used == HouseSystem::Placidus && c[0] == mdc::astro::AscendantLongitude(ramc, eps, lat) &&
                  c[9] == mdc::astro::MidheavenLongitude(ramc, eps);
        double total = 0;
        for (int i = 0; i < 12; ++i) {
            if (i < 6) ok = ok && std::fabs(Diff(c[i + 6], c[i] + kPi)) < 1e-15;
            const double span = Wrap(c[(i + 1) % 12] - c[i]);
            ok = ok && span > 0.0;
            total += span;
        }
        structure.Require(ok && std::fabs(total - kTwoPi) < 1e-12, ramc, eps, lat);
    });
    WARN(Str("Placidus semi-arc fractions: worst %.2e over %d frames", fraction.worst, fraction.frames));
    INFO(fraction.where);
    CHECK(fraction.worst < 1e-11);
    INFO(structure.where);
    CHECK(structure.violations == 0);
}

TEST_CASE("astro_placidus_at_the_equator_is_equal_division_of_right_ascension", "[astro]") {
    // At the equator each semi-arc is pi/2. The right ascensions of cusps 11, 12, 2 and 3
    // are 30, 60, 120 and 150 deg ahead of RAMC, respectively.
    Sweep err;
    for (double eps : kEps)
        for (double ramcDeg = 0.0; ramcDeg < 360.0; ramcDeg += 11.0) {
            const double ramc = ramcDeg * kDeg;
            std::array<double, 12> c{};
            mdc::astro::HouseCusps(HouseSystem::Placidus, ramc, eps, 0.0, 0.0, c);
            const double ra[] = {30.0, 60.0, 120.0, 150.0};
            const int cusp[] = {10, 11, 1, 2};
            for (int k = 0; k < 4; ++k)
                err.Measure(
                    std::fabs(Diff(c[cusp[k]], mdc::astro::MidheavenLongitude(ramc + ra[k] * kDeg, eps))),
                    ramc, eps, 0.0);
        }
    INFO(err.where);
    CHECK(err.worst < 1e-12);
}

TEST_CASE("astro_porphyry_trisects_the_quadrants", "[astro]") {
    // Porphyry divides each quadrant into three equal arcs of ecliptic longitude.
    Sweep thirds, structure;
    ForFrames(1.5, [&](double ramc, double eps, double lat) {
        std::array<double, 12> c{};
        const HouseSystem used = mdc::astro::HouseCusps(HouseSystem::Porphyry, ramc, eps, lat, 0.0, c);
        // Cusp 4 is the IC (MC + pi) and houses 7-12 are houses 1-6 plus pi: without these, any
        // cusp 4 would satisfy the trisection, which divides by its own quadrant.
        bool ok = used == HouseSystem::Porphyry && c[0] == mdc::astro::AscendantLongitude(ramc, eps, lat) &&
                  c[9] == mdc::astro::MidheavenLongitude(ramc, eps) && std::fabs(Diff(c[3], c[9] + kPi)) < 1e-15;
        for (int i = 0; i < 6; ++i)
            ok = ok && std::fabs(Diff(c[i + 6], c[i] + kPi)) < 1e-15;
        structure.Require(ok, ramc, eps, lat);
        const double lower = Wrap(c[3] - c[0]) / 3, upper = Wrap(c[0] - c[9]) / 3;
        double e = 0;
        for (int k = 0; k < 3; ++k)
            e = std::fmax(e, std::fmax(std::fabs(Wrap(c[k + 1] - c[k]) - lower),
                                       std::fabs(Wrap(c[(k + 10) % 12] - c[k + 9]) - upper)));
        thirds.Measure(e, ramc, eps, lat);
    });
    INFO(thirds.where);
    CHECK(thirds.worst < 1e-14);
    INFO(structure.where);
    CHECK(structure.violations == 0);
}

TEST_CASE("astro_whole_sign_houses_are_the_signs_from_the_rising_one", "[astro]") {
    // Cusp 1 starts the sign containing the Ascendant, counting signs from signOrigin.
    // The remaining cusps follow at 30 deg intervals.
    Sweep rule;
    for (double origin : {0.0, 24.1 * kDeg, -0.4, 6.0})
        ForFrames(5.0, [&](double ramc, double eps, double lat) {
            std::array<double, 12> c{};
            const HouseSystem used =
                mdc::astro::HouseCusps(HouseSystem::WholeSign, ramc, eps, lat, origin, c);
            const double asc = mdc::astro::AscendantLongitude(ramc, eps, lat);
            const double k = Wrap(c[0] - origin) / (kPi / 6);
            bool ok = used == HouseSystem::WholeSign && Wrap(asc - c[0]) < kPi / 6 + 1e-15 &&
                      std::fabs(k - std::round(k)) < 1e-12;
            for (int i = 1; i < 12; ++i)
                ok = ok && std::fabs(Diff(c[i], c[0] + i * kPi / 6)) < 1e-14;
            rule.Require(ok, ramc, eps, lat);
        });
    INFO(rule.where);
    CHECK(rule.violations == 0);
}

TEST_CASE("astro_whole_sign_cusps_are_the_exact_starts_of_the_twelve_signs", "[astro]") {
    // mdcZodiacPosition must place every cusp at the very start of its own sign, not at the end of
    // the sign before. The last bit of the longitude decides this.
    struct Zodiac { int system, model; };
    long wrong = 0, cusps = 0;
    for (const Zodiac z : {Zodiac{MDC_ZODIAC_TROPICAL, 0}, Zodiac{MDC_ZODIAC_SIDEREAL, MDC_AYANAMSA_LAHIRI},
                           Zodiac{MDC_ZODIAC_SIDEREAL, MDC_AYANAMSA_FAGAN_BRADLEY},
                           Zodiac{MDC_ZODIAC_SIDEREAL, MDC_AYANAMSA_KRISHNAMURTI},
                           Zodiac{MDC_ZODIAC_SIDEREAL, MDC_AYANAMSA_RAMAN}}) {
        for (int i = 0; i < 1000; ++i) {
            const double t = (i - 800) * 157766399.7, lat = std::remainder(i * 0.7, 3.0);
            double origin = 0, ramc, asc, mc, c[12], offset, width;
            int used, rising, sign;
            if (z.system == MDC_ZODIAC_SIDEREAL) REQUIRE(mdcAyanamsa(t, z.model, &origin) == 0);
            REQUIRE(mdcChartAngles(t, 0.3, lat, &ramc, &asc, &mc) == 0);
            REQUIRE(mdcZodiacPosition(t, asc, z.system, z.model, &rising, &offset, &width) == 0);
            REQUIRE(mdcHouseCusps(t, 0.3, lat, 2, origin, c, &used) == 0);
            for (int k = 0; k < 12; ++k, ++cusps) {
                REQUIRE(mdcZodiacPosition(t, c[k], z.system, z.model, &sign, &offset, &width) == 0);
                wrong += sign != (rising + k) % 12 || offset != 0;
            }
        }
    }
    INFO(wrong << " of " << cusps << " cusps");
    CHECK(wrong == 0);
}

TEST_CASE("astro_placidus_falls_back_to_porphyry_where_it_is_undefined", "[astro]") {
    // At |lat| >= pi/2 - eps some ecliptic points never rise or set, so Placidus
    // falls back to Porphyry.
    const double eps = 23.4393 * kDeg, edge = kPi / 2 - eps;
    std::array<double, 12> c{}, p{};
    for (double sgn : {1.0, -1.0}) {
        CHECK(mdc::astro::HouseCusps(HouseSystem::Placidus, 1.0, eps, sgn * std::nextafter(edge, 0.0), 0.0,
                                     c) == HouseSystem::Placidus);
        for (double lat : {edge, edge + 1e-9, 1.3, kPi / 2}) {
            CHECK(mdc::astro::HouseCusps(HouseSystem::Placidus, 1.0, eps, sgn * lat, 0.0, c) ==
                  HouseSystem::Porphyry);
            mdc::astro::HouseCusps(HouseSystem::Porphyry, 1.0, eps, sgn * lat, 0.0, p);
            CHECK(c == p);
        }
    }
}

TEST_CASE("astro_chart_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0, lon = -74.006 * kDeg, lat = 40.7128 * kDeg;
    double ramc, asc, mc, dpsi, deps, mobl, tobl;
    REQUIRE(mdcChartAngles(t, lon, lat, &ramc, &asc, &mc) == 0);
    // Local angle = ERA - equation of the origins + longitude. The chart uses position
    // nutation and LAST uses mdcNutation's IAU 2000B. Only the two origin terms survive
    // subtraction, with both nutation components entering the rotation.
    const double ut = (t - 64.0) / 86400.0, tt = mdc::TerrestrialTimeDays(ut);
    const double era = mdc::astro::EarthRotationAngle(ut);
    REQUIRE(mdcNutation(t, &dpsi, &deps, &mobl, &tobl) == 0);
    double clockDpsi, clockDeps;
    mdc::Nutation2000BFull(tt, clockDpsi, clockDeps);
    CHECK(dpsi == clockDpsi * mdc::kArcsecToRad);
    CHECK(deps == clockDeps * mdc::kArcsecToRad);
    const double clockEo = mdc::astro::EquationOfOrigins(tt, clockDpsi, clockDeps);
    double posDpsi, posDeps;
    mdc::PositionNutation(tt, posDpsi, posDeps);
    const double chartEo = mdc::astro::EquationOfOrigins(tt, posDpsi, posDeps);
    // The two models must differ enough at this instant for the checks below to distinguish them.
    REQUIRE(std::fabs(clockEo - chartEo) > 1e-11);
    const auto checkMeridian = [&](double longitude, double r) {
        double sec;
        REQUIRE(mdcLast(t, longitude, &sec) == 0);
        const double last = sec / 86400.0 * kTwoPi;
        CHECK(std::fabs(Diff(r, era - chartEo + longitude)) < 1e-11);
        CHECK(std::fabs(Diff(last, era - clockEo + longitude)) < 1e-11);
        CHECK(std::fabs(Diff(r - last, clockEo - chartEo)) < 1e-11);
    };
    checkMeridian(lon, ramc);
    const double eps = mobl + posDeps * mdc::kArcsecToRad;
    CHECK(asc == mdc::astro::AscendantLongitude(ramc, eps, lat));
    CHECK(mc == mdc::astro::MidheavenLongitude(ramc, eps));
    for (double v : {ramc, asc, mc})
        CHECK_THAT(v, InRange(0.0, kTwoPi));
    // RAMC wraps like LAST at -179.9, -73.5 and 359 deg. When GAST + longitude is just below zero
    // and adding 2pi rounds to 2pi, RAMC must be 0.
    {
        double r, a, m;
        for (double lonDeg : {-179.9, -73.5, 359.0}) {
            REQUIRE(mdcChartAngles(t, lonDeg * kDeg, lat, &r, &a, &m) == 0);
            checkMeridian(lonDeg * kDeg, r);
            CHECK_THAT(r, InRange(0.0, kTwoPi));
        }
        const double g = mdc::astro::Gast2006(ut, tt, posDpsi, posDeps);
        REQUIRE(g < kPi);
        REQUIRE(mdcChartAngles(t, -std::nextafter(g, 4.0), lat, &r, &a, &m) == 0);
        CHECK(r == 0.0);
    }

    std::array<double, 12> c{};
    int used = -1;
    for (int system : {0, 1}) {
        REQUIRE(mdcHouseCusps(t, lon, lat, system, 0.0, c.data(), &used) == 0);
        CHECK(used == system);
        CHECK(c[0] == asc);
        CHECK(c[9] == mc);
    }
    REQUIRE(mdcHouseCusps(t, lon, lat, 2, 24.0 * kDeg, c.data(), &used) == 0);
    CHECK(used == 2);
    // Tromso: Placidus falls back, and says so.
    REQUIRE(mdcHouseCusps(t, 18.9560 * kDeg, 69.6496 * kDeg, 0, 0.0, c.data(), &used) == 0);
    CHECK(used == 1);
    // Both poles are valid locations, as everywhere in the library.
    for (double plat : {kPi / 2, -kPi / 2}) {
        CHECK(mdcChartAngles(t, lon, plat, &ramc, &asc, &mc) == 0);
        CHECK(mdcHouseCusps(t, lon, plat, 0, 0.0, c.data(), &used) == 0);
        CHECK(used == 1);
    }

    // validation: the surface rules of docs/api.md
    CHECK(mdcChartAngles(nan, lon, lat, &ramc, &asc, &mc) == 5);
    CHECK(mdcChartAngles(t, 7.0, lat, &ramc, &asc, &mc) == 5);
    CHECK(mdcChartAngles(t, lon, 1.6, &ramc, &asc, &mc) == 5);
    CHECK(mdcChartAngles(t, lon, lat, nullptr, &asc, &mc) == 5);
    CHECK(mdcChartAngles(t, lon, lat, &ramc, nullptr, &mc) == 5);
    CHECK(mdcChartAngles(t, lon, lat, &ramc, &asc, nullptr) == 5);
    CHECK(mdcHouseCusps(1e30, lon, lat, 0, 0.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, nan, lat, 0, 0.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, -1.6, 0, 0.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, -1, 0.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, 3, 0.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, 2, nan, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, 0, 7.0, c.data(), &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, 0, 0.0, nullptr, &used) == 5);
    CHECK(mdcHouseCusps(t, lon, lat, 0, 0.0, c.data(), nullptr) == 5);
}

TEST_CASE("astro_house_math_matches_swiss_ephemeris_on_its_own_frame", "[astro]") {
    // Use Swiss Ephemeris's ARMC and true obliquity to isolate the house calculations.
    // Compare all twelve cusps and the Placidus fallback for each row in goldens/swe_houses.h.
    // tests/gen_swe_houses.py generates the rows for 12 instants, 16 places and 3 house systems.
    double worst = 0;
    int mismatchedFallback = 0;
    std::string where;
    for (const auto& r : swe_houses::kRows) {
        std::array<double, 12> c{};
        const HouseSystem used = mdc::astro::HouseCusps(static_cast<HouseSystem>(r.system), r.armc * kDeg,
                                                        r.eps * kDeg, r.lat * kDeg, 0.0, c);
        mismatchedFallback += static_cast<int>(used) != (r.fallback ? 1 : r.system);
        for (int k = 0; k < 12; ++k) {
            const double d = std::fabs(Diff(c[k], r.cusps[k] * kDeg)) / kDeg * 3600.0;
            if (d > worst) {
                worst = d;
                where = Str("JD %.3f UT, lat %.2f, system %d, cusp %d", r.jdUt, r.lat, r.system, k + 1);
            }
        }
    }
    INFO(Str("worst %.4f\" at %s", worst, where.c_str()));
    CHECK(worst < 0.01);
    CHECK(mismatchedFallback == 0);
}

TEST_CASE("astro_chart_frame_matches_swiss_ephemeris_1850_2050", "[astro]") {
    // Compare the public API's chart angles, cusps and fallback with Swiss Ephemeris at the
    // five sampled dates in 1850-2050 (1899, 1975, 2000, 2026 and 2049). Outside that interval,
    // report the largest difference between chart RAMC and Swiss ARMC without asserting a limit:
    // there Swiss Ephemeris uses its long-term sidereal time rather than IAU 2006.
    // tests/astro_tests.cpp checks GAST and the equation of the origins against SOFA separately.
    double worstCusp = 0, worstArmc = 0, farArmc = 0;
    for (const auto& r : swe_houses::kRows) {
        const double t = (r.jdUt - 2451545.0) * 86400.0 + 64.0, lon = r.lon * kDeg, lat = r.lat * kDeg;
        const double year = 2000.0 + (r.jdUt - 2451545.0) / 365.25;
        double ramc, asc, mc;
        REQUIRE(mdcChartAngles(t, lon, lat, &ramc, &asc, &mc) == 0);
        const double dArmc = std::fabs(Diff(ramc, r.armc * kDeg)) / kDeg * 3600.0;
        if (year < 1850 || year > 2050) {
            farArmc = std::fmax(farArmc, dArmc);
            continue;
        }
        std::array<double, 12> c{};
        int used = -1;
        REQUIRE(mdcHouseCusps(t, lon, lat, r.system, 0.0, c.data(), &used) == 0);
        INFO(Str("JD %.5f UT, lat %.4f lon %.4f, system %d", r.jdUt, r.lat, r.lon, r.system));
        CHECK(used == (r.fallback ? 1 : r.system));
        for (int k = 0; k < 12; ++k)
            worstCusp = std::fmax(worstCusp, std::fabs(Diff(c[k], r.cusps[k] * kDeg)) / kDeg * 3600.0);
        worstCusp = std::fmax(
            worstCusp,
            std::fmax(std::fabs(Diff(asc, r.asc * kDeg)), std::fabs(Diff(mc, r.mc * kDeg))) / kDeg * 3600.0);
        worstArmc = std::fmax(worstArmc, dArmc);
    }
    WARN(Str("vs Swiss Ephemeris 1850-2050: cusps/angles worst %.4f\", ARMC worst %.4f\"; outside it ARMC "
             "differs by up to %.0f\" (Swiss Ephemeris's long-term sidereal time)",
             worstCusp, worstArmc, farArmc));
    CHECK(worstCusp < 0.05);
    CHECK(worstArmc < 0.01);
}
