// Rise/set vs USNO goldens (tolerance bands DOCUMENT the current no-refraction convention,
// docs/rise-set.md §4), plus window anchoring (D4), polar NaN, and self-consistency.
#include "testing.h"
#include "goldens/usno_riseset.h"
#include <cmath>
#include <cstring>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

// There are no presence exceptions any more. Before the upper-limb fix (D10/G20) the engine's
// systematic bias pushed three events across a midnight boundary — it reported a moonrise/moonset
// on a UTC day where USNO lists none (minsk 2026-03-10, tromso 2025-08-15 x2). With the corrected
// convention the engine agrees with USNO on the PRESENCE of every event in the grid, so the
// exception list was deleted rather than adjusted.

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
            // TIGHTENED 2026-09-02 (D10/G20 fixed). Was +0.5..+18.5 / -20..-2 / -0.5..+23 /
            // -25.5..-2 min, documenting the missing 50' upper-limb convention. Measured now:
            // sun rise +0.04 mean (worst +0.58), sun set +0.08 (+0.52), moon rise -0.05 (-0.50),
            // moon set +0.11 (+0.48) — worst case 35 s across the whole grid INCLUDING the 70°N
            // rows that previously ran to 23 min. One band for all four; USNO's own minute
            // rounding contributes +-0.5 of it.
            {"sunRise", sr, r.sunRise, -1.0, +1.0},
            {"sunSet", ss, r.sunSet, -1.0, +1.0},
            {"moonRise", mr, r.moonRise, -1.0, +1.0},
            {"moonSet", ms, r.moonSet, -1.0, +1.0},
        };
        for (auto& e : evs) {
            INFO(Str("%s %04d-%02d-%02d %s", r.location, r.year, r.month, r.day, e.name));
            const bool engineHas = !std::isnan(e.got);
            const bool usnoHas = e.want >= 0;
            CHECK(engineHas == usnoHas);   // no exceptions: presence now matches USNO everywhere
            if (!engineHas || !usnoHas) continue;
            const double errMin = (e.got - dayStart) / 60.0 - e.want;
            CHECK_THAT(errMin, InRange(e.lo, e.hi));
        }
    }
}

TEST_CASE("riseset_window_is_the_local_civil_day_D4", "[riseset]") {
    // FLIPPED 2026-09-02 (defect D4 / audit G21, per fix-plan decision 0.2 — a documented
    // breaking change). The window used to be anchored on the engine's noon-based origin, so any
    // query between local 00:00 and 11:59 returned the PREVIOUS calendar day's events: an app
    // asking "today" at 9 a.m. showed yesterday's sunrise. The window is now the local CIVIL day
    // containing the queried time, so morning and afternoon queries of the same day agree.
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
    // Both queries fall on Minsk's Mar 10, so both must return Mar 10's sunrise, identically.
    CHECK_THAT(srMorning, InRange(Eng(2026, 3, 10), Eng(2026, 3, 11)));
    CHECK_THAT(srAfternoon, InRange(Eng(2026, 3, 10), Eng(2026, 3, 11)));
    CHECK(srMorning == srAfternoon);
    // The moon events from the morning query belong to the same civil day as well.
    CHECK((std::isnan(mrD) || (mrD >= Eng(2026, 3, 9, 21) && mrD < Eng(2026, 3, 10, 21))));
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

TEST_CASE("riseset_events_lie_on_the_upper_limb_horizon_crossing", "[riseset]") {
    // Self-consistency, UPDATED 2026-09-02 for the USNO convention (D10/G20): a reported event is
    // where the apparent UPPER LIMB touches the horizon, so the centre's altitude there is NOT 0 —
    // it is -(34' refraction + semidiameter): -50' for the Sun, -(34' + ~15-17') for the Moon.
    // The 15 s bisection bracket allows ~0.06° of slack either way.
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
    // Sun: centre exactly 50' below the horizon at the event.
    CHECK_THAT(sunAltAt(sr), WithinAbs(-50.0 / 60.0, 0.08));
    CHECK_THAT(sunAltAt(ss), WithinAbs(-50.0 / 60.0, 0.08));
    // Moon: 34' + its semidiameter, which ranges 14.7'-16.8' with distance -> -0.81..-0.85 deg.
    CHECK_THAT(moonAltAt(mr), InRange(-0.93, -0.73));
    CHECK_THAT(moonAltAt(ms), InRange(-0.93, -0.73));
    // and the body is still climbing/sinking through it in the right direction
    CHECK(moonAltAt(mr - 1800) < moonAltAt(mr));
    CHECK(moonAltAt(mr + 1800) > moonAltAt(mr));
    CHECK(sunAltAt(sr - 1800) < sunAltAt(sr));
    CHECK(sunAltAt(sr + 1800) > sunAltAt(sr));
    CHECK(sunAltAt(ss - 1800) > sunAltAt(ss));
    CHECK(sunAltAt(ss + 1800) < sunAltAt(ss));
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
