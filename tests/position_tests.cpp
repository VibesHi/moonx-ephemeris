// Position accuracy tests against external truth (USNO instants), with tolerances that
// DOCUMENT the current truncated-series errors (see docs/accuracy.md). After the planned
// fix these bands should be tightened by ~2 orders of magnitude.
#include "testing.h"
#include "../src/mdc.h"
#include "../src/core.h"
#include "../src/sun/sunpos.h"
#include "../src/moon/moonpos.h"
#include "../src/math/deltat.h"
#include "../src/math/nutation.h"
#include "../src/math/transform.h"
#include "../src/math/utils.h"
#include "goldens/usno_phases.h"
#include <cmath>

using namespace mdc;

using Catch::Matchers::WithinAbs;

static double Cy(double engSeconds) {
    return engSeconds / (86400.0 * 36525.0);
}

TEST_CASE("position_sun_longitude_at_usno_cardinal_instants", "[position]") {
    // USNO 2026: equinoxes/solstices (UT). True λ is exactly k·90° there. TIGHTENED 2026-09-02
    // with the position swap: the old band −15″…+75″ documented the missing-aberration bias of
    // the truncated MiniSun series (audit G9); the apparent longitude measures −1.58″…+0.99″
    // here (re-measured 2026-12-03; −1.57″ before 3.2.0), and ±1″ of that is USNO's own
    // minute-rounded instant (the Sun moves ~2.5″ per minute).
    struct {
        double t, targetDeg;
    } cases[] = {
        {Eng(2026, 3, 20, 14, 46), 0},
        {Eng(2026, 6, 21, 8, 25), 90},
        {Eng(2026, 9, 23, 0, 5), 180},
        {Eng(2026, 12, 21, 20, 50), 270},
    };
    for (auto& c : cases) {
        double lon, dist;
        SunPos(Cy(c.t), lon, dist);
        const double errArcsec = std::remainder(lon / kDeg - c.targetDeg, 360.0) * 3600.0;
        CHECK_THAT(errArcsec, InRange(-2.5, 2.5)); // measured worst 1.58″
    }
}

TEST_CASE("position_core_sun_ecliptic_is_the_sunpos_layer_verbatim", "[position]") {
    // ADDED 2026-09-02 (audit G38): mdc::core::SunEclipticAt shipped with no test at all — the one
    // core entry point the suite never called, hidden by a coverage report that was not reading
    // this file. It is a straight delegation to SunPos, and the delegation is asserted BITWISE so
    // that any future divergence (a unit change, a re-derivation, an added correction) shows up
    // here rather than only in whatever the v2 surface happens to sample.
    for (double t : {Eng(2026, 3, 20, 14, 46), Eng(1997, 10, 10, 19, 45, 36), Eng(2126, 6, 15)}) {
        double lonCore = -1, auCore = -1, lonRef = -1, auRef = -1;
        core::SunEclipticAt(t, lonCore, auCore);
        SunPos(Cy(t), lonRef, auRef);
        INFO(Str("t=%s", FmtUtc(t).c_str()));
        CHECK(lonCore == lonRef);
        CHECK(auCore == auRef);
        CHECK_THAT(lonCore, InRange(0.0, 2 * kPi));   // documented [0, 2π) half-open range
        CHECK_THAT(auCore, InRange(0.98, 1.02));      // AU here, not kilometres — the core's unit
    }
    // Truth band on the core itself, not only on the public wrapper: the same four USNO 2026
    // cardinal instants and the same ±2.5″ band as the test above (measured worst 1.58″).
    struct {
        double t, targetDeg;
    } cases[] = {
        {Eng(2026, 3, 20, 14, 46), 0},
        {Eng(2026, 6, 21, 8, 25), 90},
        {Eng(2026, 9, 23, 0, 5), 180},
        {Eng(2026, 12, 21, 20, 50), 270},
    };
    for (auto& c : cases) {
        double lon = 0, au = 0;
        core::SunEclipticAt(c.t, lon, au);
        CHECK_THAT(std::remainder(lon / kDeg - c.targetDeg, 360.0) * 3600.0, InRange(-2.5, 2.5));
    }
}

TEST_CASE("position_sun_distance_annual_sweep", "[position]") {
    double mn = 10, mx = 0;
    int mnDay = -1, mxDay = -1;
    for (int d = 0; d < 365; ++d) {
        double lon, dist;
        SunPos(Cy(Eng(2026, 1, 1) + d * 86400.0), lon, dist);
        if (dist < mn) {
            mn = dist;
            mnDay = d;
        }
        if (dist > mx) {
            mx = dist;
            mxDay = d;
        }
    }
    CHECK_THAT(mn, InRange(0.982, 0.984)); // perihelion distance ~0.9833 AU
    CHECK_THAT(mx, InRange(1.016, 1.018)); // aphelion ~1.0167 AU
    CHECK_THAT(mnDay, InRange(0, 8));      // perihelion in early January
    CHECK_THAT(mxDay, InRange(180, 190));  // aphelion in early July
}

TEST_CASE("position_moon_elongation_at_usno_new_moons", "[position]") {
    // At a true new-moon instant the true elongation is 0; the engine's residual is its
    // combined series error. TIGHTENED 2026-09-02 with the position swap: was ±0.07°
    // (≈ ±8 min of phase time), measured worst 0.00492° across the sampled years (0.00495° before
    // 3.2.0; re-measured 2026-12-03). That residual
    // is dominated by the oracle, not the engine: USNO publishes the instant rounded to the
    // minute, and ±0.5 min of elongation is ±0.0042° at the mean rate of 12.19°/day.
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind != 0) continue;
        if (p.year != 2020 && p.year != 2023 && p.year != 2026 && p.year != 2030) continue;
        const double t = Eng(p.year, p.month, p.day, p.hour, p.minute);
        const double err = std::remainder(ElongationDegAt(t), 360.0);
        CHECK_THAT(err, InRange(-0.006, 0.006)); // measured worst 0.00492 (USNO rounding-limited)
        ++checked;
    }
    CHECK(checked >= 45);
}

TEST_CASE("position_moon_longitude_rate_and_ranges", "[position]") {
    double prevLam = -1;
    for (int d = 0; d < 60; ++d) {
        const double t = Eng(2026, 1, 1) + d * 86400.0;
        double lam, bet, dist;
        MoonPos(Cy(t), lam, bet, dist);
        CHECK_THAT(lam, InRange(0.0, 2 * kPi));
        CHECK_THAT(bet / kDeg, InRange(-5.5, 5.5));
        CHECK_THAT(dist, InRange(0.90, 1.07)); // units of 384400 km
        CHECK_THAT(dist * 384400.0, InRange(350000.0, 411000.0));
        if (prevLam >= 0) {
            const double step = norm(lam - prevLam, 2 * kPi) / kDeg;
            CHECK_THAT(step, InRange(11.0, 15.6)); // daily motion 11.8–14.9°/day + jitter
        }
        prevLam = lam;
    }
}

TEST_CASE("position_moon_latitude_explores_full_range", "[position]") {
    // Over 2026 the sampled |β| must reach near the ±5.1° inclination, not just stay small.
    double mn = 10, mx = -10;
    for (int h = 0; h < 365 * 4; ++h) {
        double lam, bet, dist;
        MoonPos(Cy(Eng(2026, 1, 1) + h * 6 * 3600.0), lam, bet, dist);
        mn = std::fmin(mn, bet / kDeg);
        mx = std::fmax(mx, bet / kDeg);
    }
    CHECK_THAT(mn, InRange(-5.5, -4.9));
    CHECK_THAT(mx, InRange(4.9, 5.5));
}

TEST_CASE("position_api_equatorial_consistent_with_manual_e2q", "[position]") {
    for (double t : {Eng(2026, 9, 2, 8, 30), Eng(2020, 2, 2), Eng(1997, 10, 10, 19, 45, 36)}) {
        double lam, bet, dist, ra, dec, dist2;
        CHECK(mdcMoonEcliptic(t, &lam, &bet, &dist) == 0);
        CHECK(mdcMoonEquatorial(t, &ra, &dec, &dist2) == 0);
        // Rotate the apparent direction by the true obliquity at reception.
        const double tt = TerrestrialTimeDays((t - kEngineEpochToUtSeconds) / 86400.0);
        double dpsi, deps, ra2, dec2;
        PositionNutation(tt, dpsi, deps);
        e2q(lam, bet, MeanObliquityDeg(tt) * kDeg + deps * kArcsecToRad, ra2, dec2);
        CHECK_THAT(ra, WithinAbs(ra2, 1e-12));
        CHECK_THAT(dec, WithinAbs(dec2, 1e-12));
        CHECK(dist == dist2);
    }
}

TEST_CASE("position_horizontal_airless_centres_at_sea_level", "[position]") {
    // Horizons Q4 at JD 2459933.25 TT, 30 E, 50 N, height zero. Invert the
    // engine TT clock and offset longitude by GAST(UT1) - GAST(t) to match both clocks.
    const double t = 724744790.755224, lon = 0.5238935844519403, lat = 50 * kDeg;
    const double tolerance = 1.5 * kDeg / 3600;
    double alt, az;
    REQUIRE(mdcMoonHorizontal(t, lon, lat, &alt, &az) == 0);
    CHECK_THAT(alt, WithinAbs(-53.856825827 * kDeg, tolerance));
    CHECK_THAT(az, WithinAbs(347.086772139 * kDeg, tolerance));
    REQUIRE(mdcSunHorizontal(t, lon, lat, &alt, &az) == 0);
    CHECK_THAT(alt, WithinAbs(-37.097554422 * kDeg, tolerance));
    CHECK_THAT(az, WithinAbs(277.235212565 * kDeg, tolerance));
}

TEST_CASE("position_api_stellar_time_matches_transform_layer", "[position]") {
    const double t = Eng(2026, 3, 10, 6);
    double g = 0;
    CHECK(mdcGmst(t, &g) == 0);
    CHECK_THAT(g, WithinAbs(GlobalStellarTime(Cy(t)), 1e-9));
    // The local-sidereal half of this test went with v1: mdc* publishes GMST only. The identity
    // it asserted (lmst - gmst == longitude as a fraction of a day) is a property of the
    // transform layer, so it is checked there directly rather than through a public entry point.
    CHECK_THAT(LocalStellarTime(Cy(t), -78.4678 * kDeg) - g,
               WithinAbs(-78.4678 / 360.0 * 86400.0, 1e-6));
}
