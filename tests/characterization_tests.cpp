// Exact regression lock: recompute every characterization scenario and compare against the
// checked-in snapshot. ANY diff means engine behavior changed — regenerate deliberately with
// tests/regen_characterization.sh and review the diff like code.
#include "framework.h"
#include "characterization_common.h"
#include "goldens/engine_characterization.h"
#include <cmath>

TEST(characterization_scenarios_match_snapshot) {
    for (const CharScenario& want : kCharScenarios) {
        CharScenario got = {};
        got.name = want.name;
        got.t = want.t; got.lonDeg = want.lonDeg; got.latDeg = want.latDeg; got.tz = want.tz;
        ComputeScenario(got);
#define CMP(field) CHECK_MSG(CharClose(got.field, want.field), "%s." #field ": got %.17g want %.17g", \
                             want.name, got.field, want.field)
        CMP(eclLon); CMP(eclLat); CMP(eclDist);
        CMP(ra); CMP(dec);
        CMP(elong); CMP(elongPrecise);
        CMP(phase); CMP(age); CMP(luminance); CMP(planetshine);
        CMP(gmst); CMP(lmst);
        CMP(sunAlt); CMP(sunAz); CMP(sunDist);
        CMP(moonAlt); CMP(moonAz); CMP(posAngle);
        CMP(sunRise); CMP(sunSet); CMP(moonRise); CMP(moonSet);
        CMP(newMoon);
#undef CMP
        CHECK_MSG(got.riseCount == want.riseCount, "%s.riseCount: got %d want %d",
                  want.name, got.riseCount, want.riseCount);
    }
}

TEST(characterization_phase_sequence_matches_snapshot) {
    constexpr int n = (int)(sizeof(kCharPhasesFrom2026) / sizeof(kCharPhasesFrom2026[0]));
    CharPhaseEvent got[n];
    CHECK_EQ_INT(ComputePhaseSequence(Eng(2026, 1, 1), n, got), n);
    for (int i = 0; i < n; ++i) {
        CHECK_MSG(CharClose(got[i].when, kCharPhasesFrom2026[i].when),
                  "phase[%d].when: got %.17g want %.17g", i, got[i].when, kCharPhasesFrom2026[i].when);
        CHECK_EQ_INT(got[i].kind, kCharPhasesFrom2026[i].kind);
    }
}

TEST(characterization_zodiac_sequence_matches_snapshot) {
    constexpr int n = (int)(sizeof(kCharZodiacFromMar2026) / sizeof(kCharZodiacFromMar2026[0]));
    CharZodiacEvent got[n];
    CHECK_EQ_INT(ComputeZodiacSequence(Eng(2026, 3, 1), n, got), n);
    for (int i = 0; i < n; ++i) {
        CHECK_MSG(CharClose(got[i].when, kCharZodiacFromMar2026[i].when),
                  "zodiac[%d].when: got %.17g want %.17g", i, got[i].when, kCharZodiacFromMar2026[i].when);
        CHECK_NEAR(got[i].lonDeg, kCharZodiacFromMar2026[i].lonDeg, 1e-9);
    }
}

TEST(characterization_nextrise_daystart_match_snapshot) {
    {
        Mc mc;
        mcSetLocation(mc, 0.0, 51.48);
        mcSetTime(mc, Eng(2026, 1, 20, 12), 0.0);
        double nr = 0, ds = 0;
        mcMoonGetNextRise(mc, Eng(2026, 1, 20, 12), nr);
        mcGetNextMoonDayStart(mc, Eng(2026, 1, 20, 12), ds);
        CHECK(CharClose(nr, kCharNextRiseGreenwich));
        CHECK(CharClose(ds, kCharDayStartGreenwich));
    }
    {
        Mc mc;
        mcSetLocation(mc, 18.9560, 69.6496);
        mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
        double nr = 0, ds = 0;
        mcMoonGetNextRise(mc, Eng(2026, 1, 1, 12), nr);
        mcGetNextMoonDayStart(mc, Eng(2026, 1, 1, 12), ds);
        CHECK(CharClose(nr, kCharNextRiseTromsoJan));
        CHECK(CharClose(ds, kCharDayStartTromsoJan));
    }
}
