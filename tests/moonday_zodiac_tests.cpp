// Lunar-day features (rise count, next day start) and zodiac ingresses.
#include "testing.h"
#include <cmath>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

static int RiseCountAt(double t, double lonDeg = 0.0, double latDeg = 51.48, double tz = 0.0) {
    Mc mc;
    (void)mcSetLocation(mc, lonDeg, latDeg);
    (void)mcSetTime(mc, t, tz);
    int c = -1;
    CHECK(mcGetRiseCount(mc, c) == 0);
    return c;
}

TEST_CASE("moonday_risecount_known_value_greenwich", "[moonday]") {
    // USNO new moon 2026-01-18 19:52 UT; by Jan 20 noon two moonrises have passed → day 3
    // (verified by probe 2026-09-02).
    CHECK(RiseCountAt(Eng(2026, 1, 20, 12)) == 3);
}

TEST_CASE("moonday_risecount_day1_right_after_new_moon", "[moonday]") {
    CHECK(RiseCountAt(Eng(2026, 1, 18, 20, 32)) == 1); // 40 min after the new moon
}

TEST_CASE("moonday_risecount_increments_across_a_moonrise", "[moonday]") {
    // Engine's own next rise after 2026-01-20 12:00 Greenwich is ~2026-01-21 09:17 UT
    // (pinned exactly by the characterization golden) — the day number steps there.
    CHECK(RiseCountAt(Eng(2026, 1, 21, 8, 47)) == 3);
    CHECK(RiseCountAt(Eng(2026, 1, 21, 9, 47)) == 4);
}

TEST_CASE("moonday_risecount_plausible_range", "[moonday]") {
    for (int d = 0; d < 40; d += 3)
        CHECK_THAT(RiseCountAt(Eng(2026, 3, 1, 12) + d * 86400.0), InRange(1, 31));
}

TEST_CASE("moonday_day_start_is_min_of_new_moon_and_next_rise", "[moonday]") {
    for (double from : {Eng(2026, 1, 20, 12), Eng(2026, 2, 10, 6), Eng(2026, 2, 16, 18)}) {
        Mc mc;
        (void)mcSetLocation(mc, 0.0, 51.48);
        (void)mcSetTime(mc, from, 0.0);
        double ds = 0, nr = 0;
        CHECK(mcGetNextMoonDayStart(mc, from, ds) == 0);
        CHECK(mcMoonGetNextRise(mc, from, nr) == 0);
        CHECK(ds > from);
        CHECK(ds <= nr); // the boundary is the rise or an earlier new moon, never later
        if (ds < nr - 1.0) {
            // new-moon branch: must sit on the engine's elongation zero (±0.1°)
            CHECK_THAT(std::remainder(ElongationDegAt(ds), 360.0), WithinAbs(0.0, 0.1));
        } else {
            CHECK_THAT(ds, WithinAbs(nr, 1.0)); // rise branch: identical computation
        }
    }
}

TEST_CASE("moonday_day_start_new_moon_branch_concrete", "[moonday]") {
    // 2026-02-17: USNO new moon 12:01 UT. From a probe instant after that day's moonrise but
    // before the new moon, the next boundary must be the new moon itself, not the next rise.
    const double from = Eng(2026, 2, 17, 9, 0);
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    (void)mcSetTime(mc, from, 0.0);
    double ds = 0, nr = 0;
    CHECK(mcGetNextMoonDayStart(mc, from, ds) == 0);
    CHECK(mcMoonGetNextRise(mc, from, nr) == 0);
    if (nr < Eng(2026, 2, 17, 12, 1)) {
        // (guard: if a rise still precedes the new moon from this instant, the test's premise
        // is wrong — fail loudly so the instant gets re-picked, don't silently pass)
        FAIL(Str("premise: next rise %s precedes the new moon", FmtUtc(nr).c_str()));
    } else {
        CHECK_THAT(ds, WithinAbs(Eng(2026, 2, 17, 12, 1), 5 * 60.0));
    }
}

TEST_CASE("moonday_day_start_nan_in_polar_night", "[moonday]") {
    // Tromsø polar night: no moonrise within the scan horizon → next-rise is NaN and the
    // NaN propagates through the min() (documented in docs/moon-days-and-zodiac.md §2).
    Mc mc;
    (void)mcSetLocation(mc, 18.9560, 69.6496);
    (void)mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
    double ds = 0;
    CHECK(mcGetNextMoonDayStart(mc, Eng(2026, 1, 1, 12), ds) == 0);
    CHECK_THAT(ds, IsNaN());
}

TEST_CASE("zodiac_sequence_contract", "[zodiac]") {
    Mc mc;
    double from = Eng(2026, 1, 1);
    double prevWhen = from;
    int wraps = 0, prevLonDeg = -1;
    for (int i = 0; i < 40; ++i) {
        double when = 0, lon = 0;
        CHECK(mcGetNextMoonZodiacLon(mc, from, when, lon) == 0);
        const double lonDeg = lon / kDeg;
        // boundary is an exact multiple of 30° in [0, 330] (remainder: fmod(59.999…, 30)≈30)
        CHECK_THAT(std::remainder(lonDeg, 30.0), WithinAbs(0.0, 1e-9));
        CHECK_THAT(lonDeg, InRange(-1e-9, 330.0 + 1e-9));
        // strictly forward, spacing = 30° at lunar rates
        CHECK(when > prevWhen);
        if (i) CHECK_THAT((when - prevWhen) / 86400.0, InRange(1.9, 2.9));
        // The Moon's longitude at the reported instant is on the boundary. Band tightened with the
        // G26 bisection fix (bracket 60 s -> 5 s, and the final bracket's midpoint returned rather
        // than the last probe): measured worst longitude residual over 643 ingresses went
        // 0.006354 deg -> 0.000397 deg, so 0.002 keeps ~5x margin. Current-state assertion — it
        // may only ever tighten.
        Mc probe;
        (void)mcSetTime(probe, when, 0);
        double lam, bet, dist;
        (void)mcGetEclipticPosition(probe, lam, bet, dist);
        CHECK_THAT(std::remainder(lam / kDeg - lonDeg, 360.0), WithinAbs(0.0, 0.002));
        // consecutive boundaries advance by exactly 30° (mod 360)
        if (prevLonDeg >= 0)
            CHECK_THAT(std::remainder(lonDeg - prevLonDeg - 30.0, 360.0), WithinAbs(0.0, 1e-9));
        if (prevLonDeg == 330 && (int)std::lround(lonDeg) == 0) ++wraps;
        prevLonDeg = (int)std::lround(lonDeg);
        prevWhen = when;
        from = when + 60;
    }
    CHECK(wraps >= 3); // 40 ingresses ≈ 3.3 revolutions → the 360→0 wrap is exercised
}

TEST_CASE("zodiac_needs_no_setup", "[zodiac]") {
    Mc mc; // no SetTime, no SetLocation — the call is self-contained (geocentric)
    double when = 0, lon = 0;
    CHECK(mcGetNextMoonZodiacLon(mc, Eng(2026, 6, 1), when, lon) == 0);
    CHECK_THAT(when, InRange(Eng(2026, 6, 1), Eng(2026, 6, 4, 12)));
    CHECK_THAT(std::remainder(lon / kDeg, 30.0), WithinAbs(0.0, 1e-9));
}
