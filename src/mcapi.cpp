#include "mcapi.h"
#include "mcobject.h"
#include <new> // NOLINT(misc-include-cleaner) — required for placement new

#include "status.h"

using namespace mdc;

#define CHECK(obj)                                                                                           \
    if (!MCObject::Check(obj)) return int(mcStatus::InvalidObject);

int mcGetApiBufferSize() noexcept
{
    return sizeof(MCObject);
}

int mcInit(void* mcApi) noexcept
{
    // G49: the only entry point that used to dereference its argument unchecked — mcInit(nullptr)
    // crashed, against the contract that every failure is an mcStatus. (Alignment and buffer size
    // remain documented caller preconditions; they are not portably checkable.)
    if (mcApi == nullptr) return int(mcStatus::InvalidObject);
    (void)new (mcApi) MCObject();
    return int(mcStatus::Success);
}

int mcDestroy(void* mcApi) noexcept
{
    CHECK(mcApi);
    reinterpret_cast<MCObject*>(mcApi)->~MCObject();
    return int(mcStatus::Success);
}

int mcSetLocation(void* mcApi, double longitudeDeg, double latitudeDeg) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->SetLocation(longitudeDeg, latitudeDeg));
}

int mcSetTime(void* mcApi, double timeInSecondsSinceJ2000, double localTimeZone) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->SetTime(timeInSecondsSinceJ2000, localTimeZone));
}

int mcGetEclipticPosition(void* mcApi, double& lon, double& lat, double& distance) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetEclipticPosition(lon, lat, distance));
}

int mcGetEquatorialPosition(void* mcApi, double& ra, double& dec, double& distance) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetEquatorialPosition(ra, dec, distance));
}

int mcGetElongation(void* mcApi, double& elongation) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetElongation(elongation));
}

int mcGetElongationPrecise(void* mcApi, double& elongation) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetElongationPrecise(elongation));
}

int mcGetPhaseInformation(void* mcApi, double& phase, double& age, double& luminance) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetPhaseInformation(phase, age, luminance));
}

int mcGetPhaseInformationPrecise(void* mcApi, double& phase, double& age, double& luminance) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetPhaseInformationPrecise(phase, age, luminance));
}

int mcGetRelativePlanetshine(void* mcApi, double& planetshine) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetRelativePlanetshine(planetshine));
}

int mcGetMoonHorizontalPosition(void* mcApi, double& altitude, double& azimuth, double& posAngle) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetMoonHorizontalPosition(altitude, azimuth, posAngle));
}

int mcMoonGetRiseSet(void* mcApi, double& rise, double& set) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetMoonRiseSet(rise, set));
}

int mcMoonGetNextRise(void* mcApi, double dateFrom, double& rise) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetMoonNextRise(dateFrom, rise));
}

int mcGetNextMoonDayStart(void* mcApi, double dateFrom, double& time) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetNextMoonDayStart(dateFrom, time));
}

int mcGetNextMoonZodiacLon(void* mcApi, double dateFrom, double& occurTime, double& lon) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetNextMoonZodiacLon(dateFrom, occurTime, lon));
}

int mcGetSunHorizontalPosition(void* mcApi, double& altitude, double& azimuthFromNorth, double& distance) noexcept
{
    CHECK(mcApi);
    return int(
        reinterpret_cast<MCObject*>(mcApi)->GetSunHorizontalPosition(altitude, azimuthFromNorth, distance));
}

int mcGetSunRiseSet(void* mcApi, double& rise, double& set) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetSunRiseSet(rise, set));
}

int mcEnumeratePhases(void* mcApi, double dateStart, double dateEnd) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->EnumeratePhases(dateStart, dateEnd));
}

int mcNextPhase(void* mcApi, double& when, int& phaseKind) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->NextPhase(when, phaseKind));
}


int mcGetNewMoon(void* mcApi, double& when) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetNewMoon(when));
}

int mcGetRiseCount(void* mcApi, int& count) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetRiseCount(count));
}

int mcGetGlobalStellarTime(void* mcApi, double& globalStellarTime) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetGlobalStellarTime(globalStellarTime));
}

int mcGetLocalStellarTime(void* mcApi, double& localStallarTime) noexcept
{
    CHECK(mcApi);
    return int(reinterpret_cast<MCObject*>(mcApi)->GetLocalStellarTime(localStallarTime));
}
