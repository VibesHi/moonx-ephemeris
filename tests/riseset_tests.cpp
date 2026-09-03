// Rise/set vs USNO goldens (tolerance bands DOCUMENT the current no-refraction convention,
// docs/rise-set.md §4), plus window anchoring (D4), polar NaN, and self-consistency.
#include "testing.h"
#include "../src/mdc.h"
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

TEST_CASE("riseset_next_rise_horizon_is_a_flat_30h_G23", "[riseset]") {
    // ADDED 2026-09-03. The G23 fix replaced a step-dependent horizon (24 h + 2 latitude-dependent
    // steps, i.e. 24.25 h above 62° but 27 h at mid-latitude — shortest exactly where the Moon
    // stays down longest) with a flat 30 h. That constant is published in six documents and in
    // src/mdc.h, and the post-phase review showed by mutation that reverting it left the entire
    // suite green: nothing asserted it. This does.
    // Witness: Helsinki, the latitude two other tests already use. From 2026-01-02 11:04:05 UT the
    // next moonrise is 25.4 h away — inside 30 h, outside the old bound — and it is an ordinary
    // rise, not a graze: the Moon climbs to +34° afterwards.
    const double lonDeg = 24.94, latDeg = 60.17;
    const double from = Eng(2026, 1, 2, 11, 4, 5);
    Mc mc;
    REQUIRE(mcSetLocation(mc, lonDeg, latDeg) == 0);
    REQUIRE(mcSetTime(mc, from, 0.0) == 0);
    double rise = 0;
    CHECK(mcMoonGetNextRise(mc, from, rise) == 0);
    REQUIRE_FALSE(std::isnan(rise));
    const double hours = (rise - from) / 3600.0;
    INFO(Str("next rise %.3f h after the query", hours));
    CHECK(hours > 24.5);    // the old step-dependent bound would have missed it
    CHECK(hours < 30.0);    // and it must be inside the documented horizon
    // v2 must agree — it carries its own copy of the constant.
    double rise2 = 0;
    CHECK(mdcMoonNextRise(from, lonDeg * kDeg, latDeg * kDeg, &rise2) == 0);
    CHECK_THAT(rise2, WithinAbs(rise, 1.0));
    // And the Moon really is up afterwards: not a grazing event.
    Mc probe;
    REQUIRE(mcSetLocation(probe, lonDeg, latDeg) == 0);
    REQUIRE(mcSetTime(probe, rise + 4 * 3600.0, 0.0) == 0);
    double alt = 0, az = 0, pa = 0;
    CHECK(mcGetMoonHorizontalPosition(probe, alt, az, pa) == 0);
    CHECK(alt / kDeg > 5.0);
}

// ---------------------------------------------------------------------------------------------
// Audit G24: the rise/set window contract. The register carried this for four phases as an
// OUTSTANDING defect — "the scan probes t = 86400 exactly, so an event can bisect to the window
// end, nominally outside [start, start+86400)". Measured 2026-09-03, it is NOT reachable, and the
// reason is structural: the bisection's upper bound starts at the last probe and only ever
// decreases, and the loop exits on a ~14 s bracket, so the returned midpoint is always several
// seconds inside. Over 16 000 windows / 26 571 events the closest any event came to the window end
// was 15.820 s INSIDE it.
//
// This test pins that. It is a TRUTH assertion — the half-open window is a documented contract, so
// the bound may never be loosened. It also carries the site grid the coverage audit found missing:
// a southern polar site, both sides of the date line, and every latitude band of BOTH step
// selectors (Moon: |lat| > 62 -> 900 s, > 58 -> 3600 s, else 10800 s; Sun: > 66, > 63, else),
// including latitudes sitting exactly on each threshold.
namespace {
struct RsSite { const char* name; double lonDeg; double latDeg; };
const RsSite kWindowSites[] = {
    {"greenwich", 0.0000, 51.4800},    {"minsk", 27.5590, 53.9006},
    {"quito", -78.4678, -0.1807},      {"sydney", 151.2093, -33.8688},
    {"tromso", 18.9560, 69.6496},      {"southpolar", 0.0000, -69.6496},
    {"dateline_e", 179.9000, 20.0000}, {"dateline_w", -179.9000, -20.0000},
    {"nearpole_n", 30.0000, 82.0000},  {"nearpole_s", 30.0000, -82.0000},
    {"band58_62n", 10.0000, 60.0000},  {"band58_62s", 10.0000, -60.0000},
    {"band62_63n", 10.0000, 62.5000},  {"band62_63s", 10.0000, -62.5000},
    {"band63_66n", 10.0000, 64.5000},  {"band63_66s", 10.0000, -64.5000},
    {"exact58n", 0.0000, 58.0000},     {"exact62n", 0.0000, 62.0000},
    {"exact63n", 0.0000, 63.0000},     {"exact66n", 0.0000, 66.0000},
};
} // namespace

TEST_CASE("riseset_events_stay_inside_the_half_open_window_G24", "[riseset]") {
    constexpr double kDay = 86400.0;
    double closestToEnd = -1e30;   // most positive = closest to (or past) the window end
    long events = 0;

    for (const RsSite& s : kWindowSites) {
        const double lon = s.lonDeg * kDeg, lat = s.latDeg * kDeg;
        for (int day = 0; day < 40; ++day) {
            const double w0 = Eng(2026, 1, 1) + day * kDay;
            const double w1 = w0 + kDay;
            INFO(Str("%s day=%d", s.name, day));

            for (int body = 0; body < 2; ++body) {
                double r0 = 0, s0 = 0, r1 = 0, s1 = 0;
                auto call = [&](double start, double& r, double& st) {
                    return body == 0 ? mdcMoonRiseSet(start, lon, lat, &r, &st)
                                     : mdcSunRiseSet(start, lon, lat, &r, &st);
                };
                REQUIRE(call(w0, r0, s0) == 0);
                REQUIRE(call(w1, r1, s1) == 0);

                // INV1 — every event lies in [windowStart, windowStart + 86400).
                for (double e : {r0, s0}) {
                    if (std::isnan(e)) continue;
                    ++events;
                    CHECK(e >= w0);
                    CHECK(e < w0 + kDay);
                    closestToEnd = std::max(closestToEnd, e - (w0 + kDay));
                }
                // INV2 — consecutive windows never report the same physical event, which is what
                // a window-end leak would look like to a consumer: the same rise on two days.
                for (double a : {r0, s0})
                    for (double b : {r1, s1})
                        if (!std::isnan(a) && !std::isnan(b)) CHECK(std::fabs(a - b) >= 60.0);
            }
        }
    }
    // The grid really did produce events, not all-NaN. 1 600 windows x 2 possible events = 3 200
    // ceiling; the polar sites contribute long NaN runs, and the measured count is 2 604.
    REQUIRE(events > 2400);
    INFO(Str("closest approach to the window end: %+.3f s", closestToEnd));
    CHECK(closestToEnd < -1.0);
}
