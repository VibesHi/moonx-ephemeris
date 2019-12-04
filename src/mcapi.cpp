#include "mcapi.h"
#include "mcobject.h"
#include <new>

#define CHECK(obj) do{if (!MCObject::Check(obj)) return mcStatus::InvalidObject;}while(false)

int mcGetApiBufferSize()
{
    return sizeof(MCObject);
}

MCObject* mcInit(void* mcApi)
{
    return new(mcApi)MCObject();
}

mcStatus mcDestroy(MCObject* mcApi)
{
    CHECK(mcApi);
    mcApi->~MCObject();
    return mcStatus::Success;
}

mcStatus mcSetLocation(MCObject* mcApi, double longitudeDeg, double latitudeDeg)
{
    CHECK(mcApi);
    return mcApi->SetLocation(longitudeDeg, latitudeDeg);
}

mcStatus mcSetTime(MCObject* mcApi, double timeInSecondsSinceJ2000)
{
    CHECK(mcApi);
    return mcApi->SetTime(timeInSecondsSinceJ2000);
}

mcStatus mcGetEclipticPosition(MCObject* mcApi, double& lon, double& lat, double& distance)
{
    CHECK(mcApi);
    return mcApi->GetEclipticPosition(lon, lat, distance);
}

mcStatus mcGetEquatorialPosition(MCObject* mcApi, double& ra, double& dec, double& distance)
{
    CHECK(mcApi);
    return mcApi->GetEquatorialPosition(ra, dec, distance);
}

mcStatus mcGetElongation(MCObject* mcApi, double& elongation)
{
    CHECK(mcApi);
    return mcApi->GetElongation(elongation);
}

mcStatus mcGetElongationPrecise(MCObject* mcApi, double& elongation)
{
    CHECK(mcApi);
    return mcApi->GetElongationPrecise(elongation);
}

mcStatus mcGetPhaseInformation(MCObject* mcApi, double& phase, double& age, double& luminance)
{
    CHECK(mcApi);
    return mcApi->GetPhaseInformation(phase, age, luminance);
}

mcStatus mcGetPhaseInformationPrecise(MCObject* mcApi, double& phase, double& age, double& luminance)
{
    CHECK(mcApi);
    return mcApi->GetPhaseInformationPrecise(phase, age, luminance);
}

mcStatus mcGetRelativePlanetshine(MCObject* mcApi, double& planetshine)
{
    CHECK(mcApi);
    return mcApi->GetRelativePlanetshine(planetshine);
}

mcStatus mcGetHorizontalPosition(MCObject* mcApi, double& altitude, double& azimuth, double& posAngle)
{
    CHECK(mcApi);
    return mcApi->GetHorizontalPosition(altitude, azimuth, posAngle);
}

mcStatus mcGetRiseSet(MCObject* mcApi, double& rise, double& set)
{
    CHECK(mcApi);
    return mcApi->GetRiseSet(rise, set);
}


