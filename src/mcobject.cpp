#include "mcobject.h"
#include <cmath>

const double pi = std::atan(1) * 4;

MCObject::MCObject(): signature(Signature), status(), longitude(), latitude(), time()
{
}

mcStatus MCObject::SetLocation(double longitudeDeg, double latitudeDeg)
{
    if (longitudeDeg < -180 || longitudeDeg >= 360) return mcStatus::ArgumentRange;
    if (latitudeDeg < -90 || latitudeDeg >= 90) return mcStatus::ArgumentRange;
    if (longitudeDeg > 180) longitudeDeg -= 360;

    this->longitude = longitudeDeg / 180 * pi;
    this->latitude = latitudeDeg / 180 * pi;
    this->status |= StatusLocation;
    this->status &= ~StatusResetLocation;

    return mcStatus::Success;
}

mcStatus MCObject::SetTime(double timeInSecondsSinceJ2000)
{
    const double time = timeInSecondsSinceJ2000 / (86400. * 36525);
    if (time < -1 || time > 1) return mcStatus::ArgumentRange;
    this->time = time;
    this->status |= StatusTime;
    this->status &= ~StatusResetTime;
    return mcStatus::Success;
}
