// Unit tests for src/math/transform.cpp: GMST, local sidereal time, ecliptic to equatorial.
#include "testing.h"
#include "../src/core.h"
#include "../src/math/transform.h"
#include "../src/math/utils.h"

using namespace mdc;

using Catch::Matchers::WithinAbs;

TEST_CASE("parallactic_angle_from_independent_equatorial_station_vector", "[transform]") {
    int up=0, down=0;
    for (double t : {Eng(1900,1,1), 0., Eng(2026,3,20,12), Eng(2100,1,1)}) {
        double ra, dec, r;
        REQUIRE(mdcMoonEquatorial(t,&ra,&dec,&r) == 0);
        for (double phi : {-kPi/2,-1.3,-.6,0.,.75,1.3,kPi/2}) {
            for (double lon : {-kPi,-1.1,0.,.5,2*kPi}) {
                CAPTURE(t,phi,lon);
                double q;
                REQUIRE(mdcMoonParallacticAngle(t,lon,phi,&q) == 0);
                REQUIRE((-kPi < q && q <= kPi));
                if (std::abs(phi)==kPi/2) {
                    CHECK(q == (phi>0 ? 0 : kPi));
                    continue;
                }
                const double s=std::sin(phi), c=std::cos(phi), f=1/298.257223563, e2=f*(2-f);
                const double n=6378.137/std::sqrt(1-e2*s*s);
                const double h=core::LocalMeridian(t,lon)-ra;
                const double x=r*std::cos(dec)*std::cos(h)-n*c;
                const double y=r*std::cos(dec)*std::sin(h);
                const double z=r*std::sin(dec)-n*(1-e2)*s;
                const double H=std::atan2(y,x), D=std::atan2(z,std::hypot(x,y));
                const double expected=std::atan2(c*std::sin(H),s*std::cos(D)-c*std::sin(D)*std::cos(H));
                CHECK(std::abs(std::remainder(q-expected,2*kPi)) < 1e-10);
                if (x*c+z*s > 0) ++up; else ++down;
            }
        }
    }
    CHECK((up>0 && down>0));
}

TEST_CASE("parallactic_angle_is_undefined_at_nadir", "[transform]") {
    const double t=Eng(2026,1,1);
    double ra,dec,r;
    REQUIRE(mdcMoonEquatorial(t,&ra,&dec,&r) == 0);
    const double lon=std::remainder(ra-core::LocalMeridian(t,0)+kPi,2*kPi);
    double lat=-dec;
    for (int i=0; i<5; ++i) {
        double alt, az;
        REQUIRE(mdcMoonHorizontal(t,lon,lat,&alt,&az) == 0);
        lat -= (alt+kPi/2)*std::cos(az);
    }
    double q;
    REQUIRE(mdcMoonParallacticAngle(t,lon,lat,&q) == 0);
    CHECK(std::isnan(q));
    REQUIRE(mdcMoonParallacticAngle(t,lon,lat-1e-7,&q) == 0);
    CHECK(std::isfinite(q));
}

static double Cy(double engSeconds) {
    return engSeconds / (86400.0 * 36525.0);
}

TEST_CASE("transform_gmst_matches_published_j2000_value", "[transform]") {
    // Engine time +64 s corresponds to 2000-01-01 12:00 UT1.
    // Check GMST against the IAU 1982 value of 67310.548 s with a tolerance of 0.005 s.
    CHECK_THAT(GlobalStellarTime(Cy(64.0)), WithinAbs(67310.548, 0.005));
}

TEST_CASE("transform_gmst_daily_advance_is_sidereal", "[transform]") {
    // GMST advances 86636.555/86400 of itself per solar day: +236.5554 s (mod 86400).
    for (double t0 : {Eng(2020, 1, 1), Eng(2026, 9, 2), Eng(1997, 10, 10)}) {
        const double a = GlobalStellarTime(Cy(t0));
        const double b = GlobalStellarTime(Cy(t0 + 86400.0));
        CHECK_THAT(norm(b - a, 86400.0), WithinAbs(236.5554, 0.01));
    }
}

TEST_CASE("transform_lmst_offset_is_longitude_in_sidereal_seconds", "[transform]") {
    const double t = Cy(Eng(2026, 3, 10, 6));
    const double g = GlobalStellarTime(t);
    CHECK_THAT(LocalStellarTime(t, 30 * kDeg) - g, WithinAbs(7200.0, 1e-6));
    // Unnormalized by design: can leave [0, 86400).
    CHECK_THAT(LocalStellarTime(t, -78.4678 * kDeg) - g, WithinAbs(-78.4678 / 360.0 * 86400.0, 1e-6));
}

TEST_CASE("transform_e2q_conventions", "[transform]") {
    // λ=90°, β=0 → α=90°, δ=ε (the summer-solstice point).
    const double eps = 23.44 * kDeg;
    double ra, dec;
    e2q(90 * kDeg, 0, eps, ra, dec);
    CHECK_THAT(ra / kDeg, WithinAbs(90.0, 1e-9));
    CHECK_THAT(dec, WithinAbs(eps, 1e-12));
    e2q(0, 0, eps, ra, dec); // vernal point maps to itself
    CHECK_THAT(ra, WithinAbs(0.0, 1e-12));
    CHECK_THAT(dec, WithinAbs(0.0, 1e-12));
}

TEST_CASE("transform_e2q_declination_at_the_poles_is_exact", "[transform]") {
    // e2q clamps asin's argument to [−1, 1]. With ε = 0 the sum degenerates to sin(β) alone, so
    // β = ±π/2 hands the clamp exactly ±1.0, its boundary, on every platform.
    double ra = 0, dec = 0;
    e2q(90 * kDeg, kPi / 2, 0.0, ra, dec);
    CHECK(dec == kPi / 2);
    e2q(90 * kDeg, -kPi / 2, 0.0, ra, dec);
    CHECK(dec == -kPi / 2);
}
