// THE PORT'S GATE. This library's ephemeris used to BE astronomy-engine, vendored into src/. It is
// now this repo's own code (src/math/, src/moon/, src/sun/), transcribed from that engine term for
// term. This file is what makes that transcription a checked fact rather than a claim: it links the
// vendored engine — retained under tests/third_party/astronomy/ as a TEST-ONLY ORACLE, never
// compiled into the library — and compares the two over a dense sweep of the supported time domain.
//
// WHY TT AND NOT UT. Every position below is compared at the SAME TERRESTRIAL TIME, never at the
// same UT. The port must stay checkable independently of the DeltaT model, because DeltaT is the
// one piece this project may deliberately change later (_analysis/09-port-vs-vendor.md, "Open
// question"); driving both sides from UT would fold that future decision into every residual and
// make this gate useless the day it lands. DeltaT is compared separately, on its own input (UT),
// which is where it belongs. The one exception is the Sun's APPARENT position: the engine applies
// its light-time step in UT and re-derives TT from the shifted UT, so reproducing it necessarily
// reproduces that dependence — that row is driven by UT, and the TT the step lands on gets its own
// row so a future DeltaT change surfaces there instead of as a mystery.
//
// THRESHOLDS, and the measured worst case behind them. Angles must agree within 1e-6 arcsec and
// distances within 1 metre. The full 400 000-sample harness this test was distilled from measured:
//
//     Moon longitude / latitude / distance (ECT, pinned TT)   0        0        0
//     lunar series longitude / latitude / distance (ECM)      0        0        0
//     VSOP87 Earth L / B                              0 arcsec, 0 arcsec
//     VSOP87 Earth R                                  6.104e-05 m
//     heliocentric Earth EQJ (x,y,z)                  6.104e-05 m
//     Sun geometric longitude / latitude (pinned TT)  2.046e-10 arcsec / 2.705e-11 arcsec
//     Sun geometric distance (pinned TT)              9.155e-05 m
//     Sun apparent longitude / latitude (ECT)         2.046e-10 arcsec / 2.331e-11 arcsec
//     Sun apparent distance                           9.155e-05 m
//     DeltaT, and TT derived from UT                  0 s
//
// i.e. the worst angle is ~4900x inside the gate and the worst distance ~11 000x inside it. The
// whole Moon chain is BIT-IDENTICAL; so is the Earth's VSOP87 longitude and latitude.
//
// SINCE 3.2.0 THE LIBRARY'S EARTH IS NOT THE ENGINE'S. It adds latitude and longitude corrections
// fitted to JPL DE441 that the engine does not have (src/sun/solar_series.h; _analysis/16 sections
// 19-20). The table above describes the transcription before that change, and the transcription is
// still checked exactly where it is one:
//   - the Earth SERIES and its rotation against the engine's Earth (row "Earth series EQJ");
//   - the library's Earth against that series plus the corrections (row "... corrected");
//   - the Sun's light time and frames against the engine's own frame chain run on the library's
//     Earth (EngineSunOnOurEarth below), which this file measures BIT-IDENTICAL: the 2e-10" above
//     came from the engine's vectorized series, which these rows no longer contain.
// The MOON likewise adds DE441 offsets to the series' mean arguments (src/moon/lunar_series.h,
// LunarArgumentCorrection; _analysis/16 section 21). The Moon rows run the series with zero offsets,
// which is the published series the engine carries, and stay bit-identical; the funnel test checks
// MoonPos against the engine's Moon plus what the offsets change.
//
// WHY THE SUN IS NOT BIT-IDENTICAL, AND WHY THAT IS NOT A PORT DEFECT. astronomy.c's VsopCoords is
// auto-vectorized by the compiler: its inner sum is unfused for the first 8*floor(n/8) terms
// (fmul.2d + fadd) and fused for the scalar remainder (fmadd), so the engine's BINARY does not
// evaluate the series in source order. A VERBATIM copy of that same function, in another
// translation unit with the same flags, already disagrees with it — measured. "Bit-identical to the
// engine binary" is therefore not a property any transcription can have. What a transcription CAN
// be is bit-identical to the engine's SOURCE, and that was measured separately and holds exactly.
// The residual below is the vendored engine's codegen, not our arithmetic.
#include "testing.h"
#include "../src/math/deltat.h"
#include "../src/math/utils.h"
#include "../src/moon/lunar_series.h"
#include "../src/moon/moonpos.h"
#include "../src/sun/solar_series.h"
#include "../src/sun/sunpos.h"

// The oracle. It carries its own extern "C" guard, so it is included like any other header.
#include "third_party/astronomy/astronomy.h"

#include <cmath>

namespace {

// Gate thresholds. Angles in arcseconds, distances in metres.
constexpr double kAngleTolArcsec = 1.0e-6;
constexpr double kDistTolMetres = 1.0;

constexpr double kMetresPerAu = mdc::kKmPerAu * 1000.0;

// Sample plan. Two sweeps: the whole supported domain (about years -2000..+3000, where the ported
// series must not diverge from the engine anywhere) and a dense pass over 1900-2100 (where every
// golden in this repo lives). Sized so the whole file runs in about a second; the full 400 000
// -sample sweep lives in the port's scratchpad harness and is what the header numbers came from.
constexpr long kDomainSamples = 30000;
constexpr long kDenseSamples = 30000;

// Domain bounds in TT days from J2000.
constexpr double kDomainLoDays = -1461000.0; // ~ year -2000
constexpr double kDomainHiDays = 365250.0;   // ~ year +3000
constexpr double kDenseLoDays = -36525.0;    // 1900
constexpr double kDenseHiDays = 36525.0;     // 2100

double YearOf(double days) {
    return 2000.0 + days / 365.25;
}

// An astro_time_t with Terrestrial Time PINNED rather than derived from UT.
//
// This mirrors Astronomy_TimeFromDays' initialization exactly — including the NANs, which are the
// engine's "nutation not yet cached" marker — but sets `tt` directly. Astronomy_TerrestrialTime()
// would be the public way to do this, but it SOLVES for a `ut` whose derived `tt` is within 1e-12
// days of the target, which is 86 ns of slop and enough to move the Moon by ~5e-8 arcsec. The point
// of this file is exactness, so the field is set rather than solved for. Every engine function
// reached from here reads only `tt` and that cache; `ut` is unused (verified by call graph:
// CalcMoon, CalcVsop, e_tilt, precession and nutation take `tt` alone).
astro_time_t PinnedTt(double tt) {
    astro_time_t t;
    t.ut = 0.0;
    t.tt = tt;
    t.psi = t.eps = t.st = NAN;
    return t;
}

// One measured quantity: worst absolute difference, where it happened, and whether every sample was
// bit-identical. Bit-identity is tracked because for a transcription it is the real target — "close
// enough" in a port is a finding, and the header explains the one place it legitimately fails.
struct Stat {
    const char* name;
    const char* unit;
    double maxDiff = 0.0;
    double worstAt = 0.0;
    long samples = 0;
    long notBitEqual = 0;

    Stat(const char* n, const char* u) : name(n), unit(u) {
    }

    void Add(double ours, double theirs, double at) {
        Observe(std::fabs(ours - theirs), at);
        if (ours != theirs || std::signbit(ours) != std::signbit(theirs)) ++notBitEqual;
    }

    // For differences the caller computes (longitudes, which must wrap at 0/360).
    void AddDiff(double d, double at) {
        Observe(d, at);
        if (d != 0.0) ++notBitEqual;
    }

    void Observe(double d, double at) {
        if (std::isnan(d)) d = 1.0e300; // a NaN on either side is a failure, not a small difference
        if (d > maxDiff) {
            maxDiff = d;
            worstAt = at;
        }
        ++samples;
    }

    std::string Report() const {
        return Str("%-34s max %9.3e %-6s @ year %8.2f   bitdiff %ld/%ld", name, maxDiff, unit,
                   YearOf(worstAt), notBitEqual, samples);
    }
};

// Difference between two ecliptic longitudes in degrees, in arcseconds, handling the 0/360 wrap.
double LonDiffArcsec(double aDeg, double bDeg) {
    double d = std::fmod(aDeg - bDeg, 360.0);
    if (d > 180.0) d -= 360.0;
    if (d < -180.0) d += 360.0;
    return std::fabs(d) * 3600.0;
}

double LengthAu(const astro_vector_t& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// The Earth series' (L, B, R) to EQJ: VsopSphereToRect then VsopRotate (src/sun/solar_series.cpp),
// written out with the same expressions and literals, so the series can be compared with the engine
// on its own and the library's corrected Earth with the series plus the corrections.
mdc::Vector3 SeriesToEqj(double lon, double lat, double radius) {
    const double rCosLat = radius * std::cos(lat);
    const double x = rCosLat * std::cos(lon), y = rCosLat * std::sin(lon), z = radius * std::sin(lat);
    mdc::Vector3 equ;
    equ.x = x + 0.000000440360 * y - 0.000000190919 * z;
    equ.y = -0.000000479966 * x + 0.917482137087 * y - 0.397776982902 * z;
    equ.z = 0.397776982902 * y + 0.917482137087 * z;
    return equ;
}

// The engine's apparent Sun on the LIBRARY's Earth: Astronomy_SunPosition's own steps after its
// CalcEarth — light time, negate, then the engine's precession, nutation and true-obliquity rotation,
// which is exactly what Astronomy_Ecliptic does with an EQJ vector — fed the corrected Earth the
// engine does not have (see the header). What this checks is the library's solar frame chain.
astro_ecliptic_t EngineSunOnOurEarth(astro_time_t time) {
    const astro_time_t adjusted = Astronomy_AddDays(time, -1.0 / C_AUDAY);
    const mdc::Vector3 earth = mdc::EarthHeliocentricEqj(adjusted.tt);
    astro_vector_t sun;
    sun.status = ASTRO_SUCCESS;
    sun.x = -earth.x;
    sun.y = -earth.y;
    sun.z = -earth.z;
    sun.t = adjusted;
    return Astronomy_Ecliptic(sun);
}

// Everything the sweep measures, in one place so the loop stays readable.
struct Suite {
    Stat moonLon{"moon longitude (ECT)", "arcsec"};
    Stat moonLat{"moon latitude (ECT)", "arcsec"};
    Stat moonDist{"moon distance (ECT)", "m"};
    Stat earthEqj{"Earth series EQJ x,y,z", "m"};
    Stat earthFixed{"Earth EQJ x,y,z, corrected", "m"};
    Stat sunLon{"sun apparent longitude (ECT)", "arcsec"};
    Stat sunLat{"sun apparent latitude (ECT)", "arcsec"};
    Stat sunDist{"sun apparent distance", "m"};
    Stat deltaT{"DeltaT (Espenak/Meeus)", "s"};
    Stat lightTimeTt{"sun light-time TT (from UT)", "s"};

    // Engine calls that did not return ASTRO_SUCCESS. Counted rather than asserted per sample: a
    // REQUIRE inside the loop would add one Catch2 assertion per iteration and drown the suite's
    // assertion count in six figures of noise. One CHECK on the total says the same thing.
    long engineErrors = 0;
};

// One sample. `t` is a TT day number for everything compared at pinned TT, and doubles as the UT
// day number for the two rows that are necessarily UT-driven (see the header).
void Sample(Suite& s, double t) {
    // --- the Moon: the whole chain, at pinned Terrestrial Time -------------------------------
    // With ZERO argument offsets: the published series, which is what the engine carries. The
    // library's own Moon adds the DE441 offsets on top (see the header).
    {
        const astro_spherical_t theirs = Astronomy_EclipticGeoMoon(PinnedTt(t));
        if (theirs.status != ASTRO_SUCCESS) ++s.engineErrors;
        const mdc::MoonEcliptic ours = mdc::EclipticGeoMoon(t, mdc::LunarArgumentOffsets{});
        s.moonLon.AddDiff(LonDiffArcsec(ours.lonDeg, theirs.lon), t);
        s.moonLat.Add(ours.latDeg * 3600.0, theirs.lat * 3600.0, t);
        s.moonDist.Add(ours.distAu * kMetresPerAu, theirs.dist * kMetresPerAu, t);
    }

    // --- the Earth's heliocentric position in EQJ, at pinned TT -------------------------------
    // Astronomy_HelioVector(BODY_EARTH) is CalcVsop(&vsop[BODY_EARTH]), which is exactly what the
    // engine's internal CalcEarth macro expands to — so this reaches the same code the Sun's own
    // chain runs on, through the public API and with no DeltaT anywhere in it. The engine has no
    // DE441 corrections (see the header), so it is compared with the series alone; the library's
    // Earth is then compared with the same series plus the corrections.
    {
        const astro_vector_t theirs = Astronomy_HelioVector(BODY_EARTH, PinnedTt(t));
        if (theirs.status != ASTRO_SUCCESS) ++s.engineErrors;
        const double millennia = t / 365250.0;
        const mdc::SolarSeries series = mdc::CalcEarthSeries(millennia);
        const mdc::Vector3 seriesOnly = SeriesToEqj(series.lonRad, series.latRad, series.radiusAu);
        s.earthEqj.Add(seriesOnly.x * kMetresPerAu, theirs.x * kMetresPerAu, t);
        s.earthEqj.Add(seriesOnly.y * kMetresPerAu, theirs.y * kMetresPerAu, t);
        s.earthEqj.Add(seriesOnly.z * kMetresPerAu, theirs.z * kMetresPerAu, t);

        const mdc::Vector3 ours = mdc::EarthHeliocentricEqj(t);
        const mdc::Vector3 want = SeriesToEqj(series.lonRad + mdc::EarthLongitudeCorrection(millennia),
                                              series.latRad + mdc::EarthLatitudeCorrection(millennia),
                                              series.radiusAu);
        s.earthFixed.Add(ours.x * kMetresPerAu, want.x * kMetresPerAu, t);
        s.earthFixed.Add(ours.y * kMetresPerAu, want.y * kMetresPerAu, t);
        s.earthFixed.Add(ours.z * kMetresPerAu, want.z * kMetresPerAu, t);
    }

    // --- the time scale, on its own input ------------------------------------------------------
    // The engine exposes no `tt` getter, but Astronomy_TimeFromDays(ut).tt IS the derived TT, so
    // DeltaT falls straight out of it. Compared in seconds so the unit means something.
    {
        const astro_time_t theirs = Astronomy_TimeFromDays(t);
        s.deltaT.Add(mdc::TerrestrialTimeDays(t) * 86400.0, theirs.tt * 86400.0, t);
        s.lightTimeTt.Add(mdc::TerrestrialTimeDays(t - 1.0 / C_AUDAY) * 86400.0,
                          Astronomy_AddDays(theirs, -1.0 / C_AUDAY).tt * 86400.0, t);
    }

    // --- the Sun: apparent position, necessarily driven by UT ---------------------------------
    {
        const astro_ecliptic_t theirs = EngineSunOnOurEarth(Astronomy_TimeFromDays(t));
        if (theirs.status != ASTRO_SUCCESS) ++s.engineErrors;
        const mdc::SolarEcliptic ours = mdc::ApparentSunEcliptic(t);
        s.sunLon.AddDiff(LonDiffArcsec(ours.lonDeg, theirs.elon), t);
        s.sunLat.Add(ours.latDeg * 3600.0, theirs.elat * 3600.0, t);
        s.sunDist.Add(ours.distAu * kMetresPerAu, LengthAu(theirs.vec) * kMetresPerAu, t);
    }
}

void CheckAngle(const Stat& s) {
    WARN(s.Report());
    CHECK(s.maxDiff <= kAngleTolArcsec);
}

void CheckDistance(const Stat& s) {
    WARN(s.Report());
    CHECK(s.maxDiff <= kDistTolMetres);
}

} // namespace

TEST_CASE("oracle_port_reproduces_the_reference_engine", "[oracle]") {
    Suite s;

    // Sweep 1: the whole supported domain. The irrational offset inside the step keeps samples off
    // round day numbers, where a nutation argument could be accidentally well-behaved.
    for (long i = 0; i < kDomainSamples; ++i) {
        const double f = (i + 0.4142135623730951) / kDomainSamples;
        Sample(s, kDomainLoDays + f * (kDomainHiDays - kDomainLoDays));
    }
    // Sweep 2: 1900-2100, where every golden in this repo lives.
    for (long i = 0; i < kDenseSamples; ++i) {
        const double f = (i + 0.7320508075688772) / kDenseSamples;
        Sample(s, kDenseLoDays + f * (kDenseHiDays - kDenseLoDays));
    }

    CHECK(s.moonLon.samples == kDomainSamples + kDenseSamples);
    CHECK(s.engineErrors == 0);

    // The Moon is a pure transcription with no vectorized dependency: bit-identity is the real
    // gate, and the tolerance below is only a backstop. If this ever fails on tolerance instead,
    // the series itself has been edited.
    CheckAngle(s.moonLon);
    CheckAngle(s.moonLat);
    CheckDistance(s.moonDist);

    // DeltaT: same polynomial, same branches, same literals — bit-identical at every level.
    CheckDistance(s.deltaT); // metres tolerance reused as 1 s — far looser than the measured 0

    // BIT-IDENTITY IS ASSERTED ONLY WHERE IT IS A MEANINGFUL PROPERTY, and that is a statement
    // about the compiler rather than about the port.
    //
    // Two independently compiled implementations agree bit-for-bit only if they contract their
    // multiply-adds the same way. The oracle object is always built at -O2; MDC_ORACLE_STRICT is
    // defined by tests/run_tests.sh, the one build that compiles our sources at -O2 as well. The
    // other build paths deliberately do not match it and deliberately do not assert this:
    //   - tests/coverage.sh builds at -O0, where clang forms no FMAs at all. Measured: the Moon's
    //     longitude moves 2.0e-10 arcsec, its distance 6.0e-08 m.
    //   - the CI sanitizer job builds at -O1 under ASan/UBSan. Measured: 73 of 60 000 longitude
    //     samples and 100 latitude samples stop being bit-equal.
    // Both are ~5000x inside the tolerance gate above, which still runs everywhere and still
    // passes — what changes is only whether the last bit is claimed. If this check ever fails
    // under run_tests.sh, either the transcription changed or that script's flags did; both are
    // worth stopping for.
#ifdef MDC_ORACLE_STRICT
    CHECK(s.moonLon.notBitEqual == 0);
    CHECK(s.moonLat.notBitEqual == 0);
    CHECK(s.moonDist.notBitEqual == 0);
    CHECK(s.deltaT.notBitEqual == 0);
    CHECK(s.lightTimeTt.notBitEqual == 0);
    CHECK(s.sunLon.notBitEqual == 0); // the engine's frame chain on the library's own Earth
    CHECK(s.sunLat.notBitEqual == 0);
#endif

    // The Earth series row carries the engine's auto-vectorized VsopCoords (see the header):
    // tolerance only. The Sun rows above run on the library's Earth and are bit-identical.
    CheckDistance(s.earthEqj);
    CheckDistance(s.earthFixed);
    CheckAngle(s.sunLon);
    CheckAngle(s.sunLat);
    CheckDistance(s.sunDist);
}

TEST_CASE("oracle_position_funnels_match_the_reference_engine", "[oracle]") {
    // The same comparison one level up: through mdc::MoonPos / mdc::SunPos, the funnels the whole
    // library computes on. (Named "..._v1_..." until 2026-09-03 — these funnels were never v1's,
    // they are shared internals, and v1 no longer exists.) This is what actually guards the switch — the test above could pass
    // while a funnel converted units or normalized an angle differently. Driven in the funnels' own
    // argument (Julian centuries of engine time), so their time bridge is under test too.
    Stat lam{"MoonPos lambda", "arcsec"}, bet{"MoonPos beta", "arcsec"}, dis{"MoonPos distance", "m"};
    Stat slon{"SunPos longitude", "arcsec"}, sdis{"SunPos distance", "m"};
    long engineErrors = 0;

    constexpr long kSamples = 20000;
    // 1900-2100 in Julian centuries of engine time, the range the public API is measured on.
    constexpr double kLo = -3155673600.0 / mdc::kJulianCenturySeconds;
    constexpr double kHi = 3155673600.0 / mdc::kJulianCenturySeconds;

    for (long i = 0; i < kSamples; ++i) {
        const double f = (i + 0.4142135623730951) / kSamples;
        const double tCenturies = kLo + f * (kHi - kLo);
        // The engine must be driven from the SAME day number the funnel derives internally, by the
        // same expression — otherwise the two evaluate the ephemeris a fraction of a microsecond
        // apart and the residual is dominated by the Moon actually having moved. (Measured, when
        // this loop sampled seconds and divided: a 4.8e-7 s offset showed up as 4.0e-05 m of Moon
        // distance and 2.5e-08 arcsec of solar longitude — 200x the port's own residual, and pure
        // artefact.) A round trip through centuries is not the identity in binary floating point.
        const double ut = (tCenturies * mdc::kJulianCenturySeconds - mdc::kEngineEpochToUtSeconds) / 86400.0;
        const astro_time_t their = Astronomy_TimeFromDays(ut);

        double lambda = 0, beta = 0, distance = 0;
        mdc::MoonPos(tCenturies, lambda, beta, distance);
        const astro_spherical_t moon = Astronomy_EclipticGeoMoon(their);
        if (moon.status != ASTRO_SUCCESS) ++engineErrors;
        // The engine's Moon plus what the library's DE441 offsets change (the first test pins the
        // zero-offset chain to the engine), so the funnel is checked against the engine's conventions.
        const mdc::MoonEcliptic fixed = mdc::EclipticGeoMoon(their.tt);
        const mdc::MoonEcliptic plain = mdc::EclipticGeoMoon(their.tt, mdc::LunarArgumentOffsets{});
        const double moonLon = moon.lon + std::remainder(fixed.lonDeg - plain.lonDeg, 360.0);
        // norm() maps the engine's inclusive 360.0 onto 0, so compare with the same wrap.
        lam.AddDiff(LonDiffArcsec(lambda / kDeg, moonLon), ut);
        bet.Add(beta / kDeg * 3600.0, (moon.lat + fixed.latDeg - plain.latDeg) * 3600.0, ut);
        dis.Add(distance * 384400.0 * 1000.0, (moon.dist + fixed.distAu - plain.distAu) * kMetresPerAu, ut);

        double longitude = 0, sunDistance = 0;
        mdc::SunPos(tCenturies, longitude, sunDistance);
        const astro_ecliptic_t sun = EngineSunOnOurEarth(their);
        if (sun.status != ASTRO_SUCCESS) ++engineErrors;
        slon.AddDiff(LonDiffArcsec(longitude / kDeg, sun.elon), ut);
        sdis.Add(sunDistance * kMetresPerAu, LengthAu(sun.vec) * kMetresPerAu, ut);
    }

    CHECK(engineErrors == 0);
    CheckAngle(lam);
    CheckAngle(bet);
    CheckDistance(dis);
    CheckAngle(slon);
    CheckDistance(sdis);
}
