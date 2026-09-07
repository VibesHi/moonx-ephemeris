// Unit tests for src/math/transform.cpp: GMST, obliquity, rotation round-trips, conventions.
#include "testing.h"
#include "../src/math/transform.h"
#include "../src/math/utils.h"
#include <cmath>

using namespace mdc;

using Catch::Matchers::WithinAbs;

static double Cy(double engSeconds) {
    return engSeconds / (86400.0 * 36525.0);
}

TEST_CASE("transform_obliquity_j2000_and_2026", "[transform]") {
    CHECK_THAT(EclipticInclination(0) / kDeg, WithinAbs(23.43929111, 1e-9));
    // External truth: mean obliquity of date, 2026.0 ≈ 23.4359° (decreasing ~46.8″/cy).
    CHECK_THAT(EclipticInclination(0.26) / kDeg, InRange(23.4355, 23.4363));
    // Monotonically decreasing at ~46.8″/cy over nearby centuries.
    CHECK(EclipticInclination(0.5) < EclipticInclination(0.0));
    CHECK(EclipticInclination(0.0) < EclipticInclination(-0.5));
}

TEST_CASE("transform_gmst_matches_published_j2000_value", "[transform]") {
    // FLIPPED 2026-09-02 (defect D5 / audit G1 fixed). The engine used to feed its TT-flavoured
    // time into this UT formula and returned +64.18 s too much — 64 s of UT scaled by the
    // 1.0027379 sidereal/solar ratio. It now shifts to UT first, and at 2000-01-01 12:00:00 UTC
    // (engine t = +64 s) reproduces the published GMST 67310.548 s = 18:41:50.548 to the
    // millisecond. Truth assertion: never loosen.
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
    e2q(0, 0, eps, ra, dec); // vernal point maps to itself
    CHECK_THAT(ra, WithinAbs(0.0, 1e-12));
    CHECK_THAT(dec, WithinAbs(0.0, 1e-12));
}

TEST_CASE("transform_q2h_conventions", "[transform]") {
    // Culminating object (hour angle 0) south of a northern observer:
    // azimuth 180° (from North), altitude 90° − φ + δ.
    const double phi = 51.48 * kDeg;
    double az, alt;
    q2h(0.0, 0.0, phi, az, alt);
    CHECK_THAT(az / kDeg, WithinAbs(180.0, 1e-9));
    CHECK_THAT(alt / kDeg, WithinAbs(90.0 - 51.48, 1e-9));
    // 6h after culmination (τ=90°) the object is setting in the west: azimuth ∈ (180°, 360°).
    q2h(90 * kDeg, 0.0, phi, az, alt);
    CHECK_THAT(az / kDeg, InRange(180.0, 360.0));
    // Circumpolar object due north below the pole: azimuth 0/360.
    q2h(180 * kDeg, 80 * kDeg, phi, az, alt);
    CHECK((std::fabs(az) < 1e-9 || std::fabs(az - 2 * kPi) < 1e-9));
}

TEST_CASE("transform_safe_asin_clamps_at_exact_zenith_and_nadir_G55", "[transform]") {
    // Audit G55, pinned 2026-09-02. q2h/e2q/q2e feed asin a SUM of products of sines and cosines:
    // every term is inside [−1, 1], but the sum can round to just outside it when the true value is
    // within an ulp of ±1 — an exact zenith or nadir passage. Feeding that to a bare asin is a
    // DOMAIN ERROR, and what comes back is implementation-defined: Apple's libm returns NaN, musl
    // (the emscripten/WASM libm, measured 2026-09-07) returns a finite value. On the NaN libms a
    // NaN altitude would be returned WITH Success and, worse, silently disable the rise/set scans'
    // sign-change test (every prevAlt·alt < 0 comparison against a NaN is false), so the body would
    // simply never be seen to rise. SafeAsin clamps instead — which is what makes the result the
    // SAME on every toolchain this library ships through, rather than merely non-NaN on one.

    // Hand-built cos(zenith) slightly above 1: hour angle 0 with declination == latitude puts the
    // body exactly overhead, so cos(zenith) is sin²φ + cos²φ. Some whole-degree latitudes in
    // [−90°, +90°] make that sum round to 1 + 2.22e−16. WHICH ones is libm-dependent — 10 of the
    // 181 on Apple libm (φ = ±8°, ±12°, ±28°, ±34°, ±63°, measured 2026-09-02), 8 under
    // emscripten/musl (φ = ±8°, ±12°, ±58°, ±82°, measured 2026-09-07) — so this sweep asserts
    // only that the trap is live somewhere on the current toolchain, never where.
    int clamped = 0;
    for (int i = -90; i <= 90; ++i) {
        const double phi = i * kDeg;
        const double cosZenith = std::sin(phi) * std::sin(phi) + std::cos(phi) * std::cos(phi) * std::cos(0.0);
        double az = 0, alt = 0;
        q2h(0.0, phi, phi, az, alt);   // τ = 0, δ = φ  →  the object is at the zenith
        INFO(Str("phi=%d deg cosZenith-1=%.3e", i, cosZenith - 1.0));
        CHECK(!std::isnan(alt));
        // ulp-below-1 inputs give asin(1−ulp) = π/2 − 1.5e−8; the clamped ones give π/2 exactly.
        CHECK_THAT(alt, WithinAbs(kPi / 2, 1e-7));
        if (cosZenith > 1.0) {
            // The guard above IS the proof that the clamp is load-bearing here: the argument is
            // outside asin's domain, so an unclamped call is a domain error. What such a call
            // returns is NOT asserted — it is implementation-defined, and asserting NaN (as this
            // test did until 2026-09-07) fails on musl, which returns a finite value. That
            // assertion was a claim about the host libm, not about this library.
            CHECK(alt == kPi / 2);   // the literal the clamp returns — portable, and the point
            ++clamped;
        }
    }
    CHECK(clamped >= 1);   // not a vacuous sweep: the trap is live on this toolchain

    // Same at the nadir (τ = 180°, δ = −φ  →  cos(zenith) = −(sin²φ + cos²φ)): a libm-dependent
    // subset of the latitudes gives −1 − 2.22e−16 there too.
    int clampedNadir = 0;
    for (int i = -90; i <= 90; ++i) {
        const double phi = i * kDeg;
        const double cosZenith = std::sin(phi) * std::sin(-phi) + std::cos(phi) * std::cos(-phi) * std::cos(kPi);
        double az = 0, alt = 0;
        q2h(kPi, -phi, phi, az, alt);
        INFO(Str("phi=%d deg cosZenith+1=%.3e", i, cosZenith + 1.0));
        CHECK(!std::isnan(alt));
        CHECK_THAT(alt, WithinAbs(-kPi / 2, 1e-7));
        if (cosZenith < -1.0) {
            CHECK(alt == -kPi / 2);   // see the zenith loop: the unclamped return is not asserted
            ++clampedNadir;
        }
    }
    CHECK(clampedNadir >= 1);

    // Toolchain-independent companions: with ε = 0 the e2q sum degenerates to sin(β) alone, so
    // β = ±π/2 hands SafeAsin exactly ±1.0 — the clamp's boundary, taken on every platform.
    double ra = 0, dec = 0;
    e2q(90 * kDeg, kPi / 2, 0.0, ra, dec);
    CHECK(dec == kPi / 2);
    e2q(90 * kDeg, -kPi / 2, 0.0, ra, dec);
    CHECK(dec == -kPi / 2);
}

TEST_CASE("transform_q2h_h2q_roundtrip_south_azimuth_convention", "[transform]") {
    // h2q (dead code) expects azimuth from SOUTH — the raw M&P convention — while q2h returns
    // azimuth from North. Round-trip therefore needs a 180° shift. Asserted so any future
    // revival of h2q knows the contract.
    const double phi = 51.48 * kDeg;
    for (double tau : {10.0, 100.0, 200.0, 350.0}) {
        for (double dec : {-60.0, -10.0, 0.0, 30.0, 75.0}) {
            double az, alt, tau2, dec2;
            q2h(tau * kDeg, dec * kDeg, phi, az, alt);
            h2q(az + 180 * kDeg, alt, phi, tau2, dec2);
            CHECK_THAT(std::remainder(tau2 - tau * kDeg, 2 * kPi), WithinAbs(0.0, 1e-10));
            CHECK_THAT(dec2, WithinAbs(dec * kDeg, 1e-11));
        }
    }
}
