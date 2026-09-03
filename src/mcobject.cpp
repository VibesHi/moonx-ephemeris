#include "mcobject.h"
#include "status.h"
#include "moon/moonpos.h"
#include "sun/sunpos.h"
#include "math/transform.h"
#include "math/utils.h"
#include <cmath>

namespace mdc
{

constexpr double pi = 3.14159265358979323846; // == the former std::atan(1)*4, bit-identical

// Rise/set event condition per the USNO definition (aa.usno.navy.mil/faq/RST_defs): the apparent
// UPPER LIMB touching the horizon — Sun centre at −50' (34' refraction + 16' mean semidiameter),
// Moon topocentric centre at −(34' + its own, distance-dependent semidiameter). The engine used
// geometric altitude 0 of the centre, rising late and setting early by ~5–7 min at mid-latitudes
// and up to 23 min at 70°N (defect D10, audit G20). Mirrors mdc::core's helpers; v1 keeps its own
// scan code until removal at 3.0.0.
namespace
{
constexpr double kHorizonRefractionArcmin = 34.0;
constexpr double kSolarSemidiameterArcmin = 16.0;
constexpr double kMoonRadiusKm = 1737.4;
constexpr double kMoonMeanDistanceKm = 384400.0;
constexpr double kNextRiseHorizonSeconds = 30 * 3600.0;   // G23, see GetMoonNextRise

// `altitude` is the topocentric altitude the getter already returned; `distanceRatio` the Moon's
// distance in mean-distance units.
double MoonLimbHeight(double altitude, double distanceRatio)
{
    const double distKm = kMoonMeanDistanceKm * distanceRatio;
    return altitude + DMS(0, kHorizonRefractionArcmin) + asin(kMoonRadiusKm / distKm);
}

double SunLimbHeight(double altitude)
{
    return altitude + DMS(0, kHorizonRefractionArcmin + kSolarSemidiameterArcmin);
}
} // namespace

#define REQUIRE(what)                                                                                        \
    {                                                                                                        \
        auto status = what;                                                                                  \
        if (status != mcStatus::Success) return status;                                                      \
    }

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
        this->stellarGlobal = mdc::GlobalStellarTime(this->time);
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
        this->stellarLocal = mdc::LocalStellarTime(this->time, this->longitude);
        status |= LocalStellarTime;
    }
    return mcStatus::Success;
}

mcStatus MCObject::Data::SetLocation(double longitudeDeg, double latitudeDeg)
{
    // Non-finite values fail every comparison below, so they used to sail through as Success and
    // poison later results with NaN (defect D16, audit G34). Reject them explicitly.
    if (!std::isfinite(longitudeDeg) || !std::isfinite(latitudeDeg)) return mcStatus::ArgumentRange;
    if (longitudeDeg < -180 || longitudeDeg >= 360) return mcStatus::ArgumentRange;
    if (latitudeDeg < -90 || latitudeDeg >= 90) return mcStatus::ArgumentRange;
    if (longitudeDeg > 180) longitudeDeg -= 360;

    this->longitude = longitudeDeg / 180 * pi;
    this->latitude = latitudeDeg / 180 * pi;
    this->status |= StatusLocation;
    this->status &= ~StatusResetLocation;

    return mcStatus::Success;
}

mcStatus MCObject::Data::SetTime(double timeInSecondsSinceJ2000, double localTimeZone)
{
    // D16/G34 + G47: reject non-finite and out-of-domain times instead of returning Success and
    // producing garbage. TimeSupported() is false for NaN and +-inf by construction.
    if (!TimeSupported(timeInSecondsSinceJ2000)) return mcStatus::ArgumentRange;
    if (!std::isfinite(localTimeZone)) return mcStatus::ArgumentRange;
    const double time = timeInSecondsSinceJ2000 / (86400. * 36525);
    this->time = time;
    this->timeZone = localTimeZone;
    this->status |= StatusTime;
    this->status &= ~StatusResetTime;
    return mcStatus::Success;
}

double MCObject::Data::GetLocalMidnight() const
{
    // Start of the local CIVIL day containing the set time (defect D4, audit G21, fixed per
    // fix-plan decision 0.2 — a documented breaking change).
    //
    // The engine's t = 0 is 2000-01-01T11:58:56Z, i.e. nearly local NOON at Greenwich, and this
    // function used to floor local time on that origin. Its boundaries therefore fell at local
    // noon, so any query between local 00:00 and 11:59 returned the PREVIOUS calendar day's
    // rise/set events. Flooring on the preceding UTC midnight instead puts the boundary at local
    // 00:00, which is what "the day" means to every caller and to the almanacs.
    constexpr double kEpochFromUtcMidnight = 12 * 3600.0 - kEngineEpochToUtSeconds;   // 43136 s
    const double tz = timeZone * 3600;
    const double localSinceMidnight = time * 36525. * 86400. + kEpochFromUtcMidnight + tz;
    const double days = floor(localSinceMidnight / 86400);
    return days * 86400 - kEpochFromUtcMidnight - tz;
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

    elongation = ex > 180 * Deg() ? 360 * Deg() - e : e;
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
        moon.planetshine = pow(std::fabs(sin(e / 2)), 2.5);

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

        double sunAlt, sunAz, distance;
        REQUIRE(GetSunHorizontalPosition(sunAlt, sunAz, distance));

        const double tau = norm(stellarLocal / 86400 * 360 * Deg() - moon.alpha, 360 * Deg());

        q2h(tau, moon.delta, latitude, moon.azimuth, moon.altitude);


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


mcStatus MCObject::Data::GetMoonRiseSet(double& _rise, double& _set)
{
    if ((status & StatusMoonRiseSet) == 0)
    {
        double alt = 0, az = 0;

        REQUIRE(RequireTime());   // G52: the window comes from the set time; without one this
        REQUIRE(RequireLocation());   // silently computed the 2000-01-01 epoch day and said Success

        double step;
        if (std::fabs(this->latitude) > DMS(62))
        {
            step = 900; // 15 minutes
        }
        else if (std::fabs(this->latitude) > DMS(58))
        {
            step = 3600; // 1 hour
        }
        else
        {
            step = 3 * 3600; // 3 hours
        }


        double pa = 0;
        const double midnight = GetLocalMidnight();
        moon.rise = std::nan("");
        moon.set = std::nan("");

        double prevAlt = std::nan("");
        Data newData = *this;
        for (int i = 0;; ++i)
        {
            const double t = i * step; // exact: step and bounds are integer-valued
            if (!(t < 86400 + step / 2)) break;
            newData.SetTime(midnight + t, timeZone);
            newData.GetMoonHorizontalPosition(alt, az, pa);
            alt = MoonLimbHeight(alt, newData.moon.distance);

            if (!std::isnan(prevAlt) && (prevAlt * alt < 0))
            {
                double& target = prevAlt < 0 ? moon.rise : moon.set;
                double prevAlt2 = prevAlt;

                double a = t - step;
                double b = t;

                while (b - a > 15)
                {
                    newData.SetTime(midnight + (a + b) / 2, timeZone);
                    double alt2 = 0;
                    newData.GetMoonHorizontalPosition(alt2, az, pa);
                    alt2 = MoonLimbHeight(alt2, newData.moon.distance);
                    if (prevAlt2 * alt2 < 0)
                    {
                        b = (a + b) / 2;
                    }
                    else
                    {
                        a = (a + b) / 2;
                        prevAlt2 = alt2;
                    }
                }

                target = midnight + (a + b) / 2;
                if (!std::isnan(moon.rise) && !std::isnan(moon.set))
                {
                    break;
                }
            }

            prevAlt = alt;
        }

        status |= StatusMoonRiseSet;
    }

    _rise = moon.rise;
    _set = moon.set;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetMoonNextRise(double _dateFrom, double& _rise)
{
    double alt = 0, az = 0;

    if (!TimeSupported(_dateFrom)) return mcStatus::ArgumentRange;   // D16/G34 + G47
    REQUIRE(RequireLocation());

    double step;
    if (std::fabs(this->latitude) > DMS(62))
    {
        step = 900; // 15 minutes
    }
    else if (std::fabs(this->latitude) > DMS(58))
    {
        step = 3600; // 1 hour
    }
    else
    {
        step = 3 * 3600; // 3 hours
    }

    double pa = 0;
    double rise = std::nan("");

    double prevAlt = std::nan("");
    Data newData = *this;
    for (int i = 0;; ++i)
    {
        const double t = i * step; // exact: step and bounds are integer-valued
        // G23: the horizon used to be 24 h + 2 steps, i.e. 24.25 h at high latitude but 27 h at
        // mid-latitude — step-dependent and, at the pole-ward end, shorter than the interval over
        // which the Moon can stay down. It is a flat 30 h now, documented as such.
        if (!(t < kNextRiseHorizonSeconds)) break;
        newData.SetTime(_dateFrom + t, timeZone);
        newData.GetMoonHorizontalPosition(alt, az, pa);
        alt = MoonLimbHeight(alt, newData.moon.distance);

        if (!std::isnan(prevAlt) && (prevAlt * alt < 0))
        {
            // look only for moon Rise (skip Set)
            if (prevAlt >= 0)
            {
                prevAlt = alt;
                continue;
            }
            double prevAlt2 = prevAlt;

            double a = t - step;
            double b = t;

            while (b - a > 15)
            {
                newData.SetTime(_dateFrom + (a + b) / 2, timeZone);
                double alt2 = 0;
                newData.GetMoonHorizontalPosition(alt2, az, pa);
                alt2 = MoonLimbHeight(alt2, newData.moon.distance);
                if (prevAlt2 * alt2 < 0)
                {
                    b = (a + b) / 2;
                }
                else
                {
                    a = (a + b) / 2;
                    prevAlt2 = alt2;
                }
            }

            rise = _dateFrom + (a + b) / 2;
            if (!std::isnan(rise))
            {
                break;
            }
        }

        prevAlt = alt;
    }

    _rise = rise;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetNextMoonDayStart(double _dateFrom, double& _time)
{
    if (!TimeSupported(_dateFrom)) return mcStatus::ArgumentRange;   // D16/G34 + G47
    Data newData = *this;
    REQUIRE(newData.RequireLocation());

    // Probe forward a synodic month at a time until the "most recent" new moon lands at/after
    // `_dateFrom`. Bounded, and it MUST honour SetTime's status: near the top of the supported time
    // domain a probe steps outside it, SetTime then rejects and leaves the object's time — and its
    // cached new moon — untouched, so an unchecked loop would spin forever on a perfectly valid
    // input. (That is exactly what happened when the domain check was introduced; caught by the
    // post-phase audit. The worst real case needs three passes — the probe step is slightly shorter
    // than the longest synodic month, 29.83 d — so the cap is a backstop.)
    double newMoon = std::nan("");
    for (int i = 0; i < 8; ++i)
    {
        if (newData.SetTime(_dateFrom + i * SynodicMonth, timeZone) != mcStatus::Success) break;
        if (newData.GetNewMoon(newMoon) != mcStatus::Success) break;
        if (newMoon >= _dateFrom) break;
        newMoon = std::nan("");   // not usable unless a probe actually lands at/after _dateFrom
    }

    double nextMoonRise = 0;
    newData.GetMoonNextRise(_dateFrom, nextMoonRise);

    if (newMoon < nextMoonRise)
    {
        _time = newMoon;
    }
    else
    {
        _time = nextMoonRise;
    }

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetNextMoonZodiacLon(double _dateFrom, double& _occurTime, double& _lon)
{
    if (!TimeSupported(_dateFrom)) return mcStatus::ArgumentRange;   // D16/G34 + G47
    double lambda = 0, beta = 0, distance = 0;

    Data newData = *this;
    newData.SetTime(_dateFrom, timeZone);
    newData.GetEclipticPosition(lambda, beta, distance);

    double zodiacDegree = lambda * 180 / pi;
    int resultDegree = (int)zodiacDegree - (int)zodiacDegree % 30 + 30;
    if (resultDegree == 360)
    {
        resultDegree = 0;
    }

    double a = 0;
    double b = 3.5 * 24 * 3600; // 3.5 day

    // Bracket tolerance (audit G26), kept identical to the core's NextZodiacIngress so both
    // surfaces resolve an ingress the same way. Was 60 s, measured at max 36.91 s / 0.006354 deg of
    // residual over 643 ingresses; 5 s costs about four more evaluations for a ~16x smaller one.
    while (b - a > 5)
    {
        const double mid = (a + b) / 2.0;

        newData.SetTime(_dateFrom + mid, timeZone);
        newData.GetEclipticPosition(lambda, beta, distance);

        zodiacDegree = lambda * 180 / pi;

        if (resultDegree == 0 ? (zodiacDegree - 180 < 0) : (zodiacDegree > resultDegree))
        {
            b = mid;
        }
        else
        {
            a = mid;
        }
    }

    // Midpoint of the FINAL bracket, not the last probe — the last probe is the midpoint of the
    // previous, twice-as-wide bracket, so returning it discarded one bisection step for free.
    _occurTime = _dateFrom + (a + b) / 2.0;
    _lon = resultDegree * Deg();

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetSunHorizontalPosition(double& altitude, double& azimuth, double& distance)
{
    if ((status & StatusSunHorizontal) == 0)
    {
        REQUIRE(RequireLocation());
        REQUIRE(RequireSunPosition());
        REQUIRE(RequireStellarTimeLocal());

        const double tau = norm(stellarLocal / 86400 * 360 * Deg() - sun.alpha, 360 * Deg());

        q2h(tau, sun.delta, latitude, sun.azimuth, sun.altitude);

        // D6/G32: this set StatusSunPosition — the bit for the GEOCENTRIC position, which is
        // already set by RequireSunPosition — so StatusSunHorizontal never got set and the cache
        // never engaged: correct values, recomputed on every call (and ~700 times per
        // GetRiseCount, which also drags the Sun through every Moon probe).
        status |= StatusSunHorizontal;
    }

    altitude = sun.altitude;
    azimuth = sun.azimuth;
    distance = sun.distance;

    return mcStatus::Success;
}

mcStatus MCObject::Data::GetSunRiseSet(double& rise, double& set)
{
    if ((status & StatusSunRiseSet) == 0)
    {
        double alt = 0, az = 0, distance = 0;

        REQUIRE(RequireTime());   // G52, as in GetMoonRiseSet
        REQUIRE(RequireLocation());

        double step;
        if (std::fabs(this->latitude) > DMS(66))
        {
            step = 900; // 15 minutes
        }
        else if (std::fabs(this->latitude) > DMS(63))
        {
            step = 3600; // 1 hour
        }
        else
        {
            step = 3 * 3600; // 3 hours
        }


        const double midnight = GetLocalMidnight();
        sun.rise = std::nan("");
        sun.set = std::nan("");

        double prevAlt = std::nan("");
        Data newData = *this;
        for (int i = 0;; ++i)
        {
            const double t = i * step; // exact: step and bounds are integer-valued
            if (!(t < 86400 + step / 2)) break;
            newData.SetTime(midnight + t, timeZone);
            newData.GetSunHorizontalPosition(alt, az, distance);
            alt = SunLimbHeight(alt);

            if (!std::isnan(prevAlt) && (prevAlt * alt < 0))
            {
                double& target = prevAlt < 0 ? sun.rise : sun.set;
                double prevAlt2 = prevAlt;

                double a = t - step;
                double b = t;

                while (b - a > 15)
                {
                    newData.SetTime(midnight + (a + b) / 2, timeZone);
                    double alt2 = 0;
                    newData.GetSunHorizontalPosition(alt2, az, distance);
                    alt2 = SunLimbHeight(alt2);
                    if (prevAlt2 * alt2 < 0)
                    {
                        b = (a + b) / 2;
                    }
                    else
                    {
                        a = (a + b) / 2;
                        prevAlt2 = alt2;
                    }
                }

                target = midnight + (a + b) / 2;
                if (!std::isnan(sun.rise) && !std::isnan(sun.set))
                {
                    break;
                }
            }

            prevAlt = alt;
        }

        status |= StatusSunRiseSet;
    }

    rise = sun.rise;
    set = sun.set;

    return mcStatus::Success;
}

mcStatus MCObject::Data::EnumeratePhases(double dateStart, double dateEnd)
{
    // D16/G34 + G47: NaN endpoints used to pass (every comparison with NaN is false) and produce
    // a cursor that never terminated a range check.
    if (!TimeSupported(dateStart) || !TimeSupported(dateEnd)) return mcStatus::ArgumentRange;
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
    double e = 0;

    if (phase.currentPhase == -1)
    {
        const double m = (phase.start - FirstNewMoon) / SynodicMonth;
        // Fold the quarter index into [0, 4) (defect D7, audit G25). The n == 4 case used to fall
        // through unfolded and seed the cursor at (floor(m) + 0.75)·SM — three quarters of a month
        // PAST the start whenever the new moon sat at or after its mean-grid slot, so the first
        // reported event was the following last quarter and up to three events (~22 days) were
        // silently skipped. Measured over 2020-2030: 69 starts hit the bad window, 23 of them
        // skipped. Folding the quarter index into [0, 4) makes the seed land at or before `start`
        // in every case; the catch-up recursion below then walks forward to the first event
        // at/after it.
        //
        // The fold must be a FLOOR-modulo, not abs(). `abs(k % 8) % 4` computes |k| mod 4, which
        // equals k mod 4 only for k >= 0; for a start before the FirstNewMoon anchor (2000-01-06)
        // it swaps quarter indices 1 and 3, seeding up to 0.375 month AFTER the requested start —
        // and the catch-up recursion below only ever steps FORWARD, so the event in between is
        // lost with no error. That was the other half of D7, missed when the n == 4 case was
        // fixed: verified against two independent oracles (this repo's v2 chain, and the reference
        // engine's own moon-quarter search — tests/third_party/astronomy/) on a 1995 start.
        // mdc::core::NextPhaseAfter has always done this correctly; the two now agree.
        const int n = (int)(((lround(4 * m) % 4) + 4) % 4);
        phase.current = (floor(m) + (n - 1) * 0.25) * SynodicMonth + FirstNewMoon;
        phase.currentPhase = (n + 3) % 4;
    }
    else
    {
        phase.current += SynodicMonth / 4;
        phase.currentPhase = (phase.currentPhase + 1) % 4;
    }

    // NOTE (defect D8, audit G28): there used to be an early `if (phase.current > phase.end)
    // return Complete;` here, which returned Complete with `when`/`phaseKind` UNWRITTEN, while the
    // post-refinement check below returned Complete carrying a valid event past `end`. The two
    // flavors were indistinguishable to callers. The early exit is removed: every Complete now
    // carries a converged, range-checkable event. The cost is one extra refinement per enumeration.

    for (int i = 0; i < 10; ++i)
    {
        testData.SetTime(phase.current, this->timeZone);
        testData.GetElongation(e);
        double correction = (phase.currentPhase * 90 * Deg() - e) / (360 * Deg()) * SynodicMonth;
        if (correction < -SynodicMonth / 2)
        {
            correction += SynodicMonth;
        }
        phase.current += correction;
        if (std::fabs(correction) < 60) break;
    }

    if (phase.current < phase.start)
    {
        return NextPhase(when, phaseKind);
    }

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

        MCObject::Data testData;

        double t = this->time * 86400. * 36525.;
        // D14/G27: the loop used to exit on STEP size (<60 s), which left it systematically ~50 s
        // short of its own root, and it had no iteration cap at all (audit G53: for very large t a
        // 60 s step is below one ulp, so `t += correction` stops moving and the loop never ends —
        // now unreachable anyway, since SetTime rejects out-of-domain times). It now exits on the
        // RESIDUAL: the elongation itself, folded to +-180 deg, driven under 0.1 arcsec.
        double correction = 100000;
        for (int i = 0; i < 60 && std::fabs(correction) > 0.05; ++i)
        {
            double e = 0;
            if (testData.SetTime(t, this->timeZone) != mcStatus::Success) break;
            testData.GetElongation(e);
            const double residual = e > 180 * Deg() ? e - 360 * Deg() : e;   // signed, [-180,180)
            if (std::fabs(residual) < sec(0.1)) break;
            correction = (-e / (360 * Deg()) * 100 / 180) * SynodicMonth;
            t += correction;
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
    bool prevNeg = false;

    double rise = 0, set = 0;
    double alt = 0, az = 0, pos = 0;
    test.SetTime(start, this->timeZone);

    REQUIRE(test.GetMoonRiseSet(rise, set));

    count = 1;

    REQUIRE(test.GetMoonHorizontalPosition(alt, az, pos));
    prevNeg = (MoonLimbHeight(alt, test.moon.distance) < 0);

    // accumulation kept on purpose: start is fractional, and switching to start + i*3600.0
    // changes last-ulp rounding of the probe times (pinned behavior until the fix phase)
    for (double t = start + 3600; t < now; t += 3600.)
    {
        test.SetTime(t, this->timeZone);
        test.GetMoonHorizontalPosition(alt, az, pos);
        alt = MoonLimbHeight(alt, test.moon.distance);
        if (alt > 0 && prevNeg)
        {
            ++count;
        }
        prevNeg = alt < 0;
    }
    if (prevNeg)
    {
        test.SetTime(now, this->timeZone);
        test.GetMoonHorizontalPosition(alt, az, pos);
        alt = MoonLimbHeight(alt, test.moon.distance);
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
} // namespace mdc
