// Check Sun and Moon rise and set against USNO and exercise the search windows.
// Upper-limb crossings include a standard 34' refraction allowance.
// See "The crossing condition" in docs/rise-set.md.
#include "testing.h"
#include "../src/core.h"
#include "../src/mdc.h"
#include "../src/math/utils.h"
#include "goldens/usno_riseset.h"
#include "twilight_grid.h"
#include <cmath>
#include <cstring>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

TEST_CASE("twilight_matches_usno_yearly_tables", "[riseset]") {
    for (const auto& y : kUsnoTwilight) {
        CAPTURE(y.year, y.latDeg, y.altitudeDeg);
        TwilightGrid grid;
        REQUIRE(grid.collect(y));
        for (int j = 0; j < 2; ++j) {
            REQUIRE(grid.printed[j].size() == grid.ours[j].size());
            const double limit = y.altitudeDeg == -6 ? 32. : 33.;
            for (size_t i = 0; i < grid.printed[j].size(); ++i)
                CHECK_THAT(grid.ours[j][i], WithinAbs(grid.printed[j][i], limit));
        }
    }
}

TEST_CASE("civil_twilight_and_moon_transits_on_usno_days", "[riseset]") {
    for (const auto& r : kUsnoRiseSet) {
        CAPTURE(r.location, r.year, r.month, r.day);
        const double start = Eng(r.year, r.month, r.day), x = r.lonDeg*kDeg, y = r.latDeg*kDeg;
        double begin, end, upper, lower, oppositeUpper, oppositeLower;
        REQUIRE(mdcSunAltitudeCrossings(start, x, y, -6*kDeg, &begin, &end) == 0);
        REQUIRE(mdcMoonTransit(start, x, y, &upper, &lower) == 0);
        REQUIRE(mdcMoonTransit(start, x+kPi, y, &oppositeUpper, &oppositeLower) == 0);
        MdcMoonTransitEvent events[4];
        int count;
        REQUIRE(mdcMoonTransitsWindow(start, start+86400, x, y, events, 4, &count) == 0);
        REQUIRE(count == int(std::isfinite(upper)) + int(std::isfinite(lower)));
        for (int i=0; i<count; ++i) {
            double next;
            REQUIRE(mdcNextMoonTransit(start, x, y, events[i].kind, &next) == 0);
            CHECK(next == events[i].when);
            CHECK_THAT(next, WithinAbs(events[i].kind ? lower : upper, 0.0001));
            if (!events[i].kind && r.upperTransit >= 0)
                CHECK_THAT(next, WithinAbs(start + r.upperTransit*60, 30));
        }
        auto check = [&](double t, int minutes) {
            if (minutes < 0) CHECK(std::isnan(t));
            else CHECK_THAT(t, WithinAbs(start + minutes*60, 30));
        };
        check(begin, r.civilBegin);
        check(end, r.civilEnd);
        if (r.upperTransit >= 0) {
            check(upper, r.upperTransit);
            check(oppositeLower, r.upperTransit);
        } else {
            // Both unlisted transits in this grid are below the horizon at Tromsø.
            double alt, az, radius;
            REQUIRE(mdcMoonHorizontal(upper, x, y, &alt, &az) == 0);
            REQUIRE(mdcMoonSemidiameter(upper, &radius) == 0);
            CHECK(alt + radius + 34*kDeg/60 < 0);
        }
        if (std::isfinite(lower)) CHECK_THAT(oppositeUpper, WithinAbs(lower, 0.0001));
        else CHECK(std::isnan(oppositeUpper));
    }
}

TEST_CASE("transits_follow_both_clock_changes_and_report_total_capacity", "[riseset]") {
    // Paris, 2012-10-28. Two upper passages on a 25-hour civil day.
    const double from = Eng(2012,10,27,22), to = Eng(2012,10,28,23);
    const double x = 2.3522*kDeg, y = 48.8566*kDeg;
    MdcMoonTransitEvent full[4];
    int total;
    REQUIRE(mdcMoonTransitsWindow(from,to,x,y,full,4,&total) == 0);
    REQUIRE(total == 3);
    CHECK(full[0].kind == 0);
    CHECK(full[1].kind == 1);
    CHECK(full[2].kind == 0);
    CHECK(full[0].when < from+3600);
    CHECK(full[2].when > from+86400);
    for (int capacity = 0; capacity <= 3; ++capacity) {
        MdcMoonTransitEvent out[5]{};
        int n;
        REQUIRE(mdcMoonTransitsWindow(from,to,x,y,out+1,capacity,&n) == 0);
        CHECK(n == total);
        CHECK(out[0].when == 0);
        CHECK(out[capacity+1].when == 0);
        for (int i=0; i<capacity; ++i) {
            CHECK(out[i+1].when == full[i].when);
            CHECK(out[i+1].kind == full[i].kind);
        }
    }

    // New York, 2004-04-04. The upper transit belongs to the next date.
    const double a = Eng(2004,4,4,5), b = Eng(2004,4,5,4);
    double upper, lower;
    REQUIRE(mdcMoonTransit(a,-74*kDeg,40.71*kDeg,&upper,&lower) == 0);
    REQUIRE(upper >= b);
    REQUIRE(mdcMoonTransitsWindow(a,b,-74*kDeg,40.71*kDeg,full,4,&total) == 0);
    REQUIRE(total == 1);
    CHECK(full[0].kind == 1);
    CHECK_THAT(full[0].when, WithinAbs(lower, 0.0001));
}

TEST_CASE("transit_queries_partition_time_and_resume_strictly", "[riseset]") {
    for (double t : {Eng(-1999,1,1), -86400., Eng(2026,1,1), Eng(2999,6,1)}) {
        const double x = .4, stop = t+172800;
        MdcMoonTransitEvent events[5], part[5];
        int n, count;
        REQUIRE(mdcMoonTransitsWindow(t,stop,x,0,events,5,&n) == 0);
        REQUIRE((n >= 3 && n <= 4));
        double cursor[2] = {t,t};
        for (int i=0; i<n; ++i) {
            const auto [when,kind] = events[i];
            CAPTURE(t,i,when,kind);
            REQUIRE((kind == 0 || kind == 1));
            REQUIRE((t <= when && when < stop));
            if (i) {
                CHECK(when > events[i-1].when);
                CHECK(kind != events[i-1].kind);
            }
            double next;
            REQUIRE(mdcNextMoonTransit(cursor[kind],x,kPi/2,kind,&next) == 0);
            CHECK(next == when);
            cursor[kind] = next;
            const double before = std::nextafter(when,when-1), after = std::nextafter(when,when+1);
            REQUIRE(mdcNextMoonTransit(before,x,-kPi/2,kind,&next) == 0);
            CHECK(next == when);
            REQUIRE(mdcMoonTransitsWindow(before,when,x,0,part,5,&count) == 0);
            CHECK(count == 0);
            REQUIRE(mdcMoonTransitsWindow(when,after,x,0,part,5,&count) == 0);
            REQUIRE(count == 1);
            CHECK(part[0].when == when);
            CHECK(part[0].kind == kind);
            REQUIRE(mdcMoonTransitsWindow(when,stop,x,0,part,5,&count) == 0);
            REQUIRE(count == n-i);
            for (int j=0; j<count; ++j) {
                CHECK(part[j].when == events[i+j].when);
                CHECK(part[j].kind == events[i+j].kind);
            }
        }
    }
}

TEST_CASE("moon_transits_count_once_at_clock_joins_and_engine_zero", "[riseset]") {
    // Select a meridian that puts an upper passage at or near each join.
    // Rotation uses UT even where the model gives a TT twice.
    for (int year : {-500,500,1600,1700,1800,1860,1900,1920,1941,1961,1986,2000,2005,2050,2150}) {
        const double t = year == 2000 ? 0. : ((year-2000)*365.24217+14)*86400 + mdc::kEngineEpochToUtSeconds;
        double ra, dec, r;
        REQUIRE(mdcMoonEquatorial(t,&ra,&dec,&r) == 0);
        const double lon = std::remainder(ra-mdc::core::LocalMeridian(t,0),2*kPi);
        CAPTURE(year, t, lon);
        MdcMoonTransitEvent events[2];
        int n;
        REQUIRE(mdcMoonTransitsWindow(t-2,t+2,lon,0,events,2,&n) == 0);
        REQUIRE(n == 1);
        REQUIRE(events[0].kind == 0);
        double first, second;
        REQUIRE(mdcNextMoonTransit(t-2,lon,0,0,&first) == 0);
        CHECK(first == events[0].when);
        REQUIRE(mdcNextMoonTransit(first,lon,0,0,&second) == 0);
        CHECK(second > t+86400);
    }
}

TEST_CASE("moon_transit_checks_arguments_and_domain_cutoff", "[riseset]") {
    MdcMoonTransitEvent e[4];
    int n;
    double w;
    const double end = mdc::kMaxSupportedTimeSeconds;
    for (int kind : {0,1}) {
        REQUIRE(mdcNextMoonTransit(end,0,0,kind,&w) == 0);
        CHECK_THAT(w, IsNaN());
        REQUIRE(mdcNextMoonTransit(end-1,0,0,kind,&w) == 0);
        CHECK_THAT(w, IsNaN());
        REQUIRE(mdcNextMoonTransit(mdc::kMinSupportedTimeSeconds,0,0,kind,&w) == 0);
        CHECK(w > mdc::kMinSupportedTimeSeconds);
    }
    for (double bad : {std::nan(""), end+1}) {
        CHECK(mdcMoonTransitsWindow(bad,0,0,0,e,4,&n) == 5);
        CHECK(mdcMoonTransitsWindow(0,bad,0,0,e,4,&n) == 5);
        CHECK(mdcNextMoonTransit(bad,0,0,0,&w) == 5);
    }
    CHECK(mdcNextMoonTransit(0,0,0,2,&w) == 5);
    CHECK(mdcNextMoonTransit(0,0,0,-1,&w) == 5);
    CHECK(mdcNextMoonTransit(0,0,0,0,nullptr) == 5);
    CHECK(mdcNextMoonTransit(0,0,2,0,&w) == 5);
    CHECK(mdcNextMoonTransit(0,7,0,0,&w) == 5);
    CHECK(mdcMoonTransitsWindow(0,1,7,0,e,4,&n) == 5);
    CHECK(mdcMoonTransitsWindow(0,1,0,2,e,4,&n) == 5);
    CHECK(mdcMoonTransitsWindow(0,1,0,0,e,-1,&n) == 5);
    CHECK(mdcMoonTransitsWindow(0,1,0,0,nullptr,0,&n) == 5);
    CHECK(mdcMoonTransitsWindow(0,1,0,0,e,4,nullptr) == 5);
    for (double to : {-1.,0.,172801.}) CHECK(mdcMoonTransitsWindow(0,to,0,0,e,4,&n) == 5);
}

TEST_CASE("centre_crossings_and_meridian_window_edges", "[riseset]") {
    const double t = Eng(2026, 3, 10), lat = 50*kDeg;
    double a, b, c, d;
    for (double level : {-kPi/2, kPi/2}) {
        REQUIRE(mdcSunAltitudeCrossings(t, 0, lat, level, &a, &b) == 0);
        CHECK(std::isnan(a));
        CHECK(std::isnan(b));
    }
    for (double level : {-18*kDeg, 0., 6*kDeg, 35*kDeg}) {
        REQUIRE(mdcSunAltitudeCrossings(t, 0, lat, level, &a, &b) == 0);
        REQUIRE((t <= a && a < b && b < t+86400));
        for (double event : {a, b}) {
            double alt, az;
            REQUIRE(mdcSunHorizontal(event, 0, lat, &alt, &az) == 0);
            CHECK_THAT(alt, WithinAbs(level, 1e-9));
        }
        REQUIRE(mdcSunAltitudeCrossings(a, 0, lat, level, &c, &d) == 0);
        CHECK(c == a);
        REQUIRE(mdcSunAltitudeCrossings(a-86400, 0, lat, level, &c, &d) == 0);
        CHECK((std::isnan(c) || c < a));
    }
    REQUIRE(mdcMoonTransit(t, 0, kPi/2, &a, &b) == 0);
    REQUIRE(mdcMoonTransit(a, 0, -kPi/2, &c, &d) == 0);
    CHECK(c == a);
    REQUIRE(mdcMoonTransit(a-86400, 0, lat, &c, &d) == 0);
    CHECK(std::isnan(c));
    const double last = 10.*36525*86400;
    REQUIRE(mdcMoonTransit(last, 0, lat, &a, &b) == 0);
    REQUIRE(mdcSunAltitudeCrossings(last, 0, lat, 0, &c, &d) == 0);
    CHECK((std::isnan(a) && std::isnan(b) && std::isnan(c) && std::isnan(d)));
}

// On each UTC day, require NaN exactly where the USNO fixture marks an event absent with -1.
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
            // For events present in both, compare the unrounded library time with USNO's
            // printed minute. All four event types allow ±1 minute; USNO's minute rounding alone
            // contributes up to 30 s. See "US Naval Observatory"
            // in docs/accuracy.md for the measured errors on 142 printed events in 2024–2027.
            {"sunRise", sr, r.sunRise, -1.0, +1.0},
            {"sunSet", ss, r.sunSet, -1.0, +1.0},
            {"moonRise", mr, r.moonRise, -1.0, +1.0},
            {"moonSet", ms, r.moonSet, -1.0, +1.0},
        };
        for (auto& e : evs) {
            INFO(Str("%s %04d-%02d-%02d %s", r.location, r.year, r.month, r.day, e.name));
            const bool engineHas = !std::isnan(e.got);
            const bool usnoHas = e.want >= 0;
            CHECK(engineHas == usnoHas);
            if (!engineHas || !usnoHas) continue;
            const double errMin = (e.got - dayStart) / 60.0 - e.want;
            CHECK_THAT(errMin, InRange(e.lo, e.hi));
        }
    }
}

TEST_CASE("riseset_civil_day_start_matches_before_and_after_noon", "[riseset]") {
    // CivilDayStart maps 09:00 and 15:00 in New York (UTC-4 on this date) to the same local
    // midnight. The test passes that midnight to the daily calls as the window start.
    double srMorning, ssD, mrD, msD, srAfternoon;
    const double nyLon = -74.0060 * kDeg, nyLat = 40.7128 * kDeg;
    {   // 09:00 local
        const double w = CivilDayStart(Eng(2026, 3, 10, 13), -4.0);
        (void)mdcSunRiseSet(w, nyLon, nyLat, &srMorning, &ssD);
        (void)mdcMoonRiseSet(w, nyLon, nyLat, &mrD, &msD);
    }
    {   // 15:00 local
        const double w = CivilDayStart(Eng(2026, 3, 10, 19), -4.0);
        (void)mdcSunRiseSet(w, nyLon, nyLat, &srAfternoon, &ssD);
    }
    // Both queries fall on New York's Mar 10 (04:00 to 04:00 UTC), so both must return that
    // day's sunrise, identically.
    CHECK_THAT(srMorning, InRange(Eng(2026, 3, 10, 4), Eng(2026, 3, 11, 4)));
    CHECK_THAT(srAfternoon, InRange(Eng(2026, 3, 10, 4), Eng(2026, 3, 11, 4)));
    CHECK(srMorning == srAfternoon);
    // If the Moon rises, its rise must fall within the same local day.
    CHECK((std::isnan(mrD) || (mrD >= Eng(2026, 3, 10, 4) && mrD < Eng(2026, 3, 11, 4))));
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
    // The lunar semidiameter spans 14.7'-16.8' (docs/accuracy.md), so the centre sits
    // 0.81°-0.85° below the horizon at the event; the band adds 0.08°.
    CHECK_THAT(moonAltAt(mr), InRange(-0.93, -0.73));
    CHECK_THAT(moonAltAt(ms), InRange(-0.93, -0.73));
    // Check the direction of motion at moonrise, sunrise and sunset.
    CHECK(moonAltAt(mr - 1800) < moonAltAt(mr));
    CHECK(moonAltAt(mr + 1800) > moonAltAt(mr));
    CHECK(sunAltAt(sr - 1800) < sunAltAt(sr));
    CHECK(sunAltAt(sr + 1800) > sunAltAt(sr));
    CHECK(sunAltAt(ss - 1800) > sunAltAt(ss));
    CHECK(sunAltAt(ss + 1800) < sunAltAt(ss));
}

TEST_CASE("riseset_short_polar_excursions", "[riseset]") {
    // Reference times are seconds after UT1 midnight at longitude 0°. They come from JPL DE441
    // with IAU SOFA, using the crossing convention in docs/rise-set.md (upper limb, spherical
    // lunar parallax).
    // In June, check the first sunset and sunrise. The daily API omits any second sunset.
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

TEST_CASE("riseset_windows_include_their_last_half_second", "[riseset]") {
    // Ask for windows that end half a second after an event and half a second before it. In
    // September the Sun rises later each day and in March it sets later, so a 24-hour window that
    // ends at such an event does not contain the one of the day before.
    const double lat = 50*kDeg;
    const auto near = [](double got, double want) { return std::abs(got-want) < .001; };
    double rise, set, a, b;
    for (const double day : {Eng(2026,9,10), Eng(2026,3,10)}) {
        const bool autumn = day == Eng(2026,9,10);
        REQUIRE(mdcSunRiseSet(day, 0, lat, &rise, &set) == 0);
        REQUIRE(mdcSunRiseSet((autumn ? rise : set)-86399.5, 0, lat, &a, &b) == 0);
        CHECK(near(autumn ? a : b, autumn ? rise : set));
        REQUIRE(mdcSunAltitudeCrossings(day, 0, lat, -.1, &rise, &set) == 0);
        REQUIRE(mdcSunAltitudeCrossings((autumn ? rise : set)-86399.5, 0, lat, -.1, &a, &b) == 0);
        CHECK(near(autumn ? a : b, autumn ? rise : set));
        for (const bool upward : {true, false}) {
            REQUIRE(mdcMoonRiseSet(day, 0, lat, &rise, &set) == 0);
            const double event = upward ? rise : set;
            REQUIRE(mdcMoonRiseSet(event-86399.5, 0, lat, &a, &b) == 0);
            CHECK(near(upward ? a : b, event));
            REQUIRE(mdcMoonTransit(day, 0, lat, &rise, &set) == 0);
            const double transit = upward ? rise : set;
            REQUIRE(mdcMoonTransit(transit-86399.5, 0, lat, &a, &b) == 0);
            CHECK(near(upward ? a : b, transit));
            for (const auto window : {mdcMoonRiseSetWindow, mdcSunRiseSetWindow}) {
                REQUIRE(window(day, day+86400, 0, lat, &rise, &set) == 0);
                const double e = upward ? rise : set;
                REQUIRE(window(e-3600, e+.5, 0, lat, &a, &b) == 0);
                CHECK(near(upward ? a : b, e));
                REQUIRE(window(e-3600, e-.5, 0, lat, &a, &b) == 0);
                CHECK(std::isnan(upward ? a : b));
            }
        }
    }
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
    // The base scan step is one hour for the Moon in Helsinki and the Sun in Skellefteå.
    {
        const double lon = 24.94 * kDeg, lat = 60.17 * kDeg; // Helsinki
        double mr, ms;
        CHECK(mdcMoonRiseSet(Eng(2026, 3, 10), lon, lat, &mr, &ms) == 0);
        CHECK((!std::isnan(mr) && !std::isnan(ms)));
        CHECK_THAT(mr - Eng(2026, 3, 10), InRange(0.0, 86400.0));
        double nr = 0; // mdcMoonNextRise and mdcMoonRiseSet share RiseSetScan.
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
    // In Sydney (UTC+10) this UTC day starts at 10:00 local. Sunset falls in the UTC
    // morning and the following sunrise in the UTC evening.
    double sr, ss;
    CHECK(mdcSunRiseSet(Eng(2026, 6, 21), 151.2093 * kDeg, -33.8688 * kDeg, &sr, &ss) == 0);
    CHECK((!std::isnan(sr) && !std::isnan(ss)));
    CHECK_THAT(ss - Eng(2026, 6, 21), InRange(5 * 3600.0, 9 * 3600.0));
    CHECK_THAT(sr - Eng(2026, 6, 21), InRange(19 * 3600.0, 23 * 3600.0));
}

TEST_CASE("riseset_next_rise_within_the_30h_horizon", "[riseset]") {
    // In Helsinki the next moonrise falls more than 24.5 hours after this start, so a one-day
    // search would miss it; mdcMoonNextRise searches 30 hours (docs/api.md).
    const double lon = 24.94 * kDeg, lat = 60.17 * kDeg;
    const double from = Eng(2026, 1, 2, 11, 4, 5);
    double rise = 0;
    CHECK(mdcMoonNextRise(from, lon, lat, &rise) == 0);
    REQUIRE_FALSE(std::isnan(rise));
    const double hours = (rise - from) / 3600.0;
    INFO(Str("next rise %.3f h after the query", hours));
    CHECK(hours > 24.5);
    CHECK(hours < 30.0);
    // Four hours later the Moon should be well above the horizon.
    double alt = 0, az = 0;
    CHECK(mdcMoonHorizontal(rise + 4 * 3600.0, lon, lat, &alt, &az) == 0);
    CHECK(alt / kDeg > 5.0);
}

// Check the Sun and Moon at 20 sites. Pair each of the first 40 UTC days of 2026
// with the following day. The sites cover both polar regions, both sides of the date line and
// each scanner step band in docs/rise-set.md (Moon 58°/62°, Sun 63°/66°), including latitudes
// exactly on each threshold.
namespace {
struct RsSite { const char* name; double lonDeg; double latDeg; };
const RsSite kWindowSites[] = {
    {"greenwich", 0.0000, 51.4800},    {"new_york", -74.0060, 40.7128},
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

TEST_CASE("riseset_events_stay_inside_the_half_open_window", "[riseset]") {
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

                // The daily window includes its start and excludes its end.
                for (double e : {r0, s0}) {
                    if (std::isnan(e)) continue;
                    ++events;
                    CHECK(e >= w0);
                    CHECK(e < w0 + kDay);
                    closestToEnd = std::max(closestToEnd, e - (w0 + kDay));
                }
                // A leak at the window end would report the same event in two adjacent windows.
                // On this grid, events in adjacent windows are at least a minute apart.
                for (double a : {r0, s0})
                    for (double b : {r1, s1})
                        if (!std::isnan(a) && !std::isnan(b)) CHECK(std::fabs(a - b) >= 60.0);
            }
        }
    }
    // Require enough events to exercise the bounds even with gaps at polar sites.
    REQUIRE(events > 2400);
    // This sample requires a gap of more than one second. The API sets no minimum gap.
    INFO(Str("closest approach to the window end: %+.3f s", closestToEnd));
    CHECK(closestToEnd < -1.0);
}
