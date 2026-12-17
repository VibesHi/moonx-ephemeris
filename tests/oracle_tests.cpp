// Compatibility with the test-only Astronomy Engine. At matched TT we can compare the
// zero-offset lunar series and its rotations, the VSOP87 Earth and the time conversion.
// Pinning the engine's nutation cache keeps the rotation check independent of its five-term
// nutation. Its vectorized VSOP sums can round differently, so Earth uses a distance bound.
//
// The apparent Sun is a direct fit that already includes light time and aberration. The
// engine's shifted, negated Earth cannot predict that fit. Use the engine for reception TT
// and check the transformation from the fitted mean axes to the true ecliptic of date.
// These tests check transcription, conventions and units. Accuracy needs an external
// ephemeris such as JPL DE441.
#include "testing.h"
#include "../src/math/deltat.h"
#include "../src/math/nutation.h"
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

// Sample the whole domain and give 1900-2100 a second, denser pass.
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

// Pin TT directly. Astronomy_TerrestrialTime solves for UT with up to 1e-12 day
// of slop, enough to move the Moon by about 5e-8 arcsec.
astro_time_t PinnedTt(double tt) {
    astro_time_t t;
    t.ut = 0.0;
    t.tt = tt;
    t.psi = t.eps = t.st = NAN;
    return t;
}

// Track both the largest difference and how often the last bit differs.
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
    Stat lightTimeTt{"TT at UT minus one au light time", "s"};

    // Engine calls that did not return ASTRO_SUCCESS. Counted rather than asserted per sample: a
    // REQUIRE inside the loop would add one Catch2 assertion per iteration and drown the suite's
    // assertion count in six figures of noise. One CHECK on the total says the same thing.
    long engineErrors = 0;
};

// Use t as a TT day number for the transcribed series and a UT day number
// for the time conversion and the apparent Sun.
void Sample(Suite& s, double t) {
    // The engine uses its cached psi and eps (arcseconds) when supplied. Compare
    // the same raw series through two independent rotations with the same tilt.
    {
        astro_time_t time = PinnedTt(t);
        mdc::PositionNutation(t, time.psi, time.eps);
        const astro_spherical_t theirs = Astronomy_EclipticGeoMoon(time);
        if (theirs.status != ASTRO_SUCCESS) ++s.engineErrors;
        const mdc::MoonEcliptic ours = mdc::EclipticGeoMoon(t, mdc::LunarArgumentOffsets{});
        s.moonLon.AddDiff(LonDiffArcsec(ours.lonDeg, theirs.lon), t);
        s.moonLat.Add(ours.latDeg * 3600.0, theirs.lat * 3600.0, t);
        s.moonDist.Add(ours.distAu * kMetresPerAu, theirs.dist * kMetresPerAu, t);
    }

    // --- the Earth's heliocentric position in EQJ, at pinned TT -------------------------------
    // The engine has the uncorrected VSOP87 series. Check the corrected Earth
    // separately against that series plus both angular corrections.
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

    // Compare the derived TT at reception and at shifted UT, independent of the solar fit.
    const astro_time_t reception = Astronomy_TimeFromDays(t);
    s.deltaT.Add(mdc::TerrestrialTimeDays(t) * 86400.0, reception.tt * 86400.0, t);
    s.lightTimeTt.Add(mdc::TerrestrialTimeDays(t - 1.0 / C_AUDAY) * 86400.0,
                      Astronomy_AddDays(reception, -1.0 / C_AUDAY).tt * 86400.0, t);

    // The fit is on mean axes at reception. Nutation changes only longitude.
    {
        const double tt = reception.tt;
        const auto mean = mdc::SunBeforeNutation(tt);
        double dpsi, deps;
        mdc::PositionNutation(tt, dpsi, deps);
        const double lon = mdc::norm(mean.lonRad + dpsi * mdc::kArcsecToRad, 2 * kPi);
        const mdc::SolarEcliptic ours = mdc::ApparentSunEcliptic(t);
        s.sunLon.AddDiff(LonDiffArcsec(ours.lonDeg, lon * mdc::kRadToDeg), t);
        s.sunLat.Add(ours.latDeg * 3600.0, mean.latRad * mdc::kRadToDeg * 3600.0, t);
        s.sunDist.Add(ours.distAu * kMetresPerAu, mean.radiusAu * kMetresPerAu, t);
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
    // Sweep 2: 1900-2100.
    for (long i = 0; i < kDenseSamples; ++i) {
        const double f = (i + 0.7320508075688772) / kDenseSamples;
        Sample(s, kDenseLoDays + f * (kDenseHiDays - kDenseLoDays));
    }

    CHECK(s.moonLon.samples == kDomainSamples + kDenseSamples);
    CHECK(s.engineErrors == 0);

    // At matched nutation the raw Moon is a transcription.
    CheckAngle(s.moonLon);
    CheckAngle(s.moonLat);
    CheckDistance(s.moonDist);

    // DeltaT: same polynomial, same branches, same literals — bit-identical at every level.
    CheckDistance(s.deltaT); // metres tolerance reused as 1 s — far looser than the measured 0

    // Only the native -O2 build matches the engine's optimization settings.
    // Other builds can contract multiply-adds differently and use the same
    // angular and distance bounds without requiring identical rounding.
#ifdef MDC_ORACLE_STRICT
    CHECK(s.moonLon.notBitEqual == 0);
    CHECK(s.moonLat.notBitEqual == 0);
    CHECK(s.moonDist.notBitEqual == 0);
    CHECK(s.deltaT.notBitEqual == 0);
    CHECK(s.lightTimeTt.notBitEqual == 0);
    CHECK(s.sunLon.notBitEqual == 0); // fitted coordinates on true axes at the engine's TT
    CHECK(s.sunLat.notBitEqual == 0);
#endif

    // The engine's auto-vectorized VSOP series is checked to tolerance.
    CheckDistance(s.earthEqj);
    CheckDistance(s.earthFixed);
    CheckAngle(s.sunLon);
    CheckAngle(s.sunLat);
    CheckDistance(s.sunDist);
}

TEST_CASE("oracle_position_funnels_match_the_reference_engine", "[oracle]") {
    // Check the time bridge, angular conventions and distances through the two
    // funnels. Supply the fitted quantities at the engine's TT and independently
    // account for position nutation on the mean ecliptic of date.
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
        // Use the funnels' day number. Round-tripping through seconds and
        // centuries can move the sample by a fraction of a microsecond.
        const double ut = (tCenturies * mdc::kJulianCenturySeconds - mdc::kEngineEpochToUtSeconds) / 86400.0;
        astro_time_t their = Astronomy_TimeFromDays(ut);
        mdc::PositionNutation(their.tt, their.psi, their.eps);

        double lambda = 0, beta = 0, distance = 0;
        mdc::MoonPos(tCenturies, lambda, beta, distance);
        const astro_spherical_t moon = Astronomy_EclipticGeoMoon(their);
        if (moon.status != ASTRO_SUCCESS) ++engineErrors;
        // Add only the fit's change on mean axes. The engine already rotated
        // the zero-offset Moon to true axes using the supplied nutation.
        const auto fixed = mdc::MoonBeforeNutation(their.tt);
        const auto plain = mdc::CalcLunarSeries(their.tt / 36525.0, mdc::LunarArgumentOffsets{});
        const double moonLon = moon.lon + std::remainder(fixed.lonRad - plain.lonRad, 2 * kPi) / kDeg;
        lam.AddDiff(LonDiffArcsec(lambda / kDeg, moonLon), ut);
        bet.Add(beta / kDeg * 3600.0, (moon.lat + (fixed.latRad - plain.latRad) / kDeg) * 3600.0, ut);
        dis.Add(distance * 384400.0 * 1000.0, (moon.dist + fixed.distAu - plain.distAu) * kMetresPerAu, ut);

        double longitude = 0, sunDistance = 0;
        mdc::SunPos(tCenturies, longitude, sunDistance);
        const auto sun = mdc::SunBeforeNutation(their.tt);
        slon.AddDiff(LonDiffArcsec(longitude / kDeg, sun.lonRad / kDeg + their.psi / 3600.0), ut);
        sdis.Add(sunDistance * kMetresPerAu, sun.radiusAu * kMetresPerAu, ut);
    }

    CHECK(engineErrors == 0);
    CheckAngle(lam);
    CheckAngle(bet);
    CheckDistance(dis);
    CheckAngle(slon);
    CheckDistance(sdis);
}
