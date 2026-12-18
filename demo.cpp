// This demo calls the public API (src/mdc.h) and prints the results for inspection.
// The test suite verifies behaviour (tests/README.md).
//
// The API is stateless. Calls can run concurrently with separate output storage.
// Angles are in radians, distances in kilometres and instants in engine seconds.
// mdcMoonAge returns elapsed days and mdcGmst returns sidereal seconds.
#include "src/mdc.h"

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>

namespace
{
// Consumer epoch: 2000-01-01T11:58:56Z. See docs/time-and-coordinates.md.
const double kEpochSeconds = 946727936.0;
const double kPi = 3.14159265358979323846;

void PrintStatusOrExit(const char* label, int status)
{
    if (status != 0)
    {
        std::cerr << label << "unexpected status " << status << std::endl;
        std::exit(EXIT_FAILURE);
    }
    std::cout << label << status;
}

std::string PrintTime(double when, double tz)
{
    if (std::isnan(when)) return "nan\n";
    const double localSeconds = when + kEpochSeconds + tz * 3600.0;
    const time_t t = (time_t)localSeconds;
    struct tm* gm = gmtime(&t);
    return asctime(gm);
}

// The caller chooses the start of the 86,400-second rise/set window. The API clips it to
// the supported time range. This example uses local midnight at a fixed UTC offset.
// When clocks change, the interval between local midnights can be shorter or longer.
// The engine epoch is 43,136 seconds after UTC midnight. Add that offset and the time zone
// offset before rounding down to the start of the local day.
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
    // Unix seconds: `time` is 1997-10-10 18:25:36 UTC and `riseFrom` 2023-07-29 16:21:50 UTC.
    const double time = 876507936 - kEpochSeconds;
    // Greenwich, 51.48° N, 0° E; times are printed in UTC.
    const double tz = 0.0;
    const double lonRad = 0.0 * kPi / 180.0;
    const double latRad = 51.48 * kPi / 180.0;
    const double riseFrom = 1690664400.0 - kEpochSeconds - 4 * 3600.0 - 40 * 60.0 + 110;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "MoonDataCalculator — src/mdc.h" << std::endl;

    int major = 0, minor = 0, patch = 0;
    PrintStatusOrExit("mdcVersion: ", mdcVersion(&major, &minor, &patch));
    std::cout << "  -> " << major << "." << minor << "." << patch << std::endl;
    std::cout << "instant: " << PrintTime(time, tz) << std::endl;

    // ---- positions (geocentric, equinox of date) ----
    double mLon = 0, mLat = 0, mDistKm = 0;
    PrintStatusOrExit("mdcMoonEcliptic: ", mdcMoonEcliptic(time, &mLon, &mLat, &mDistKm));
    std::cout << "\n  " << mLon << " rad  " << mLat << " rad  " << mDistKm << " km" << std::endl;

    double ra = 0, dec = 0, eqDistKm = 0;
    PrintStatusOrExit("mdcMoonEquatorial: ", mdcMoonEquatorial(time, &ra, &dec, &eqDistKm));
    std::cout << "\n  " << ra << " rad  " << dec << " rad  " << eqDistKm << " km" << std::endl;

    double sLon = 0, sDistKm = 0;
    PrintStatusOrExit("mdcSunEcliptic: ", mdcSunEcliptic(time, &sLon, &sDistKm));
    std::cout << "\n  " << sLon << " rad  " << sDistKm << " km" << std::endl;

    double mSemi = 0, sSemi = 0;
    PrintStatusOrExit("mdcMoonSemidiameter: ", mdcMoonSemidiameter(time, &mSemi));
    std::cout << "  -> " << mSemi << " rad (" << mSemi * 180 / kPi * 60 << " arcmin)" << std::endl;
    PrintStatusOrExit("mdcSunSemidiameter:  ", mdcSunSemidiameter(time, &sSemi));
    std::cout << "  -> " << sSemi << " rad (" << sSemi * 180 / kPi * 60 << " arcmin)" << std::endl;

    double gmst = 0;
    PrintStatusOrExit("mdcGmst: ", mdcGmst(time, &gmst));
    std::cout << "  -> " << gmst << " s" << std::endl << std::endl;

    // ---- phase scalars ----
    // ageDays is elapsed time since the actual preceding new moon (USNO's definition), and
    // illuminatedFraction is (1 + cos i)/2 on the true phase angle i. The age is a separate call
    // because it runs a bounded new-moon search — several times dearer than the
    // instantaneous scalars beside it.
    double phase = 0, age = 0, illum = 0, earthshine = 0;
    int octant = -1;
    PrintStatusOrExit("mdcPhaseInfo: ", mdcPhaseInfo(time, &phase, &illum));
    std::cout << std::endl;
    PrintStatusOrExit("mdcPhaseOctant: ", mdcPhaseOctant(time, &octant));
    std::cout << "  -> " << octant << " (0 new … 4 full … 7 waning crescent)" << std::endl;
    PrintStatusOrExit("mdcMoonAge:   ", mdcMoonAge(time, &age));
    std::cout << std::endl;
    PrintStatusOrExit("mdcEarthshine: ", mdcEarthshine(time, &earthshine));
    std::cout << "\n  phaseFraction " << phase << "  ageDays " << age << "  illuminated " << illum
              << std::endl;
    std::cout << "  earthshine " << earthshine << " (its exact complement: sum = "
              << earthshine + illum << ")" << std::endl
              << std::endl;

    // ---- topocentric ----
    double alt = 0, az = 0, limb = 0;
    PrintStatusOrExit("mdcMoonHorizontal: ", mdcMoonHorizontal(time, lonRad, latRad, &alt, &az));
    std::cout << "  -> alt " << alt << " rad  az " << az << " rad" << std::endl;
    PrintStatusOrExit("mdcMoonBrightLimbAngle: ",
                      mdcMoonBrightLimbAngle(time, lonRad, latRad, &limb));
    std::cout << "  -> " << limb << " rad" << std::endl << std::endl;

    // ---- events ----
    const double dayStart = CivilDayStart(time, tz);
    std::cout << "rise/set window starts " << PrintTime(dayStart, tz);

    double mRise = 0, mSet = 0, sRise = 0, sSet = 0, nextRise = 0;
    PrintStatusOrExit("mdcMoonRiseSet: ", mdcMoonRiseSet(dayStart, lonRad, latRad, &mRise, &mSet));
    std::cout << "\n  rise " << PrintTime(mRise, tz) << "  set  " << PrintTime(mSet, tz);
    PrintStatusOrExit("mdcSunRiseSet: ", mdcSunRiseSet(dayStart, lonRad, latRad, &sRise, &sSet));
    std::cout << "\n  rise " << PrintTime(sRise, tz) << "  set  " << PrintTime(sSet, tz);
    PrintStatusOrExit("mdcMoonNextRise: ", mdcMoonNextRise(riseFrom, lonRad, latRad, &nextRise));
    std::cout << "\n  from " << PrintTime(riseFrom, tz) << "  rise " << PrintTime(nextRise, tz)
              << std::endl;

    double newMoon = 0, when = 0, ingress = 0, boundary = 0;
    int kind = -1, day = 0;
    PrintStatusOrExit("mdcMostRecentNewMoon: ", mdcMostRecentNewMoon(time, &newMoon));
    std::cout << "\n  " << PrintTime(newMoon, tz);
    PrintStatusOrExit("mdcNextPhaseAfter: ", mdcNextPhaseAfter(time, &when, &kind));
    std::cout << "  -> kind " << kind << " (0 new, 1 first quarter, 2 full, 3 last quarter)"
              << std::endl;
    std::cout << "  " << PrintTime(when, tz);
    PrintStatusOrExit("mdcNextZodiacIngress: ", mdcNextZodiacIngress(time, &ingress, &boundary));
    std::cout << "  -> boundary " << boundary << " rad" << std::endl;
    std::cout << "  " << PrintTime(ingress, tz);
    double octWhen = 0, crossWhen = 0;
    int octKind = -1;
    PrintStatusOrExit("mdcNextOctantAfter: ", mdcNextOctantAfter(time, &octWhen, &octKind));
    std::cout << "  -> octant " << octKind << std::endl;
    std::cout << "  " << PrintTime(octWhen, tz);
    PrintStatusOrExit("mdcNextMoonLongitude(boundary): ",
                      mdcNextMoonLongitude(time, boundary, &crossWhen));
    std::cout << "  (the generic crossing; the ingress above is its 30-degree special case)"
              << std::endl;
    std::cout << "  " << PrintTime(crossWhen, tz);
    PrintStatusOrExit("mdcLunarDayNumber: ", mdcLunarDayNumber(time, lonRad, latRad, &day));
    std::cout << "  -> " << day << std::endl << std::endl;

    // ---- the error contract ----
    // mdcGmst returns status 5 (ArgumentRange) for a non-finite or out-of-range time or a
    // null output pointer. Input times span −40 to +10 Julian centuries from the epoch.
    // Accuracy varies across this range. See “Limits” in docs/accuracy.md.
    double ignored = 0;
    std::cout << "mdcGmst(NaN) -> " << mdcGmst(std::nan(""), &ignored) << std::endl;
    std::cout << "mdcGmst(past the domain top) -> " << mdcGmst(3.2e10, &ignored) << std::endl;
    std::cout << "mdcGmst(null out) -> " << mdcGmst(time, nullptr) << std::endl;
    return 0;
}
