// Unit tests for src/math/transform.cpp: GMST, obliquity, rotation round-trips, conventions.
#include "testing.h"
#include "../src/math/transform.h"
#include "../src/math/utils.h"
#include <cmath>

using Catch::Matchers::WithinAbs;

static double Cy(double engSeconds) { return engSeconds / (86400.0 * 36525.0); }

TEST_CASE("transform_obliquity_j2000_and_2026", "[transform]") {
    CHECK_THAT(EclipticInclination(0) / kDeg, WithinAbs(23.43929111, 1e-9));
    // External truth: mean obliquity of date, 2026.0 ≈ 23.4359° (decreasing ~46.8″/cy).
    CHECK_THAT(EclipticInclination(0.26) / kDeg, InRange(23.4355, 23.4363));
    // Monotonically decreasing at ~46.8″/cy over nearby centuries.
    CHECK(EclipticInclination(0.5) < EclipticInclination(0.0));
    CHECK(EclipticInclination(0.0) < EclipticInclination(-0.5));
}

TEST_CASE("transform_gmst_j2000_documents_64s_bias", "[transform]") {
    // Engine feeds its TT-flavoured time into a UT formula (defect D5): at 2000-01-01 12:00 UTC
    // (engine t = +64 s) the published GMST is 67310.548 s; the engine returns +64.18 s more.
    CHECK_THAT(GlobalStellarTime(Cy(64.0)), WithinAbs(67310.548 + 64.18, 0.05));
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
    CHECK_THAT(LocalStellarTime(t, -78.4678 * kDeg) - g,
               WithinAbs(-78.4678 / 360.0 * 86400.0, 1e-6));
}

TEST_CASE("transform_time_equation_is_dead_code_and_15x_too_small", "[transform]") {
    // TimeEquationRad is never called by the engine (dead code, D13) AND its amplitudes are
    // 15× too small: HMS(0, 7.7) is 7.7 arcminutes, not 7.7 minutes of time (docs §6).
    // A correct 2-term EoT peaks near ±16 min of time ≈ 0.07 rad; this peaks ≈ 0.0047 rad.
    double peak = 0;
    for (int l = 0; l < 360; ++l)
        peak = std::fmax(peak, std::fabs(TimeEquationRad(l * kDeg)));
    CHECK_THAT(peak, InRange(0.003, 0.006));   // documents the wrong scale — don't "fix" to 0.07
    CHECK_THAT(TimeEquationRad(0), WithinAbs(HMS(0, 7.7) * std::sin(DMS(78)), 1e-15));
}

TEST_CASE("transform_e2q_q2e_roundtrip", "[transform]") {
    const double eps = 23.44 * kDeg;
    for (int li = 0; li < 360; li += 37) {
        for (double b : {-85.0, -45.0, -5.0, 0.0, 5.0, 45.0, 85.0}) {
            double ra, dec, lam2, bet2;
            e2q(li * kDeg, b * kDeg, eps, ra, dec);
            q2e(ra, dec, eps, lam2, bet2);
            CHECK_THAT(std::remainder(lam2 - li * kDeg, 2 * kPi), WithinAbs(0.0, 1e-11));
            CHECK_THAT(bet2, WithinAbs(b * kDeg, 1e-12));
        }
    }
}

TEST_CASE("transform_e2q_conventions", "[transform]") {
    // λ=90°, β=0 → α=90°, δ=ε (the summer-solstice point).
    const double eps = 23.44 * kDeg;
    double ra, dec;
    e2q(90 * kDeg, 0, eps, ra, dec);
    CHECK_THAT(ra / kDeg, WithinAbs(90.0, 1e-9));
    CHECK_THAT(dec, WithinAbs(eps, 1e-12));
    e2q(0, 0, eps, ra, dec);  // vernal point maps to itself
    CHECK_THAT(ra, WithinAbs(0.0, 1e-12));
    CHECK_THAT(dec, WithinAbs(0.0, 1e-12));
}

TEST_CASE("transform_q2h_conventions", "[transform]") {
    // Culminating object (hour angle 0) south of a northern observer:
    // azimuth 180° (from North), altitude 90° − φ + δ.
    const double phi = 51.48 * kDeg;
    double az, alt;
    q2h(0.0, 0.0, phi, 0.0, az, alt);
    CHECK_THAT(az / kDeg, WithinAbs(180.0, 1e-9));
    CHECK_THAT(alt / kDeg, WithinAbs(90.0 - 51.48, 1e-9));
    // 6h after culmination (τ=90°) the object is setting in the west: azimuth ∈ (180°, 360°).
    q2h(90 * kDeg, 0.0, phi, 0.0, az, alt);
    CHECK_THAT(az / kDeg, InRange(180.0, 360.0));
    // Circumpolar object due north below the pole: azimuth 0/360.
    q2h(180 * kDeg, 80 * kDeg, phi, 0.0, az, alt);
    CHECK((std::fabs(az) < 1e-9 || std::fabs(az - 2 * kPi) < 1e-9));
}

TEST_CASE("transform_q2h_h2q_roundtrip_south_azimuth_convention", "[transform]") {
    // h2q (dead code) expects azimuth from SOUTH — the raw M&P convention — while q2h returns
    // azimuth from North. Round-trip therefore needs a 180° shift. Asserted so any future
    // revival of h2q knows the contract.
    const double phi = 51.48 * kDeg;
    for (double tau : {10.0, 100.0, 200.0, 350.0}) {
        for (double dec : {-60.0, -10.0, 0.0, 30.0, 75.0}) {
            double az, alt, tau2, dec2;
            q2h(tau * kDeg, dec * kDeg, phi, 0.0, az, alt);
            h2q(az + 180 * kDeg, alt, phi, 0.0, tau2, dec2);
            CHECK_THAT(std::remainder(tau2 - tau * kDeg, 2 * kPi), WithinAbs(0.0, 1e-10));
            CHECK_THAT(dec2, WithinAbs(dec * kDeg, 1e-11));
        }
    }
}
