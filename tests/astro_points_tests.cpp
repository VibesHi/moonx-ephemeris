// ASTRO module points: the Lahiri ayanamsa (mdcAyanamsa) against the Indian Astronomical Ephemeris
// 2026 (goldens/iae_ayanamsa.h, tests/gen_iae_ayanamsa.sh) and IAU SOFA's general precession; the
// Moon's mean node (mdcMoonNode kind 0) against SOFA's Omega; the true (osculating) node against JPL
// DE441 (goldens/de441_moon_node.h).
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/astro/ayanamsa.h"
#include "../src/astro/lunar_node.h"
#include "../src/math/deltat.h"
#include "../src/math/nutation.h"
#include "../src/math/utils.h"
#include "goldens/de441_moon_node.h"
#include "goldens/iae_ayanamsa.h"
#include "goldens/annual_ayanamsa.h"
#include "goldens/apogee.h"
#include "goldens/sofa_astro.h"
#include <cmath>
#include <iterator>
#include <limits>

namespace {
constexpr double kAs = 206264.80624709636; // arcseconds per radian
constexpr double kTwoPiT = 6.283185307179586476925287;
double WrapPi(double r) {
    return std::remainder(r, kTwoPiT);
}
// Engine seconds of a UT Julian date (the library's bridge: UT = (t - 64)/86400 days from J2000.0).
double EngineOfJdUt(double jdUt) {
    return (jdUt - 2451545.0) * 86400.0 + 64.0;
}
// Engine seconds at which the library's TT equals jdTt (its Delta-T inverted), so a comparison with a
// TT-tabulated ephemeris carries no Delta-T.
double EngineOfJdTt(double jdTt) {
    const double tt = jdTt - 2451545.0;
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut = tt - (mdc::TerrestrialTimeDays(ut) - ut);
    return EngineOfJdUt(ut + 2451545.0);
}
// Maximum absolute difference in true node longitude from DE441 at matched TT, in arcseconds.
// The band may only tighten.
constexpr double kNodeBandArcsec = 22.0;
} // namespace

TEST_CASE("lunar_apogee_matches_sofa_and_horizons_elements", "[astro][apogee]") {
    for (int kind : {0, 1}) {
        double lon2 = 0, rate2 = 0;
        int n = 0;
        for (const auto& r : apogee::rows) {
            CAPTURE(r.jd, kind);
            double lon, rate;
            REQUIRE(mdcMoonApogee(EngineOfJdTt(r.jd), kind, &lon, &rate) == 0);
            CHECK((lon >= 0 && lon < kTwoPiT));
            const double a = WrapPi(lon - (kind ? r.osculating : r.mean))*kAs;
            const double b = (rate - (kind ? r.osculatingRate : r.meanRate))*kAs;
            CHECK(std::abs(a) <= (kind ? 30.5 : .0021));
            CHECK(std::abs(b) <= (kind ? 39.0 : .0011));
            lon2 += a*a;
            rate2 += b*b;
            ++n;
        }
        REQUIRE(n == 1001);
        CHECK(std::sqrt(lon2/n) <= (kind ? 7.23 : .00057));
        CHECK(std::sqrt(rate2/n) <= (kind ? 7.99 : .00025));
    }
}

TEST_CASE("projected_apogees_match_rotated_mean_orbit_and_horizons", "[astro][apogee]") {
    static_assert(std::size(apogee::directions) == std::size(apogee::rows));
    // Longitude, latitude, angular separation and longitude rate, in
    // arcseconds and arcseconds/day. Bounds round up the measured grid.
    constexpr double worst[2][4] = {{.0021, .00000016, .0021, .0011}, {30.33, 2.55, 30.42, 38.86}};
    constexpr double rms[2][4] = {{.00057, .000000031, .00057, .00025}, {7.23, .474, 7.23, 7.99}};
    for (int kind : {0,1}) {
        double sums[4] = {};
        int n = 0, flips = 0;
        for (const auto& ref : apogee::directions) {
            const double jd = apogee::rows[n].jd;
            CAPTURE(jd,kind);
            double lon, lat, rate;
            REQUIRE(mdcMoonApogeeEcliptic(EngineOfJdTt(jd),kind,&lon,&lat,&rate) == 0);
            REQUIRE((lon >= 0 && lon < kTwoPiT));
            REQUIRE(std::abs(lat) <= kPi/2);
            const double a = WrapPi(lon - (kind ? ref.oscLon : ref.meanLon));
            const double b = kind ? ref.oscLat : ref.meanLat;
            const double r = kind ? ref.oscRate : ref.meanRate;
            const double sep = 2*std::asin(std::hypot(std::sin((lat-b)/2),
                std::sqrt(std::cos(lat)*std::cos(b))*std::sin(a/2)));
            const double errors[] = {a*kAs, (lat-b)*kAs, sep*kAs, (rate-r)*kAs};
            for (int j=0; j<4; ++j) {
                CAPTURE(j);
                CHECK(std::abs(errors[j]) <= worst[kind][j]);
                sums[j] += errors[j]*errors[j];
            }
            flips += (rate<0) != (r<0);
            ++n;
        }
        REQUIRE(n == 1001);
        CHECK(flips <= (kind ? 1 : 0));
        for (int j=0; j<4; ++j) CHECK(std::sqrt(sums[j]/n) <= rms[kind][j]);
    }
}

TEST_CASE("apogee_directions_validate_kind_storage_and_limits", "[astro][apogee]") {
    double a,b,c;
    for (int kind : {0,1}) {
        for (double t : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
            REQUIRE(mdcMoonApogeeEcliptic(t,kind,&a,&b,&c) == 0);
            CHECK((a >= 0 && a < kTwoPiT));
            CHECK(std::abs(b) <= kPi/2);
            CHECK(std::isfinite(c));
        }
    }
    for (double t : {std::nan(""),mdc::kMinSupportedTimeSeconds-1,mdc::kMaxSupportedTimeSeconds+1})
        CHECK(mdcMoonApogeeEcliptic(t,0,&a,&b,&c) == 5);
    for (int kind : {-1,2}) CHECK(mdcMoonApogeeEcliptic(0,kind,&a,&b,&c) == 5);
    CHECK(mdcMoonApogeeEcliptic(0,1,nullptr,&b,&c) == 5);
    CHECK(mdcMoonApogeeEcliptic(0,1,&a,nullptr,&c) == 5);
    CHECK(mdcMoonApogeeEcliptic(0,1,&a,&b,nullptr) == 5);
}

TEST_CASE("apogee_directions_cross_zero_and_reverse_smoothly", "[astro][apogee]") {
    for (int kind : {0,1}) {
        bool wrap=false, reversed=false;
        double last=0, previous=0;
        for (int i=0;i<4000;++i) {
            double lon,lat,rate;
            REQUIRE(mdcMoonApogeeEcliptic(i*86400.,kind,&lon,&lat,&rate) == 0);
            if (i>0 && std::abs(lon-last)>kPi) {
                wrap=true;
                CHECK(std::abs(WrapPi(lon-last)) < (kind ? .110 : .00196));
            }
            if (previous*rate<0) reversed=true;
            CHECK(std::abs(rate) < (kind ? .111 : .00196));
            previous=rate;
            last=lon;
        }
        CHECK(wrap);
        CHECK(reversed == (kind==1));
    }
}

TEST_CASE("fagan_bradley_mean_positions_midpoints_and_extensions", "[astro][annual]") {
    constexpr int model=MDC_AYANAMSA_FAGAN_BRADLEY;
    static_assert(model==1 && std::size(annual_ayanamsa::fagan)==201);
    auto epoch=[](double year){return (year-1900)*365.242198781-36524.68648;};
    auto mean=[](double tt) {
        double rad,psi,eps;
        const double t=EngineOfJdTt(2451545.0+tt);
        REQUIRE(mdcAyanamsa(t,model,&rad)==0);
        mdc::PositionNutation(mdc::TerrestrialTimeDays((t-64)/86400),psi,eps);
        return rad*kAs-psi;
    };
    double previous=0;
    for (const auto& r : annual_ayanamsa::fagan) {
        CAPTURE(r.year);
        const int angle=36000*r.degrees+600*r.minutes+r.tenthsOfSecond;
        const double seconds=(1080000-angle)/10.;
        const double value=mean(epoch(r.year));
        CHECK(std::abs(value-seconds)<1e-6);
        CHECK(std::llround(10*(108000-value))==angle);
        if (r.year>1800) CHECK(std::abs(mean(epoch(r.year-.5))-(previous+seconds)/2)<1e-6);
        previous=seconds;
    }
    for (double y : {-1999.,1700.,1799.9999,2000.0001,2026.,2999.}) {
        const double edge=epoch(y<1800 ? 1800 : 2000);
        const auto p=mdc::astro::GeneralPrecessionArcsec;
        CHECK(std::abs(mean(epoch(y))-mean(edge)-(p(epoch(y))-p(edge)))<1e-6);
    }
    CHECK(std::isnan(mdc::astro::AnnualMeanArcsec(0,4)));
}

TEST_CASE("primer_anchors_and_example_arithmetic", "[astro][annual]") {
    // pp. 13, 142-143. Table III gives a tenth of an arcsecond.
    const double b1950=50*365.242198781-36524.68648;
    const double anchor=360*3600-(335*3600+57*60+28.64);
    CHECK(std::abs(mdc::astro::AnnualMeanArcsec(b1950,1)-anchor-.04)<1e-9);
    // p. 16 uses the true vernal point at 1963-01-01 0 h UT.
    const double book=30*3600-(5*3600+46*60+49.62);
    CHECK(std::abs(book-(24*3600+13*60+10.38))<1e-9);
    double got;
    REQUIRE(mdcAyanamsa(Eng(1963,1,1),1,&got)==0);
    CHECK(std::abs(got*kAs-book)<.12);
    // p. 138 interpolates Table IV correctly but prints the 34-degree
    // Table V correction at 24 degrees 21 minutes.
    const double iv=std::round(100*(-44.72+(-45.15+44.72)*460/600))/100;
    const double v=6.85+(7.12-6.85)*21/60;
    const double start=108000-mdc::astro::AnnualMeanArcsec(-26*365.242198781-36524.68648,1);
    CHECK(std::abs(start-(7*3600+60+8.3))<1e-9);
    CHECK(std::abs(start+iv+9.45-(7*3600+32.7))<1e-9);
    CHECK(std::abs(start+iv+v-(7*3600+30.1945))<1e-9);
}

TEST_CASE("annual_ayanamsa_printed_years_and_interpolation", "[astro][annual]") {
    auto mean = [](int model, double tt) {
        double rad = 0, psi, eps;
        REQUIRE(mdcAyanamsa(EngineOfJdTt(2451545.0 + tt), model, &rad) == 0);
        mdc::PositionNutation(tt, psi, eps);
        return rad*kAs - psi;
    };
    auto jan = [](int y) { return (Eng(y, 1, 1)-64)/86400; };
    double previous = 0;
    int model = 0;
    for (const auto& r : annual_ayanamsa::rows) {
        CAPTURE(r.model, r.year);
        double seconds = 3600*r.degrees + 60*r.minutes + r.seconds;
        if (r.model == 3 && r.year == 1932) {
            CHECK(r.minutes == 7);
            seconds += 20*60;
        }
        CHECK(std::abs(mean(r.model, jan(r.year))-seconds) < 1e-6);
        if (r.model == model) {
            double middle = (jan(r.year-1)+jan(r.year))/2;
            CHECK(std::abs(mean(model, middle)-(previous+seconds)/2) < 1e-6);
        }
        model = r.model;
        previous = seconds;
    }
    CHECK(std::abs(mean(2, jan(1963))-(23*3600+15*60)) < 1e-6);
    // The Manual's worked examples are one second above Table IV.
    CHECK(std::abs(mean(3, jan(1912))-(21*3600+10*60+55)+1) < 1e-6);
    CHECK(std::abs(mean(3, jan(1918))-(21*3600+15*60+57)+1) < 1e-6);
    for (int year : {-1999, 0, 1700, 2026, 2999}) {
        int edge = year < 1880 ? 1880 : 2000;
        CHECK(std::abs(mean(3, jan(year))-mean(3, jan(edge))-(year-edge)*151./3) < 1e-6);
        double delta = year < 1840 ? mdc::astro::GeneralPrecessionArcsec(jan(year)) -
                                      mdc::astro::GeneralPrecessionArcsec(jan(1840))
                                   : (year-2001)*50.2388475;
        CHECK(std::abs(mean(2, jan(year))-mean(2, jan(year < 1840 ? 1840 : 2001))-delta) < 1e-6);
    }
}

TEST_CASE("astro_general_precession_is_sofa_p06e_over_the_whole_domain", "[astro]") {
    // SOFA's iauP06e gives the IAU 2006 general precession in longitude (p_A) in radians. Both use
    // the Capitaine et al. (2003) polynomial; the IAE's misprinted t^4 coefficient
    // (src/astro/ayanamsa.h) would fail here far from J2000.
    double worst = 0;
    for (const auto& r : sofa_astro::kRows)
        worst = std::fmax(worst, std::fabs(mdc::astro::GeneralPrecessionArcsec(r.tt) - r.p06ePa * kAs));
    INFO(Str("worst %.3e arcsec over %zu epochs", worst, std::size(sofa_astro::kRows)));
    CHECK(worst < 1e-9);
}

TEST_CASE("astro_lahiri_mean_ayanamsa_reproduces_the_iae_printed_values", "[astro]") {
    // Compare with the IAE's printed mean ayanamsa at J2000.0, 2026.0 and 2027.0 (January 0.0 TT
    // of each year for the last two), within its printed 0.01" plus half a unit of rounding.
    for (const auto& m : iae_ayanamsa::kMean) {
        const double ours = mdc::astro::LahiriMeanArcsec(m.jdTt - 2451545.0);
        INFO(Str("JD %.1f TT: ours %.4f\", IAE %.2f\"", m.jdTt, ours, m.arcsec));
        CHECK(std::fabs(ours - m.arcsec) < 0.015);
    }
}

TEST_CASE("astro_true_ayanamsa_matches_the_iae_table", "[astro]") {
    // kTrue holds the IAE 2026 table's entries dated before 2027-02-13, printed to 0.1";
    // tests/gen_iae_ayanamsa.sh says why the later entries are left out.
    // The difference includes table rounding and the choice of nutation.
    double sum2 = 0, worst = 0;
    for (const auto& r : iae_ayanamsa::kTrue) {
        double rad = 0;
        REQUIRE(mdcAyanamsa(EngineOfJdUt(r.jdUt0h - 60.0 / 86400.0), 0, &rad) == 0);
        const double d = rad * kAs - r.trueArcsec;
        INFO(Str("%s: ours %.3f\", IAE %.1f\", diff %+.3f\"", r.date, rad * kAs, r.trueArcsec, d));
        CHECK(std::fabs(d) < 0.07);
        sum2 += d * d;
        worst = std::fmax(worst, std::fabs(d));
    }
    WARN(Str("true ayanamsa vs IAE 2026: RMS %.4f\", worst %.4f\" over %zu entries",
             std::sqrt(sum2 / std::size(iae_ayanamsa::kTrue)), worst, std::size(iae_ayanamsa::kTrue)));
}

TEST_CASE("astro_true_ayanamsa_is_the_mean_plus_the_nutation_in_longitude", "[astro]") {
    // Subtracting the ayanamsa from an apparent longitude must cancel the position nutation.
    for (double years : {-1999.5, -500.0, 1500.0, 1956.2, 2026.8, 2999.0}) {
        const double t = (years - 2000.0) * 365.25 * 86400.0;
        double rad, dpsi, deps;
        REQUIRE(mdcAyanamsa(t, 0, &rad) == 0);
        const double tt = mdc::TerrestrialTimeDays((t - 64.0) / 86400.0);
        mdc::PositionNutation(tt, dpsi, deps);
        CHECK(std::fabs(rad * kAs - dpsi - mdc::astro::LahiriMeanArcsec(tt)) < 1e-9);
    }
}

TEST_CASE("astro_mean_node_is_sofa_faom03_over_the_whole_domain", "[astro]") {
    // SOFA's iauFaom03 gives the mean node longitude (IERS 2010 eq. 5.43).
    // Check the rate against a central difference of the library's longitude.
    double worst = 0, worstRate = 0;
    for (const auto& r : sofa_astro::kRows) {
        worst = std::fmax(worst, std::fabs(WrapPi(mdc::astro::MeanNodeLongitude(r.tt) - r.faom03)));
        const double h = 0.5;
        const double numeric =
            WrapPi(mdc::astro::MeanNodeLongitude(r.tt + h) - mdc::astro::MeanNodeLongitude(r.tt - h)) /
            (2 * h);
        worstRate = std::fmax(worstRate, std::fabs(mdc::astro::MeanNodeRate(r.tt) - numeric));
    }
    INFO(Str("worst %.3e rad, rate %.3e rad/day", worst, worstRate));
    CHECK(worst < 1e-12);
    CHECK(worstRate < 1e-12);
}

TEST_CASE("astro_node_rates_are_the_derivatives_of_the_returned_longitudes", "[astro]") {
    // Check both node rates against central differences of the longitudes returned by mdcMoonNode.
    double worst[2] = {0, 0};
    for (double years = -1999.0; years <= 2999.0; years += 37.3) {
        const double t = (years - 2000.0) * 365.25 * 86400.0;
        for (int kind : {0, 1}) {
            const double h = 0.01 * 86400.0;
            double lon, rate, lonA, lonB, unused;
            REQUIRE(mdcMoonNode(t, kind, &lon, &rate) == 0);
            REQUIRE(mdcMoonNode(t - h, kind, &lonA, &unused) == 0);
            REQUIRE(mdcMoonNode(t + h, kind, &lonB, &unused) == 0);
            worst[kind] = std::fmax(worst[kind], std::fabs(rate - WrapPi(lonB - lonA) / (2 * h / 86400.0)));
        }
    }
    WARN(Str("rate - d(lon)/dt: mean %.3e, true %.3e rad/day", worst[0], worst[1]));
    CHECK(worst[0] < 1e-8);
    CHECK(worst[1] < 1e-6);
}

TEST_CASE("astro_true_node_tracks_de441", "[astro]") {
    // The same limit applies to the modern, wide and full-domain grids.
    double sum2 = 0, worstModern = 0, worstAll = 0;
    std::size_t n = 0;
    const auto check = [&](const auto& span, bool modern) {
        for (const auto& r : span) {
            double lon, rate;
            REQUIRE(mdcMoonNode(EngineOfJdTt(r.jdTt), 1, &lon, &rate) == 0);
            const double d = WrapPi(lon - r.node) * kAs;
            INFO(Str("JD %.3f TT: diff %+.2f\"", r.jdTt, d));
            CHECK(std::fabs(d) <= kNodeBandArcsec);
            if (modern) {
                sum2 += d * d;
                ++n;
                worstModern = std::fmax(worstModern, std::fabs(d));
            }
            worstAll = std::fmax(worstAll, std::fabs(d));
        }
    };
    check(de441_moon_node::kModern, true);
    check(de441_moon_node::kWide, false);
    check(de441_moon_node::kDomain, false);
    WARN(Str("true node vs DE441: RMS %.2f\", worst %.2f\" over 2020-2030; worst %.1f\" over the domain",
             std::sqrt(sum2 / n), worstModern, worstAll));
}

TEST_CASE("astro_points_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0;
    double a = -1, lon = -1, rate = 0, dpsi, deps;
    REQUIRE(mdcAyanamsa(t, 0, &a) == 0);
    CHECK_THAT(a * kAs / 3600.0, InRange(24.2, 24.3));
    for (int kind : {0, 1}) {
        REQUIRE(mdcMoonNode(t, kind, &lon, &rate) == 0);
        CHECK_THAT(lon, InRange(0.0, kTwoPiT - 1e-15));
        CHECK(std::isfinite(rate));
    }
    // The mean node regresses. Its longitude includes position nutation.
    REQUIRE(mdcMoonNode(t, 0, &lon, &rate) == 0);
    CHECK_THAT(rate * 365.25 * 180.0 / 3.14159265358979323846, InRange(-19.36, -19.34));
    const double tt = mdc::TerrestrialTimeDays((t - 64.0) / 86400.0);
    mdc::PositionNutation(tt, dpsi, deps);
    CHECK(std::fabs(WrapPi(lon - mdc::astro::MeanNodeLongitude(tt) - dpsi * mdc::kArcsecToRad)) < 1e-15);
    // validation: the surface rules of docs/api.md
    CHECK(mdcAyanamsa(nan, 0, &a) == 5);
    CHECK(mdcAyanamsa(1e30, 0, &a) == 5);
    CHECK(mdcAyanamsa(t, 1, &a) == 0);
    CHECK(mdcAyanamsa(t, 4, &a) == 5);
    CHECK(mdcAyanamsa(t, -1, &a) == 5);
    CHECK(mdcAyanamsa(t, 0, nullptr) == 5);
    CHECK(mdcMoonNode(nan, 0, &lon, &rate) == 5);
    CHECK(mdcMoonNode(t, 2, &lon, &rate) == 5);
    CHECK(mdcMoonNode(t, -1, &lon, &rate) == 5);
    CHECK(mdcMoonNode(t, 1, nullptr, &rate) == 5);
    CHECK(mdcMoonNode(t, 1, &lon, nullptr) == 5);
    const double lo = -40.0 * 36525.0 * 86400.0, hi = 10.0 * 36525.0 * 86400.0;
    for (double edge : {lo, hi}) {
        CHECK(mdcAyanamsa(edge, 0, &a) == 0);
        CHECK(mdcMoonNode(edge, 0, &lon, &rate) == 0);
        CHECK(mdcMoonNode(edge, 1, &lon, &rate) == 0);
    }
}
