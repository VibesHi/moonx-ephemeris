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

mcStatus MCObject::Data::RequireMoonPosition()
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

        double sunAlt, sunAz;
        REQUIRE(GetSunHorizontalPosition(sunAlt, sunAz));

        const double tau = norm(stellarLocal / 86400 * 360 * Deg() - moon.alpha, 360 * Deg());

        q2h(tau, moon.delta, latitude, longitude, moon.azimuth, moon.altitude);

        
        moon.posAngle = acos(cos(sunAlt) * cos(moon.altitude) * sin(sun.azimuth - moon.azimuth));


        const double parallax = asin(6378.0 / (384400.0 * moon.distance)) * cos(moon.altitude);
        moon.altitude -= parallax;

        status |= StatusMoonHorizontal;
    }

    altitude = moon.altitude;
    azimuth = moon.azimuth;
    posAngle = moon.posAngle;

    return mcStatus::Success;
}

static double CosT(double alt,double lat, double dec)
{
    return (sin(alt) - sin(lat) * sin(dec)) / (cos(lat) * cos(dec));
}

mcStatus MCObject::Data::GetMoonRiseSet(double& _rise, double& _set)
{
    if ((status & StatusMoonRiseSet) == 0)
    {
        const double altitude = -DMS(0, 50);
        const double scale = (366.2422 / 365.2422) * 86400 / (360 * Deg());

        double alt, az, pos;

        REQUIRE(GetMoonHorizontalPosition(alt, az, pos));
        REQUIRE(RequireLocation());

        const double hemisphere = latitude < 0 ? -1 : 1;

        double dAz = 180 * Deg() - az;

        Data newData = *this;
        do
        {
            if (abs(dAz) > 10 * Deg())
            {
                dAz = (dAz > 0 ? 1 : -1) * 10 * Deg();
            }

            newData.AdjustTime(hemisphere * dAz / (360 * Deg()) * 86400 * 0.92); // 1/0.92 is approximately moon speed ratio.
            newData.GetMoonHorizontalPosition(alt, az, pos);
            dAz = 180 * Deg() - az;
        } while (abs(dAz) > 0.1 * Deg());

        double cosT = CosT(altitude, latitude, newData.moon.delta);
        if (abs(cosT) > 1)
        {
            moon.rise = moon.set = NAN;
            return mcStatus::Success;
        }

        const double t0 = acos(cosT) * scale;

        do
        {
            Data riseData = newData;
            riseData.AdjustTime(-hemisphere * t0);
            riseData.GetMoonHorizontalPosition(alt, az, pos);
            const double w0 = alt - altitude;
            cosT = CosT(altitude, latitude, riseData.moon.delta);
            if (cosT > 1)
            {
                moon.rise = NAN;
                break;
            }
            const double t1 = acos(cosT) * scale;
            riseData.AdjustTime(hemisphere * (+t0 - t1));
            riseData.GetMoonHorizontalPosition(alt, az, pos);
            const double w1 = alt - altitude;
            moon.rise = newData.time * 86400. * 36525. - (w1 * t0 - w0 * t1) / (w1 - w0);
        } while (false);

        do
        {
            Data setData = newData;
            setData.AdjustTime(+hemisphere * t0);
            setData.GetMoonHorizontalPosition(alt, az, pos);
            const double w0 = alt - altitude;
            cosT = CosT(altitude, latitude, setData.moon.delta);
            if (cosT > 1)
            {
                moon.set = NAN;
                break;
            }
            const double t1 = acos(cosT) * scale;
            setData.AdjustTime(hemisphere * (+t1 - t0));
            setData.GetMoonHorizontalPosition(alt, az, pos);
            const double w1 = alt - altitude;
            moon.set = newData.time * 86400. * 36525. + (w1 * t0 - w0 * t1) / (w1 - w0);
        } while (false);

        status |= StatusMoonRiseSet;
    }

    _rise = moon.rise;
    _set = moon.set;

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

        status |= StatusSunPosition;
    }

    altitude = sun.altitude;
    azimuth = sun.azimuth;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetSunRiseSet(double& rise, double& set)
{
    if ((status & StatusSunRiseSet) == 0)
    {
        const double scale = 366.2422 / 365.2422 * 86400 / (360 * Deg());

        double alt, az;

        REQUIRE(GetSunHorizontalPosition(alt, az));
        REQUIRE(RequireLocation());
        const double hemisphere = latitude < 0 ? -1 : 1;

        double dAz = 180 * Deg() - az;
        Data newData = *this;
        do
        {
            newData.AdjustTime(hemisphere * dAz / (360 * Deg()) * 86400);
            newData.GetSunHorizontalPosition(alt, az);
            dAz = 180 * Deg() - az;
        } while (abs(dAz) > 0.001 * Deg());

        double cosT = CosT(-DMS(0, 51), latitude, newData.sun.delta);
        if (abs(cosT) > 1)
        {
            sun.rise = sun.set = NAN;
            return mcStatus::Success;
        }

        double t = acos(cosT) *  scale;

        Data riseData = newData;

        riseData.AdjustTime(-hemisphere * t);
        riseData.RequireSunPosition();
        riseData.GetSunHorizontalPosition(alt, az);
        cosT = CosT(-DMS(0, 51), latitude, riseData.sun.delta);
        t = acos(cosT) * scale;
        sun.rise = newData.time * 86400. * 36525. - t;

        Data setData = newData;

        setData.AdjustTime(+hemisphere * t);
        setData.RequireSunPosition();
        setData.GetSunHorizontalPosition(alt, az);
        cosT = CosT(-DMS(0, 51), latitude, setData.sun.delta);
        t = acos(cosT) * scale;
        sun.set = newData.time * 86400. * 36525. + t;

        status |= StatusSunRiseSet;
    }

    rise = sun.rise;
    set = sun.set;

    return mcStatus::Success;
}

mcStatus MCObject::Data::EnumeratePhases(double dateStart, double dateEnd)
{
    if (dateEnd <= dateStart)
    {
        return mcStatus::InvalidDate;
    }

    phase.start = dateStart;
    phase.end = dateEnd;
    phase.currentPhase = -1;
    phase.current = dateStart;

    return mcStatus::Success;
}

mcStatus MCObject::Data::NextPhase(double& when, int& phaseKind)
{
    MCObject::Data testData;
    double e;

    if (phase.currentPhase == -1)
    {
        const double m = (phase.start - FirstNewMoon) / SynodicMonth;
        int n = lround(4 * m) % 8;
        if (n > 4)
        {
            n = n % 4;
        }
        phase.current = (floor(m) + (n - 1) * 0.25) * SynodicMonth + FirstNewMoon;
        phase.currentPhase = (n + 3) % 4;
    }
    else
    {
        phase.current += SynodicMonth / 4;
        phase.currentPhase = (phase.currentPhase + 1) % 4;
    }

    if (phase.current > phase.end)
    {
        return mcStatus::Complete;
    }

    for (int i = 0; i < 10; ++i)
    {
        testData.SetTime(phase.current);
        testData.GetElongation(e);
        double correction = (phase.currentPhase * 90 * Deg() - e) / (360 * Deg()) * SynodicMonth;
        if (correction < -SynodicMonth / 2)
        {
            correction += SynodicMonth;
        }
        phase.current += correction;
        if (abs(correction) < 60) break;
    }

    if (phase.current < phase.start)
    {
        return NextPhase(when, phaseKind);
    }

    /*testData.SetTime(phase.current);
    testData.GetElongation(e);*/
    when = phase.current;
    phaseKind = phase.currentPhase;
    if (phase.current > phase.end)
    {
        return mcStatus::Complete;
    }
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetNewMoon(double& when)
{
    if ((status & StatusNewMoon) == 0)
    {
        REQUIRE(RequireTime());

        const double m = floor((this->time * 86400. * 36525. - FirstNewMoon) / SynodicMonth);
        MCObject::Data testData;

        double t = FirstNewMoon + m * SynodicMonth;

        for (int i = 0; i < 10; ++i)
        {
            double e;
            testData.SetTime(t);
            testData.GetElongation(e);
            double correction = -e / (360 * Deg()) * SynodicMonth;
            if (correction < -SynodicMonth / 2)
            {
                correction += SynodicMonth;
            }
            t += correction;
            if (abs(correction) < 60) break;
        }
        moon.newMoon = t;
        status |= StatusNewMoon;
    }
    when = moon.newMoon;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetRiseCount(int& count)
{
    REQUIRE(RequireTime());
    REQUIRE(RequireLocation());

    double start;
    REQUIRE(GetNewMoon(start));

    const double now = time * 86400. * 36525.;

    Data test = *this;
    bool prevNeg = 0;

    double rise, set;

    REQUIRE(GetMoonRiseSet(rise, set));

    count = 1;

    double alt, az, pos;
    test.SetTime(start);
    REQUIRE(test.GetMoonHorizontalPosition(alt, az, pos));
    prevNeg = (alt < 0);

    for (double t = start + 3600; t < now; t += 3600.)
    {
        test.SetTime(t);
        test.GetMoonHorizontalPosition(alt, az, pos);
        if (alt > 0 && prevNeg)
        {
            ++count;
        }
        prevNeg = alt < 0;
    }
    if (prevNeg)
    {
        test.SetTime(now);
        test.GetMoonHorizontalPosition(alt, az, pos);
        if (alt > 0)
        {
            ++count;
        }
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetGlobalStellarTime(double& globalStellarTime)
{
    REQUIRE(RequireStellarTimeGlobal());
    globalStellarTime = this->stellarGlobal;
    return mcStatus::Success;
}

mcStatus MCObject::Data::GetLocalStellarTime(double& localStellarTime)
{
    REQUIRE(RequireStellarTimeLocal());
    localStellarTime = this->stellarLocal;
    return mcStatus::Success;
}


MCObject::MCObject() : signature(Signature)
{
}
