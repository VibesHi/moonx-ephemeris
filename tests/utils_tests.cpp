// Unit tests for src/math/utils.cpp — including its traps, asserted as current behavior.
#include "testing.h"
#include "../src/math/utils.h"
#include <cmath>

using namespace mdc;

using Catch::Matchers::WithinAbs;

TEST_CASE("utils_deg_is_radians_per_degree", "[utils]") {
    CHECK_THAT(Deg() * 180.0, WithinAbs(3.14159265358979323846, 1e-15));
    CHECK_THAT(360 * Deg(), WithinAbs(2 * 3.14159265358979323846, 1e-15));
}

TEST_CASE("utils_norm_wraps_into_range_for_any_sign", "[utils]") {
    CHECK_THAT(norm(370, 360), WithinAbs(10, 1e-12));
    CHECK_THAT(norm(-10, 360), WithinAbs(350, 1e-12));
    CHECK_THAT(norm(720.5, 360), WithinAbs(0.5, 1e-12));
    CHECK_THAT(norm(-720.5, 360), WithinAbs(359.5, 1e-12));
    CHECK(norm(0, 360) == 0.0);
    CHECK(norm(360, 360) == 0.0);
    CHECK_THAT(norm(-1e-9, 360), WithinAbs(360.0 - 1e-9, 1e-15));
    CHECK_THAT(norm(5.5, 1.0), WithinAbs(0.5, 1e-12));
}

TEST_CASE("utils_norm_clamps_at_the_wrap_boundary_G54", "[utils]") {
    // Audit G54, pinned 2026-09-02. The bare expression value − floor(value/range)·range does NOT
    // always land in [0, range) when `range` is INEXACT (2π is the case that matters here): one ulp
    // below an exact multiple of 2π the quotient rounds up across the integer and the subtraction
    // yields a tiny NEGATIVE number. Downstream that turned a longitude a hair before 0° Aries into
    // "360°", which made the zodiac search skip the imminent ingress and report the next one,
    // ~2.3 days late. norm() clamps both ends; this pins that it does.
    //
    // Measured 2026-09-02 over k = 1…200 with value = nextbelow(k·2π): 18 of the 200 multiples
    // produce a negative bare result (worst −8.53e−14), and none produces one ≥ range. norm() must
    // return exactly 0 for those and must never leave [0, 2π) for any of them.
    int negativeBare = 0;
    for (int k = 1; k <= 200; ++k) {
        const double v = std::nextafter(k * 2 * kPi, 0.0);
        const double bare = v - std::floor(v / (2 * kPi)) * (2 * kPi);
        if (bare < 0.0) ++negativeBare;
        INFO(Str("k=%d bare=%.6e", k, bare));
        // upper bound is nextbelow(2π): the contract is HALF-open, and InRange is inclusive
        CHECK_THAT(norm(v, 2 * kPi), InRange(0.0, std::nextafter(2 * kPi, 0.0)));
    }
    // Guard against a vacuous sweep: if the toolchain ever stopped producing the negative bare
    // value, this test would be pinning nothing and must say so rather than pass quietly.
    CHECK(negativeBare >= 1);
    // The concrete case the fix was written against — measured bare value −7.105e−15 at k = 17.
    const double v17 = std::nextafter(17 * 2 * kPi, 0.0);
    CHECK(v17 - std::floor(v17 / (2 * kPi)) * (2 * kPi) < 0.0);
    CHECK(norm(v17, 2 * kPi) == 0.0);
    CHECK(!std::signbit(norm(v17, 2 * kPi)));   // +0.0, never −0.0: the sign leaks into atan2 users
}

TEST_CASE("utils_dms_sign_propagates_to_minutes_seconds", "[utils]") {
    CHECK_THAT(DMS(30) / Deg(), WithinAbs(30.0, 1e-12));
    CHECK_THAT(DMS(30, 30) / Deg(), WithinAbs(30.5, 1e-12));
    CHECK_THAT(DMS(-30, 30) / Deg(), WithinAbs(-30.5, 1e-12));
    CHECK_THAT(DMS(23, 26, 21.448) / Deg(), WithinAbs(23.0 + 26.0 / 60 + 21.448 / 3600, 1e-12));
    CHECK_THAT(DMS(0, 30) / Deg(), WithinAbs(0.5, 1e-12));
    // Trap (documented in docs/time-and-coordinates.md §5): a negative zero degree part cannot
    // carry its sign — DMS(-0.0, 30) is +0.5°, not −0.5°.
    CHECK_THAT(DMS(-0.0, 30) / Deg(), WithinAbs(0.5, 1e-12));
}

TEST_CASE("utils_hms_scales_hours_but_not_minutes", "[utils]") {
    CHECK_THAT(HMS(1) / Deg(), WithinAbs(15.0, 1e-12));
    CHECK_THAT(HMS(24) / Deg(), WithinAbs(360.0, 1e-12));
    // Trap: minutes are NOT scaled by 15 — HMS(1, 30) is 15.5°, not the 22.5° that
    // "1h30m of time" would be. (This made the
    // since-removed TimeEquationRad 15x too small.)
    CHECK_THAT(HMS(1, 30) / Deg(), WithinAbs(15.5, 1e-12));
}

TEST_CASE("utils_sec_converts_arcseconds", "[utils]") {
    CHECK_THAT(sec(3600) / Deg(), WithinAbs(1.0, 1e-12));
    CHECK_THAT(sec(-3600) / Deg(), WithinAbs(-1.0, 1e-12));
    CHECK_THAT(sec(1296000) / Deg(), WithinAbs(360.0, 1e-9));
}
