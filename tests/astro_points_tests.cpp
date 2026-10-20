// ASTRO module points: the Lahiri ayanamsa (mdcAyanamsa) against the Indian Astronomical Ephemeris
// 2026 (goldens/iae_ayanamsa.h, tests/gen_iae_ayanamsa.sh) and IAU SOFA's general precession; the
// Moon's mean node (mdcMoonNode kind 0) against SOFA's Omega; the true (osculating) node against JPL
// DE441 (goldens/de441_moon_node.h). Design and measurements: _analysis/16 section 15.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/astro/ayanamsa.h"
#include "../src/astro/lunar_node.h"
#include "../src/math/deltat.h"
#include "goldens/de441_moon_node.h"
#include "goldens/iae_ayanamsa.h"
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
// Current-state band for |true node - DE441|, by era (measured 2026-10-20 over 42 478 epochs by
// _analysis/16-probes/node_vs_de441.cpp: worst 41" in 1500-2500, 71" over 1000-3000, 882" at -2000 —
// the core Moon's own error, enlarged ~11x (1/sin i) in the node). Bands may only tighten.
double NodeBandArcsec(double jdTt) {
    const double year = 2000.0 + (jdTt - 2451545.0) / 365.25;
    if (year >= 1500 && year <= 2500) return 45.0;
    if (year >= 1000 && year <= 3000) return 80.0;
    return 950.0;
}
} // namespace

TEST_CASE("astro_general_precession_is_sofa_p06e_over_the_whole_domain", "[astro]") {
    // TRUTH: the same polynomial (Capitaine et al. 2003). The IAE's misprinted t^4 coefficient would
    // show here as 550" at -2000.
    double worst = 0;
    for (const auto& r : sofa_astro::kRows)
        worst = std::fmax(worst, std::fabs(mdc::astro::GeneralPrecessionArcsec(r.tt) - r.p06ePa * kAs));
    INFO(Str("worst %.3e arcsec over %zu epochs", worst, std::size(sofa_astro::kRows)));
    CHECK(worst < 1e-9);
}

TEST_CASE("astro_lahiri_mean_ayanamsa_reproduces_the_iae_printed_values", "[astro]") {
    // TRUTH: the IAE's own definition at its own epochs (J2000.0, 2026.0, 2027.0 = Jan 0.0 TT), to its
    // printed 0.01" (plus half a unit of rounding).
    for (const auto& m : iae_ayanamsa::kMean) {
        const double ours = mdc::astro::LahiriMeanArcsec(m.jdTt - 2451545.0);
        INFO(Str("JD %.1f TT: ours %.4f\", IAE %.2f\"", m.jdTt, ours, m.arcsec));
        CHECK(std::fabs(ours - m.arcsec) < 0.015);
    }
}

TEST_CASE("astro_true_ayanamsa_matches_the_iae_table", "[astro]") {
    // Current state: the IAE 2026 true-ayanamsa table (0.1" printed), 139 entries. Measured
    // 2026-10-20: see _analysis/16 section 15. The difference is the table's rounding plus 2000B vs the
    // IAE's nutation.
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
    // TRUTH (the IAE's definition): true = mean + dpsi, with the module's own nutation.
    for (double years : {-1999.5, -500.0, 1500.0, 1956.2, 2026.8, 2999.0}) {
        const double t = (years - 2000.0) * 365.25 * 86400.0;
        double rad, dpsi, deps, mobl, tobl;
        REQUIRE(mdcAyanamsa(t, 0, &rad) == 0);
        REQUIRE(mdcNutation(t, &dpsi, &deps, &mobl, &tobl) == 0);
        const double tt = mdc::TerrestrialTimeDays((t - 64.0) / 86400.0);
        CHECK(std::fabs((rad - dpsi) * kAs - mdc::astro::LahiriMeanArcsec(tt)) < 1e-9);
    }
}

TEST_CASE("astro_mean_node_is_sofa_faom03_over_the_whole_domain", "[astro]") {
    // TRUTH: IERS 2010 eq. 5.43, the polynomial SOFA's iauFaom03 implements; and its rate is the
    // polynomial's derivative.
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
    // TRUTH (the API's definition of the rate), for both kinds, by central difference over +-h.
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
    // Current state, per era band (NodeBandArcsec), at matched TT.
    double sum2 = 0, worstModern = 0, worstAll = 0;
    std::size_t n = 0;
    const auto check = [&](const auto& span, bool modern) {
        for (const auto& r : span) {
            double lon, rate;
            REQUIRE(mdcMoonNode(EngineOfJdTt(r.jdTt), 1, &lon, &rate) == 0);
            const double d = WrapPi(lon - r.node) * kAs;
            INFO(Str("JD %.3f TT: diff %+.2f\"", r.jdTt, d));
            CHECK(std::fabs(d) <= NodeBandArcsec(r.jdTt));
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
    double a = -1, lon = -1, rate = 0, dpsi, deps, mobl, tobl;
    REQUIRE(mdcAyanamsa(t, 0, &a) == 0);
    CHECK_THAT(a * kAs / 3600.0, InRange(24.2, 24.3)); // 2026.8: 24 deg 13-14'
    for (int kind : {0, 1}) {
        REQUIRE(mdcMoonNode(t, kind, &lon, &rate) == 0);
        CHECK_THAT(lon, InRange(0.0, kTwoPiT - 1e-15));
        CHECK(std::isfinite(rate));
    }
    // The mean node regresses at 19.35 deg/year; it is the mean plus the nutation in longitude.
    REQUIRE(mdcMoonNode(t, 0, &lon, &rate) == 0);
    CHECK_THAT(rate * 365.25 * 180.0 / 3.14159265358979323846, InRange(-19.36, -19.34));
    REQUIRE(mdcNutation(t, &dpsi, &deps, &mobl, &tobl) == 0);
    const double tt = mdc::TerrestrialTimeDays((t - 64.0) / 86400.0);
    CHECK(std::fabs(WrapPi(lon - mdc::astro::MeanNodeLongitude(tt) - dpsi)) < 1e-15);
    // validation: the surface rules of docs/api.md
    CHECK(mdcAyanamsa(nan, 0, &a) == 5);
    CHECK(mdcAyanamsa(1e30, 0, &a) == 5);
    CHECK(mdcAyanamsa(t, 1, &a) == 5);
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
