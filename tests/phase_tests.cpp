// Phase-event enumeration vs USNO goldens + the enumeration contract, including the
// D7 seed skip pinned EXACTLY as it behaves today. Tolerances document the current
// truncated-series accuracy (docs/accuracy.md §2) — tighten after the fix:
// target ≥90% minute-exact, worst ≤ ±1 min (handoff §9).
#include "testing.h"
#include "../src/mdc.h"
#include "goldens/usno_phases.h"
#include <cmath>
#include <vector>

using Catch::Matchers::WithinAbs;

struct Event {
    double when;
    int kind;
};

// All engine events 2019-12..2031-01, enumerated once with a padded start (avoids D7).
static const std::vector<Event>& EngineEvents() {
    static std::vector<Event> ev = [] {
        std::vector<Event> v;
        for (const MdcPhaseEvent& e : PhasesInRange(Eng(2019, 12, 1), Eng(2031, 1, 31)))
            v.push_back({e.when, e.kind});
        return v;
    }();
    return ev;
}

static double UsnoEng(const UsnoPhase& p) {
    return Eng(p.year, p.month, p.day, p.hour, p.minute);
}

// Engine event matching a USNO row (same kind within 1 day), or nullptr.
static const Event* Match(const UsnoPhase& p) {
    const double t = UsnoEng(p);
    for (const auto& e : EngineEvents())
        if (e.kind == p.kind && std::fabs(e.when - t) < 86400.0) return &e;
    return nullptr;
}

TEST_CASE("phase_every_usno_2020_2030_matched_within_1min", "[phase]") {
    // TIGHTENED 2026-09-02 with the position swap: the ±8 min band documented the truncated
    // series; every one of the 545 events now lands within ±1 min of USNO (raw, unrounded:
    // −0.58…+0.63 min, re-measured 2026-12-03 — and ±0.5 min of that is USNO publishing rounded
    // minutes). The band below is ±1.5 min, a margin over that.
    int matched = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year < 2020) continue;
        INFO(Str("USNO %04d-%02d-%02d %02d:%02d kind %d", p.year, p.month, p.day, p.hour, p.minute, p.kind));
        const Event* e = Match(p);
        CHECK(e != nullptr);
        if (!e) continue;
        ++matched;
        const double errMin = (e->when - UsnoEng(p)) / 60.0;
        CHECK_THAT(errMin, InRange(-1.5, 1.5));
    }
    CHECK(matched == 545);
}

TEST_CASE("phase_current_accuracy_documented", "[phase]") {
    // FLIPPED 2026-09-02 with the astronomy-engine position swap (audit G6/G9). Was documenting
    // the truncated-series baseline (mean +1.61, RMS 2.98, 59/545 beyond 5 min); now pins the
    // fixed engine. Measured on the swapped core: mean +0.058 min, RMS 0.293 min, 0/545 beyond
    // 5 min — raw (unrounded) error against USNO's published minutes, so ±0.5 min of the spread
    // is USNO's own rounding. Bands are the measured values plus a small margin and may only
    // ever tighten (tests/README.md).
    double sum = 0, sumSq = 0;
    int n = 0, over5 = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year < 2020) continue;
        const Event* e = Match(p);
        if (!e) continue;
        const double err = (e->when - UsnoEng(p)) / 60.0;
        sum += err;
        sumSq += err * err;
        ++n;
        if (std::fabs(err) > 5.0) ++over5;
    }
    CHECK(n == 545);
    const double mean = sum / n, rms = std::sqrt(sumSq / n);
    WARN(Str("phase err vs USNO: mean %+.2f min, RMS %.2f min, >5min: %d/%d", mean, rms, over5, n));
    CHECK_THAT(mean, InRange(-0.2, 0.2));  // measured +0.058
    CHECK_THAT(rms, InRange(0.0, 0.45));   // measured 0.293
    CHECK(over5 == 0);                     // measured 0/545 (was 59/545)
}

TEST_CASE("phase_seed_is_correct_before_the_anchor_D7", "[phase]") {
    // The OTHER half of D7, found by the post-phase review and fixed 2026-09-03. The quarter-index
    // fold used abs(k % 8) % 4, i.e. |k| mod 4 — right for starts at or after the FirstNewMoon
    // anchor (2000-01-06) and WRONG before it, where it swaps quarter indices 1 and 3. That seeded
    // the cursor up to 0.375 month AFTER the requested start, and since the catch-up recursion only
    // steps forward, the event in between was lost with no error. A 1995-01 start reported the
    // 01-16 full moon and never the 01-08 first quarter.
    // v2's mdcNextPhaseAfter has always folded correctly, so it is the oracle here: for a dense
    // sweep of pre-anchor starts the two surfaces must name the same first event.
    int checked = 0, mismatches = 0;
    for (int y = 1960; y < 2000; y += 3) {
        for (int mo = 1; mo <= 12; ++mo) {
            for (int d : {3, 11, 19, 27}) {
                const double start = Eng(y, mo, d, 7);
                double w2 = 0;
                int k2 = -1;
                if (mdcNextPhaseAfter(start, &w2, &k2) != 0) continue;
                const auto evs = PhasesInRange(start, start + 60 * 86400.0);
                if (evs.empty()) continue;
                const double w1 = evs.front().when;
                const int k1 = evs.front().kind;
                ++checked;
                INFO(Str("start %s: range-first kind %d at %s, next-after kind %d at %s",
                         FmtUtc(start).c_str(), k1, FmtUtc(w1).c_str(), k2, FmtUtc(w2).c_str()));
                const bool ok = (k1 == k2) && std::fabs(w1 - w2) < 120.0;
                CHECK(ok);
                if (!ok) ++mismatches;
            }
        }
    }
    CHECK(checked >= 600);
    CHECK(mismatches == 0);
}

TEST_CASE("phase_pre2000_enumeration_1997", "[phase]") {
    std::vector<Event> got;
    for (const MdcPhaseEvent& e : PhasesInRange(Eng(1997, 9, 1), Eng(1997, 12, 1)))
        got.push_back({e.when, e.kind});
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year != 1997 || p.month < 9 || p.month > 11) continue;
        const double t = UsnoEng(p);
        bool found = false;
        for (const auto& e : got)
            if (e.kind == p.kind && std::fabs(e.when - t) <= 90.0) {   // tightened with the swap
                found = true;
                break;
            }
        INFO(Str("1997 phase %02d-%02d %02d:%02d kind %d", p.month, p.day, p.hour, p.minute, p.kind));
        CHECK(found);
        ++checked;
    }
    CHECK(checked == 13); // USNO lists 13 phases in Sep-Nov 1997
}

TEST_CASE("phase_kinds_cycle_and_spacing", "[phase]") {
    const auto& ev = EngineEvents();
    CHECK(ev.size() >= 545);
    for (size_t i = 1; i < ev.size(); ++i) {
        CHECK((ev[i].kind - ev[i - 1].kind + 4) % 4 == 1);
        CHECK_THAT((ev[i].when - ev[i - 1].when) / 86400.0, InRange(6.4, 8.4));
    }
}

TEST_CASE("phase_solver_converges_on_engine_elongation", "[phase]") {
    // The instants land on the ENGINE's own elongation targets to well under a minute —
    // proving the published error is the position series, not the solver (handoff §4.2).
    int n = 0;
    for (const auto& e : EngineEvents()) {
        if (e.when < Eng(2026, 1, 1) || e.when > Eng(2026, 4, 1)) continue;
        CHECK_THAT(std::remainder(ElongationDegAt(e.when) - e.kind * 90.0, 360.0), WithinAbs(0.0, 0.01));
        ++n;
    }
    CHECK(n >= 11);
}

// ---- D7: the seed skip, pinned exactly -------------------------------------------------

static int SeedIndexMod8(double start) {
    const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
    return (int)std::abs(std::lround(4 * m) % 8);
}

TEST_CASE("phase_seed_correct_outside_the_bad_window", "[phase]") {
    // Starts whose seed index n != 4 must yield exactly the next engine event.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (size_t i = 0; i < ev.size(); i += 7) {
        for (double off : {60.0, 6 * 3600.0, 2 * 86400.0}) {
            const double start = ev[i].when - off;
            if (SeedIndexMod8(start) == 4) continue; // D7 territory, covered below
            const Event* expect = nullptr;
            for (const auto& e : ev)
                if (e.when >= start) {
                    expect = &e;
                    break;
                }
            if (!expect) continue;
            const auto evs = PhasesInRange(start, start + 40 * 86400.0);
            REQUIRE_FALSE(evs.empty());
            const double when = evs.front().when;
            const int kind = evs.front().kind;
            INFO(Str("start %s: got kind %d %s, expected kind %d %s", FmtUtc(start).c_str(), kind,
                     FmtUtc(when).c_str(), expect->kind, FmtUtc(expect->when).c_str()));
            CHECK((std::fabs(when - expect->when) < 90 && kind == expect->kind));
            ++checked;
        }
    }
    CHECK(checked >= 150);
}

TEST_CASE("phase_seed_skip_fixed_D7", "[phase]") {
    // FLIPPED 2026-09-02 (defect D7 / audit G25 fixed by folding the quarter index n == 4 -> 0).
    // This test used to assert the bug: for a start inside the bad window (seed index 4) whose
    // new moon sat at/after its mean-grid slot, the enumerator seeded 0.75 month PAST the start
    // and reported the following LAST QUARTER, silently skipping up to three events. Over
    // 2020-2030, 23 of the 69 bad-window starts skipped; the other 46 were rescued by the
    // catch-up recursion. Now every one of them must return the immediate next event.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (const auto& e : ev) {
        if (e.kind != 0) continue;                  // new moons only
        const double start = e.when - 60.0;         // one minute before the new moon
        if (SeedIndexMod8(start) != 4) continue;    // the formerly-bad window
        const auto evs = PhasesInRange(start, start + 40 * 86400.0);
        REQUIRE_FALSE(evs.empty());
        const double when = evs.front().when;
        const int kind = evs.front().kind;
        INFO(Str("start %s -> kind %d at %s", FmtUtc(start).c_str(), kind, FmtUtc(when).c_str()));
        CHECK(kind == 0);                           // the new moon itself, never a jump ahead
        CHECK_THAT(when, WithinAbs(e.when, 90.0));
        ++checked;
    }
    CHECK(checked >= 30);   // the whole former bad window: 69 starts over 2020-2030
}

// Truth assertion (post-D7): from ANY start, the first reported event is the engine's own next
// event — no window, seed index or lunation parity may change that.
TEST_CASE("phase_first_event_is_always_the_next_one", "[phase]") {
    const auto& ev = EngineEvents();
    int checked = 0;
    for (size_t i = 0; i < ev.size(); i += 3) {
        for (double off : {60.0, 3 * 3600.0, 1.5 * 86400.0, 6.0 * 86400.0}) {
            const double start = ev[i].when - off;
            const Event* expect = nullptr;
            for (const auto& e : ev)
                if (e.when >= start) { expect = &e; break; }
            if (!expect) continue;
            const auto evs = PhasesInRange(start, start + 40 * 86400.0);
            REQUIRE_FALSE(evs.empty());
            const double when = evs.front().when;
            const int kind = evs.front().kind;
            INFO(Str("start %s: got kind %d %s, expected kind %d %s", FmtUtc(start).c_str(), kind,
                     FmtUtc(when).c_str(), expect->kind, FmtUtc(expect->when).c_str()));
            CHECK(kind == expect->kind);
            CHECK_THAT(when, WithinAbs(expect->when, 90.0));
            ++checked;
        }
    }
    CHECK(checked >= 400);
}

TEST_CASE("phase_padded_enumeration_recovers_from_seed_skip", "[phase]") {
    // A 40-day look-back pad (> 0.75·SM + SM/8) neutralized D7. Kept after the fix
    // as a compatibility check: padding must remain harmless.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (const auto& e : ev) {
        if (e.kind != 0 || checked >= 5) continue;
        const double start = e.when - 60.0;
        if (SeedIndexMod8(start) != 4) continue;
        const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
        if (std::floor(m) != (double)std::lround(m)) continue; // only actual skip cases
        double firstAtOrAfter = 0;
        int kindAtOrAfter = -1;
        for (const MdcPhaseEvent& e : PhasesInRange(start - 40 * 86400.0, start + 40 * 86400.0)) {
            if (e.when >= start && kindAtOrAfter < 0) {
                firstAtOrAfter = e.when;
                kindAtOrAfter = e.kind;
            }
        }
        CHECK(kindAtOrAfter == 0);
        CHECK_THAT(firstAtOrAfter, WithinAbs(e.when, 1.0));
        ++checked;
    }
    CHECK(checked == 5);
}

// ---- contract ---------------------------------------------------------------------------

TEST_CASE("phase_enumerate_rejects_empty_range", "[phase]") {
    MdcPhaseEvent buf[4];
    int count = -1;
    CHECK(mdcPhasesInRange(1000.0, 1000.0, buf, 4, &count) == 3); // InvalidDate
    CHECK(mdcPhasesInRange(1000.0, 999.0, buf, 4, &count) == 3);
}

// REMOVED with v1 (2026-09-03): phase_complete_always_carries_a_range_checkable_event_D8,
// phase_complete_with_payload_flavor_D8 and phase_enumeration_needs_no_prior_settime. All three
// asserted properties of v1's stateful NextPhase CURSOR — the two flavors of its `Complete` status
// and the fact that enumeration worked on an object with no SetTime. mdcPhasesInRange has no
// cursor and no object: it fills a caller's buffer and reports a count, so there is no Complete
// status to disambiguate and nothing to configure beforehand. The behaviour those tests protected
// cannot regress because the mechanism that could regress is gone.

// ---------------------------------------------------------------------------------------------
// Audit G57 / _analysis/11 §8: WHERE agreement with USNO ends, and why.
//
// Our ΔT comes from the Espenak/Meeus canon. USNO's published times follow it closely through the
// mid-2050s and then diverge — measured 2026-09-03, USNO's implied ΔT flattens toward ~114 s while
// the canon's parabola climbs to 202.7 s by 2100. That is NOT an ephemeris error: our Moon
// longitude at 2100 is 1.10" from JPL Horizons (2.096" before 3.2.0, note 11 §3), worth about 2 s
// of event time against an observed 87.3 s (88.7 s before 3.2.0; docs/accuracy.md §4).
//
// This test exists so the boundary is machine-checked instead of remembered. It is a
// CURRENT-STATE assertion: the bands encode today's measured divergence so that silent WORSENING
// fails, and they may only ever tighten. It is not a claim that either side is wrong — ΔT past the
// observed record is an extrapolation, and two publishers may legitimately differ.
TEST_CASE("phase_usno_agreement_boundary_is_the_deltat_model_G57", "[phase]") {
    struct Era { int year; double meanLo, meanHi; double minExactLo; };
    // measured 2026-09-03 (mean seconds, ours − USNO; minute-exact %), with margin
    const Era eras[] = {
        {2055, -20.0, +10.0, 70.0},   // measured  -3.4 s, 87.8 %
        {2070, -55.0, -15.0, 10.0},   // measured -35.5 s, 28.6 %
        {2085, -80.0, -30.0,  0.0},   //  between the two rows below
        {2100, -110.0, -65.0, 0.0},   // measured -88.7 s,  0.0 %
    };
    for (const Era& era : eras) {
        std::vector<double> errs;
        for (int i = 0; i < kUsnoPhaseFarCount; ++i) {
            const UsnoPhase& p = kUsnoPhasesFar[i];
            if (p.year != era.year) continue;
            const double want = Eng(p.year, p.month, p.day, p.hour, p.minute);
            double when = 0;
            int kind = -1;
            REQUIRE(mdcNextPhaseAfter(want - 6 * 3600.0, &when, &kind) == 0);
            if (kind != p.kind || std::fabs(when - want) > 3600.0) continue;
            errs.push_back(when - want);
        }
        REQUIRE(errs.size() > 40);
        double mean = 0;
        int exact = 0;
        for (double e : errs) {
            mean += e;
            if (std::fabs(std::round(e / 60.0)) < 0.5) ++exact;
        }
        mean /= (double)errs.size();
        const double pct = 100.0 * exact / (double)errs.size();
        INFO(Str("year %d: mean %+.1f s over %zu events, %.1f%% minute-exact", era.year, mean,
                 errs.size(), pct));
        CHECK(mean > era.meanLo);
        CHECK(mean < era.meanHi);
        CHECK(pct >= era.minExactLo);
    }
}
