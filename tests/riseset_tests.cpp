// Rise/set vs USNO goldens (tolerance bands DOCUMENT the current no-refraction convention,
// docs/rise-set.md §4), plus window anchoring (D4), polar NaN, and self-consistency.
#include "framework.h"
#include "test_helpers.h"
#include "goldens/usno_riseset.h"
#include <cmath>
#include <cstring>

// Engine events pushed across a midnight boundary by the systematic bias — the engine finds an
// event on this UTC day where USNO lists none (verified 2026-09-02; see docs/rise-set.md §4).
struct PresenceException { const char* loc; short y; unsigned char m, d; const char* field; };
static const PresenceException kKnownPresenceExceptions[] = {
    {"minsk", 2026, 3, 10, "moonRise"},
    {"tromso", 2025, 8, 15, "moonRise"},
    {"tromso", 2025, 8, 15, "moonSet"},
};
static bool IsKnownException(const UsnoRiseSetDay& r, const char* field) {
    for (const auto& e : kKnownPresenceExceptions)
        if (!std::strcmp(e.loc, r.location) && e.y == r.year && e.m == r.month && e.d == r.day &&
            !std::strcmp(e.field, field)) return true;
    return false;
}

TEST(riseset_usno_grid_within_documented_bands) {
    for (int i = 0; i < kUsnoRiseSetCount; ++i) {
        const UsnoRiseSetDay& r = kUsnoRiseSet[i];
        Mc mc;
        mcSetLocation(mc, r.lonDeg, r.latDeg);
        const double dayStart = Eng(r.year, r.month, r.day);
        mcSetTime(mc, dayStart + 18 * 3600.0, 0.0);  // after local-noon anchor → this UTC day
        double sr = 0, ss = 0, mr = 0, ms = 0;
        CHECK_EQ_INT(mcGetSunRiseSet(mc, sr, ss), 0);
        CHECK_EQ_INT(mcMoonGetRiseSet(mc, mr, ms), 0);

        struct { const char* name; double got; short want; double lo, hi; } evs[] = {
            // bands = measured range (docs/accuracy.md §3) + ~2 min margin; tighten after fix
            {"sunRise", sr, r.sunRise, +0.5, +18.5},
            {"sunSet", ss, r.sunSet, -20.0, -2.0},
            {"moonRise", mr, r.moonRise, -0.5, +23.0},
            {"moonSet", ms, r.moonSet, -25.5, -2.0},
        };
        for (auto& e : evs) {
            const bool engineHas = !std::isnan(e.got);
            const bool usnoHas = e.want >= 0;
            if (IsKnownException(r, e.name)) {
                CHECK_MSG(engineHas != usnoHas, "%s %04d-%02d-%02d %s: exception no longer applies",
                          r.location, r.year, r.month, r.day, e.name);
                continue;
            }
            CHECK_MSG(engineHas == usnoHas, "%s %04d-%02d-%02d %s: engine %s vs USNO %s",
                      r.location, r.year, r.month, r.day, e.name,
                      engineHas ? "event" : "none", usnoHas ? "event" : "none");
            if (!engineHas || !usnoHas) continue;
            const double gotMin = (e.got - dayStart) / 60.0;
            const double errMin = gotMin - e.want;
            CHECK_MSG(errMin >= e.lo && errMin <= e.hi,
                      "%s %04d-%02d-%02d %s: err %+.2f min outside [%.1f, %.1f]",
                      r.location, r.year, r.month, r.day, e.name, errMin, e.lo, e.hi);
        }
    }
}

TEST(riseset_noon_anchored_window_documented_D4) {
    // Same Minsk calendar day queried at local 09:00 vs 15:00: the morning query returns the
    // PREVIOUS day's events (verified; docs/rise-set.md §2). Flip when/if the anchor is fixed.
    double srMorning, ssD, mrD, msD, srAfternoon;
    {
        Mc mc;
        mcSetLocation(mc, 27.5590, 53.9006);
        mcSetTime(mc, Eng(2026, 3, 10, 6), 3.0);  // 09:00 local
        mcGetSunRiseSet(mc, srMorning, ssD);
        mcMoonGetRiseSet(mc, mrD, msD);
    }
    {
        Mc mc;
        mcSetLocation(mc, 27.5590, 53.9006);
        mcSetTime(mc, Eng(2026, 3, 10, 12), 3.0);  // 15:00 local
        mcGetSunRiseSet(mc, srAfternoon, ssD);
    }
    CHECK_IN(srMorning, Eng(2026, 3, 9), Eng(2026, 3, 10));      // Mar 9 sunrise
    CHECK_IN(srAfternoon, Eng(2026, 3, 10), Eng(2026, 3, 11));   // Mar 10 sunrise
    CHECK_NEAR(srAfternoon - srMorning, 86400.0, 15 * 60.0);
}

TEST(riseset_polar_night_all_nan) {
    Mc mc;
    mcSetLocation(mc, 18.9560, 69.6496);          // Tromsø
    mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
    double sr, ss, mr, ms;
    CHECK_EQ_INT(mcGetSunRiseSet(mc, sr, ss), 0);
    CHECK_EQ_INT(mcMoonGetRiseSet(mc, mr, ms), 0);
    CHECK_NAN(sr); CHECK_NAN(ss); CHECK_NAN(mr); CHECK_NAN(ms);
}

TEST(riseset_events_lie_on_the_altitude_zero_crossing) {
    // Self-consistency: at a reported event the engine's own (parallax-corrected, unrefracted)
    // altitude is ~0 (15 s bisection bracket → ≤ ~0.06°), with the right sign on either side.
    Mc mc;
    mcSetLocation(mc, 0.0, 51.48);
    mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
    double mr, ms, sr, ss;
    mcMoonGetRiseSet(mc, mr, ms);
    mcGetSunRiseSet(mc, sr, ss);
    auto moonAltAt = [](double t) {
        Mc m2;
        mcSetLocation(m2, 0.0, 51.48);
        mcSetTime(m2, t, 0.0);
        double alt, az, pa;
        mcGetMoonHorizontalPosition(m2, alt, az, pa);
        return alt / kDeg;
    };
    auto sunAltAt = [](double t) {
        Mc m2;
        mcSetLocation(m2, 0.0, 51.48);
        mcSetTime(m2, t, 0.0);
        double alt, az, d;
        mcGetSunHorizontalPosition(m2, alt, az, d);
        return alt / kDeg;
    };
    CHECK(!std::isnan(mr)); CHECK(!std::isnan(ms));
    CHECK(!std::isnan(sr)); CHECK(!std::isnan(ss));
    CHECK_NEAR(moonAltAt(mr), 0.0, 0.08);
    CHECK_NEAR(moonAltAt(ms), 0.0, 0.08);
    CHECK_NEAR(sunAltAt(sr), 0.0, 0.08);
    CHECK_NEAR(sunAltAt(ss), 0.0, 0.08);
    CHECK(moonAltAt(mr - 1800) < 0); CHECK(moonAltAt(mr + 1800) > 0);
    CHECK(sunAltAt(sr - 1800) < 0); CHECK(sunAltAt(sr + 1800) > 0);
    CHECK(sunAltAt(ss - 1800) > 0); CHECK(sunAltAt(ss + 1800) < 0);
}

TEST(riseset_next_rise_semantics) {
    Mc mc;
    mcSetLocation(mc, 0.0, 51.48);
    mcSetTime(mc, Eng(2026, 1, 20, 12), 0.0);
    double nr = 0;
    CHECK_EQ_INT(mcMoonGetNextRise(mc, Eng(2026, 1, 20, 12), nr), 0);
    CHECK(nr > Eng(2026, 1, 20, 12));
    CHECK(nr < Eng(2026, 1, 22));  // within its ~25 h scan horizon
    auto altAt = [](double t) {
        Mc m2;
        mcSetLocation(m2, 0.0, 51.48);
        mcSetTime(m2, t, 0.0);
        double alt, az, pa;
        mcGetMoonHorizontalPosition(m2, alt, az, pa);
        return alt;
    };
    CHECK(altAt(nr - 1200) < 0);
    CHECK(altAt(nr + 1200) > 0);
}

TEST(riseset_next_rise_nan_in_polar_night) {
    Mc mc;
    mcSetLocation(mc, 18.9560, 69.6496);
    mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
    double nr = 0;
    CHECK_EQ_INT(mcMoonGetNextRise(mc, Eng(2026, 1, 1, 12), nr), 0);
    CHECK_NAN(nr);
}

TEST(riseset_mid_band_latitudes_use_finer_steps) {
    // Exercises the 1 h coarse-step bands: Moon 58–62° (Helsinki) and Sun 63–66° (Skellefteå).
    {
        Mc mc;
        mcSetLocation(mc, 24.94, 60.17);           // Helsinki
        mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
        double mr, ms;
        CHECK_EQ_INT(mcMoonGetRiseSet(mc, mr, ms), 0);
        CHECK(!std::isnan(mr) && !std::isnan(ms));
        CHECK_IN(mr - Eng(2026, 3, 10), 0.0, 86400.0);
        double nr = 0;  // GetMoonNextRise carries its own copy of the step-band selection
        CHECK_EQ_INT(mcMoonGetNextRise(mc, Eng(2026, 3, 10, 12), nr), 0);
        CHECK(std::isnan(nr) || nr > Eng(2026, 3, 10, 12));
    }
    {
        Mc mc;
        mcSetLocation(mc, 20.95, 64.75);           // Skellefteå
        mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
        double sr, ss;
        CHECK_EQ_INT(mcGetSunRiseSet(mc, sr, ss), 0);
        CHECK(!std::isnan(sr) && !std::isnan(ss));
        CHECK_IN((ss - sr) / 3600.0, 9.0, 13.5);   // near-equinox day length
    }
}

TEST(riseset_southern_hemisphere_utc_window) {
    // Sydney (UTC+10) scanned with tz=0: within the UTC day the SET comes in the UTC morning
    // and the RISE in the UTC evening (local winter ~7:00/17:00 +10h). Both must be found —
    // the southern-hemisphere scan bug fixed in c5c4a7a must stay fixed.
    Mc mc;
    mcSetLocation(mc, 151.2093, -33.8688);
    mcSetTime(mc, Eng(2026, 6, 21, 18), 0.0);   // tz 0 → UTC-day window 2026-06-21
    double sr, ss;
    CHECK_EQ_INT(mcGetSunRiseSet(mc, sr, ss), 0);
    CHECK(!std::isnan(sr) && !std::isnan(ss));
    CHECK_IN(ss - Eng(2026, 6, 21), 5 * 3600.0, 9 * 3600.0);    // set ~07:0x UTC
    CHECK_IN(sr - Eng(2026, 6, 21), 19 * 3600.0, 23 * 3600.0);  // rise ~21:0x UTC
}
