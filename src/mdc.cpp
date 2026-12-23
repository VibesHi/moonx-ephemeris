// Validate arguments and convert units for the public C API.
#include "mdc.h"
#include <cmath>
#include "api_common.h"
#include "core.h"
#include "math/utils.h"
#include "status.h"

namespace
{

using mdc::mcStatus;
// Shared argument validators and status helpers from api_common.h.
using mdc::api::Bad;
using mdc::api::kPi;
using mdc::api::Ok;
using mdc::api::ValidLocation;
using mdc::api::ValidTime;

constexpr double kMoonMeanDistanceKm = 384400.0;     // the engine's native Moon distance unit
constexpr double kAstronomicalUnitKm = 149597870.7;  // IAU 2012 exact definition

// Both directions of the apsis search. The distance is the one mdcMoonEcliptic returns.
int MoonApsis(double t, int direction, double* when, int* kind, double* distKm)
{
    if (!ValidTime(t) || !when || !kind || !distKm) return Bad();
    mdc::core::MoonApsis(t, direction, *when, *kind);
    if (ValidTime(*when))
    {
        double lon, lat, ratio;
        mdc::core::MoonEclipticAt(*when, lon, lat, ratio);
        *distKm = ratio * kMoonMeanDistanceKm;
        return Ok();
    }
    *when = *distKm = std::nan("");
    *kind = -1;
    return Ok();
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

    int mdcSunEquatorial(double t, double* raRad, double* decRad, double* distKm)
    {
        if (!ValidTime(t) || !raRad || !decRad || !distKm) return Bad();
        double au;
        mdc::core::SunEquatorialAt(t, *raRad, *decRad, au);
        *distKm = au * kAstronomicalUnitKm;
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

    int mdcMoonPhaseAngle(double t, double* angleRad)
    {
        if (!ValidTime(t) || !angleRad) return Bad();
        *angleRad = mdc::core::MoonPhaseAngleAt(t);
        return Ok();
    }

    int mdcPhaseOctant(double t, int* octant)
    {
        if (!ValidTime(t) || !octant) return Bad();
        *octant = mdc::core::PhaseOctantAt(t);
        return Ok();
    }

    int mdcPhaseUsno(double t, int* phase, int* percent)
    {
        if (!ValidTime(t) || !phase || !percent) return Bad();
        mdc::core::PhaseUsnoAt(t, *phase, *percent);
        return Ok();
    }

    int mdcDayPhase(double from, double to, int system, int* phase)
    {
        if (!ValidTime(from) || !ValidTime(to) || to <= from || to - from > 172800 ||
            (system != MDC_DAY_PHASE_ASTRONOMICAL && system != MDC_DAY_PHASE_ASTROLOGICAL) || !phase) return Bad();
        const int name = mdc::core::DayPhase(from, to, system == MDC_DAY_PHASE_ASTROLOGICAL);
        if (name < 0) return Bad();
        *phase = name;
        return Ok();
    }

    int mdcTithi(double t, int* tithi, double* start, double* end)
    {
        if (!ValidTime(t) || !tithi || !start || !end) return Bad();
        mdc::core::TithiAt(t, *tithi, *start, *end);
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

    int mdcMoonParallacticAngle(double t, double lonRad, double latRad, double* angleRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !angleRad) return Bad();
        *angleRad = mdc::core::MoonParallacticAngleAt(t, lonRad, latRad);
        return Ok();
    }

    int mdcSunMoonSubpoints(double t, double* sunLonRad, double* sunLatRad, double* moonLonRad,
                            double* moonLatRad)
    {
        if (!ValidTime(t) || !sunLonRad || !sunLatRad || !moonLonRad || !moonLatRad) return Bad();
        mdc::core::SunMoonSubpoints(t, *sunLonRad, *sunLatRad, *moonLonRad, *moonLatRad);
        return Ok();
    }

    int mdcMoonBrightLimbAngle(double t, double lonRad, double latRad, double* angleRad)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !angleRad) return Bad();
        *angleRad = mdc::core::MoonBrightLimbAngleAt(t, lonRad, latRad);
        return Ok();
    }

    int mdcMoonRiseSetWindow(double from, double to, double lonRad, double latRad, double* rise, double* set)
    {
        if (!ValidTime(from) || !ValidTime(to) || to <= from || to - from > 172800 ||
            !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::RiseSetInWindow(from, to, lonRad, latRad, true, *rise, *set);
        return Ok();
    }

    int mdcSunRiseSetWindow(double from, double to, double lonRad, double latRad, double* rise, double* set)
    {
        if (!ValidTime(from) || !ValidTime(to) || to <= from || to - from > 172800 ||
            !ValidLocation(lonRad, latRad) || !rise || !set) return Bad();
        mdc::core::RiseSetInWindow(from, to, lonRad, latRad, false, *rise, *set);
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

    int mdcSunAltitudeCrossings(double dayStart, double lonRad, double latRad, double altRad,
                                double* rising, double* setting)
    {
        if (!ValidTime(dayStart) || !ValidLocation(lonRad, latRad) ||
            !(altRad >= -kPi / 2 && altRad <= kPi / 2) || !rising || !setting) return Bad();
        mdc::core::SunAltitudeCrossings(dayStart, lonRad, latRad, altRad, *rising, *setting);
        return Ok();
    }

    int mdcMoonTransit(double dayStart, double lonRad, double latRad, double* upper, double* lower)
    {
        if (!ValidTime(dayStart) || !ValidLocation(lonRad, latRad) || !upper || !lower) return Bad();
        mdc::core::MoonTransit(dayStart, lonRad, *upper, *lower);
        return Ok();
    }

    int mdcNextMoonTransit(double from, double lonRad, double latRad, int kind, double* when)
    {
        if (!ValidTime(from) || !ValidLocation(lonRad, latRad) || kind < 0 || kind > 1 || !when) return Bad();
        const double end = mdc::kMaxSupportedTimeSeconds;
        // Even at 14 degrees per hour, 27 hours covers more than one revolution.
        const double limit = from + 27 * 3600;
        *when = from == end ? std::nan("")
                            : mdc::core::MoonTransitBetween(std::nextafter(from, end), std::fmin(limit, end),
                                                            lonRad, kind);
        return std::isfinite(*when) || limit > end ? Ok() : Bad();
    }

    int mdcMoonTransitsWindow(double from, double to, double lonRad, double latRad, MdcMoonTransitEvent* out,
                              int capacity, int* count)
    {
        if (!ValidTime(from) || !ValidTime(to) || to <= from || to - from > 172800 ||
            !ValidLocation(lonRad, latRad) || !out || capacity < 0 || !count)
            return Bad();
        const double last = std::nextafter(to, from);
        int n = 0;
        while (from <= last)
        {
            int kind = -1;
            const double t = mdc::core::MoonTransitBetween(from, last, lonRad, kind);
            if (std::isnan(t)) break;
            if (n < capacity) out[n] = {t, kind};
            ++n;
            from = std::nextafter(t, to);
        }
        *count = n;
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
        // Fill MdcPhaseEvent records one at a time in chronological order.
        int n = 0;
        double from = t0;
        while (n < capacity)
        {
            double when;
            int kind;
            mdc::core::NextPhaseAfter(from, when, kind);
            // If the search runs out of candidates, count only the events already written.
            if (!std::isfinite(when) || when >= t1) break;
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

    int mdcNextMoonElongation(double from, double targetRad, double* when)
    {
        if (!ValidTime(from) || !when || !(targetRad >= -kPi && targetRad <= 2 * kPi)) return Bad();
        *when = mdc::core::NextMoonElongation(from, targetRad);
        return Ok();
    }

    int mdcMostRecentMoonElongation(double before, double targetRad, double* when)
    {
        if (!ValidTime(before) || !when || !(targetRad >= -kPi && targetRad <= 2 * kPi)) return Bad();
        *when = mdc::core::PreviousMoonElongation(before, targetRad);
        return Ok();
    }

    int mdcNextMoonApsis(double from, double* when, int* kind, double* distKm)
    {
        return MoonApsis(from, 1, when, kind, distKm);
    }

    int mdcMostRecentMoonApsis(double before, double* when, int* kind, double* distKm)
    {
        return MoonApsis(before, -1, when, kind, distKm);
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

    int mdcMostRecentMoonLongitude(double before, double targetLonRad, double* when)
    {
        if (!ValidTime(before) || !when || !std::isfinite(targetLonRad) ||
            targetLonRad < -kPi || targetLonRad > 2 * kPi) return Bad();
        *when = mdc::core::PreviousMoonLongitude(before, targetLonRad);
        return Ok();
    }

    int mdcLunarDayBounds(double t, double lonRad, double latRad, int* number, double* start, double* end)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !number || !start || !end) return Bad();
        mdc::core::LunarDayBounds(t, lonRad, latRad, *number, *start, *end);
        return Ok();
    }

    int mdcLunarDayInterval(double t, double lonRad, double latRad, int* number, double* start, double* end)
    {
        if (!ValidTime(t) || !ValidLocation(lonRad, latRad) || !number || !start || !end) return Bad();
        return mdc::core::LunarDayInterval(t, lonRad, latRad, *number, *start, *end) ? Ok() : Bad();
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
