// mdcMostRecentNewMoon returns the most recent new moon at or before `t`.
// The lookup and phase enumerator share a secant refinement. It stops when the
// time step is below 0.01 s in magnitude or after 12 iterations.
#include "testing.h"
#include "../src/mdc.h"
#include "goldens/usno_phases.h"
#include <cmath>
#include <vector>

using Catch::Matchers::WithinAbs;

static std::vector<double> UsnoNewMoons(int yearFrom, int yearTo) {
    std::vector<double> v;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind == 0 && p.year >= yearFrom && p.year <= yearTo)
            v.push_back(Eng(p.year, p.month, p.day, p.hour, p.minute));
    }
    return v;
}

static double EngineNewMoonAt(double t) {
    double nm = 0;
    CHECK(mdcMostRecentNewMoon(t, &nm) == 0);
    return nm;
}

TEST_CASE("newmoon_exact_reset_is_inclusive", "[newmoon]") {
    for (double t : {Eng(1902, 12, 30, 12), Eng(2002, 1, 14, 12), Eng(2003, 5, 2, 12)}) {
        const double s = EngineNewMoonAt(t);
        CHECK(EngineNewMoonAt(s - .01) < s - 28 * 86400);
        CHECK(EngineNewMoonAt(s) == s);
        CHECK(EngineNewMoonAt(s + .01) == s);
        double age;
        REQUIRE(mdcMoonAge(s, &age) == 0);
        CHECK(age == 0);
    }
}

TEST_CASE("newmoon_most_recent_at_or_before", "[newmoon]") {
    // Query 1 hour, 2 days, 14 days and 28 days after every ninth USNO new moon in 2020–2030.
    // Each result must be at or before the query and within 60 s of the printed minute.
    // See docs/accuracy.md for the separate USNO comparison over 1700–2100.
    const auto nms = UsnoNewMoons(2020, 2030);
    CHECK(nms.size() >= 130);
    int checked = 0;
    for (size_t i = 0; i < nms.size(); i += 9) {
        for (double off : {3600.0, 2 * 86400.0, 14 * 86400.0, 28 * 86400.0}) {
            const double t = nms[i] + off;
            const double nm = EngineNewMoonAt(t);
            CHECK(nm <= t);
            INFO(Str("probe %s: engine NM %s vs USNO %s", FmtUtc(t).c_str(), FmtUtc(nm).c_str(),
                     FmtUtc(nms[i]).c_str()));
            CHECK_THAT(nm, WithinAbs(nms[i], 60.0));
            ++checked;
        }
    }
    CHECK(checked >= 56);
}

TEST_CASE("newmoon_1997_pre2000", "[newmoon]") {
    // For the October 10 UTC query, the new moon must be within five minutes of
    // the USNO time of 1997-10-01 16:52 UT.
    const double nm = EngineNewMoonAt(Eng(1997, 10, 10, 19, 45, 36));
    CHECK_THAT(nm, WithinAbs(Eng(1997, 10, 1, 16, 52), 5 * 60.0));
}

TEST_CASE("newmoon_lookup_agrees_with_enumerator", "[newmoon]") {
    // For every fifth USNO new moon in 2024–2026, look back from five days later.
    // The lookup must agree within 15 s with the new moon returned by mdcPhasesInRange.
    const auto nms = UsnoNewMoons(2024, 2026);
    for (size_t i = 0; i < nms.size(); i += 5) {
        const double probe = nms[i] + 5 * 86400.0;
        const double viaGetter = EngineNewMoonAt(probe);
        MdcPhaseEvent evs[8];
        int count = 0;
        CHECK(mdcPhasesInRange(nms[i] - 5 * 86400.0, nms[i] + 5 * 86400.0, evs,
                               (int)(sizeof(evs) / sizeof(evs[0])), &count) == 0);
        double best = 0;
        bool found = false;
        for (int k = 0; k < count; ++k) {
            if (evs[k].kind == 0) {
                best = evs[k].when;
                found = true;
            }
        }
        CHECK(found);
        if (found) CHECK_THAT(viaGetter, WithinAbs(best, 15.0));
    }
}

// The same query must return the same instant, even after a lookup in the next lunation.
// The two new moons must be about one synodic month apart.
TEST_CASE("newmoon_is_deterministic_and_steps_by_a_lunation", "[newmoon]") {
    const double t1 = Eng(2026, 1, 25, 12);
    double a = 0, b = 0, c = 0, d = 0;
    CHECK(mdcMostRecentNewMoon(t1, &a) == 0);
    CHECK(mdcMostRecentNewMoon(t1, &b) == 0);
    CHECK(a == b);                                            // pure function: bit-identical
    CHECK(mdcMostRecentNewMoon(t1 + 35 * 86400.0, &c) == 0);  // next lunation
    CHECK_THAT(c - a, WithinAbs(kSynodicMonthSec, 86400.0));
    CHECK(mdcMostRecentNewMoon(t1, &d) == 0);                 // and back, with no path dependence
    CHECK(d == a);
}

TEST_CASE("newmoon_far_future_2126", "[newmoon]") {
    // The lookup must terminate and return a new moon at or before the query, at most
    // 30 days earlier. At that instant the elongation must be within 0.05° of zero.
    const double t = Eng(2126, 6, 15);
    const double nm = EngineNewMoonAt(t);
    CHECK(nm <= t);
    CHECK(t - nm <= 30 * 86400.0);
    CHECK_THAT(std::remainder(ElongationDegAt(nm), 360.0), WithinAbs(0.0, 0.05));
}
