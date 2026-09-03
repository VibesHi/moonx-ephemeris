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
// Returns empty on a rejected range so callers can test that too.
inline std::vector<MdcPhaseEvent> PhasesInRange(double t0, double t1, int cap = 64) {
    std::vector<MdcPhaseEvent> out((size_t)cap);
    int count = 0;
    if (mdcPhasesInRange(t0, t1, out.data(), cap, &count) != 0) return {};
    out.resize((size_t)count);
    return out;
}
