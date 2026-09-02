// Exact regression lock: recompute every characterization scenario and compare against the
// checked-in snapshot. ANY diff means engine behavior changed — regenerate deliberately with
// tests/regen_characterization.sh and review the diff like code.
#include "testing.h"
#include "characterization_common.h"
#include "goldens/engine_characterization.h"
#include <cmath>

TEST_CASE("characterization_scenarios_match_snapshot", "[char]") {
    for (const CharScenario& want : kCharScenarios) {
        CharScenario got = {};
        got.name = want.name;
        got.t = want.t;
        got.lonDeg = want.lonDeg;
        got.latDeg = want.latDeg;
        got.tz = want.tz;
        ComputeScenario(got);
#define CMP(field)                                                                                           \
    do {                                                                                                     \
        INFO(Str("%s." #field ": got %.17g want %.17g", want.name, (double)got.field, (double)want.field));  \
        CHECK(CharClose(got.field, want.field));                                                             \
    } while (0)
        CMP(eclLon);
        CMP(eclLat);
        CMP(eclDist);
        CMP(ra);
        CMP(dec);
        CMP(elong);
        CMP(elongPrecise);
        CMP(phase);
        CMP(age);
        CMP(luminance);
        CMP(planetshine);
        CMP(gmst);
        CMP(lmst);
        CMP(sunAlt);
        CMP(sunAz);
        CMP(sunDist);
        CMP(moonAlt);
        CMP(moonAz);
        CMP(posAngle);
        CMP(sunRise);
        CMP(sunSet);
        CMP(moonRise);
        CMP(moonSet);
        CMP(newMoon);
#undef CMP
        INFO(Str("%s.riseCount: got %d want %d", want.name, got.riseCount, want.riseCount));
        CHECK(got.riseCount == want.riseCount);
    }
}

TEST_CASE("characterization_phase_sequence_matches_snapshot", "[char]") {
    constexpr int n = (int)(sizeof(kCharPhasesFrom2026) / sizeof(kCharPhasesFrom2026[0]));
    CharPhaseEvent got[n];
    CHECK(ComputePhaseSequence(Eng(2026, 1, 1), n, got) == n);
    for (int i = 0; i < n; ++i) {
        INFO(Str("phase[%d].when: got %.17g want %.17g", i, got[i].when, kCharPhasesFrom2026[i].when));
        CHECK(CharClose(got[i].when, kCharPhasesFrom2026[i].when));
        CHECK(got[i].kind == kCharPhasesFrom2026[i].kind);
    }
}

TEST_CASE("characterization_zodiac_sequence_matches_snapshot", "[char]") {
    constexpr int n = (int)(sizeof(kCharZodiacFromMar2026) / sizeof(kCharZodiacFromMar2026[0]));
    CharZodiacEvent got[n];
    CHECK(ComputeZodiacSequence(Eng(2026, 3, 1), n, got) == n);
    for (int i = 0; i < n; ++i) {
        INFO(Str("zodiac[%d].when: got %.17g want %.17g", i, got[i].when, kCharZodiacFromMar2026[i].when));
        CHECK(CharClose(got[i].when, kCharZodiacFromMar2026[i].when));
        CHECK(CharClose(got[i].lonDeg, kCharZodiacFromMar2026[i].lonDeg));
    }
}

TEST_CASE("characterization_nextrise_daystart_match_snapshot", "[char]") {
    {
        Mc mc;
        (void)mcSetLocation(mc, 0.0, 51.48);
        (void)mcSetTime(mc, Eng(2026, 1, 20, 12), 0.0);
        double nr = 0, ds = 0;
        (void)mcMoonGetNextRise(mc, Eng(2026, 1, 20, 12), nr);
        (void)mcGetNextMoonDayStart(mc, Eng(2026, 1, 20, 12), ds);
        CHECK(CharClose(nr, kCharNextRiseGreenwich));
        CHECK(CharClose(ds, kCharDayStartGreenwich));
    }
    {
        Mc mc;
        (void)mcSetLocation(mc, 18.9560, 69.6496);
        (void)mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
        double nr = 0, ds = 0;
        (void)mcMoonGetNextRise(mc, Eng(2026, 1, 1, 12), nr);
        (void)mcGetNextMoonDayStart(mc, Eng(2026, 1, 1, 12), ds);
        CHECK(CharClose(nr, kCharNextRiseTromsoJan));
        CHECK(CharClose(ds, kCharDayStartTromsoJan));
    }
}
