#pragma once
#ifndef MDC_ASTRO_ASPECTS_H
#define MDC_ASTRO_ASPECTS_H

#include <array>
#include "../mdc_astro.h"

namespace mdc::astro
{

constexpr MdcAspectRule AspectRuleDeg(double angleDeg, double orbDeg)
{
    constexpr double kDegToRad = 3.14159265358979323846 / 180.0;
    MdcAspectRule r{};
    r.angleRad = angleDeg * kDegToRad;
    r.orbRad = orbDeg * kDegToRad;
    return r;
}

// The default aspect rules (_analysis/16 section 12, owner decision 2026-10-20): conjunction, opposition,
// trine, square, sextile, quintile, with orbs of 10, 10, 8, 5, 6 and 1 deg. The order is the public
// rule index (mdc_astro.h). Deliberately not `inline`: an inline variable is a preemptible symbol
// in a shared library, which the Android NDK's default (non-PIC) code cannot address, so the NDK's
// -shared link failed on it; as a plain constexpr it has internal linkage.
constexpr std::array<MdcAspectRule, 6> kDefaultAspectRules = {
    AspectRuleDeg(0, 10), AspectRuleDeg(180, 10), AspectRuleDeg(120, 8),
    AspectRuleDeg(90, 5), AspectRuleDeg(60, 6),   AspectRuleDeg(72, 1),
};

// Every aspect among lon[0..count) under rules[0..ruleCount), by the definition of an orb:
// |separation - angle| <= orb, separation the shorter arc; the closest rule wins, the first on a tie.
// Both comparisons allow 1e-12 rad (~2e-7") for the inputs' rounding.
// Writes the first `capacity` (pairs in index order) and returns the total.
int FindAspects(const double* lon, int count, const MdcAspectRule* rules, int ruleCount, MdcAspect* out,
                int capacity);

} // namespace mdc::astro

#endif
