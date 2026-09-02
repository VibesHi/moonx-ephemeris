// Phase-event enumeration vs USNO goldens + the enumeration contract, including the
// D7 seed skip pinned EXACTLY as it behaves today. Tolerances document the current
// truncated-series accuracy (docs/accuracy.md §2) — tighten after the fix:
// target ≥90% minute-exact, worst ≤ ±1 min (handoff §9).
#include "testing.h"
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
        Mc mc;
        (void)mcEnumeratePhases(mc, Eng(2019, 12, 1), Eng(2031, 1, 31));
        for (;;) {
            double when = 0;
            int kind = -1;
            if (mcNextPhase(mc, when, kind) != 0) break;
            v.push_back({when, kind});
        }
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
    // series; every one of the 545 events now lands within ±1 min of USNO (raw, unrounded —
    // and ±0.5 min of that is USNO publishing rounded minutes).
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

TEST_CASE("phase_pre2000_enumeration_1997", "[phase]") {
    Mc mc;
    (void)mcEnumeratePhases(mc, Eng(1997, 9, 1), Eng(1997, 12, 1));
    std::vector<Event> got;
    for (;;) {
        double when = 0;
        int kind = -1;
        if (mcNextPhase(mc, when, kind) != 0) break;
        got.push_back({when, kind});
    }
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year != 1997 || p.month < 9 || p.month > 11) continue;
        const double t = UsnoEng(p);
        bool found = false;
        for (const auto& e : got)
            if (e.kind == p.kind && std::fabs(e.when - t) <= 8 * 60.0) {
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
            Mc mc;
            (void)mcEnumeratePhases(mc, start, start + 40 * 86400.0);
            double when = 0;
            int kind = -1;
            CHECK(mcNextPhase(mc, when, kind) == 0);
            INFO(Str("start %s: got kind %d %s, expected kind %d %s", FmtUtc(start).c_str(), kind,
                     FmtUtc(when).c_str(), expect->kind, FmtUtc(expect->when).c_str()));
            CHECK((std::fabs(when - expect->when) < 90 && kind == expect->kind));
            ++checked;
        }
    }
    CHECK(checked >= 150);
}

TEST_CASE("phase_seed_skip_bug_documented_D7", "[phase]") {
    // CURRENT BUG, asserted on purpose. A start just before a new moon with seed index
    // n == 4 (odd lunation number) seeds the cursor at (floor(m) + 0.75)·SM:
    //   - if the new moon sits AT/AFTER its mean-grid slot (floor(m) == lround(m)), that is
    //     ~0.75 month past the start → the first reported event is the following LAST
    //     QUARTER and everything in between is silently skipped;
    //   - if it drifted BEFORE the slot (floor(m) == lround(m) − 1), the seed lands ~0.25
    //     month before the start and the catch-up recursion rescues it (correct output).
    // When the seed is fixed (fold n==4 → 0), FLIP the skip branch into its negation.
    const auto& ev = EngineEvents();
    int skips = 0, rescues = 0;
    for (const auto& e : ev) {
        if (e.kind != 0) continue; // new moons only
        const double start = e.when - 60.0;
        if (SeedIndexMod8(start) != 4) continue; // only the documented bad window
        const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
        const bool expectSkip = std::floor(m) == (double)std::lround(m);
        Mc mc;
        (void)mcEnumeratePhases(mc, start, start + 40 * 86400.0);
        double when = 0;
        int kind = -1;
        CHECK(mcNextPhase(mc, when, kind) == 0);
        INFO(Str("start %s expectSkip=%d", FmtUtc(start).c_str(), (int)expectSkip));
        if (expectSkip) {
            CHECK(kind == 3);                                                 // the following last quarter…
            CHECK_THAT((when - start) / kSynodicMonthSec, InRange(0.6, 0.9)); // ~0.75 mo ahead
            ++skips;
        } else {
            CHECK(kind == 0); // rescued: the new moon itself
            CHECK_THAT(when, WithinAbs(e.when, 90.0));
            ++rescues;
        }
    }
    WARN(Str("D7 bad-window new moons 2020-2030: %d skip (~3 events each), %d rescued", skips, rescues));
    CHECK(skips >= 15);
    CHECK(rescues >= 15);
}

TEST_CASE("phase_padded_enumeration_recovers_from_seed_skip", "[phase]") {
    // A 40-day look-back pad (> 0.75·SM + SM/8) neutralizes D7.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (const auto& e : ev) {
        if (e.kind != 0 || checked >= 5) continue;
        const double start = e.when - 60.0;
        if (SeedIndexMod8(start) != 4) continue;
        const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
        if (std::floor(m) != (double)std::lround(m)) continue; // only actual skip cases
        Mc mc;
        (void)mcEnumeratePhases(mc, start - 40 * 86400.0, start + 40 * 86400.0);
        double firstAtOrAfter = 0;
        int kindAtOrAfter = -1;
        for (;;) {
            double when = 0;
            int kind = -1;
            if (mcNextPhase(mc, when, kind) != 0) break;
            if (when >= start && kindAtOrAfter < 0) {
                firstAtOrAfter = when;
                kindAtOrAfter = kind;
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
    Mc mc;
    CHECK(mcEnumeratePhases(mc, 1000.0, 1000.0) == 3); // InvalidDate
    CHECK(mcEnumeratePhases(mc, 1000.0, 999.0) == 3);
}

TEST_CASE("phase_complete_semantics_documented_D8", "[phase]") {
    // A range in the gap between two events: the single call may either leave the outputs
    // untouched or fill them with an event past the end — never a silent in-range event.
    const auto& ev = EngineEvents();
    size_t i = 1;
    while (i < ev.size() && ev[i].when < Eng(2026, 1, 1))
        ++i;
    const double gapStart = ev[i - 1].when + 86400.0, gapEnd = ev[i].when - 86400.0;
    CHECK(gapEnd > gapStart);
    Mc mc;
    CHECK(mcEnumeratePhases(mc, gapStart, gapEnd) == 0);
    double when = -999;
    int kind = -999;
    const int st = mcNextPhase(mc, when, kind);
    CHECK(st == 1); // Complete
    CHECK((when == -999 || when > gapEnd || when < gapStart));
    // Once Complete, stays Complete.
    CHECK(mcNextPhase(mc, when, kind) == 1);
}

TEST_CASE("phase_complete_with_payload_flavor_D8", "[phase]") {
    // The OTHER Complete flavor: the cursor's mean-grid slot lies inside the range but the
    // converged event lands past `end` — NextPhase then returns Complete WITH the out-params
    // filled by that beyond-range event. Requires a pair whose spacing exceeds SM/4 enough.
    const auto& ev = EngineEvents();
    int exercised = 0;
    for (size_t i = 1; i < ev.size() && exercised < 3; ++i) {
        if (ev[i].when - ev[i - 1].when < kSynodicMonthSec / 4 + 3 * 3600.0) continue;
        const double endT = ev[i].when - 1800.0; // grid slot < end < converged event
        Mc mc;
        CHECK(mcEnumeratePhases(mc, ev[i - 1].when - 3600.0, endT) == 0);
        double when = -999;
        int kind = -999;
        CHECK(mcNextPhase(mc, when, kind) == 0);       // the previous event, in range
        CHECK(mcNextPhase(mc, when, kind) == 1);       // Complete…
        CHECK_THAT(when, WithinAbs(ev[i].when, 90.0)); // …with the beyond-end event filled in
        CHECK(kind == ev[i].kind);
        ++exercised;
    }
    CHECK(exercised == 3);
}

TEST_CASE("phase_enumeration_needs_no_prior_settime", "[phase]") {
    Mc mc; // fresh object: EnumeratePhases/NextPhase must work without mcSetTime
    CHECK(mcEnumeratePhases(mc, Eng(2026, 1, 1), Eng(2026, 3, 1)) == 0);
    double when = 0;
    int kind = -1;
    CHECK(mcNextPhase(mc, when, kind) == 0);
    CHECK_THAT(when, InRange(Eng(2025, 12, 25), Eng(2026, 3, 2)));
}
