#include "mcapi.h"
#include <cmath>

const double pi = std::atan(1) * 4;

class MCObject
{
    static constexpr unsigned Signature = 'MCAO';
    static constexpr unsigned StatusTime = 1;
    static constexpr unsigned StatusLocation = 2;

    unsigned signature;
    unsigned status;
    double longitude;
    double latitude;
    double time;
public:

    MCObject()
        : signature(Signature), status(), longitude(), latitude(), time()
    {
    }

    static bool Check(const MCObject* mcApi)
    {
        return (mcApi != nullptr) && (mcApi->signature != Signature);
    }


    mcStatus SetLocation(double longitudeDeg, double latitudeDeg)
    {
        if (longitudeDeg < -180 || longitudeDeg >= 360) return mcStatus::ArgumentRange;
        if (latitudeDeg < -90 || latitudeDeg >= 90) return mcStatus::ArgumentRange;
        if (longitudeDeg > 180) longitudeDeg -= 360;

        this->longitude = longitudeDeg / 180 * pi;
        this->latitude = latitudeDeg / 180 * pi;
        this->status |= StatusLocation;

        return mcStatus::Success;
    }


    mcStatus SetTime(double timeInSecondsSinceJ2000)
    {
        const double time = timeInSecondsSinceJ2000 / (86400. * 365.25);
        if (time < -1 || time > 1) return mcStatus::ArgumentRange;
        this->time = time;
        this->status |= StatusTime;
        return mcStatus::Success;
    }
};

#define CHECK(obj) do{if (!MCObject::Check(obj)) return mcStatus::InvalidObject;}while(false)

int mcGetApiBufferSize()
{
    return sizeof(MCObject);
}

mcStatus mcInit(void* mcApi)
{
    (void)new(mcApi)MCObject();
    return mcStatus::Success;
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
    return mcStatus::NotImplemented;
}

mcStatus mcGetEquatorialPosition(MCObject* mcApi, double& ra, double& dec, double& distance)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetElongation(MCObject* mcApi, double& elongation)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetElongationPrecise(MCObject* mcApi, double& elongation)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetPhaseInformation(MCObject* mcApi, double& phase, double& age, double& luminance)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetRelativePlanetshine(MCObject* mcApi, double& planetshine)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetHorizontalPosition(MCObject* mcApi, double& altitude, double& azimuth, double& posAngle)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}

mcStatus mcGetRiseSet(MCObject* mcApi, double& rise, double& set)
{
    CHECK(mcApi);
    return mcStatus::NotImplemented;
}


