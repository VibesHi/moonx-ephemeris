// Check solar longitude and lunar elongation near USNO events. Compare airless altitudes
// and azimuths with JPL Horizons. Check ranges, daily motion and agreement between the
// public API, core calculations and coordinate transforms.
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

TEST_CASE("position_subpoints_put_the_centres_overhead", "[position]") {
    bool north[2] = {}, south[2] = {}, wrap[2] = {};
    for (int i=0; i<=1000; ++i) {
        const double offset = i == 1000 ? 0 : (i*137%359)*86400. + (i*17%23)*3600.;
        const double t = kMinSupportedTimeSeconds + i * (kMaxSupportedTimeSeconds-kMinSupportedTimeSeconds)/1000 + offset;
        double lon[2], lat[2];
        REQUIRE(mdcSunMoonSubpoints(t,&lon[0],&lat[0],&lon[1],&lat[1]) == 0);
        for (int k : {0,1}) {
            CAPTURE(i,k,t);
            REQUIRE((-kPi <= lon[k] && lon[k] < kPi));
            REQUIRE(std::abs(lat[k]) <= kPi/2);
            north[k] |= lat[k] > 0;
            south[k] |= lat[k] < 0;
            wrap[k] |= std::abs(lon[k]) > 178*kDeg;
            double alt, az;
            const auto horizontal = k ? mdcMoonHorizontal : mdcSunHorizontal;
            REQUIRE(horizontal(t,lon[k],lat[k],&alt,&az) == 0);
            CHECK(std::abs(alt-kPi/2) < 4e-12);
        }
        double q;
        REQUIRE(mdcMoonParallacticAngle(t,lon[1],lat[1],&q) == 0);
        CHECK(std::isnan(q));
        REQUIRE(mdcMoonParallacticAngle(t,lon[1],lat[1]+1e-7,&q) == 0);
        CHECK(std::isfinite(q));
    }
    for (int k : {0,1}) CHECK((north[k] && south[k] && wrap[k]));
}

TEST_CASE("position_map_and_orientation_validate_all_outputs", "[position]") {
    double a,b,c,d;
    CHECK(mdcSunMoonSubpoints(0,nullptr,&b,&c,&d) == 5);
    CHECK(mdcSunMoonSubpoints(0,&a,nullptr,&c,&d) == 5);
    CHECK(mdcSunMoonSubpoints(0,&a,&b,nullptr,&d) == 5);
    CHECK(mdcSunMoonSubpoints(0,&a,&b,&c,nullptr) == 5);
    CHECK(mdcMoonParallacticAngle(0,0,0,nullptr) == 5);
    for (double bad : {std::nan(""), kMaxSupportedTimeSeconds+1}) {
        CHECK(mdcSunMoonSubpoints(bad,&a,&b,&c,&d) == 5);
        CHECK(mdcMoonParallacticAngle(bad,0,0,&a) == 5);
        CHECK(mdcMoonParallacticAngle(0,bad,0,&a) == 5);
        CHECK(mdcMoonParallacticAngle(0,0,bad,&a) == 5);
    }
}

TEST_CASE("position_sun_longitude_at_usno_cardinal_instants", "[position]") {
    // At the four 2026 equinoxes and solstices the Sun's apparent longitude reaches
    // successive multiples of 90°. USNO prints UT to the minute, so the sampled longitude
    // can differ from the target. Allow ±2.5″ at each sample: the Sun's longitude advances
    // about 2.5″ per minute, one printed minute.
    // The June sample is one minute later than the entry in goldens/usno_seasons.h.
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
        CHECK_THAT(errArcsec, InRange(-2.5, 2.5));
    }
}

TEST_CASE("position_core_sun_ecliptic_is_the_sunpos_layer_verbatim", "[position]") {
    // SunEclipticAt converts seconds to centuries and returns both SunPos outputs unchanged.
    // Exact equality catches an extra correction or a change of units.
    for (double t : {Eng(2026, 3, 20, 14, 46), Eng(1997, 10, 10, 19, 45, 36), Eng(2126, 6, 15)}) {
        double lonCore = -1, auCore = -1, lonRef = -1, auRef = -1;
        core::SunEclipticAt(t, lonCore, auCore);
        SunPos(Cy(t), lonRef, auRef);
        INFO(Str("t=%s", FmtUtc(t).c_str()));
        CHECK(lonCore == lonRef);
        CHECK(auCore == auRef);
        // InRange is inclusive, so this also accepts 2π; public angles wrap to [0, 2π)
        // (docs/api.md).
        CHECK_THAT(lonCore, InRange(0.0, 2 * kPi));
        CHECK_THAT(auCore, InRange(0.98, 1.02)); // core distance in AU
    }
    // Apply the same ±2.5″ longitude check to SunEclipticAt at the four 2026 UT minutes.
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
    CHECK_THAT(mn, InRange(0.982, 0.984)); // perihelion distance in AU
    CHECK_THAT(mx, InRange(1.016, 1.018)); // aphelion distance in AU
    CHECK_THAT(mnDay, InRange(0, 8));      // perihelion in early January
    CHECK_THAT(mxDay, InRange(180, 190));  // aphelion in early July
}

TEST_CASE("position_moon_elongation_at_usno_new_moons", "[position]") {
    // For new moons in 2020, 2023, 2026 and 2030, compare elongation at the printed USNO
    // UT minute with 0° along the shortest arc. The residual can reflect time rounding,
    // clock differences and the solar and lunar positions. Half a minute at the mean elongation
    // rate of 12.19°/day is 0.0042°.
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind != 0) continue;
        if (p.year != 2020 && p.year != 2023 && p.year != 2026 && p.year != 2030) continue;
        const double t = Eng(p.year, p.month, p.day, p.hour, p.minute);
        const double err = std::remainder(ElongationDegAt(t), 360.0);
        CHECK_THAT(err, InRange(-0.006, 0.006)); // degrees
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
            CHECK_THAT(step, InRange(11.0, 15.6)); // daily advance in degrees
        }
        prevLam = lam;
    }
}

TEST_CASE("position_moon_latitude_explores_full_range", "[position]") {
    // Check both the northern and southern extremes of lunar latitude over 2026. The Moon's
    // orbit is inclined about 5.1° to the ecliptic, so each extreme should exceed 4.9°.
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
    // JPL Horizons (DE441) at 30° E, 50° N, sea level. Send one GET per body to
    // https://ssd.jpl.nasa.gov/api/horizons.api with COMMAND='301' (Moon) or '10' (Sun).
    //   format=text EPHEM_TYPE=OBSERVER CENTER='coord@399' COORD_TYPE=GEODETIC
    //   SITE_COORD='30,50,0' TIME_TYPE='TT' TLIST='2459933.25' REF_SYSTEM=ICRF
    //   QUANTITIES='4,30,49' APPARENT=AIRLESS CSV_FORMAT=YES CAL_FORMAT=JD
    //   ANG_FORMAT=DEG EXTRA_PREC=YES
    // Q4 gives azimuth then elevation in degrees. Q30 (TDB−UTC) and Q49 (UT1−UTC) are
    // in seconds. The rows between $$SOE and $$EOE, Moon then Sun, each ending in LF,
    // have SHA-256 f7da9fb69882a6eb23decb33437ea667b00b9e95dc28d6e24d4498ac5c0c887f.
    // 2459933.250000000, , ,  347.086772139,     -53.856825827,     69.183531,  -0.01793,
    // 2459933.250000000, , ,  277.235212565,     -37.097554422,     69.183531,  -0.01793,
    //
    // Match TT for the ephemeris. Set J = 2459933.25, D = J - 2451545 and u = D*86400.
    // Repeat u = D*86400 - DeltaTSeconds(u/86400) five times, then set t = u + 64.
    // For Horizons UT1, use SOFA with the site's WGS84 cylindrical coordinates in km.
    // iauDtdb(J, 0, frac(J + 0.5 - Q30/86400), 30*kDeg, 4107.86409, 4862.78904)
    // gives TDB−TT ≈ −0.000471185811 s. Set dt = Q30 - (TDB−TT) - Q49 in seconds.
    // Horizons UT1 in engine seconds is h = (D - dt/86400)*86400 + 64.
    // Preserve the local sidereal angle at h using HorizonFrame's GAST in src/core.cpp.
    // lon = HorizonFrame(h, 30*kDeg).local - HorizonFrame(t, 0).local.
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
    // LocalStellarTime adds the longitude offset in seconds to GMST without wrapping.
    // api_lmst_is_gmst_advanced_by_longitude in api_tests.cpp checks mdcLmst and its wrap.
    CHECK_THAT(LocalStellarTime(Cy(t), -78.4678 * kDeg) - g,
               WithinAbs(-78.4678 / 360.0 * 86400.0, 1e-6));
}
