#pragma once
#ifndef _MC_OBJECT_H_
#define _MC_OBJECT_H_
#include "mcapi.h"
#include "status.h"

class MCObject
{
    static constexpr unsigned Signature = 'MCAO';
    static constexpr unsigned StatusTime = 1;
    static constexpr unsigned StatusLocation = 2;

    static constexpr unsigned StatusSunPosition = 0x100;
    static constexpr unsigned StatusMoonPositionEcliptic = 0x200;
    static constexpr unsigned StatusMoonPositionEquatorial = 0x400;
    static constexpr unsigned StatusMoonPositionHorizontal = 0x800;
    static constexpr unsigned StatusMoonPositionsAll = StatusMoonPositionEcliptic | StatusMoonPositionEquatorial | StatusMoonPositionHorizontal;
    static constexpr unsigned StatusRiseSet = 0x1000;

    static constexpr unsigned StatusResetTime = StatusSunPosition | StatusMoonPositionEcliptic | StatusMoonPositionsAll | StatusRiseSet;
    static constexpr unsigned StatusResetLocation = StatusMoonPositionHorizontal | StatusRiseSet;


    unsigned signature;
    unsigned status;
    double longitude;
    double latitude;
    double time;
public:

    MCObject();

    inline static bool Check(const void* mcApi)
    {
        return (mcApi != nullptr) && (reinterpret_cast<const MCObject*>(mcApi)->signature == Signature);
    }


    mcStatus SetLocation(double longitudeDeg, double latitudeDeg);

    mcStatus SetTime(double timeInSecondsSinceJ2000);

    mcStatus GetEclipticPosition(double& lon, double& lat, double& distance) { return mcStatus::NotImplemented; }

    mcStatus GetEquatorialPosition(double& ra, double& dec, double& distance) { return mcStatus::NotImplemented; }

    mcStatus GetElongation(double& elongation) { return mcStatus::NotImplemented; }

    mcStatus GetElongationPrecise(double& elongation) { return mcStatus::NotImplemented; }

    mcStatus GetPhaseInformation(double& phase, double& age, double& luminance) { return mcStatus::NotImplemented; }

    mcStatus GetPhaseInformationPrecise(double& phase, double& age, double& luminance) { return mcStatus::NotImplemented; }

    mcStatus GetRelativePlanetshine(double& planetshine) { return mcStatus::NotImplemented; }

    mcStatus GetMoonHorizontalPosition(double& altitude, double& azimuth, double& posAngle) { return mcStatus::NotImplemented; }

    mcStatus GetMoonRiseSet(double& rise, double& set) { return mcStatus::NotImplemented; }

    mcStatus GetSunHorizontalPosition(double& altitude, double& azimuth, double& posAngle) { return mcStatus::NotImplemented; }

    mcStatus GetSunRiseSet(double& rise, double& set) { return mcStatus::NotImplemented; }

    mcStatus EnumeratePhases(double dateStart, double dateEnd) { return  mcStatus::NotImplemented; }

    mcStatus NextPhase(double& when, int& phaseKind) { return mcStatus::Complete; }
};

#endif
