// Position accuracy tests against external truth (USNO instants), with tolerances that
// DOCUMENT the current truncated-series errors (see docs/accuracy.md). After the planned
// fix these bands should be tightened by ~2 orders of magnitude.
#include "framework.h"
#include "test_helpers.h"
#include "../src/sun/sunpos.h"
#include "../src/moon/moonpos.h"
#include "../src/math/transform.h"
#include "../src/math/utils.h"
#include "goldens/usno_phases.h"
#include <cmath>

static double Cy(double engSeconds) { return engSeconds / (86400.0 * 36525.0); }

TEST(position_sun_longitude_at_usno_cardinal_instants) {
    // USNO 2026: equinoxes/solstices (UT). True λ is exactly k·90° there; the engine's error
    // is the geometric-vs-apparent gap: measured +2.8″…+48.8″ (bias ≈ missing aberration).
    struct { double t, targetDeg; } cases[] = {
        {Eng(2026, 3, 20, 14, 46), 0},
        {Eng(2026, 6, 21, 8, 25), 90},
        {Eng(2026, 9, 23, 0, 5), 180},
        {Eng(2026, 12, 21, 20, 50), 270},
    };
    for (auto& c : cases) {
        double lon, dist;
        SunPos(Cy(c.t), lon, dist);
        const double errArcsec = std::remainder(lon / kDeg - c.targetDeg, 360.0) * 3600.0;
        CHECK_IN(errArcsec, -15.0, 75.0);  // current-state band; tighten to ±2″ after the fix
    }
}

TEST(position_sun_distance_annual_sweep) {
    double mn = 10, mx = 0;
    int mnDay = -1, mxDay = -1;
    for (int d = 0; d < 365; ++d) {
        double lon, dist;
        SunPos(Cy(Eng(2026, 1, 1) + d * 86400.0), lon, dist);
        if (dist < mn) { mn = dist; mnDay = d; }
        if (dist > mx) { mx = dist; mxDay = d; }
    }
    CHECK_IN(mn, 0.982, 0.984);   // perihelion distance ~0.9833 AU
    CHECK_IN(mx, 1.016, 1.018);   // aphelion ~1.0167 AU
    CHECK_IN(mnDay, 0, 8);        // perihelion in early January
    CHECK_IN(mxDay, 180, 190);    // aphelion in early July
}

TEST(position_moon_elongation_at_usno_new_moons) {
    // At a true new-moon instant the true elongation is 0; the engine's residual is its
    // combined series error. Measured range across 2026 samples: −0.051°…+0.016°.
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind != 0) continue;
        if (p.year != 2020 && p.year != 2023 && p.year != 2026 && p.year != 2030) continue;
        const double t = Eng(p.year, p.month, p.day, p.hour, p.minute);
        const double err = std::remainder(ElongationDegAt(t), 360.0);
        CHECK_IN(err, -0.07, 0.07);  // current-state band (≈ ±8 min of phase time)
        ++checked;
    }
    CHECK(checked >= 45);
}

TEST(position_moon_longitude_rate_and_ranges) {
    double prevLam = -1;
    for (int d = 0; d < 60; ++d) {
        const double t = Eng(2026, 1, 1) + d * 86400.0;
        double lam, bet, dist;
        MoonPos(Cy(t), lam, bet, dist);
        CHECK_IN(lam, 0.0, 2 * kPi);
        CHECK_IN(bet / kDeg, -5.5, 5.5);
        CHECK_IN(dist, 0.90, 1.07);            // units of 384400 km
        CHECK_IN(dist * 384400.0, 350000.0, 411000.0);
        if (prevLam >= 0) {
            const double step = norm(lam - prevLam, 2 * kPi) / kDeg;
            CHECK_IN(step, 11.0, 15.6);        // daily motion 11.8–14.9°/day + series jitter
        }
        prevLam = lam;
    }
}

TEST(position_moon_latitude_explores_full_range) {
    // Over 2026 the sampled |β| must actually reach near the ±5.1° inclination, not just stay small.
    double mn = 10, mx = -10;
    for (int h = 0; h < 365 * 4; ++h) {
        double lam, bet, dist;
        MoonPos(Cy(Eng(2026, 1, 1) + h * 6 * 3600.0), lam, bet, dist);
        mn = std::fmin(mn, bet / kDeg);
        mx = std::fmax(mx, bet / kDeg);
    }
    CHECK_IN(mn, -5.5, -4.9);
    CHECK_IN(mx, 4.9, 5.5);
}

TEST(position_api_equatorial_consistent_with_manual_e2q) {
    for (double t : {Eng(2026, 9, 2, 8, 30), Eng(2020, 2, 2), Eng(1997, 10, 10, 19, 45, 36)}) {
        Mc mc;
        mcSetTime(mc, t, 0);
        double lam, bet, dist, ra, dec, dist2;
        mcGetEclipticPosition(mc, lam, bet, dist);
        mcGetEquatorialPosition(mc, ra, dec, dist2);
        double ra2, dec2;
        e2q(lam, bet, EclipticInclination(Cy(t)), ra2, dec2);
        CHECK_NEAR(ra, ra2, 1e-12);
        CHECK_NEAR(dec, dec2, 1e-12);
        CHECK_NEAR(dist, dist2, 0.0);
    }
}

TEST(position_api_stellar_time_matches_transform_layer) {
    Mc mc;
    const double t = Eng(2026, 3, 10, 6);
    mcSetTime(mc, t, 0);
    mcSetLocation(mc, -78.4678, -0.1807);
    double g = 0, l = 0;
    mcGetGlobalStellarTime(mc, g);
    mcGetLocalStellarTime(mc, l);
    CHECK_NEAR(g, GlobalStellarTime(Cy(t)), 1e-9);
    CHECK_NEAR(l - g, -78.4678 / 360.0 * 86400.0, 1e-6);
}
