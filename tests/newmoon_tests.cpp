// mdcMostRecentNewMoon: most recent new moon at or before `t` (residual-exit solver).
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
    // Probe +1h, +2d, +14d, +28d after a sample of USNO new moons: the engine must return
    // THAT new moon, and never a time after the probe. TIGHTENED 2026-09-02: the ±8 min band
    // covered the truncated series (worst +6.4 min) plus the D14 solver slop; with both fixed the
    // worst measured deviation from USNO is 34.88 s (35.29 s before 3.2.0; re-measured
    // 2026-12-03) — measured over the whole 2020-2030 golden
    // set at all four probe offsets below, of which ±30 s is USNO's own minute rounding. (An
    // earlier 32.6 s here came from a narrower 2024-2026 sample; the post-phase audit caught it.)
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
    // Demo-era case, verified by probe: USNO 1997-10-01 16:52 UT; engine ≈ 16:55.
    // (v1 took a timezone here; it never affected the result — a new moon is a geocentric
    // instant — and v2 has no timezone concept at all.)
    const double nm = EngineNewMoonAt(Eng(1997, 10, 10, 19, 45, 36));
    CHECK_THAT(nm, WithinAbs(Eng(1997, 10, 1, 16, 52), 5 * 60.0));
}

TEST_CASE("newmoon_agrees_with_enumerator_D14", "[newmoon]") {
    // FLIPPED 2026-09-02 (defect D14 / audit G27). GetNewMoon used to exit on STEP size (<60 s),
    // stopping ~50 s short of its own root, and the band here documented the resulting ≤90 s gap
    // against the enumerator. It now exits on the RESIDUAL (elongation < 0.1″) and is bounded by
    // an iteration cap; measured worst gap 8.7 s over 37 new moons — the two solvers now agree to
    // a few seconds, so the band is 15 s.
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

// Was `newmoon_caching_and_invalidation`, a v1 object-cache test. v2 is stateless so there is no
// cache to invalidate — but the property that test was really protecting survives and matters more
// without one: the solver is a pure function, so the same argument must give a bit-identical answer
// every time, and stepping a lunation forward must move the answer by a lunation.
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
    // The 2023 fix (09e3e75) removed the ±100 y clamp; the solver must still terminate and
    // return a plausible at-or-before new moon (no USNO golden this far out).
    const double t = Eng(2126, 6, 15);
    const double nm = EngineNewMoonAt(t);
    CHECK(nm <= t);
    CHECK(t - nm <= 30 * 86400.0);
    CHECK_THAT(std::remainder(ElongationDegAt(nm), 360.0), WithinAbs(0.0, 0.05));
}
