#include "mcobject.h"
#include <cmath>

const double pi = std::atan(1) * 4;

#define REQUIRE(what) { auto status = what; if (status != mcStatus::Success) return status; }

mcStatus MCObject::Data::GetEclipticInclination()
{
    REQUIRE(RequireTime());
    
    if ((status & StatusEclipticInclination) == 0)
    {
        epsilon = EclipticInclination(time);
        status |= StatusEclipticInclination;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::RequireSunPosition()
{
    REQUIRE(RequireTime());
    REQUIRE(GetEclipticInclination());

    if ((status & StatusSunPosition) == 0)
    {
        SunPos(this->time, sun.lambda, sun.distance);
        e2q(sun.lambda, 0, epsilon, sun.alpha, sun.delta);
        status |= StatusSunPosition;
    }

    return mcStatus::Success;
}

_NODISCARD mcStatus MCObject::Data::RequireMoonPosition()
{
    REQUIRE(RequireTime());
    REQUIRE(GetEclipticInclination());

    if ((status & StatusMoonPosition) == 0)
    {
        MoonPos(time, moon.lambda, moon.beta, moon.distance);
        e2q(moon.lambda, moon.beta, epsilon, moon.alpha, moon.delta);
        status |= StatusMoonPosition;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::RequireTime() const
{
    if ((status & StatusTime) == 0)
    {
        return mcStatus::InvalidDate;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::RequireLocation() const
{
    if ((status & StatusLocation) == 0)
    {
        return mcStatus::LocationRequired;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::SetLocation(double longitudeDeg, double latitudeDeg)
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

mcStatus MCObject::Data::SetTime(double timeInSecondsSinceJ2000)
{
    const double time = timeInSecondsSinceJ2000 / (86400. * 36525);
    if (time < -1 || time > 1) return mcStatus::ArgumentRange;
    this->time = time;
    this->status |= StatusTime;
    this->status &= ~StatusResetTime;
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetEclipticPosition(double& lon, double& lat, double& distance)
{
    REQUIRE(RequireMoonPosition());
    lon = moon.lambda;
    lat = moon.beta;
    distance = moon.distance;
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetEquatorialPosition(double& ra, double& dec, double& distance)
{
    REQUIRE(RequireMoonPosition());
    ra = moon.alpha;
    dec = moon.delta;
    distance = moon.distance;
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetElongation(double& elongation)
{
    REQUIRE(RequireSunPosition());
    REQUIRE(RequireMoonPosition());
    elongation = norm(moon.lambda - sun.lambda + 360 * Deg(), 360 * Deg());
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetElongationPrecise(double& elongation)
{
    double ex;
    REQUIRE(GetElongation(ex));
    const double e = acos(cos(moon.beta) * cos(moon.lambda - sun.lambda));

    elongation = ex > 180*Deg() ? 360 * Deg() - e : e;
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetPhaseInformation(double& phase, double& age, double& luminance)
{
    double e;
    REQUIRE(GetElongation(e));

    phase = e / (360 * Deg());

    age = phase * 29.53;

    const auto psi = sin(e / 2);
    luminance = psi * psi;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetPhaseInformationPrecise(double& phase, double& age, double& luminance)
{
    double ep, e;
    REQUIRE(GetElongation(e));
    REQUIRE(GetElongationPrecise(ep));

    phase = e / (360 * Deg());

    age = phase * 29.53;

    const auto psi = sin(ep / 2);
    luminance = psi * psi;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetRelativePlanetshine(double& planetshine)
{
    double e;
    REQUIRE(GetElongation(e));
    planetshine = pow(abs(sin(e / 2)), 2.5);
    return mcStatus::Success;
}


MCObject::MCObject() : signature(Signature)
{
}
