// Shared test include: Catch2 (vendored, tests/third_party/catch2/) + engine helpers +
// the two project-local extensions used across the suite.
#pragma once
#include "third_party/catch2/catch_amalgamated.hpp"
#include "test_helpers.h"
#include "../src/mdc.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

// printf-style formatting for INFO()/WARN() context lines.
inline std::string Str(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    char b[512];
    std::vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    return b;
}

// CHECK_THAT(x, InRange(lo, hi)) — inclusive range matcher for any arithmetic type.
class InRangeMatcher : public Catch::Matchers::MatcherGenericBase {
    public:
    InRangeMatcher(double lo, double hi) : lo_(lo), hi_(hi) {
    }
    template <typename T> bool match(const T& x) const {
        return (double)x >= lo_ && (double)x <= hi_;
    }
    std::string describe() const override {
        return Str("is in [%.10g, %.10g]", lo_, hi_);
    }

    private:
    double lo_, hi_;
};
inline InRangeMatcher InRange(double lo, double hi) {
    return InRangeMatcher(lo, hi);
}

// ---------------------------------------------------------------------------------------------
// v2 conveniences. Added 2026-09-03 with the removal of v1, whose object API carried a timezone
// and an implicit rise/set window; the mdc* surface is stateless and takes the window explicitly,
// so the two things v1 did implicitly are done here, once, in the open.

// mdcPhasesInRange as a vector, replacing v1's stateful EnumeratePhases/NextPhase cursor pair.
// Continues past the per-call capacity the way the header prescribes, so the caller gets EVERY
// event in the range however long it is. Returns empty on a rejected range so callers can test
// that too; `ok` distinguishes "rejected" from "genuinely empty".
inline std::vector<MdcPhaseEvent> PhasesInRange(double t0, double t1, bool* ok = nullptr) {
    constexpr int kChunk = 64;
    std::vector<MdcPhaseEvent> all;
    MdcPhaseEvent buf[kChunk];
    double from = t0;
    for (;;) {
        int count = 0;
        if (mdcPhasesInRange(from, t1, buf, kChunk, &count) != 0) {
            if (ok) *ok = false;
            return {};
        }
        all.insert(all.end(), buf, buf + count);
        if (count < kChunk) break;
        from = buf[count - 1].when + 60.0;   // past the solver tolerance, per mdc.h
    }
    if (ok) *ok = true;
    return all;
}
