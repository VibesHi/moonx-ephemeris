// Shared test include: Catch2 (vendored, tests/third_party/catch2/) + engine helpers +
// the two project-local extensions used across the suite.
#pragma once
#include "third_party/catch2/catch_amalgamated.hpp"
#include "test_helpers.h"
#include <cstdarg>
#include <cstdio>
#include <string>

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
