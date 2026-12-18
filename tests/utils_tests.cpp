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

TEST_CASE("utils_norm_clamps_at_the_wrap_boundary", "[utils]") {
    // Just below a multiple of 2π, the quotient can round up to an integer, leaving a
    // slightly negative remainder after subtraction. Unclamped, that would put a longitude just
    // before 0° Aries at 360° and make a zodiac search skip the imminent crossing. Check that
    // norm() stays in [0, 2π) throughout the sweep.
    int negativeBare = 0;
    for (int k = 1; k <= 200; ++k) {
        const double v = std::nextafter(k * 2 * kPi, 0.0);
        const double bare = v - std::floor(v / (2 * kPi)) * (2 * kPi);
        if (bare < 0.0) ++negativeBare;
        INFO(Str("k=%d bare=%.6e", k, bare));
        // InRange includes both endpoints, so use the largest double below 2π.
        CHECK_THAT(norm(v, 2 * kPi), InRange(0.0, std::nextafter(2 * kPi, 0.0)));
    }
    // Ensure the sweep exercises the negative-remainder case at least once.
    CHECK(negativeBare >= 1);

    // At k = 17, the bare remainder is negative and norm() must return +0.0.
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
    // DMS subtracts minutes and seconds only when deg < 0. For −0.0 the comparison is false.
    CHECK_THAT(DMS(-0.0, 30) / Deg(), WithinAbs(0.5, 1e-12));
}
