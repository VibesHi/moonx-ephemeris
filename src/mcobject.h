#pragma once
#ifndef _MC_OBJECT_H_
#define _MC_OBJECT_H_
#include "mcapi.h"
#include <yvals_core.h>
#include "status.h"
#include "sun/sunpos.h"
#include "moon/moonpos.h"
#include "math/transform.h"
#include "math/utils.h"

class MCObject
{
    static constexpr unsigned Signature = 'MCAO';
    static constexpr unsigned StatusTime = 1;
    static constexpr unsigned StatusLocation = 2;

    static constexpr unsigned StatusSunPosition = 0x100;
    static constexpr unsigned StatusSunHorizontal = 0x200;
    static constexpr unsigned StatusSunRiseSet = 0x400;

    static constexpr unsigned StatusMoonPosition = 0x1000;
    static constexpr unsigned StatusMoonHorizontal = 0x2000;    
    static constexpr unsigned StatusMoonRiseSet = 0x4000;

    static constexpr unsigned StatusEclipticInclination = 0x100000;

    static constexpr unsigned StatusResetTime = 0
        | StatusSunPosition | StatusSunHorizontal | StatusSunRiseSet
        | StatusMoonPosition | StatusMoonHorizontal | StatusMoonRiseSet
        | StatusEclipticInclination;

    static constexpr unsigned StatusResetLocation = 0
        | StatusMoonHorizontal | StatusMoonRiseSet
        | StatusSunHorizontal | StatusSunRiseSet
        ;


    unsigned signature{};
    unsigned status{};
    double longitude{};
    double latitude{};
    double time{};

    struct
    {
        double lambda;
        double alpha;
        double delta;
        double distance;
    } sun{};

    struct
    {
        double lambda;
        double beta;
        double alpha;
        double delta;
        double distance;
    } moon{};

    double epsilon{};

    mcStatus RequireTime() const;

    mcStatus RequireLocation() const;

    mcStatus GetEclipticInclination();

    mcStatus RequireSunPosition();

    mcStatus RequireMoonPosition();

public:

    MCObject();

    inline static bool Check(const void* mcApi)
    {
        return (mcApi != nullptr) && (reinterpret_cast<const MCObject*>(mcApi)->signature == Signature);
    }

    mcStatus SetLocation(double longitudeDeg, double latitudeDeg);

    mcStatus SetTime(double timeInSecondsSinceJ2000);

    mcStatus GetEclipticPosition(double& lon, double& lat, double& distance);

    mcStatus GetEquatorialPosition(double& ra, double& dec, double& distance);

    mcStatus GetElongation(double& elongation);

    mcStatus GetElongationPrecise(double& elongation);

    mcStatus GetPhaseInformation(double& phase, double& age, double& luminance);

    mcStatus GetPhaseInformationPrecise(double& phase, double& age, double& luminance);

    mcStatus GetRelativePlanetshine(double& planetshine) { return mcStatus::NotImplemented; }

    mcStatus GetMoonHorizontalPosition(double& altitude, double& azimuth, double& posAngle) { return mcStatus::NotImplemented; }

    mcStatus GetMoonRiseSet(double& rise, double& set) { return mcStatus::NotImplemented; }

    mcStatus GetSunHorizontalPosition(double& altitude, double& azimuth, double& posAngle) { return mcStatus::NotImplemented; }

    mcStatus GetSunRiseSet(double& rise, double& set) { return mcStatus::NotImplemented; }

    mcStatus EnumeratePhases(double dateStart, double dateEnd) { return  mcStatus::NotImplemented; }

    mcStatus NextPhase(double& when, int& phaseKind) { return mcStatus::Complete; }
};

#endif
