// v2 public surface: validation + unit conversion over the stateless core (design: _analysis/05).
#include "mdc.h"
#include "core.h"
#include "status.h"
#include "math/utils.h"

namespace
{

using mdc::mcStatus;

constexpr double kMoonMeanDistanceKm = 384400.0;     // the engine's native Moon distance unit
constexpr double kAstronomicalUnitKm = 149597870.7;  // IAU 2012 exact definition
constexpr double kPi = 3.14159265358979323846;

// Every public entry point validates its time argument with this: finite AND inside the supported
// domain (audit G47). NaN and +-inf fail the range comparison, so one predicate covers both, and
// no search loop can be reached with an input it cannot terminate on (audit G53).
bool Finite(double v)
{
    return mdc::TimeSupported(v);
}

bool ValidLocation(double lonRad, double latRad)
{
    // v2 range: physical values only (unlike v1's degree-wrapping quirk).
    return Finite(lonRad) && Finite(latRad) && lonRad >= -kPi && lonRad <= 2 * kPi &&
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
        if (!Finite(t) || !lonRad || !latRad || !distKm) return Bad();
        double ratio;
        mdc::core::MoonEclipticAt(t, *lonRad, *latRad, ratio);
        *distKm = ratio * kMoonMeanDistanceKm;
        return Ok();
    }

    int mdcMoonEquatorial(double t, double* raRad, double* decRad, double* distKm)
    {
        if (!Finite(t) || !raRad || !decRad || !distKm) return Bad();
        double ratio;
        mdc::core::MoonEquatorialAt(t, *raRad, *decRad, ratio);
        *distKm = ratio * kMoonMeanDistanceKm;
        return Ok();
    }

    int mdcSunEcliptic(double t, double* lonRad, double* distKm)
    {
        if (!Finite(t) || !lonRad || !distKm) return Bad();
        double au;
        mdc::core::SunEclipticAt(t, *lonRad, au);
        *distKm = au * kAstronomicalUnitKm;
        return Ok();
    }

    int mdcElongation(double t, double* elongRad)
    {
        if (!Finite(t) || !elongRad) return Bad();
        *elongRad = mdc::core::ElongationAt(t);
        return Ok();
    }

    int mdcElongationPrecise(double t, double* elongRad)
    {
        if (!Finite(t) || !elongRad) return Bad();
        *elongRad = mdc::core::ElongationPreciseAt(t);
        return Ok();
    }

    int mdcPhaseInfo(double t, double* phaseFraction, double* illuminatedFraction)
    {
        if (!Finite(t) || !phaseFraction || !illuminatedFraction) return Bad();
        mdc::core::PhaseInfoAt(t, *phaseFraction, *illuminatedFraction);
        return Ok();
    }

    int mdcMoonAge(double t, double* ageDays)
    {
        if (!Finite(t) || !ageDays) return Bad();
        *ageDays = mdc::core::MoonAgeAt(t);
        return Ok();
    }

    int mdcEarthshine(double t, double* earthIlluminatedFraction)
    {
        if (!Finite(t) || !earthIlluminatedFraction) return Bad();
        *earthIlluminatedFraction = mdc::core::EarthshineAt(t);
        return Ok();
    }

    int mdcMoonHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad)
    {
        if (!Finite(t) || !ValidLocation(lonRad, latRad) || !altRad || !azRad) return Bad();
        mdc::core::MoonHorizontalAt(t, lonRad, latRad, *altRad, *azRad);
        return Ok();
    }

    int mdcSunHorizontal(double t, double lonRad, double latRad, double* altRad, double* azRad)
    {
        if (!Finite(t) || !ValidLocation(lonRad, latRad) || !altRad || !azRad) return Bad();
        mdc::core::SunHorizontalAt(t, lonRad, latRad, *altRad, *azRad);
        return Ok();
    }

    int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad)
    {
        if (!Finite(t) || !ValidLocation(lonRad, latRad) || !angleRad) return Bad();
        *angleRad = mdc::core::MoonBrightLimbAngleAt(t, lonRad, latRad);
        return Ok();
    }

    int mdcMoonRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set)
    {
        if (!Finite(dayStart) || !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::MoonRiseSetInWindow(dayStart, lonRad, latRad, *rise, *set);
        return Ok();
    }

    int mdcSunRiseSet(double dayStart, double lonRad, double latRad, double* rise, double* set)
    {
        if (!Finite(dayStart) || !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::SunRiseSetInWindow(dayStart, lonRad, latRad, *rise, *set);
        return Ok();
    }

    int mdcMoonNextRise(double from, double lonRad, double latRad, double* rise)
    {
        if (!Finite(from) || !ValidLocation(lonRad, latRad) || !rise) return Bad();
        *rise = mdc::core::MoonNextRise(from, lonRad, latRad);
        return Ok();
    }

    int mdcNextPhaseAfter(double from, double* when, int* kind)
    {
        if (!Finite(from) || !when || !kind) return Bad();
        mdc::core::NextPhaseAfter(from, *when, *kind);
        return Ok();
    }

    int mdcPhasesInRange(double t0, double t1, MdcPhaseEvent* out, int capacity, int* count)
    {
        if (!Finite(t0) || !Finite(t1) || !out || !count || capacity < 0) return Bad();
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
        if (!Finite(t) || !when) return Bad();
        *when = mdc::core::MostRecentNewMoon(t);
        return Ok();
    }

    int mdcNextZodiacIngress(double from, double* when, double* boundaryRad)
    {
        if (!Finite(from) || !when || !boundaryRad) return Bad();
        *when = mdc::core::NextZodiacIngress(from, *boundaryRad);
        return Ok();
    }

    int mdcLunarDayNumber(double t, double lonRad, double latRad, int* day)
    {
        if (!Finite(t) || !ValidLocation(lonRad, latRad) || !day) return Bad();
        *day = mdc::core::LunarDayNumber(t, lonRad, latRad);
        return Ok();
    }

    int mdcNextLunarDayStart(double from, double lonRad, double latRad, double* when)
    {
        if (!Finite(from) || !ValidLocation(lonRad, latRad) || !when) return Bad();
        *when = mdc::core::NextLunarDayStart(from, lonRad, latRad);
        return Ok();
    }

    int mdcGmst(double t, double* seconds)
    {
        if (!Finite(t) || !seconds) return Bad();
        *seconds = mdc::core::GmstAt(t);
        return Ok();
    }

    int mdcLmst(double t, double lonRad, double* seconds)
    {
        // Longitude is validated on the same range as every other location-taking entry point;
        // latitude is not a parameter because sidereal time does not depend on it.
        if (!Finite(t) || !Finite(lonRad) || lonRad < -kPi || lonRad > 2 * kPi || !seconds)
            return Bad();
        *seconds = mdc::core::LmstAt(t, lonRad);
        return Ok();
    }

} // extern "C"
