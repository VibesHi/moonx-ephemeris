// API-contract tests: lifecycle, status-code gates, argument ranges, caching semantics —
// including the known bugs asserted AS CURRENT BEHAVIOR (flip these when fixing).
#include "framework.h"
#include "test_helpers.h"
#include <cmath>
#include <cstring>

TEST(api_buffer_size_and_lifecycle) {
    const int size = mcGetApiBufferSize();
    CHECK_IN(size, 64, 1024);              // sanity: small POD object, compiler-dependent
    CHECK_EQ_INT(mcGetApiBufferSize(), size);
    void* buf = std::malloc((size_t)size);
    CHECK_EQ_INT(mcInit(buf), 0);
    CHECK_EQ_INT(mcDestroy(buf), 0);
    std::free(buf);
}

TEST(api_invalid_object_rejected) {
    char zeroed[1024];
    std::memset(zeroed, 0, sizeof zeroed);
    double a, b, c;
    int i;
    CHECK_EQ_INT(mcGetEclipticPosition(zeroed, a, b, c), 2);
    CHECK_EQ_INT(mcSetTime(zeroed, 0, 0), 2);
    CHECK_EQ_INT(mcSetLocation(zeroed, 0, 0), 2);
    CHECK_EQ_INT(mcGetRiseCount(zeroed, i), 2);
    CHECK_EQ_INT(mcDestroy(zeroed), 2);
    CHECK_EQ_INT(mcGetElongation(nullptr, a), 2);
}

TEST(api_gates_before_settime) {
    Mc mc;  // fresh: no time, no location → InvalidDate (3) for time-gated getters
    double a, b, c;
    int i;
    CHECK_EQ_INT(mcGetEclipticPosition(mc, a, b, c), 3);
    CHECK_EQ_INT(mcGetEquatorialPosition(mc, a, b, c), 3);
    CHECK_EQ_INT(mcGetElongation(mc, a), 3);
    CHECK_EQ_INT(mcGetElongationPrecise(mc, a), 3);
    CHECK_EQ_INT(mcGetPhaseInformation(mc, a, b, c), 3);
    CHECK_EQ_INT(mcGetPhaseInformationPrecise(mc, a, b, c), 3);
    CHECK_EQ_INT(mcGetRelativePlanetshine(mc, a), 3);
    CHECK_EQ_INT(mcGetNewMoon(mc, a), 3);
    CHECK_EQ_INT(mcGetGlobalStellarTime(mc, a), 3);
    CHECK_EQ_INT(mcGetRiseCount(mc, i), 3);       // time checked before location here
    CHECK_EQ_INT(mcGetLocalStellarTime(mc, a), 4);  // location checked first here
}

TEST(api_gates_before_setlocation) {
    Mc mc;
    mcSetTime(mc, Eng(2026, 9, 2, 8, 30), 0);
    double a, b, c;
    int i;
    CHECK_EQ_INT(mcGetMoonHorizontalPosition(mc, a, b, c), 4);
    CHECK_EQ_INT(mcGetSunHorizontalPosition(mc, a, b, c), 4);
    CHECK_EQ_INT(mcGetLocalStellarTime(mc, a), 4);
    CHECK_EQ_INT(mcMoonGetRiseSet(mc, a, b), 4);
    CHECK_EQ_INT(mcGetSunRiseSet(mc, a, b), 4);
    CHECK_EQ_INT(mcMoonGetNextRise(mc, Eng(2026, 9, 2), a), 4);
    CHECK_EQ_INT(mcGetNextMoonDayStart(mc, Eng(2026, 9, 2), a), 4);
    CHECK_EQ_INT(mcGetRiseCount(mc, i), 4);
}

TEST(api_setlocation_ranges) {
    Mc mc;
    CHECK_EQ_INT(mcSetLocation(mc, -180.0, 0.0), 0);
    CHECK_EQ_INT(mcSetLocation(mc, -180.0001, 0.0), 5);   // ArgumentRange
    CHECK_EQ_INT(mcSetLocation(mc, 359.9999, 0.0), 0);
    CHECK_EQ_INT(mcSetLocation(mc, 360.0, 0.0), 5);
    CHECK_EQ_INT(mcSetLocation(mc, 0.0, 89.9999), 0);
    CHECK_EQ_INT(mcSetLocation(mc, 0.0, 90.0), 5);        // +90 rejected…
    CHECK_EQ_INT(mcSetLocation(mc, 0.0, -90.0), 0);       // …while −90 is accepted (quirk)
    CHECK_EQ_INT(mcSetLocation(mc, 0.0, -90.0001), 5);
}

TEST(api_setlocation_wraps_longitudes_above_180) {
    const double t = Eng(2026, 9, 2, 8, 30);
    double a1, z1, p1, a2, z2, p2;
    {
        Mc mc;
        CHECK_EQ_INT(mcSetLocation(mc, 200.0, 45.0), 0);
        mcSetTime(mc, t, 0);
        mcGetMoonHorizontalPosition(mc, a1, z1, p1);
    }
    {
        Mc mc;
        CHECK_EQ_INT(mcSetLocation(mc, -160.0, 45.0), 0);
        mcSetTime(mc, t, 0);
        mcGetMoonHorizontalPosition(mc, a2, z2, p2);
    }
    CHECK(a1 == a2 && z1 == z2 && p1 == p2);  // bitwise: same wrapped longitude
}

TEST(api_settime_accepts_any_epoch_distance) {
    Mc mc;
    CHECK_EQ_INT(mcSetTime(mc, Eng(1600, 1, 1), 0), 0);   // ±100 y clamp removed in 09e3e75
    CHECK_EQ_INT(mcSetTime(mc, Eng(2500, 1, 1), 0), 0);
    double lam, bet, dist;
    CHECK_EQ_INT(mcGetEclipticPosition(mc, lam, bet, dist), 0);
    CHECK_IN(lam, 0.0, 2 * kPi);
}

TEST(api_stale_planetshine_bug_D3_documented) {
    // CURRENT BUG, asserted on purpose (docs/api.md): mcSetTime does NOT invalidate the
    // planetshine cache, so the same object keeps returning the first queried time's value.
    // When the reset mask gains StatusMoonPlanetshine, FLIP these assertions.
    const double t1 = Eng(2026, 1, 10, 12);   // waxing gibbous-ish
    const double t2 = Eng(2026, 1, 3, 10);    // full moon
    Mc mc;
    mcSetTime(mc, t1, 0);
    double ps1 = -1, ps2 = -1, psFresh = -1;
    mcGetRelativePlanetshine(mc, ps1);
    mcSetTime(mc, t2, 0);
    mcGetRelativePlanetshine(mc, ps2);
    Mc fresh;
    mcSetTime(fresh, t2, 0);
    mcGetRelativePlanetshine(fresh, psFresh);
    CHECK(ps2 == ps1);                     // stale (the bug)
    CHECK(std::fabs(psFresh - ps2) > 0.1); // a fresh object disagrees materially
}

TEST(api_phase_scalar_identities) {
    Mc mc;
    const double t = Eng(2026, 1, 10, 12);
    mcSetTime(mc, t, 0);
    double e, ep, phase, age, lum, phaseP, ageP, lumP, ps;
    mcGetElongation(mc, e);
    mcGetElongationPrecise(mc, ep);
    mcGetPhaseInformation(mc, phase, age, lum);
    mcGetPhaseInformationPrecise(mc, phaseP, ageP, lumP);
    {
        Mc fresh;  // D3: planetshine must be read at this time on a fresh object
        mcSetTime(fresh, t, 0);
        mcGetRelativePlanetshine(fresh, ps);
    }
    CHECK_NEAR(phase, e / (2 * kPi), 1e-12);
    CHECK_NEAR(age, phase * 29.53, 1e-9);
    const double s = std::sin(e / 2);
    CHECK_NEAR(lum, s * s, 1e-12);
    const double sp = std::sin(ep / 2);
    CHECK_NEAR(lumP, sp * sp, 1e-12);
    CHECK_NEAR(phaseP, phase, 0.0);        // "precise" phase/age are the plain ones
    CHECK_NEAR(ageP, age, 0.0);
    CHECK_NEAR(ps, std::pow(std::fabs(s), 2.5), 1e-12);
    // precise vs plain elongation differ by at most the Moon's ecliptic latitude
    CHECK_NEAR(std::remainder(ep - e, 2 * kPi), 0.0, 5.5 * kDeg);
}

TEST(api_elongation_precise_folds_when_waning) {
    Mc mc;
    mcSetTime(mc, Eng(2026, 1, 10, 12), 0);   // waning: e ∈ (180°, 360°)
    double e, ep;
    mcGetElongation(mc, e);
    mcGetElongationPrecise(mc, ep);
    CHECK(e > kPi);
    CHECK(ep > kPi);                           // folded to the waning half, not the raw acos
}

TEST(api_sun_horizontal_stable_across_calls_D6) {
    // The sun-horizontal cache never engages (wrong status bit) — the value must still be
    // stable and correct across repeated calls.
    Mc mc;
    mcSetLocation(mc, 27.5590, 53.9006);
    mcSetTime(mc, Eng(2026, 3, 10, 12), 3);
    double a1, z1, d1, a2, z2, d2;
    mcGetSunHorizontalPosition(mc, a1, z1, d1);
    mcGetSunHorizontalPosition(mc, a2, z2, d2);
    CHECK(a1 == a2 && z1 == z2 && d1 == d2);
}

TEST(api_riseset_without_settime_quirk) {
    // GetMoonRiseSet/GetSunRiseSet gate only on location; without mcSetTime they scan the
    // day window around the zero-initialized epoch (t=0 ≈ 2000-01-01) and return Success.
    // Documented quirk — a time gate would be the reasonable fix-phase behavior.
    Mc mc;
    mcSetLocation(mc, 0.0, 51.48);
    double r = 0, s = 0;
    CHECK_EQ_INT(mcMoonGetRiseSet(mc, r, s), 0);
    const double window = 3 * 86400.0;
    if (!std::isnan(r)) CHECK_IN(r, -window, window);   // events near the epoch day
    if (!std::isnan(s)) CHECK_IN(s, -window, window);
}
