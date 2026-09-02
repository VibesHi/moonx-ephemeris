// API-contract tests: lifecycle, status-code gates, argument ranges, caching semantics —
// including the known bugs asserted AS CURRENT BEHAVIOR (flip these when fixing).
#include "testing.h"
#include <cmath>
#include <cstring>

using Catch::Matchers::WithinAbs;

TEST_CASE("api_buffer_size_and_lifecycle", "[api]") {
    const int size = mcGetApiBufferSize();
    CHECK_THAT(size, InRange(64, 1024)); // sanity: small POD object, compiler-dependent
    CHECK(mcGetApiBufferSize() == size);
    void* buf = std::malloc((size_t)size);
    CHECK(mcInit(buf) == 0);
    CHECK(mcDestroy(buf) == 0);
    std::free(buf);
}

TEST_CASE("api_invalid_object_rejected", "[api]") {
    char zeroed[1024];
    std::memset(zeroed, 0, sizeof zeroed);
    double a, b, c;
    int i;
    CHECK(mcGetEclipticPosition(zeroed, a, b, c) == 2);
    CHECK(mcSetTime(zeroed, 0, 0) == 2);
    CHECK(mcSetLocation(zeroed, 0, 0) == 2);
    CHECK(mcGetRiseCount(zeroed, i) == 2);
    CHECK(mcDestroy(zeroed) == 2);
    CHECK(mcGetElongation(nullptr, a) == 2);
}

TEST_CASE("api_gates_before_settime", "[api]") {
    Mc mc; // fresh: no time, no location → InvalidDate (3) for time-gated getters
    double a, b, c;
    int i;
    CHECK(mcGetEclipticPosition(mc, a, b, c) == 3);
    CHECK(mcGetEquatorialPosition(mc, a, b, c) == 3);
    CHECK(mcGetElongation(mc, a) == 3);
    CHECK(mcGetElongationPrecise(mc, a) == 3);
    CHECK(mcGetPhaseInformation(mc, a, b, c) == 3);
    CHECK(mcGetPhaseInformationPrecise(mc, a, b, c) == 3);
    CHECK(mcGetRelativePlanetshine(mc, a) == 3);
    CHECK(mcGetNewMoon(mc, a) == 3);
    CHECK(mcGetGlobalStellarTime(mc, a) == 3);
    CHECK(mcGetRiseCount(mc, i) == 3);        // time checked before location here
    CHECK(mcGetLocalStellarTime(mc, a) == 4); // location checked first here
}

TEST_CASE("api_gates_before_setlocation", "[api]") {
    Mc mc;
    (void)mcSetTime(mc, Eng(2026, 9, 2, 8, 30), 0);
    double a, b, c;
    int i;
    CHECK(mcGetMoonHorizontalPosition(mc, a, b, c) == 4);
    CHECK(mcGetSunHorizontalPosition(mc, a, b, c) == 4);
    CHECK(mcGetLocalStellarTime(mc, a) == 4);
    CHECK(mcMoonGetRiseSet(mc, a, b) == 4);
    CHECK(mcGetSunRiseSet(mc, a, b) == 4);
    CHECK(mcMoonGetNextRise(mc, Eng(2026, 9, 2), a) == 4);
    CHECK(mcGetNextMoonDayStart(mc, Eng(2026, 9, 2), a) == 4);
    CHECK(mcGetRiseCount(mc, i) == 4);
}

TEST_CASE("api_setlocation_ranges", "[api]") {
    Mc mc;
    CHECK(mcSetLocation(mc, -180.0, 0.0) == 0);
    CHECK(mcSetLocation(mc, -180.0001, 0.0) == 5); // ArgumentRange
    CHECK(mcSetLocation(mc, 359.9999, 0.0) == 0);
    CHECK(mcSetLocation(mc, 360.0, 0.0) == 5);
    CHECK(mcSetLocation(mc, 0.0, 89.9999) == 0);
    CHECK(mcSetLocation(mc, 0.0, 90.0) == 5);  // +90 rejected…
    CHECK(mcSetLocation(mc, 0.0, -90.0) == 0); // …while −90 is accepted (quirk)
    CHECK(mcSetLocation(mc, 0.0, -90.0001) == 5);
}

TEST_CASE("api_setlocation_wraps_longitudes_above_180", "[api]") {
    const double t = Eng(2026, 9, 2, 8, 30);
    double a1, z1, p1, a2, z2, p2;
    {
        Mc mc;
        CHECK(mcSetLocation(mc, 200.0, 45.0) == 0);
        (void)mcSetTime(mc, t, 0);
        (void)mcGetMoonHorizontalPosition(mc, a1, z1, p1);
    }
    {
        Mc mc;
        CHECK(mcSetLocation(mc, -160.0, 45.0) == 0);
        (void)mcSetTime(mc, t, 0);
        (void)mcGetMoonHorizontalPosition(mc, a2, z2, p2);
    }
    CHECK((a1 == a2 && z1 == z2 && p1 == p2)); // bitwise: same wrapped longitude
}

TEST_CASE("api_settime_accepts_any_epoch_distance", "[api]") {
    Mc mc;
    CHECK(mcSetTime(mc, Eng(1600, 1, 1), 0) == 0); // ±100 y clamp removed in 09e3e75
    CHECK(mcSetTime(mc, Eng(2500, 1, 1), 0) == 0);
    double lam, bet, dist;
    CHECK(mcGetEclipticPosition(mc, lam, bet, dist) == 0);
    CHECK_THAT(lam, InRange(0.0, 2 * kPi));
}

TEST_CASE("api_stale_planetshine_bug_D3_documented", "[api]") {
    // CURRENT BUG, asserted on purpose (docs/api.md): mcSetTime does NOT invalidate the
    // planetshine cache, so the same object keeps returning the first queried time's value.
    // When the reset mask gains StatusMoonPlanetshine, FLIP these assertions.
    const double t1 = Eng(2026, 1, 10, 12); // waxing gibbous-ish
    const double t2 = Eng(2026, 1, 3, 10);  // full moon
    Mc mc;
    (void)mcSetTime(mc, t1, 0);
    double ps1 = -1, ps2 = -1, psFresh = -1;
    (void)mcGetRelativePlanetshine(mc, ps1);
    (void)mcSetTime(mc, t2, 0);
    (void)mcGetRelativePlanetshine(mc, ps2);
    Mc fresh;
    (void)mcSetTime(fresh, t2, 0);
    (void)mcGetRelativePlanetshine(fresh, psFresh);
    CHECK(ps2 == ps1);                     // stale (the bug)
    CHECK(std::fabs(psFresh - ps2) > 0.1); // a fresh object disagrees materially
}

TEST_CASE("api_phase_scalar_identities", "[api]") {
    Mc mc;
    const double t = Eng(2026, 1, 10, 12);
    (void)mcSetTime(mc, t, 0);
    double e, ep, phase, age, lum, phaseP, ageP, lumP, ps;
    (void)mcGetElongation(mc, e);
    (void)mcGetElongationPrecise(mc, ep);
    (void)mcGetPhaseInformation(mc, phase, age, lum);
    (void)mcGetPhaseInformationPrecise(mc, phaseP, ageP, lumP);
    {
        Mc fresh; // D3: planetshine must be read at this time on a fresh object
        (void)mcSetTime(fresh, t, 0);
        (void)mcGetRelativePlanetshine(fresh, ps);
    }
    CHECK_THAT(phase, WithinAbs(e / (2 * kPi), 1e-12));
    CHECK_THAT(age, WithinAbs(phase * 29.53, 1e-9));
    const double s = std::sin(e / 2);
    CHECK_THAT(lum, WithinAbs(s * s, 1e-12));
    const double sp = std::sin(ep / 2);
    CHECK_THAT(lumP, WithinAbs(sp * sp, 1e-12));
    CHECK(phaseP == phase); // "precise" phase/age are the plain ones
    CHECK(ageP == age);
    CHECK_THAT(ps, WithinAbs(std::pow(std::fabs(s), 2.5), 1e-12));
    // precise vs plain elongation differ by at most the Moon's ecliptic latitude
    CHECK_THAT(std::remainder(ep - e, 2 * kPi), WithinAbs(0.0, 5.5 * kDeg));
}

TEST_CASE("api_elongation_precise_folds_when_waning", "[api]") {
    Mc mc;
    (void)mcSetTime(mc, Eng(2026, 1, 10, 12), 0); // waning: e ∈ (180°, 360°)
    double e, ep;
    (void)mcGetElongation(mc, e);
    (void)mcGetElongationPrecise(mc, ep);
    CHECK(e > kPi);
    CHECK(ep > kPi); // folded to the waning half, not the raw acos
}

TEST_CASE("api_sun_horizontal_stable_across_calls_D6", "[api]") {
    // The sun-horizontal cache never engages (wrong status bit) — the value must still be
    // stable and correct across repeated calls.
    Mc mc;
    (void)mcSetLocation(mc, 27.5590, 53.9006);
    (void)mcSetTime(mc, Eng(2026, 3, 10, 12), 3);
    double a1, z1, d1, a2, z2, d2;
    (void)mcGetSunHorizontalPosition(mc, a1, z1, d1);
    (void)mcGetSunHorizontalPosition(mc, a2, z2, d2);
    CHECK((a1 == a2 && z1 == z2 && d1 == d2));
}

TEST_CASE("api_nonfinite_inputs_documented_D16", "[api]") {
    // CURRENT QUIRK, asserted on purpose: NaN/inf inputs pass the range checks (every
    // comparison with NaN is false) and propagate NaN through results WITH Success status.
    // No crash, no hang — but garbage marked as success. When SetTime/SetLocation gain
    // finiteness checks (ArgumentRange), FLIP these assertions.
    Mc mc;
    double lam = 0, bet = 0, dist = 0, e = 0, when = 0, nm = 0;
    int kind = -1;
    CHECK(mcSetTime(mc, std::nan(""), 0) == 0); // accepted (quirk)
    CHECK(mcGetEclipticPosition(mc, lam, bet, dist) == 0);
    CHECK_THAT(lam, Catch::Matchers::IsNaN());
    CHECK(mcGetNewMoon(mc, nm) == 0); // terminates, no hang
    CHECK_THAT(nm, Catch::Matchers::IsNaN());
    CHECK(mcSetTime(mc, INFINITY, 0) == 0);
    CHECK(mcGetElongation(mc, e) == 0);
    CHECK_THAT(e, Catch::Matchers::IsNaN());
    CHECK(mcSetLocation(mc, std::nan(""), 45.0) == 0); // accepted (quirk)
    CHECK(mcSetLocation(mc, 0.0, std::nan("")) == 0);
    CHECK(mcEnumeratePhases(mc, std::nan(""), 1e9) == 0); // accepted (quirk)
    CHECK(mcNextPhase(mc, when, kind) == 0);              // terminates, no hang
    CHECK_THAT(when, Catch::Matchers::IsNaN());
}

TEST_CASE("api_riseset_without_settime_quirk", "[api]") {
    // GetMoonRiseSet/GetSunRiseSet gate only on location; without mcSetTime they scan the
    // day window around the zero-initialized epoch (t=0 ≈ 2000-01-01) and return Success.
    // Documented quirk — a time gate would be the reasonable fix-phase behavior.
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    double r = 0, s = 0;
    CHECK(mcMoonGetRiseSet(mc, r, s) == 0);
    const double window = 3 * 86400.0;
    if (!std::isnan(r)) CHECK_THAT(r, InRange(-window, window)); // events near the epoch day
    if (!std::isnan(s)) CHECK_THAT(s, InRange(-window, window));
}
