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
public:

    MCObject()
        : signature(Signature), status(), longitude(), latitude()
    {
    }

    static bool Check(const MCObject* mcApi)
    {
        return (mcApi != nullptr) && (mcApi->signature != Signature);
    }


    void SetLocation(double longitude, double latitude)
    {
        this->longitude = longitude;
        this->latitude = latitude;
        this->status |= StatusLocation;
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

mcStatus mcSetLocation(MCObject* mcApi, double longitudeDeg, double latitudeDeg)
{
    CHECK(mcApi);
    if (longitudeDeg < -180 || longitudeDeg >= 360) return mcStatus::ArgumentRange;
    if (latitudeDeg < -90 || latitudeDeg >= 90) return mcStatus::ArgumentRange;
    if (longitudeDeg > 180) longitudeDeg -= 360;
    mcApi->SetLocation(longitudeDeg / 180 * pi, latitudeDeg / 180 * pi);
    return mcStatus::Success;
}

