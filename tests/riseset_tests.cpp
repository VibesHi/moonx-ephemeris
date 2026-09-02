// Rise/set vs USNO goldens (tolerance bands DOCUMENT the current no-refraction convention,
// docs/rise-set.md §4), plus window anchoring (D4), polar NaN, and self-consistency.
#include "testing.h"
#include "goldens/usno_riseset.h"
#include <cmath>
#include <cstring>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

// Engine events pushed across a midnight boundary by the systematic bias — the engine finds an
// event on this UTC day where USNO lists none (verified 2026-09-02; see docs/rise-set.md §4).
struct PresenceException {
    const char* loc;
    short y;
    unsigned char m, d;
    const char* field;
};
static const PresenceException kKnownPresenceExceptions[] = {
    {"minsk", 2026, 3, 10, "moonRise"},
    {"tromso", 2025, 8, 15, "moonRise"},
    {"tromso", 2025, 8, 15, "moonSet"},
};
static bool IsKnownException(const UsnoRiseSetDay& r, const char* field) {
    for (const auto& e : kKnownPresenceExceptions)
        if (!std::strcmp(e.loc, r.location) && e.y == r.year && e.m == r.month && e.d == r.day &&
            !std::strcmp(e.field, field))
            return true;
    return false;
}

TEST_CASE("riseset_usno_grid_within_documented_bands", "[riseset]") {
    for (int i = 0; i < kUsnoRiseSetCount; ++i) {
        const UsnoRiseSetDay& r = kUsnoRiseSet[i];
        Mc mc;
        (void)mcSetLocation(mc, r.lonDeg, r.latDeg);
        const double dayStart = Eng(r.year, r.month, r.day);
        (void)mcSetTime(mc, dayStart + 18 * 3600.0, 0.0); // after local-noon anchor → this UTC day
        double sr = 0, ss = 0, mr = 0, ms = 0;
        CHECK(mcGetSunRiseSet(mc, sr, ss) == 0);
        CHECK(mcMoonGetRiseSet(mc, mr, ms) == 0);

        struct {
            const char* name;
            double got;
            short want;
            double lo, hi;
        } evs[] = {
            // bands = measured range (docs/accuracy.md §3) + ~2 min margin; tighten after fix
            {"sunRise", sr, r.sunRise, +0.5, +18.5},
            {"sunSet", ss, r.sunSet, -20.0, -2.0},
            {"moonRise", mr, r.moonRise, -0.5, +23.0},
            {"moonSet", ms, r.moonSet, -25.5, -2.0},
        };
        for (auto& e : evs) {
            INFO(Str("%s %04d-%02d-%02d %s", r.location, r.year, r.month, r.day, e.name));
            const bool engineHas = !std::isnan(e.got);
            const bool usnoHas = e.want >= 0;
            if (IsKnownException(r, e.name)) {
                CHECK(engineHas != usnoHas); // exception no longer applies if this fails
                continue;
            }
            CHECK(engineHas == usnoHas);
            if (!engineHas || !usnoHas) continue;
            const double errMin = (e.got - dayStart) / 60.0 - e.want;
            CHECK_THAT(errMin, InRange(e.lo, e.hi));
        }
    }
}

TEST_CASE("riseset_noon_anchored_window_documented_D4", "[riseset]") {
    // Same Minsk calendar day queried at local 09:00 vs 15:00: the morning query returns the
    // PREVIOUS day's events (verified; docs/rise-set.md §2). Flip when/if the anchor is fixed.
    double srMorning, ssD, mrD, msD, srAfternoon;
    {
        Mc mc;
        (void)mcSetLocation(mc, 27.5590, 53.9006);
        (void)mcSetTime(mc, Eng(2026, 3, 10, 6), 3.0); // 09:00 local
        (void)mcGetSunRiseSet(mc, srMorning, ssD);
        (void)mcMoonGetRiseSet(mc, mrD, msD);
    }
    {
        Mc mc;
        (void)mcSetLocation(mc, 27.5590, 53.9006);
        (void)mcSetTime(mc, Eng(2026, 3, 10, 12), 3.0); // 15:00 local
        (void)mcGetSunRiseSet(mc, srAfternoon, ssD);
    }
    CHECK_THAT(srMorning, InRange(Eng(2026, 3, 9), Eng(2026, 3, 10)));    // Mar 9 sunrise
    CHECK_THAT(srAfternoon, InRange(Eng(2026, 3, 10), Eng(2026, 3, 11))); // Mar 10 sunrise
    CHECK_THAT(srAfternoon - srMorning, WithinAbs(86400.0, 15 * 60.0));
}

TEST_CASE("riseset_polar_night_all_nan", "[riseset]") {
    Mc mc;
    (void)mcSetLocation(mc, 18.9560, 69.6496); // Tromsø
    (void)mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
    double sr, ss, mr, ms;
    CHECK(mcGetSunRiseSet(mc, sr, ss) == 0);
    CHECK(mcMoonGetRiseSet(mc, mr, ms) == 0);
    CHECK_THAT(sr, IsNaN());
    CHECK_THAT(ss, IsNaN());
    CHECK_THAT(mr, IsNaN());
    CHECK_THAT(ms, IsNaN());
}

TEST_CASE("riseset_events_lie_on_the_altitude_zero_crossing", "[riseset]") {
    // Self-consistency: at a reported event the engine's own (parallax-corrected, unrefracted)
    // altitude is ~0 (15 s bisection bracket → ≤ ~0.06°), with the right sign on either side.
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    (void)mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
    double mr, ms, sr, ss;
    (void)mcMoonGetRiseSet(mc, mr, ms);
    (void)mcGetSunRiseSet(mc, sr, ss);
    auto moonAltAt = [](double t) {
        Mc m2;
        (void)mcSetLocation(m2, 0.0, 51.48);
        (void)mcSetTime(m2, t, 0.0);
        double alt, az, pa;
        (void)mcGetMoonHorizontalPosition(m2, alt, az, pa);
        return alt / kDeg;
    };
    auto sunAltAt = [](double t) {
        Mc m2;
        (void)mcSetLocation(m2, 0.0, 51.48);
        (void)mcSetTime(m2, t, 0.0);
        double alt, az, d;
        (void)mcGetSunHorizontalPosition(m2, alt, az, d);
        return alt / kDeg;
    };
    CHECK(!std::isnan(mr));
    CHECK(!std::isnan(ms));
    CHECK(!std::isnan(sr));
    CHECK(!std::isnan(ss));
    CHECK_THAT(moonAltAt(mr), WithinAbs(0.0, 0.08));
    CHECK_THAT(moonAltAt(ms), WithinAbs(0.0, 0.08));
    CHECK_THAT(sunAltAt(sr), WithinAbs(0.0, 0.08));
    CHECK_THAT(sunAltAt(ss), WithinAbs(0.0, 0.08));
    CHECK(moonAltAt(mr - 1800) < 0);
    CHECK(moonAltAt(mr + 1800) > 0);
    CHECK(sunAltAt(sr - 1800) < 0);
    CHECK(sunAltAt(sr + 1800) > 0);
    CHECK(sunAltAt(ss - 1800) > 0);
    CHECK(sunAltAt(ss + 1800) < 0);
}

TEST_CASE("riseset_next_rise_semantics", "[riseset]") {
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    (void)mcSetTime(mc, Eng(2026, 1, 20, 12), 0.0);
    double nr = 0;
    CHECK(mcMoonGetNextRise(mc, Eng(2026, 1, 20, 12), nr) == 0);
    CHECK(nr > Eng(2026, 1, 20, 12));
    CHECK(nr < Eng(2026, 1, 22)); // within its ~25 h scan horizon
    auto altAt = [](double t) {
        Mc m2;
        (void)mcSetLocation(m2, 0.0, 51.48);
        (void)mcSetTime(m2, t, 0.0);
        double alt, az, pa;
        (void)mcGetMoonHorizontalPosition(m2, alt, az, pa);
        return alt;
    };
    CHECK(altAt(nr - 1200) < 0);
    CHECK(altAt(nr + 1200) > 0);
}

TEST_CASE("riseset_next_rise_nan_in_polar_night", "[riseset]") {
    Mc mc;
    (void)mcSetLocation(mc, 18.9560, 69.6496);
    (void)mcSetTime(mc, Eng(2026, 1, 1, 11), 1.0);
    double nr = 0;
    CHECK(mcMoonGetNextRise(mc, Eng(2026, 1, 1, 12), nr) == 0);
    CHECK_THAT(nr, IsNaN());
}

TEST_CASE("riseset_mid_band_latitudes_use_finer_steps", "[riseset]") {
    // Exercises the 1 h coarse-step bands: Moon 58–62° (Helsinki) and Sun 63–66° (Skellefteå).
    {
        Mc mc;
        (void)mcSetLocation(mc, 24.94, 60.17); // Helsinki
        (void)mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
        double mr, ms;
        CHECK(mcMoonGetRiseSet(mc, mr, ms) == 0);
        CHECK((!std::isnan(mr) && !std::isnan(ms)));
        CHECK_THAT(mr - Eng(2026, 3, 10), InRange(0.0, 86400.0));
        double nr = 0; // GetMoonNextRise carries its own copy of the step-band selection
        CHECK(mcMoonGetNextRise(mc, Eng(2026, 3, 10, 12), nr) == 0);
        CHECK((std::isnan(nr) || nr > Eng(2026, 3, 10, 12)));
    }
    {
        Mc mc;
        (void)mcSetLocation(mc, 20.95, 64.75); // Skellefteå
        (void)mcSetTime(mc, Eng(2026, 3, 10, 18), 0.0);
        double sr, ss;
        CHECK(mcGetSunRiseSet(mc, sr, ss) == 0);
        CHECK((!std::isnan(sr) && !std::isnan(ss)));
        CHECK_THAT((ss - sr) / 3600.0, InRange(9.0, 13.5)); // near-equinox day length
    }
}

TEST_CASE("riseset_southern_hemisphere_utc_window", "[riseset]") {
    // Sydney (UTC+10) scanned with tz=0: within the UTC day the SET comes in the UTC morning
    // and the RISE in the UTC evening (local winter ~7:00/17:00 +10h). Both must be found —
    // the southern-hemisphere scan bug fixed in c5c4a7a must stay fixed.
    Mc mc;
    (void)mcSetLocation(mc, 151.2093, -33.8688);
    (void)mcSetTime(mc, Eng(2026, 6, 21, 18), 0.0); // tz 0 → UTC-day window 2026-06-21
    double sr, ss;
    CHECK(mcGetSunRiseSet(mc, sr, ss) == 0);
    CHECK((!std::isnan(sr) && !std::isnan(ss)));
    CHECK_THAT(ss - Eng(2026, 6, 21), InRange(5 * 3600.0, 9 * 3600.0));   // set ~07:0x UTC
    CHECK_THAT(sr - Eng(2026, 6, 21), InRange(19 * 3600.0, 23 * 3600.0)); // rise ~21:0x UTC
}
