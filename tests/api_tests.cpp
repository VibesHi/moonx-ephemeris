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

TEST_CASE("api_planetshine_cache_invalidated_by_settime_D3", "[api]") {
    // FLIPPED 2026-09-02 (defect D3 / audit G31 fixed). StatusMoonPlanetshine was missing from
    // StatusResetTime, so mcGetRelativePlanetshine returned the value computed at the FIRST time
    // ever queried on that object, forever. A reused object must now agree with a fresh one.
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
    CHECK(ps2 != ps1);            // recomputed for the new time, not the stale first value
    CHECK(ps2 == psFresh);        // and bit-identical to a fresh object at the same time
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

TEST_CASE("api_rejects_nonfinite_and_out_of_domain_inputs_D16", "[api]") {
    // FLIPPED 2026-09-02 (defect D16 / audit G34, plus the domain rule G47). These inputs used to
    // be ACCEPTED with Success: every comparison with NaN is false, so they slipped through the
    // range checks and propagated garbage — after the position swap they no longer even produced
    // NaN, but plausible-looking zeros, which is worse. They are now ArgumentRange (5).
    Mc mc;
    double lam = 0, bet = 0, dist = 0, e = 0, when = 0, nm = 0;
    int kind = -1;
    CHECK(mcSetTime(mc, std::nan(""), 0) == 5);
    CHECK(mcSetTime(mc, INFINITY, 0) == 5);
    CHECK(mcSetTime(mc, -INFINITY, 0) == 5);
    CHECK(mcSetTime(mc, 0.0, std::nan("")) == 5);          // the timezone argument too
    CHECK(mcSetLocation(mc, std::nan(""), 45.0) == 5);
    CHECK(mcSetLocation(mc, 0.0, std::nan("")) == 5);
    CHECK(mcEnumeratePhases(mc, std::nan(""), 1e9) == 5);
    CHECK(mcEnumeratePhases(mc, 0.0, std::nan("")) == 5);
    CHECK(mcMoonGetNextRise(mc, std::nan(""), when) == 5);
    CHECK(mcGetNextMoonDayStart(mc, std::nan(""), when) == 5);
    CHECK(mcGetNextMoonZodiacLon(mc, std::nan(""), when, lam) == 5);

    // Out-of-domain finite times are rejected the same way (audit G47): the ephemeris' DeltaT
    // model is published for -1999..+3000 and beyond it no accuracy statement holds. This also
    // means no search loop can be entered with a value it could not terminate on (audit G53).
    CHECK(mcSetTime(mc, 1e18, 0) == 5);
    CHECK(mcSetTime(mc, -1e18, 0) == 5);
    CHECK(mcSetTime(mc, 1e30, 0) == 5);
    CHECK(mcEnumeratePhases(mc, 0.0, 1e24) == 5);

    // A rejected setter leaves the object without a time: dependent getters say so.
    CHECK(mcGetEclipticPosition(mc, lam, bet, dist) == 3);   // InvalidDate
    CHECK(mcGetNewMoon(mc, nm) == 3);
    CHECK(mcGetElongation(mc, e) == 3);
    CHECK(mcNextPhase(mc, when, kind) == 1);                 // no enumeration was ever accepted

    // And the wide, useful range consumers actually rely on still works (the 2023 fix that
    // removed the +-100-year clamp is preserved).
    CHECK(mcSetTime(mc, Eng(1600, 1, 1), 0) == 0);
    CHECK(mcSetTime(mc, Eng(2500, 6, 15), 0) == 0);
    CHECK(mcGetElongation(mc, e) == 0);
    CHECK(std::isfinite(e));
}

TEST_CASE("api_next_moon_day_start_terminates_at_the_domain_edge", "[api]") {
    // REGRESSION TEST for a hang introduced by the domain check (9441d1e) and caught by the
    // post-phase audit. GetNextMoonDayStart probes forward a synodic month at a time; near the top
    // of the supported domain a probe lands outside it, SetTime rejects, and the object keeps its
    // previous time AND its cached new moon — so the original unchecked `do { } while (newMoon <
    // dateFrom)` never advanced and spun forever on a perfectly valid in-domain input.
    // If this ever regresses the suite HANGS here rather than failing, which is the loudest
    // possible signal; that is deliberate.
    const double domainMax = 10.0 * 86400.0 * 36525.0;   // +10 Julian centuries, the documented top
    Mc mc;
    CHECK(mcSetLocation(mc, 0.0, 51.48) == 0);
    for (double offset : {10 * 86400.0, 3 * 86400.0, 43200.0, 0.0}) {
        double when = 0;
        INFO(Str("dateFrom = domainMax - %.0f s", offset));
        CHECK(mcGetNextMoonDayStart(mc, domainMax - offset, when) == 0);
        // A result is either a real boundary or NaN — the documented "no such event" convention —
        // but the call must RETURN, and must never invent a time outside the supported domain.
        CHECK((std::isnan(when) || when <= domainMax));
    }
    // The ordinary case is unaffected: a boundary within a lunar day of the query.
    double when = 0;
    CHECK(mcGetNextMoonDayStart(mc, Eng(2026, 1, 15), when) == 0);
    CHECK_THAT(when, InRange(Eng(2026, 1, 15), Eng(2026, 1, 17)));
}

TEST_CASE("api_init_rejects_null_buffer_G49", "[api]") {
    // G49: mcInit was the one entry point that dereferenced its argument unchecked, so
    // mcInit(nullptr) crashed instead of returning a status. Every failure is an mcStatus.
    CHECK(mcInit(nullptr) == 2);   // InvalidObject
}

TEST_CASE("api_riseset_requires_settime_G52", "[api]") {
    // FLIPPED 2026-09-02 (audit G52). GetMoonRiseSet/GetSunRiseSet gated only on location, so
    // without mcSetTime they silently scanned the day window around the zero-initialized epoch
    // (t = 0, i.e. 2000-01-01) and returned Success — while docs/api.md claimed they require a
    // time. They now return InvalidDate, matching every other time-dependent getter.
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    double r = 0, s = 0;
    CHECK(mcMoonGetRiseSet(mc, r, s) == 3);
    CHECK(mcGetSunRiseSet(mc, r, s) == 3);
    // with a time set, they work as before
    CHECK(mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0) == 0);
    CHECK(mcMoonGetRiseSet(mc, r, s) == 0);
    CHECK(mcGetSunRiseSet(mc, r, s) == 0);
}

