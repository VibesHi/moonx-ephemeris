// Demonstration of the public surface (src/mdc.h). Asserts nothing — it prints, so that a build
// can be eyeballed end to end. The suite is what verifies behaviour (tests/README.md).
//
// Rewritten 2026-09-03 when v1 was removed. It used to print every v2 value beside its `mc*`
// counterpart to show the deliberate differences between the surfaces; there is one surface now.
//
// The API is STATELESS: no object, no lifecycle, callable from any thread. Units are uniform —
// RADIANS for every angle, KILOMETRES for every distance, engine-seconds for time.
#include "src/mdc.h"

#include <cmath>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>

namespace
{
// Consumer epoch: 2000-01-01T11:58:56Z. See docs/time-and-coordinates.md.
const double kEpochSeconds = 946727936.0;
const double kPi = 3.14159265358979323846;

std::string PrintTime(double when, double tz)
{
    if (std::isnan(when)) return "nan\n";
    const double localSeconds = when + kEpochSeconds + tz * 3600.0;
    const time_t t = (time_t)localSeconds;
    struct tm* gm = gmtime(&t);
    return asctime(gm);
}

// The rise/set window is the LOCAL CIVIL DAY containing an instant, and the API takes it
// explicitly rather than deriving it from a stored timezone. The engine epoch sits
// 43136 s = 12 h − 64 s after the preceding UTC midnight, so the floor has to happen in civil
// seconds, not on the raw engine value.
double CivilDayStart(double t, double tz)
{
    const double kEpochFromUtcMidnight = 43136.0;
    const double tzSec = tz * 3600.0;
    return std::floor((t + kEpochFromUtcMidnight + tzSec) / 86400.0) * 86400.0
           - kEpochFromUtcMidnight - tzSec;
}
} // namespace

int main()
{
    const double time = 876507936 - kEpochSeconds;
    const double tz = 3.0;
    const double lonRad = 27.5589717 * kPi / 180.0;
    const double latRad = 53.9006 * kPi / 180.0;
    const double riseFrom = 1690664400.0 - kEpochSeconds - 4 * 3600.0 - 40 * 60.0 + 110;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "MoonDataCalculator — src/mdc.h" << std::endl;

    int major = 0, minor = 0, patch = 0;
    std::cout << "mdcVersion: " << mdcVersion(&major, &minor, &patch) << "  -> " << major << "."
              << minor << "." << patch << std::endl;
    std::cout << "instant: " << PrintTime(time, tz) << std::endl;

    // ---- positions (geocentric, equinox of date) ----
    double mLon = 0, mLat = 0, mDistKm = 0;
    std::cout << "mdcMoonEcliptic: " << mdcMoonEcliptic(time, &mLon, &mLat, &mDistKm) << std::endl;
    std::cout << "  " << mLon << " rad  " << mLat << " rad  " << mDistKm << " km" << std::endl;

    double ra = 0, dec = 0, eqDistKm = 0;
    std::cout << "mdcMoonEquatorial: " << mdcMoonEquatorial(time, &ra, &dec, &eqDistKm) << std::endl;
    std::cout << "  " << ra << " rad  " << dec << " rad  " << eqDistKm << " km" << std::endl;

    double sLon = 0, sDistKm = 0;
    std::cout << "mdcSunEcliptic: " << mdcSunEcliptic(time, &sLon, &sDistKm) << std::endl;
    std::cout << "  " << sLon << " rad  " << sDistKm << " km" << std::endl;

    double mSemi = 0, sSemi = 0;
    std::cout << "mdcMoonSemidiameter: " << mdcMoonSemidiameter(time, &mSemi) << "  -> " << mSemi
              << " rad (" << mSemi * 180 / kPi * 60 << " arcmin)" << std::endl;
    std::cout << "mdcSunSemidiameter:  " << mdcSunSemidiameter(time, &sSemi) << "  -> " << sSemi
              << " rad (" << sSemi * 180 / kPi * 60 << " arcmin)" << std::endl;

    double gmst = 0;
    std::cout << "mdcGmst: " << mdcGmst(time, &gmst) << "  -> " << gmst << " s" << std::endl
              << std::endl;

    // ---- phase scalars ----
    // ageDays is elapsed time since the ACTUAL preceding new moon (USNO's definition), and
    // illuminatedFraction is (1 + cos i)/2 on the true phase angle i. The age is a separate call
    // because it runs a bounded new-moon search — several times dearer than the
    // instantaneous scalars beside it.
    double phase = 0, age = 0, illum = 0, earthshine = 0;
    int octant = -1;
    std::cout << "mdcPhaseInfo: " << mdcPhaseInfo(time, &phase, &illum) << std::endl;
    std::cout << "mdcPhaseOctant: " << mdcPhaseOctant(time, &octant) << "  -> " << octant
              << " (0 new … 4 full … 7 waning crescent)" << std::endl;
    std::cout << "mdcMoonAge:   " << mdcMoonAge(time, &age) << std::endl;
    std::cout << "mdcEarthshine: " << mdcEarthshine(time, &earthshine) << std::endl;
    std::cout << "  phaseFraction " << phase << "  ageDays " << age << "  illuminated " << illum
              << std::endl;
    std::cout << "  earthshine " << earthshine << " (its exact complement: sum = "
              << earthshine + illum << ")" << std::endl
              << std::endl;

    // ---- topocentric ----
    double alt = 0, az = 0, limb = 0;
    std::cout << "mdcMoonHorizontal: " << mdcMoonHorizontal(time, lonRad, latRad, &alt, &az)
              << "  -> alt " << alt << " rad  az " << az << " rad" << std::endl;
    std::cout << "mdcMoonBrightLimbAngle: " << mdcMoonBrightLimbAngle(time, lonRad, latRad, &limb)
              << "  -> " << limb << " rad" << std::endl
              << std::endl;

    // ---- events ----
    const double dayStart = CivilDayStart(time, tz);
    std::cout << "rise/set window starts " << PrintTime(dayStart, tz);

    double mRise = 0, mSet = 0, sRise = 0, sSet = 0, nextRise = 0;
    std::cout << "mdcMoonRiseSet: " << mdcMoonRiseSet(dayStart, lonRad, latRad, &mRise, &mSet)
              << std::endl;
    std::cout << "  rise " << PrintTime(mRise, tz) << "  set  " << PrintTime(mSet, tz);
    std::cout << "mdcSunRiseSet: " << mdcSunRiseSet(dayStart, lonRad, latRad, &sRise, &sSet)
              << std::endl;
    std::cout << "  rise " << PrintTime(sRise, tz) << "  set  " << PrintTime(sSet, tz);
    std::cout << "mdcMoonNextRise: " << mdcMoonNextRise(riseFrom, lonRad, latRad, &nextRise)
              << std::endl;
    std::cout << "  from " << PrintTime(riseFrom, tz) << "  rise " << PrintTime(nextRise, tz)
              << std::endl;

    double newMoon = 0, when = 0, ingress = 0, boundary = 0;
    int kind = -1, day = 0;
    std::cout << "mdcMostRecentNewMoon: " << mdcMostRecentNewMoon(time, &newMoon) << std::endl;
    std::cout << "  " << PrintTime(newMoon, tz);
    std::cout << "mdcNextPhaseAfter: " << mdcNextPhaseAfter(time, &when, &kind)
              << "  -> kind " << kind << " (0 new, 1 first quarter, 2 full, 3 last quarter)"
              << std::endl;
    std::cout << "  " << PrintTime(when, tz);
    std::cout << "mdcNextZodiacIngress: " << mdcNextZodiacIngress(time, &ingress, &boundary)
              << "  -> boundary " << boundary << " rad" << std::endl;
    std::cout << "  " << PrintTime(ingress, tz);
    double octWhen = 0, crossWhen = 0;
    int octKind = -1;
    std::cout << "mdcNextOctantAfter: " << mdcNextOctantAfter(time, &octWhen, &octKind)
              << "  -> octant " << octKind << std::endl;
    std::cout << "  " << PrintTime(octWhen, tz);
    std::cout << "mdcNextMoonLongitude(boundary): "
              << mdcNextMoonLongitude(time, boundary, &crossWhen)
              << "  (the generic crossing; the ingress above is its 30-degree special case)"
              << std::endl;
    std::cout << "  " << PrintTime(crossWhen, tz);
    std::cout << "mdcLunarDayNumber: " << mdcLunarDayNumber(time, lonRad, latRad, &day) << "  -> "
              << day << std::endl
              << std::endl;

    // ---- the error contract ----
    // Non-finite and out-of-domain input is REJECTED (status 5, ArgumentRange) rather than
    // quietly producing a number. The supported domain is −40…+10 Julian centuries from the
    // epoch. NOTE that accuracy is NOT uniform across it — see docs/conventions.md §4.
    double ignored = 0;
    std::cout << "mdcGmst(NaN) -> " << mdcGmst(std::nan(""), &ignored) << std::endl;
    std::cout << "mdcGmst(past the domain top) -> " << mdcGmst(3.2e10, &ignored) << std::endl;
    std::cout << "mdcGmst(null out) -> " << mdcGmst(time, nullptr) << std::endl;
    return 0;
}
