#include "src/mcapi.h"
#include "src/mdc.h"
#include <iostream>
#include <functional>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>

void CallFunction(void* obj, const char* function, int (*f)(void*, int&))
{
    int v1;
    int status = f(obj, v1);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << v1 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int (*f)(void*, double&))
{
    double v1;
    int status = f(obj, v1);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int (*f)(void*, double&, double&))
{
    double v1, v2;
    int status = f(obj, v1, v2);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
        std::cout << std::fixed << v2 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int (*f)(void*, double&, double&, double&))
{
    double v1, v2, v3;
    int status = f(obj, v1, v2, v3);
    std::cout << function << ": " << int(status) << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
        std::cout << std::fixed << v2 << std::endl;
        std::cout << std::fixed << v3 << std::endl;
    }

    std::cout << std::endl;
}

#define CHECK_FUNCTION(obj, F) CallFunction((obj), #F, F)

std::string PrintTime(double when, double tz);
void DemoV2(void* obj, double time, double tz, double lonDeg, double latDeg, double riseFrom);

const double J2000Seconds = 946727936.0;

int main()
{
    int size = mcGetApiBufferSize();
    void* obj = new char[size];
    (void)mcInit(obj);
    const double time = 876507936 - J2000Seconds;
    const double tz = 3.0;
    const double lonDeg = 27.5589717;
    const double latDeg = 53.9006;
    const double riseFrom = 1690664400.0 - 946727936.0 - 4 * 60 * 60 - 40 * 60 + 110;
    std::cout << PrintTime(time, tz) << std::endl;

    (void)mcSetTime(obj, time, tz);
    (void)mcSetLocation(obj, lonDeg, latDeg);

    std::cout << "=== v1 (src/mcapi.h) — DEPRECATED, removed in 3.0.0 ===" << std::endl << std::endl;

    CHECK_FUNCTION(obj, mcGetGlobalStellarTime);

    CHECK_FUNCTION(obj, mcGetRiseCount);
    CHECK_FUNCTION(obj, mcMoonGetRiseSet);

    double nextRise;
    (void)mcMoonGetNextRise(obj, riseFrom, nextRise);
    std::cout << PrintTime(riseFrom, tz) << PrintTime(nextRise, tz) << std::endl << std::endl;

    double nr, ns;
    (void)mcMoonGetRiseSet(obj, nr, ns);
    std::cout << PrintTime(nr, tz) << PrintTime(ns, tz) << std::endl;

    CHECK_FUNCTION(obj, mcGetNewMoon);

    DemoV2(obj, time, tz, lonDeg, latDeg, riseFrom);
    return 0;
}

// ---------------------------------------------------------------------------------------------
// v2 (src/mdc.h) — the primary surface since 2.0.0, on the same instants as the v1 block above.
//
// Stateless: no object, no lifecycle, callable from any thread. Units are uniform — RADIANS for
// every angle, KILOMETRES for every distance, engine-seconds for time. Each value is printed
// next to its v1 counterpart so the DELIBERATE differences show up; this demo asserts nothing.
// ---------------------------------------------------------------------------------------------
void DemoV2(void* obj, double time, double tz, double lonDeg, double latDeg, double riseFrom)
{
    const double pi = 3.14159265358979323846;
    const double lonRad = lonDeg * pi / 180.0;
    const double latRad = latDeg * pi / 180.0;

    std::cout << std::endl
              << "=== v2 (src/mdc.h) — the primary surface ===" << std::endl
              << std::endl;
    std::cout << std::fixed << std::setprecision(6);

    int major = 0, minor = 0, patch = 0;
    std::cout << "mdcVersion: " << mdcVersion(&major, &minor, &patch) << std::endl;
    std::cout << major << "." << minor << "." << patch << std::endl << std::endl;

    // Positions come from the one shared funnel, so the ANGLES match v1 bit for bit
    // (tests/v2_tests.cpp: v2_positions_bit_equal_v1). Only the distance unit differs:
    // v2 reports kilometres, v1 the historical mean-distance ratio.
    double mLon = 0, mLat = 0, mDistKm = 0;
    std::cout << "mdcMoonEcliptic: " << mdcMoonEcliptic(time, &mLon, &mLat, &mDistKm) << std::endl;
    std::cout << mLon << " rad  " << mLat << " rad  " << mDistKm << " km" << std::endl;
    double v1Lon = 0, v1Lat = 0, v1Dist = 0;
    (void)mcGetEclipticPosition(obj, v1Lon, v1Lat, v1Dist);
    std::cout << "  v1 mcGetEclipticPosition: " << v1Lon << " rad  " << v1Lat << " rad  " << v1Dist
              << " (mean-distance ratio)" << std::endl
              << std::endl;

    double ra = 0, dec = 0, eqDistKm = 0;
    std::cout << "mdcMoonEquatorial: " << mdcMoonEquatorial(time, &ra, &dec, &eqDistKm) << std::endl;
    std::cout << ra << " rad  " << dec << " rad  " << eqDistKm << " km" << std::endl << std::endl;

    double sLon = 0, sDistKm = 0;
    std::cout << "mdcSunEcliptic: " << mdcSunEcliptic(time, &sLon, &sDistKm) << std::endl;
    std::cout << sLon << " rad  " << sDistKm << " km" << std::endl << std::endl;

    double gmst = 0;
    std::cout << "mdcGmst: " << mdcGmst(time, &gmst) << std::endl;
    std::cout << gmst << " s" << std::endl << std::endl;

    // THE headline difference. v1's contract DEFINES age = phase x 29.53 mean days and
    // luminance = sin^2(elongation/2); it is deprecated, so those formulas stay frozen.
    // v2 computes the quantities themselves: ageDays is the elapsed time since the ACTUAL new
    // moon, and illuminatedFraction is (1 + cos i)/2 from the true phase angle i. The two ages
    // can differ by hours, because the Moon's angular rate varies across a lunation.
    // Cost note: the age is a separate call because it runs a bounded new-moon search,
    // about an order of magnitude dearer than the two instantaneous scalars.
    double phase = 0, age = 0, illum = 0;
    std::cout << "mdcPhaseInfo: " << mdcPhaseInfo(time, &phase, &illum) << std::endl;
    std::cout << "mdcMoonAge:   " << mdcMoonAge(time, &age) << std::endl;
    std::cout << "phaseFraction " << phase << "  ageDays " << age << "  illuminatedFraction "
              << illum << std::endl;
    double v1Phase = 0, v1Age = 0, v1Lum = 0;
    (void)mcGetPhaseInformation(obj, v1Phase, v1Age, v1Lum);
    std::cout << "  v1 mcGetPhaseInformation: phase " << v1Phase << "  age " << v1Age
              << "  luminance " << v1Lum << std::endl;
    std::cout << "  age difference: " << (age - v1Age) * 24.0 << " h" << std::endl << std::endl;

    // mdcEarthshine is the Earth's illuminated fraction seen from the Moon, (1 - cos i)/2 — the
    // exact complement of illuminatedFraction. v1's "planetshine" is a display curve of the
    // MOON's lit fraction, |sin(e/2)|^2.5: a different quantity under a misleading name.
    double earthshine = 0;
    std::cout << "mdcEarthshine: " << mdcEarthshine(time, &earthshine) << std::endl;
    std::cout << earthshine << "  (earthshine + illuminated = " << earthshine + illum << ")"
              << std::endl;
    double v1Planetshine = 0;
    (void)mcGetRelativePlanetshine(obj, v1Planetshine);
    std::cout << "  v1 mcGetRelativePlanetshine: " << v1Planetshine << std::endl << std::endl;

    double alt = 0, az = 0;
    std::cout << "mdcMoonHorizontal: " << mdcMoonHorizontal(time, lonRad, latRad, &alt, &az)
              << std::endl;
    std::cout << "alt " << alt << " rad  az " << az << " rad" << std::endl;
    double limb = 0;
    std::cout << "mdcMoonBrightLimbAngle: "
              << mdcMoonBrightLimbAngle(time, lonRad, latRad, &limb) << std::endl;
    std::cout << limb << " rad" << std::endl;
    double v1Alt = 0, v1Az = 0, v1PosAngle = 0;
    (void)mcGetMoonHorizontalPosition(obj, v1Alt, v1Az, v1PosAngle);
    std::cout << "  v1 mcGetMoonHorizontalPosition: alt " << v1Alt << " rad  az " << v1Az
              << " rad  posAngle " << v1PosAngle << " rad" << std::endl;
    std::cout << "  (v1's posAngle keeps its pinned formula, defect D9; mdcMoonBrightLimbAngle"
              << " is the corrected replacement)" << std::endl
              << std::endl;

    // v1 picks the rise/set window itself: the local CIVIL day containing the time set on the
    // object (defect D4, fixed 2026-09-02 — it used to be anchored at local noon). v2 takes the
    // window EXPLICITLY, so this reproduces v1's choice with the same arithmetic the object uses
    // (src/mcobject.cpp, GetLocalMidnight): the engine epoch sits 43136 s = 12 h - 64 s after the
    // preceding UTC midnight.
    const double epochFromUtcMidnight = 43136.0;
    const double tzSec = tz * 3600.0;
    const double dayStart =
        std::floor((time + epochFromUtcMidnight + tzSec) / 86400.0) * 86400.0 - epochFromUtcMidnight
        - tzSec;
    std::cout << "day window starts " << PrintTime(dayStart, tz);

    double mRise = 0, mSet = 0;
    std::cout << "mdcMoonRiseSet: " << mdcMoonRiseSet(dayStart, lonRad, latRad, &mRise, &mSet)
              << std::endl;
    std::cout << PrintTime(mRise, tz);
    std::cout << PrintTime(mSet, tz);
    double v1Rise = 0, v1Set = 0;
    (void)mcMoonGetRiseSet(obj, v1Rise, v1Set);
    std::cout << "  v1 mcMoonGetRiseSet: " << PrintTime(v1Rise, tz);
    std::cout << "                       " << PrintTime(v1Set, tz) << std::endl;

    double sRise = 0, sSet = 0;
    std::cout << "mdcSunRiseSet: " << mdcSunRiseSet(dayStart, lonRad, latRad, &sRise, &sSet)
              << std::endl;
    std::cout << PrintTime(sRise, tz);
    std::cout << PrintTime(sSet, tz) << std::endl;

    double nextRise = 0;
    std::cout << "mdcMoonNextRise: " << mdcMoonNextRise(riseFrom, lonRad, latRad, &nextRise)
              << std::endl;
    std::cout << "from " << PrintTime(riseFrom, tz);
    std::cout << "rise " << PrintTime(nextRise, tz);
    double v1NextRise = 0;
    (void)mcMoonGetNextRise(obj, riseFrom, v1NextRise);
    std::cout << "  v1 mcMoonGetNextRise: " << PrintTime(v1NextRise, tz) << std::endl;

    double newMoon = 0;
    std::cout << "mdcMostRecentNewMoon: " << mdcMostRecentNewMoon(time, &newMoon) << std::endl;
    std::cout << PrintTime(newMoon, tz);
    double v1NewMoon = 0;
    (void)mcGetNewMoon(obj, v1NewMoon);
    std::cout << "  v1 mcGetNewMoon: " << PrintTime(v1NewMoon, tz) << std::endl;

    double when = 0;
    int kind = -1;
    std::cout << "mdcNextPhaseAfter: " << mdcNextPhaseAfter(time, &when, &kind) << std::endl;
    std::cout << "kind " << kind << " (0 new, 1 first quarter, 2 full, 3 last quarter)"
              << std::endl;
    std::cout << PrintTime(when, tz) << std::endl;

    double ingress = 0, boundary = 0;
    std::cout << "mdcNextZodiacIngress: " << mdcNextZodiacIngress(time, &ingress, &boundary)
              << std::endl;
    std::cout << "boundary " << boundary << " rad" << std::endl;
    std::cout << PrintTime(ingress, tz);
    double v1Ingress = 0, v1Boundary = 0;
    (void)mcGetNextMoonZodiacLon(obj, time, v1Ingress, v1Boundary);
    std::cout << "  v1 mcGetNextMoonZodiacLon: boundary " << v1Boundary << " rad, "
              << PrintTime(v1Ingress, tz) << std::endl;

    int day = 0;
    std::cout << "mdcLunarDayNumber: " << mdcLunarDayNumber(time, lonRad, latRad, &day)
              << std::endl;
    std::cout << day << std::endl << std::endl;

    // The v2 error contract: non-finite and out-of-domain input is REJECTED (status 5,
    // ArgumentRange) instead of quietly producing a number. The supported time domain is
    // -40..+10 Julian centuries from the epoch, i.e. about years -1999..+3000.
    double ignored = 0;
    std::cout << "mdcGmst(NaN) rejected with: " << mdcGmst(std::nan(""), &ignored) << std::endl;
    std::cout << "mdcGmst(+10.14 centuries, past the limit) rejected with: "
              << mdcGmst(3.2e10, &ignored) << std::endl;
    std::cout << "mdcGmst(null out) rejected with: " << mdcGmst(time, nullptr) << std::endl;
}

std::string PrintTime(double when, double tz)
{
    if (std::isnan(when))
    {
        return "nan\n";
    }
    const double J2000Seconds = 946727936.0;
    double localTimeSeconds = when + J2000Seconds + tz * 3600;

    const time_t localTime = (time_t)localTimeSeconds;
    struct tm* gmTime = gmtime(&localTime);
    return asctime(gmTime);
}
