// Unit tests for src/math/utils.cpp — including its traps, asserted as current behavior.
#include "framework.h"
#include "../src/math/utils.h"
#include <cmath>

TEST(utils_deg_is_radians_per_degree) {
    CHECK_NEAR(Deg() * 180.0, 3.14159265358979323846, 1e-15);
    CHECK_NEAR(360 * Deg(), 2 * 3.14159265358979323846, 1e-15);
}

TEST(utils_norm_wraps_into_range_for_any_sign) {
    CHECK_NEAR(norm(370, 360), 10, 1e-12);
    CHECK_NEAR(norm(-10, 360), 350, 1e-12);
    CHECK_NEAR(norm(720.5, 360), 0.5, 1e-12);
    CHECK_NEAR(norm(-720.5, 360), 359.5, 1e-12);
    CHECK_NEAR(norm(0, 360), 0, 0.0);
    CHECK_NEAR(norm(360, 360), 0, 0.0);
    CHECK_NEAR(norm(-1e-9, 360), 360.0 - 1e-9, 1e-15);
    CHECK_NEAR(norm(5.5, 1.0), 0.5, 1e-12);
}

TEST(utils_dms_sign_propagates_to_minutes_seconds) {
    CHECK_NEAR(DMS(30) / Deg(), 30.0, 1e-12);
    CHECK_NEAR(DMS(30, 30) / Deg(), 30.5, 1e-12);
    CHECK_NEAR(DMS(-30, 30) / Deg(), -30.5, 1e-12);
    CHECK_NEAR(DMS(23, 26, 21.448) / Deg(), 23.0 + 26.0 / 60 + 21.448 / 3600, 1e-12);
    CHECK_NEAR(DMS(0, 30) / Deg(), 0.5, 1e-12);
    // Trap (documented in docs/time-and-coordinates.md §5): a negative zero degree part cannot
    // carry its sign — DMS(-0.0, 30) is +0.5°, not −0.5°.
    CHECK_NEAR(DMS(-0.0, 30) / Deg(), 0.5, 1e-12);
}

TEST(utils_hms_scales_hours_but_not_minutes) {
    CHECK_NEAR(HMS(1) / Deg(), 15.0, 1e-12);
    CHECK_NEAR(HMS(24) / Deg(), 360.0, 1e-12);
    // Trap: minutes are NOT scaled by 15 — HMS(1, 30) is 15.5°, not the 22.5° that
    // "1h30m of time" would be. This is what makes the dead TimeEquationRad 15x too small.
    CHECK_NEAR(HMS(1, 30) / Deg(), 15.5, 1e-12);
}

TEST(utils_sec_converts_arcseconds) {
    CHECK_NEAR(sec(3600) / Deg(), 1.0, 1e-12);
    CHECK_NEAR(sec(-3600) / Deg(), -1.0, 1e-12);
    CHECK_NEAR(sec(1296000) / Deg(), 360.0, 1e-9);
}
