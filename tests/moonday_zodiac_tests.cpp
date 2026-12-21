// Lunar-day features (rise count, next day start) and zodiac ingresses.
#include "testing.h"
#include "../src/math/utils.h"
#include "../src/mdc.h"
#include "../src/mdc_astro.h"
#include <cmath>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

TEST_CASE("sign_stays_own_boundaries_and_support_exact_continuation", "[zodiac]") {
    constexpr double lo=mdc::kMinSupportedTimeSeconds, hi=mdc::kMaxSupportedTimeSeconds;
    for (auto bounds : {mdcMoonSignBounds,mdcSunSignBounds}) {
        for (int system : {0,1,2}) for (int model : {0,1,2,3}) {
            if (model && system!=1) continue;
            const int count=system==2 ? 13 : 12;
            for (double t : {lo,hi,0.,Eng(-1999,2,1),Eng(1840,1,1),Eng(1932,1,1),
                             Eng(2000,1,30),Eng(2001,1,1),Eng(2998,1,1)}) {
                CAPTURE(t,system,model);
                int k,j;
                double a,b,u,v;
                REQUIRE(bounds(t,system,model,&k,&a,&b)==0);
                CHECK((k>=0 && k<count));
                if (t==lo) CHECK(std::isnan(a));
                else {
                    REQUIRE(a<=t);
                    REQUIRE(bounds(a,system,model,&j,&u,&v)==0);
                    CHECK((u==a && j==k));
                    CHECK((v==b || (std::isnan(b) && std::isnan(v))));
                    REQUIRE(bounds(std::nextafter(a,lo),system,model,&j,&u,&v)==0);
                    CHECK((v==a && (j+1)%count==k));
                }
                if (t==hi) CHECK(std::isnan(b));
                else {
                    REQUIRE(b>t);
                    REQUIRE(bounds(b,system,model,&j,&u,&v)==0);
                    CHECK((u==b && j==(k+1)%count));
                    REQUIRE(bounds(std::nextafter(b,hi),system,model,&j,&u,&v)==0);
                    CHECK((u==b && j==(k+1)%count));
                }
            }
        }
    }
}

TEST_CASE("sign_intervals_are_stable_across_delta_t_joins", "[zodiac]") {
    for (int year : {-500,500,1600,1700,1800,1860,1900,1920,1941,1961,1986,2005,2050,2150}) {
        const double t=((year-2000)*365.24217+14)*86400+64;
        for (auto call : {mdcMoonSignBounds,mdcSunSignBounds}) {
            for (int system : {0,1,2}) for (int model : {0,1,2,3}) {
                if (system!=1 && model!=0) continue;
                CAPTURE(year,system,model);
                int k,j;
                double a,b,u,v;
                REQUIRE(call(t-1,system,model,&k,&a,&b)==0);
                for (double instant : {t,t+1}) {
                    REQUIRE(call(instant,system,model,&j,&u,&v)==0);
                    CHECK((u==a && v==b && j==k));
                }
            }
        }
    }
}

TEST_CASE("complete_lunar_signs_in_civil_windows", "[zodiac]") {
    // Consecutive midnight instants in UTC, UTC+14, UTC-11 and a
    // northern 25-hour day. Sign stays themselves are geocentric.
    const double day=Eng(2000,1,30);
    for (double start : {day,day-14*3600,day+11*3600,Eng(2012,10,27,22)}) {
        const double stop=start+(start==Eng(2012,10,27,22) ? 90000 : 86400);
        double t=start;
        int n=0,last=-1;
        while (t<stop) {
            int sign;
            double a,b;
            REQUIRE(mdcMoonSignBounds(t,MDC_ZODIAC_ASTRONOMICAL,0,&sign,&a,&b)==0);
            CAPTURE(t,sign,a,b);
            REQUIRE((a<=t && t<b));
            if (n) {
                CHECK(a==t);
                CHECK(sign==(last+1)%13);
            }
            last=sign;
            t=b;
            REQUIRE(++n<=4);
        }
        if (start==day) CHECK(n==3);
    }
}

static int RiseCountAt(double t, double lonDeg = 0.0, double latDeg = 51.48) {
    int c = -1;
    CHECK(mdcLunarDayNumber(t, lonDeg * kDeg, latDeg * kDeg, &c) == 0);
    return c;
}

TEST_CASE("a_short_appearance_has_one_rise_time_for_every_lunar_day_call", "[moonday][continuation]") {
    // At 68 N a scan from the new moon and a scan from mid-day once
    // selected different upward crossings eleven nanoseconds apart.
    const double day = Eng(2000,11,2), lat = 68*kDeg;
    double rise, set, other, start, end;
    int n, count;
    REQUIRE(mdcMoonRiseSet(day, 0, lat, &rise, &set) == 0);
    REQUIRE((rise > day && set > rise && set < rise+300));
    REQUIRE(mdcLunarDayBounds(26365661.867155574, 0, lat, &n, &start, &end) == 0);
    CHECK(n == 5);
    CHECK(end == rise);
    // Include both former solutions even on a build that rounds the
    // shared crossing to a different tick.
    double probe = 26455987.251534354;
    for (int i = 0; i < 6; ++i) {
        CAPTURE(probe);
        REQUIRE(mdcLunarDayNumber(probe, 0, lat, &count) == 0);
        CHECK(count == (probe < rise ? 5 : 6));
        REQUIRE(mdcLunarDayInterval(probe, 0, lat, &n, &start, &end) == 0);
        CHECK(n == count);
        CHECK((probe < rise ? end : start) == rise);
        probe = std::nextafter(probe, set);
    }
    for (double from : {day, day+217, rise-1, std::nextafter(rise, day)}) {
        CAPTURE(from, rise);
        REQUIRE(mdcMoonNextRise(from, 0, lat, &other) == 0);
        CHECK(other == rise);
        REQUIRE(mdcNextLunarDayStart(from, 0, lat, &other) == 0);
        CHECK(other == rise);
    }
    const double last = std::nextafter(rise, day);
    REQUIRE(mdcLunarDayBounds(last, 0, lat, &n, &start, &end) == 0);
    CHECK(n == 5);
    CHECK(end == rise);
    REQUIRE(mdcLunarDayNumber(last, 0, lat, &count) == 0);
    CHECK(count == 5);
    double t = rise;
    for (int i = 0; i < 6; ++i) {
        CAPTURE(t);
        REQUIRE(mdcLunarDayNumber(t, 0, lat, &count) == 0);
        CHECK(count == 6);
        REQUIRE(mdcLunarDayBounds(t, 0, lat, &n, &start, &end) == 0);
        CHECK(n == count);
        CHECK(start == rise);
        REQUIRE(mdcNextLunarDayStart(t, 0, lat, &other) == 0);
        CHECK(other == end);
        REQUIRE(mdcMoonNextRise(t, 0, lat, &other) == 0);
        CHECK(other == end);
        CHECK(other > set);
        t = std::nextafter(t, set);
    }
    REQUIRE(mdcMoonRiseSetWindow(last, rise, 0, lat, &other, &end) == 0);
    CHECK(std::isnan(other));
    REQUIRE(mdcMoonRiseSetWindow(rise, t, 0, lat, &other, &end) == 0);
    CHECK(other == rise);
}

TEST_CASE("complete_lunar_days_join_across_polar_gaps", "[moonday][continuation]") {
    const double day = 86400;
    for (double lat : {0., 53.9*kDeg, 68*kDeg, -68*kDeg, 85*kDeg, -85*kDeg, kPi/2, -kPi/2}) {
        int gaps = 0, resets = 0;
        double t = Eng(2026,1,1);
        while (t < Eng(2026,4,1)) {
            CAPTURE(lat,t);
            int n, m;
            double a, b, x, y;
            REQUIRE(mdcLunarDayInterval(t,0,lat,&n,&a,&b) == 0);
            REQUIRE((a <= t && t < b && b-a < 33*day));
            REQUIRE(mdcLunarDayBounds(t,0,lat,&m,&x,&y) == 0);
            CHECK(n == m);
            CHECK(a == x);
            if (std::isfinite(y)) CHECK(b == y);
            else { CHECK(b > t+108000); ++gaps; }
            REQUIRE(mdcLunarDayInterval(a,0,lat,&m,&x,&y) == 0);
            CHECK(m == n);
            CHECK(x == a);
            CHECK(y == b);
            REQUIRE(mdcLunarDayInterval(std::nextafter(b,a),0,lat,&m,&x,&y) == 0);
            CHECK(m == n);
            CHECK(x == a);
            CHECK(y == b);
            REQUIRE(mdcLunarDayInterval(b,0,lat,&m,&x,&y) == 0);
            REQUIRE(x == b);
            CHECK(y > b);
            if (m == 1) {
                ++resets;
                REQUIRE(mdcMostRecentNewMoon(b,&x) == 0);
                CHECK(x == b);
                if (b-a >= 108000) {
                    REQUIRE(mdcNextLunarDayStart(b-108000,0,lat,&x) == 0);
                    CHECK(x == b);
                }
            } else CHECK(m == n+1);
            t = b;
        }
        CHECK(resets >= 2);
        if (std::abs(lat) > 80*kDeg) CHECK(gaps > 0);
    }
}

TEST_CASE("complete_lunar_day_ends_even_just_after_a_reset", "[moonday]") {
    const double lon = 27.56*kDeg, lat = 53.90*kDeg;
    double t, start, end;
    int n;
    REQUIRE(mdcMostRecentNewMoon(Eng(2011,11,25,12),&t) == 0);
    REQUIRE(mdcLunarDayInterval(t,lon,lat,&n,&start,&end) == 0);
    CHECK(n == 1);
    CHECK(start == t);
    REQUIRE((t < end && end < t+1));
    t = end;
    REQUIRE(mdcLunarDayInterval(t,lon,lat,&n,&start,&end) == 0);
    CHECK(n == 2);
    CHECK(start == t);
    CHECK(end > t);
}

TEST_CASE("complete_lunar_day_clips_only_the_unavailable_side", "[moonday]") {
    int n;
    double start,end;
    REQUIRE(mdcLunarDayInterval(mdc::kMinSupportedTimeSeconds,0,0,&n,&start,&end) == 0);
    CHECK(std::isnan(start));
    CHECK(end > mdc::kMinSupportedTimeSeconds);
    REQUIRE(mdcLunarDayInterval(mdc::kMaxSupportedTimeSeconds,0,0,&n,&start,&end) == 0);
    CHECK(start < mdc::kMaxSupportedTimeSeconds);
    CHECK(std::isnan(end));
}

TEST_CASE("moonday_risecount_known_value_greenwich", "[moonday]") {
    // The USNO new moon on 2026-01-18 at 19:52 UT starts day 1. By noon UTC on January 20,
    // two moonrises at Greenwich bring the count to day 3.
    CHECK(RiseCountAt(Eng(2026, 1, 20, 12)) == 3);
}

TEST_CASE("moonday_risecount_day1_right_after_new_moon", "[moonday]") {
    CHECK(RiseCountAt(Eng(2026, 1, 18, 20, 32)) == 1); // 40 min after the new moon
}

TEST_CASE("moonday_risecount_increments_across_a_moonrise", "[moonday]") {
    // Check day 3 before moonrise at Greenwich and day 4 after it. The characterization
    // test compares the rise time to the snapshot with a tolerance for rounding.
    CHECK(RiseCountAt(Eng(2026, 1, 21, 8, 47)) == 3);
    CHECK(RiseCountAt(Eng(2026, 1, 21, 9, 47)) == 4);
}

TEST_CASE("moonday_risecount_plausible_range", "[moonday]") {
    for (int d = 0; d < 40; d += 3)
        CHECK_THAT(RiseCountAt(Eng(2026, 3, 1, 12) + d * 86400.0), InRange(1, 31));
}

TEST_CASE("moonday_counts_short_polar_intervals", "[moonday]") {
    // At 68° N, 0° longitude, expect lunar day 22 at noon UTC on 2000-10-20: an independent
    // DE441 + SOFA calculation gives 21 rises since the 2000-09-27 new moon, including one short
    // passage above and two short passages below the horizon. tools/accuracy/run.sh ... tests
    // prints this calculation (see tools/accuracy/README.md).
    CHECK(RiseCountAt(Eng(2000, 10, 20, 12), 0, 68) == 22);
}

TEST_CASE("moonday_day_start_is_min_of_new_moon_and_next_rise", "[moonday]") {
    for (double from : {Eng(2026, 1, 20, 12), Eng(2026, 2, 10, 6), Eng(2026, 2, 16, 18)}) {

        double ds = 0, nr = 0;
        CHECK(mdcNextLunarDayStart(from, 0.0, 51.48 * kDeg, &ds) == 0);
        CHECK(mdcMoonNextRise(from, 0.0, 51.48 * kDeg, &nr) == 0);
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

    double ds = 0, nr = 0;
    CHECK(mdcNextLunarDayStart(from, 0.0, 51.48 * kDeg, &ds) == 0);
    CHECK(mdcMoonNextRise(from, 0.0, 51.48 * kDeg, &nr) == 0);
    if (nr < Eng(2026, 2, 17, 12, 1)) {
        // (guard: if a rise still precedes the new moon from this instant, the test's premise
        // is wrong — fail loudly so the instant gets re-picked, don't silently pass)
        FAIL(Str("premise: next rise %s precedes the new moon", FmtUtc(nr).c_str()));
    } else {
        CHECK_THAT(ds, WithinAbs(Eng(2026, 2, 17, 12, 1), 5 * 60.0));
    }
}

TEST_CASE("moonday_new_moon_during_polar_gap", "[moonday]") {
    const double from = Eng(2025, 5, 26, 12), lat = 68 * kDeg;
    double rise, start, reset;
    REQUIRE(mdcMoonNextRise(from, 0, lat, &rise) == 0);
    REQUIRE_THAT(rise, IsNaN());
    REQUIRE(mdcMostRecentNewMoon(from + 86400, &reset) == 0);
    REQUIRE(reset > from);
    REQUIRE(mdcNextLunarDayStart(from, 0, lat, &start) == 0);
    CHECK(start == reset);
    // Resuming at the returned new moon moves on instead of returning it again.
    double next = 0;
    REQUIRE(mdcNextLunarDayStart(start, 0, lat, &next) == 0);
    CHECK(!(next <= start));
}

TEST_CASE("moonday_day_start_nan_in_polar_night", "[moonday]") {
    // Neither a moonrise nor a new moon occurs within 30 hours.
    double ds = 0;
    CHECK(mdcNextLunarDayStart(Eng(2026, 1, 1, 12), 18.9560 * kDeg, 69.6496 * kDeg, &ds) == 0);
    CHECK_THAT(ds, IsNaN());
}

TEST_CASE("zodiac_sequence_contract", "[zodiac]") {
    double from = Eng(2026, 1, 1);
    double prevWhen = from;
    int wraps = 0, prevLonDeg = -1;
    for (int i = 0; i < 40; ++i) {
        double when = 0, lon = 0;
        CHECK(mdcNextZodiacIngress(from, &when, &lon) == 0);
        const double lonDeg = lon / kDeg;
        // boundary is an exact multiple of 30° in [0, 330] (remainder: fmod(59.999…, 30)≈30)
        CHECK_THAT(std::remainder(lonDeg, 30.0), WithinAbs(0.0, 1e-9));
        CHECK_THAT(lonDeg, InRange(-1e-9, 330.0 + 1e-9));
        // strictly forward, spacing = 30° at lunar rates
        CHECK(when > prevWhen);
        if (i) CHECK_THAT((when - prevWhen) / 86400.0, InRange(1.9, 2.9));
        // At the reported ingress time, the Moon's longitude must be within 0.0001°
        // of the sign boundary, accounting for the wrap at 360°.
        double lam, bet, dist;
        CHECK(mdcMoonEcliptic(when, &lam, &bet, &dist) == 0);
        CHECK_THAT(std::remainder(lam / kDeg - lonDeg, 360.0), WithinAbs(0.0, 0.0001));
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
    // self-contained: the ingress is geocentric, so there is nothing to configure
    double when = 0, lon = 0;
    CHECK(mdcNextZodiacIngress(Eng(2026, 6, 1), &when, &lon) == 0);
    CHECK_THAT(when, InRange(Eng(2026, 6, 1), Eng(2026, 6, 4, 12)));
    CHECK_THAT(std::remainder(lon / kDeg, 30.0), WithinAbs(0.0, 1e-9));
}
