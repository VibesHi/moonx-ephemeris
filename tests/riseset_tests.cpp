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
        const double dayStart = Eng(r.year, r.month, r.day);
        const double lon = r.lonDeg * kDeg, lat = r.latDeg * kDeg;
        double sr = 0, ss = 0, mr = 0, ms = 0;
        CHECK(mdcSunRiseSet(dayStart, lon, lat, &sr, &ss) == 0);
        CHECK(mdcMoonRiseSet(dayStart, lon, lat, &mr, &ms) == 0);

        struct {
            const char* name;
            double got;
            short want;
            double lo, hi;
        } evs[] = {
            // TIGHTENED 2026-09-02 (D10/G20 fixed). Was +0.5..+18.5 / -20..-2 / -0.5..+23 /
            // -25.5..-2 min, documenting the missing 50' upper-limb convention. Re-measured
            // 2026-12-03 (docs/rise-set.md): sun rise +0.05 mean (worst +0.49), sun set +0.09
            // (+0.53), moon rise -0.05 (-0.50), moon set +0.10 (+0.49) — worst case 32 s (35 s
            // when first measured) across the whole grid INCLUDING the 70°N rows that previously
            // ran to 23 min. One band for all four; USNO's own minute rounding contributes +-0.5
            // of it.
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
    const double minskLon = 27.5590 * kDeg, minskLat = 53.9006 * kDeg;
    {   // 09:00 local
        const double w = CivilDayStart(Eng(2026, 3, 10, 6), 3.0);
        (void)mdcSunRiseSet(w, minskLon, minskLat, &srMorning, &ssD);
        (void)mdcMoonRiseSet(w, minskLon, minskLat, &mrD, &msD);
    }
    {   // 15:00 local — same civil day, so it must select the same window
        const double w = CivilDayStart(Eng(2026, 3, 10, 12), 3.0);
        (void)mdcSunRiseSet(w, minskLon, minskLat, &srAfternoon, &ssD);
    }
    // Both queries fall on Minsk's Mar 10, so both must return Mar 10's sunrise, identically.
    CHECK_THAT(srMorning, InRange(Eng(2026, 3, 10), Eng(2026, 3, 11)));
    CHECK_THAT(srAfternoon, InRange(Eng(2026, 3, 10), Eng(2026, 3, 11)));
    CHECK(srMorning == srAfternoon);
    // The moon events from the morning query belong to the same civil day as well.
    CHECK((std::isnan(mrD) || (mrD >= Eng(2026, 3, 9, 21) && mrD < Eng(2026, 3, 10, 21))));
}

TEST_CASE("riseset_polar_night_all_nan", "[riseset]") {
    const double w = CivilDayStart(Eng(2026, 1, 1, 11), 1.0);   // Tromsø
    double sr, ss, mr, ms;
    CHECK(mdcSunRiseSet(w, 18.9560 * kDeg, 69.6496 * kDeg, &sr, &ss) == 0);
    CHECK(mdcMoonRiseSet(w, 18.9560 * kDeg, 69.6496 * kDeg, &mr, &ms) == 0);
    CHECK_THAT(sr, IsNaN());
    CHECK_THAT(ss, IsNaN());
    CHECK_THAT(mr, IsNaN());
    CHECK_THAT(ms, IsNaN());
}

TEST_CASE("riseset_events_lie_on_the_upper_limb_horizon_crossing", "[riseset]") {
    // At upper-limb contact the centre lies below the horizon by roughly
    // 34' plus the semidiameter. Allow for the difference between WGS84
    // pointing and the conventional rise/set parallax.
    const double gLat = 51.48 * kDeg;
    const double w = CivilDayStart(Eng(2026, 3, 10, 18), 0.0);
    double mr, ms, sr, ss;
    (void)mdcMoonRiseSet(w, 0.0, gLat, &mr, &ms);
    (void)mdcSunRiseSet(w, 0.0, gLat, &sr, &ss);
    auto moonAltAt = [gLat](double t) {
        double alt = 0, az = 0;
        (void)mdcMoonHorizontal(t, 0.0, gLat, &alt, &az);
        return alt / kDeg;
    };
    auto sunAltAt = [gLat](double t) {
        double alt = 0, az = 0;
        (void)mdcSunHorizontal(t, 0.0, gLat, &alt, &az);
        return alt / kDeg;
    };
    CHECK(!std::isnan(mr));
    CHECK(!std::isnan(ms));
    CHECK(!std::isnan(sr));
    CHECK(!std::isnan(ss));
    // The solar threshold is 50' below the geocentric horizon.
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

TEST_CASE("riseset_short_polar_excursions", "[riseset]") {
    // DE441 + SOFA, conventional spherical limb thresholds, longitude zero.
    // The Sun sets twice on this date. The short night ends seven minutes after midnight.
    const double june = Eng(2000, 6, 30);
    double rise, set, next;
    REQUIRE(mdcSunRiseSet(june, 0, 66 * kDeg, &rise, &set) == 0);
    CHECK_THAT(set - june, WithinAbs(16, 2));
    CHECK_THAT(rise - june, WithinAbs(428, 2));

    const double nov = Eng(2000, 11, 2);
    REQUIRE(mdcMoonRiseSet(nov, 0, 68 * kDeg, &rise, &set) == 0);
    CHECK_THAT(rise - nov, WithinAbs(60714, 10));
    CHECK_THAT(set - nov, WithinAbs(60891, 10));
    REQUIRE(mdcMoonNextRise(nov, 0, 68 * kDeg, &next) == 0);
    CHECK_THAT(next, WithinAbs(rise, .001));
}

TEST_CASE("riseset_next_rise_in_last_minutes_of_window", "[riseset]") {
    const double from = Eng(2025, 9, 30, 12);
    double rise;
    REQUIRE(mdcMoonNextRise(from, 0, 64 * kDeg, &rise) == 0);
    REQUIRE_THAT(rise, WithinAbs(Eng(2025, 10, 1, 17, 58), 60));
    double atEnd;
    REQUIRE(mdcMoonNextRise(rise - 30 * 3600, 0, 64 * kDeg, &atEnd) == 0);
    CHECK_THAT(atEnd, WithinAbs(rise, .001));
    REQUIRE(mdcMoonNextRise(from - 300, 0, 64 * kDeg, &rise) == 0);
    CHECK_THAT(rise, IsNaN());
}

TEST_CASE("riseset_continue_from_first_of_two_moonrises", "[riseset]") {
    const double start = Eng(2000, 1, 1), lat = -70 * kDeg;
    double first, set, second;
    REQUIRE(mdcMoonRiseSet(start, 0, lat, &first, &set) == 0);
    REQUIRE_THAT(first - start, WithinAbs(297, 2));
    double atStart;
    REQUIRE(mdcMoonRiseSet(first, 0, lat, &atStart, &set) == 0);
    CHECK_THAT(atStart, WithinAbs(first, .001));
    REQUIRE(mdcMoonNextRise(first, 0, lat, &second) == 0);
    CHECK_THAT(second - start, WithinAbs(86272, 2));
    int before, at;
    REQUIRE(mdcLunarDayNumber(first - 1, 0, lat, &before) == 0);
    REQUIRE(mdcLunarDayNumber(first, 0, lat, &at) == 0);
    CHECK(at == before + 1);
}

TEST_CASE("riseset_windows_end_at_supported_limit", "[riseset]") {
    const double from = 10 * 36525 * 86400.0 - 1;
    double rise, set;
    for (auto call : {mdcMoonRiseSet, mdcSunRiseSet}) {
        REQUIRE(call(from, 0, 0, &rise, &set) == 0);
        CHECK_THAT(rise, IsNaN());
        CHECK_THAT(set, IsNaN());
    }
    REQUIRE(mdcMoonNextRise(from, 0, 0, &rise) == 0);
    CHECK_THAT(rise, IsNaN());
}

TEST_CASE("riseset_next_rise_semantics", "[riseset]") {
    const double gLat = 51.48 * kDeg;
    double nr = 0;
    CHECK(mdcMoonNextRise(Eng(2026, 1, 20, 12), 0.0, gLat, &nr) == 0);
    CHECK(nr > Eng(2026, 1, 20, 12));
    CHECK(nr < Eng(2026, 1, 22));
    auto altAt = [gLat](double t) {
        double alt = 0, az = 0;
        (void)mdcMoonHorizontal(t, 0.0, gLat, &alt, &az);
        return alt;
    };
    CHECK(altAt(nr - 1200) < 0);
    CHECK(altAt(nr + 1200) > 0);
}

TEST_CASE("riseset_next_rise_nan_in_polar_night", "[riseset]") {
    double nr = 0;
    CHECK(mdcMoonNextRise(Eng(2026, 1, 1, 12), 18.9560 * kDeg, 69.6496 * kDeg, &nr) == 0);
    CHECK_THAT(nr, IsNaN());
}

TEST_CASE("riseset_mid_band_latitudes_use_finer_steps", "[riseset]") {
    // Exercises the 1 h coarse-step bands: Moon 58–62° (Helsinki) and Sun 63–66° (Skellefteå).
    {
        const double lon = 24.94 * kDeg, lat = 60.17 * kDeg; // Helsinki
        double mr, ms;
        CHECK(mdcMoonRiseSet(Eng(2026, 3, 10), lon, lat, &mr, &ms) == 0);
        CHECK((!std::isnan(mr) && !std::isnan(ms)));
        CHECK_THAT(mr - Eng(2026, 3, 10), InRange(0.0, 86400.0));
        double nr = 0; // MoonNextRise carries its own copy of the step-band selection
        CHECK(mdcMoonNextRise(Eng(2026, 3, 10, 12), lon, lat, &nr) == 0);
        CHECK((std::isnan(nr) || nr > Eng(2026, 3, 10, 12)));
    }
    {
        double sr, ss; // Skellefteå
        CHECK(mdcSunRiseSet(Eng(2026, 3, 10), 20.95 * kDeg, 64.75 * kDeg, &sr, &ss) == 0);
        CHECK((!std::isnan(sr) && !std::isnan(ss)));
        CHECK_THAT((ss - sr) / 3600.0, InRange(9.0, 13.5)); // near-equinox day length
    }
}

TEST_CASE("riseset_southern_hemisphere_utc_window", "[riseset]") {
    // Sydney (UTC+10) scanned with tz=0: within the UTC day the SET comes in the UTC morning
    // and the RISE in the UTC evening (local winter ~7:00/17:00 +10h). Both must be found —
    // the southern-hemisphere scan bug fixed in c5c4a7a must stay fixed.
    double sr, ss;   // tz 0 → UTC-day window 2026-06-21
    CHECK(mdcSunRiseSet(Eng(2026, 6, 21), 151.2093 * kDeg, -33.8688 * kDeg, &sr, &ss) == 0);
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
    const double lon = 24.94 * kDeg, lat = 60.17 * kDeg;
    const double from = Eng(2026, 1, 2, 11, 4, 5);
    double rise = 0;
    CHECK(mdcMoonNextRise(from, lon, lat, &rise) == 0);
    REQUIRE_FALSE(std::isnan(rise));
    const double hours = (rise - from) / 3600.0;
    INFO(Str("next rise %.3f h after the query", hours));
    CHECK(hours > 24.5);    // the old step-dependent bound would have missed it
    CHECK(hours < 30.0);    // and it must be inside the documented horizon
    // (this used to cross-check v1 and v2 against each other; with v1 removed the constant has
    // one home, and the bounds above are what pin it)
    // And the Moon really is up afterwards: not a grazing event.
    double alt = 0, az = 0;
    CHECK(mdcMoonHorizontal(rise + 4 * 3600.0, lon, lat, &alt, &az) == 0);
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
