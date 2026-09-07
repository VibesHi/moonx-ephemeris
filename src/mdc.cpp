// v2 public surface: validation + unit conversion over the stateless core (design: _analysis/05).
#include "mdc.h"
#include <cmath>
#include "core.h"
#include "status.h"
#include "math/utils.h"

namespace
{

using mdc::mcStatus;

constexpr double kMoonMeanDistanceKm = 384400.0;     // the engine's native Moon distance unit
constexpr double kAstronomicalUnitKm = 149597870.7;  // IAU 2012 exact definition
constexpr double kPi = 3.14159265358979323846;

// Every public entry point validates its TIME argument with this: finite AND inside the supported
// domain (audit G47). NaN and +-inf fail the range comparison, so one predicate covers both, and
// no search loop can be reached with an input it cannot terminate on (audit G53).
//
// This was called `Finite` until 2026-09-03, and ValidLocation below borrowed it for longitude and
// latitude. That was correct only by accident: the time domain spans ~-1.26e11..3.16e10 seconds,
// so every physical coordinate passed it. Narrowing the time domain — under active discussion,
// _analysis/11-jpl-horizons.md section 8 — would have silently begun rejecting valid coordinates
// with no test to catch it.
bool ValidTime(double v)
{
    return mdc::TimeSupported(v);
}

bool ValidLocation(double lonRad, double latRad)
{
    // v2 range: physical values only (unlike v1's degree-wrapping quirk). Finiteness here is
    // exactly finiteness — coordinates have nothing to do with the supported time domain.
    return std::isfinite(lonRad) && std::isfinite(latRad) && lonRad >= -kPi && lonRad <= 2 * kPi &&
           latRad >= -kPi / 2 && latRad <= kPi / 2;
}

int Ok()
{
    return (int)mcStatus::Success;
}

int Bad()
{
    return (int)mcStatus::ArgumentRange;
}

} // namespace

extern "C"
{

    int mdcVersion(int* major, int* minor, int* patch)
    {
        if (!major || !minor || !patch) return Bad();
        *major = MDC_VERSION_MAJOR;
        *minor = MDC_VERSION_MINOR;
        *patch = MDC_VERSION_PATCH;
        return Ok();
    }

    int mdcMoonEcliptic(double t, double* lonRad, double* latRad, double* distKm)
    {
        if (!ValidTime(t) || !lonRad || !latRad || !distKm) return Bad();
        double ratio;
        mdc::core::MoonEclipticAt(t, *lonRad, *latRad, ratio);
        *distKm = ratio * kMoonMeanDistanceKm;
        return Ok();
    }

    int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm)
    {
        if (!ValidTime(t) || !raRad || !decRad || !distKm) return Bad();
        double ratio;
        mdc::core::MoonEquatorialAt(t, *raRad, *decRad, ratio);
        *distKm = ratio * kMoonMeanDistanceKm;
        return Ok();
    }

    int mdcSunEcliptic(double t, double* lonRad, double* distKm)
    {
        if (!ValidTime(t) || !lonRad || !distKm) return Bad();
        double au;
        mdc::core::SunEclipticAt(t, *lonRad, au);
        *distKm = au * kAstronomicalUnitKm;
        return Ok();
    }

    int mdcMoonSemidiameter(double t, double* semidiamRad)
    {
        if (!ValidTime(t) || !semidiamRad) return Bad();
        *semidiamRad = mdc::core::MoonSemidiameterAt(t);
        return Ok();
    }

    int mdcSunSemidiameter(double t, double* semidiamRad)
    {
        if (!ValidTime(t) || !semidiamRad) return Bad();
        *semidiamRad = mdc::core::SunSemidiameterAt(t);
        return Ok();
    }

    int mdcElongation(double t, double* elongRad)
    {
        if (!ValidTime(t) || !elongRad) return Bad();
        *elongRad = mdc::core::ElongationAt(t);
        return Ok();
    }

    int mdcElongationPrecise(double t, double* elongRad)
    {
        if (!ValidTime(t) || !elongRad) return Bad();
        *elongRad = mdc::core::ElongationPreciseAt(t);
        return Ok();
    }

    int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction)
    {
        if (!ValidTime(t) || !phaseFraction || !illuminatedFraction) return Bad();
        mdc::core::PhaseInfoAt(t, *phaseFraction, *illuminatedFraction);
        return Ok();
    }

    int mdcPhaseOctant(double t, int* octant)
    {
        if (!ValidTime(t) || !octant) return Bad();
        *octant = mdc::core::PhaseOctantAt(t);
        return Ok();
    }

    int mdcMoonAge(double t, double* ageDays)
    {
        if (!ValidTime(t) || !ageDays) return Bad();
        *ageDays = mdc::core::MoonAgeAt(t);
        return Ok();
    }

    int mdcEarthshine(double t, double* earthIlluminatedFraction)
    {
        if (!ValidTime(t) || !earthIlluminatedFraction) return Bad();
        *earthIlluminatedFraction = mdc::core::EarthshineAt(t);
        return Ok();
    }

    int mdcMoonHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !altRad || !azRad) return Bad();
        mdc::core::MoonHorizontalAt(t, lonRad, latRad, *altRad, *azRad);
        return Ok();
    }

    int mdcSunHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !altRad || !azRad) return Bad();
        mdc::core::SunHorizontalAt(t, lonRad, latRad, *altRad, *azRad);
        return Ok();
    }

    int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !angleRad) return Bad();
        *angleRad = mdc::core::MoonBrightLimbAngleAt(t, lonRad, latRad);
        return Ok();
    }

    int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set)
    {
        if (!ValidTime(dayStart) || !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::MoonRiseSetInWindow(dayStart, lonRad, latRad, *rise, *set);
        return Ok();
    }

    int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set)
    {
        if (!ValidTime(dayStart) || !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::SunRiseSetInWindow(dayStart, lonRad, latRad, *rise, *set);
        return Ok();
    }

    int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise)
    {
        if (!ValidTime(from) || !ValidLocation(lonRad, latRad) || !rise) return Bad();
        *rise = mdc::core::MoonNextRise(from, lonRad, latRad);
        return Ok();
    }

    int mdcNextPhaseAfter(double from, double* when, int* kind)
    {
        if (!ValidTime(from) || !when || !kind) return Bad();
        mdc::core::NextPhaseAfter(from, *when, *kind);
        return Ok();
    }

    int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count)
    {
        if (!ValidTime(t0) || !ValidTime(t1) || !out || !count || capacity < 0) return Bad();
        if (t1 <= t0) return (int)mcStatus::InvalidDate;
        // core fills parallel arrays; adapt to the struct layout without heap use
        int n = 0;
        double from = t0;
        while (n < capacity)
        {
            double when;
            int kind;
            mdc::core::NextPhaseAfter(from, when, kind);
            if (when >= t1) break;
            out[n].when = when;
            out[n].kind = kind;
            ++n;
            from = when + 60;
        }
        *count = n;
        return Ok();
    }

    int mdcMostRecentNewMoon(double t, double* when)
    {
        if (!ValidTime(t) || !when) return Bad();
        *when = mdc::core::MostRecentNewMoon(t);
        return Ok();
    }

    int mdcNextOctantAfter(double from, double* when, int* octant)
    {
        if (!ValidTime(from) || !when || !octant) return Bad();
        mdc::core::NextOctantAfter(from, *when, *octant);
        return Ok();
    }

    int mdcNextZodiacIngress(double from, double* when, double* boundaryRad)
    {
        if (!ValidTime(from) || !when || !boundaryRad) return Bad();
        *when = mdc::core::NextZodiacIngress(from, *boundaryRad);
        return Ok();
    }

    int mdcNextMoonLongitude(double from, double targetLonRad, double* when)
    {
        // The target is a longitude and is validated on the same range as every other longitude
        // argument ([-pi, 2*pi]); the core reduces it mod 2*pi.
        if (!ValidTime(from) || !when) return Bad();
        if (!std::isfinite(targetLonRad) || targetLonRad < -kPi || targetLonRad > 2 * kPi)
            return Bad();
        *when = mdc::core::NextMoonLongitudeAfter(from, targetLonRad);
        return Ok();
    }

    int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !day) return Bad();
        *day = mdc::core::LunarDayNumber(t, lonRad, latRad);
        return Ok();
    }

    int mdcNextLunarDayStart(double from, double lonRad, double latRad, double* when)
    {
        if (!ValidTime(from) || !ValidLocation(lonRad, latRad) || !when) return Bad();
        *when = mdc::core::NextLunarDayStart(from, lonRad, latRad);
        return Ok();
    }

    int mdcGmst(double t, double* seconds)
    {
        if (!ValidTime(t) || !seconds) return Bad();
        *seconds = mdc::core::GmstAt(t);
        return Ok();
    }

    int mdcLmst(double t, double lonRad, double* seconds)
    {
        // Longitude is validated on the same range as every other location-taking entry point;
        // latitude is not a parameter because sidereal time does not depend on it.
        if (!ValidTime(t) || !std::isfinite(lonRad) || lonRad < -kPi || lonRad > 2 * kPi || !seconds)
            return Bad();
        *seconds = mdc::core::LmstAt(t, lonRad);
        return Ok();
    }

} // extern "C"
