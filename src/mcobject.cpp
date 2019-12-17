#include "mcobject.h"
#include <cmath>

const double pi = std::atan(1) * 4;

#define REQUIRE(what) { auto status = what; if (status != mcStatus::Success) return status; }

mcStatus MCObject::Data::GetEclipticInclination()
{
    if ((status & StatusEclipticInclination) == 0)
    {
        REQUIRE(RequireTime());

        epsilon = EclipticInclination(time);
        status |= StatusEclipticInclination;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::RequireSunPosition()
{
    if ((status & StatusSunPosition) == 0)
    {
        REQUIRE(RequireTime());
        REQUIRE(GetEclipticInclination());

        SunPos(this->time, sun.lambda, sun.distance);
        e2q(sun.lambda, 0, epsilon, sun.alpha, sun.delta);
        status |= StatusSunPosition;
    }

    return mcStatus::Success;
}

_NODISCARD mcStatus MCObject::Data::RequireMoonPosition()
{
    if ((status & StatusMoonPosition) == 0)
    {
        REQUIRE(RequireTime());
        REQUIRE(GetEclipticInclination());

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


mcStatus MCObject::Data::RequireStellarTimeGlobal()
{
    if ((status & GlobalStellarTime) == 0)
    {
        REQUIRE(RequireTime());
        this->stellarGlobal = ::GlobalStellarTime(this->time);
        status |= GlobalStellarTime;
    }
    return mcStatus::Success;
}


mcStatus MCObject::Data::RequireStellarTimeLocal()
{
    if ((status & LocalStellarTime) == 0)
    {
        REQUIRE(RequireLocation());
        REQUIRE(RequireTime());
        this->stellarLocal = ::LocalStellarTime(this->time, this->longitude);
        status |= LocalStellarTime;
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

void MCObject::Data::AdjustTime(double seconds)
{
    if (status & StatusTime)
    {
        time += seconds / 86400. / 36525.;
        status &= ~StatusResetTime;
    }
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
    if ((status & StatusMoonPlanetshine) == 0)
    {
        double e;
        REQUIRE(GetElongation(e));
        moon.planetshine = pow(abs(sin(e / 2)), 2.5);

        status |= StatusMoonPlanetshine;
    }

    planetshine = moon.planetshine;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetMoonHorizontalPosition(double& altitude, double& azimuth, double& posAngle)
{
    if ((status & StatusMoonHorizontal) == 0)
    {
        REQUIRE(RequireLocation());
        REQUIRE(RequireMoonPosition());
        REQUIRE(RequireStellarTimeLocal());

        const double tau = norm(stellarLocal / 86400 * 360 * Deg() - moon.alpha, 360 * Deg());

        q2h(tau, moon.delta, latitude, longitude, moon.azimuth, moon.altitude);

        const double parallax = asin(6378.0 / (384400.0 * moon.distance)) * cos(moon.altitude);
        moon.altitude -= parallax;

        moon.posAngle = 0; //TODO: Position angle

        status |= StatusMoonHorizontal;
    }

    altitude = moon.altitude;
    azimuth = moon.azimuth;
    posAngle = moon.posAngle;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetMoonRiseSet(double& rise, double& set)
{
    double alt, az, pos;

    REQUIRE(GetMoonHorizontalPosition(alt, az, pos));
    REQUIRE(RequireLocation());

    double dAz = 180 * Deg() - az;
    Data newData = *this;
    do
    {
        newData.AdjustTime(dAz / (360 * Deg()) * 86400);
        newData.GetMoonHorizontalPosition(alt, az, pos);
        dAz = 180 * Deg() - az;
    } while (abs(dAz) > 0.001 * Deg());

    double cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(newData.moon.delta)) / (cos(latitude) * cos(newData.moon.delta));
    if (abs(cosT) > 1)
    {
        rise = set = NAN;
        return mcStatus::Success;
    }

    double t0 = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360 * Deg());

    Data riseData = newData;

    riseData.AdjustTime(-t0);

    double t1 = t0;
    while (true)
    {
        riseData.RequireMoonPosition();
        riseData.GetMoonHorizontalPosition(alt, az, pos);
        cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(riseData.moon.delta)) / (cos(latitude) * cos(riseData.moon.delta));
        if (cosT > 1)
        {
            rise = NAN;
            break;
        }
        t0 = t1;
        t1 = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360 * Deg());
        rise = newData.time * 86400. * 36525. - t1;

        if (abs(t0 - t1) < 10) break;
        riseData.AdjustTime(-(t1 - t0));
    };

    Data setData = newData;

    t1 = t0;
    setData.AdjustTime(t0);
    while (true)
    {
        setData.RequireMoonPosition();
        setData.GetMoonHorizontalPosition(alt, az, pos);
        cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(setData.moon.delta)) / (cos(latitude) * cos(setData.moon.delta));
        if (cosT > 1)
        {
            set = NAN;
            break;
        }
        t0 = t1;
        t1 = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360 * Deg());
        if (abs(t0 - t1) < 10) break;
        setData.AdjustTime(+(t1 - t0));
        set = newData.time * 86400. * 36525. + t1;
    }

    return mcStatus::Success;
}


mcStatus MCObject::Data::GetSunHorizontalPosition(double& altitude, double& azimuth)
{
    if ((status & StatusSunHorizontal) == 0)
    {

        REQUIRE(RequireLocation());
        REQUIRE(RequireSunPosition());
        REQUIRE(RequireStellarTimeLocal());

        const double tau = norm(stellarLocal / 86400 * 360 * Deg() - sun.alpha, 360 * Deg());

        q2h(tau, sun.delta, latitude, longitude, sun.azimuth, sun.altitude);
    }

    altitude = sun.altitude;
    azimuth = sun.azimuth;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetSunRiseSet(double& rise, double& set)
{
    double alt, az;

    REQUIRE(GetSunHorizontalPosition(alt, az));
    REQUIRE(RequireLocation());

    double dAz = 180 * Deg() - az;
    Data newData = *this;
    do
    {
        newData.AdjustTime(dAz / (360*Deg()) * 86400);
        newData.GetSunHorizontalPosition(alt, az);
        dAz = 180 * Deg() - az;
    } while (abs(dAz) > 0.001 * Deg());

    double cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(newData.sun.delta)) / (cos(latitude) * cos(newData.sun.delta));
    if (abs(cosT) > 1)
    {
        rise = set = NAN;
        return mcStatus::Success;
    }

    double t = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360*Deg());

    Data riseData = newData;

    riseData.AdjustTime(-t);
    riseData.RequireSunPosition();
    riseData.GetSunHorizontalPosition(alt, az);
    cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(riseData.sun.delta)) / (cos(latitude) * cos(riseData.sun.delta));
    t = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360 * Deg());
    rise = newData.time * 86400. * 36525. - t;

    Data setData = newData;

    setData.AdjustTime(+t);
    setData.RequireSunPosition();
    setData.GetSunHorizontalPosition(alt, az);
    cosT = (sin(-DMS(0, 51)) - sin(latitude) * sin(setData.sun.delta)) / (cos(latitude) * cos(setData.sun.delta));
    t = acos(cosT) * 86400.0 * (86400. / 86401.84812866) / (360 * Deg());
    set = newData.time * 86400. * 36525. + t;

    return mcStatus::Success;
}


MCObject::MCObject() : signature(Signature)
{
}
