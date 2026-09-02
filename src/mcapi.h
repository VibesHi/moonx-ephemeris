#pragma once
#ifndef MDC_MCAPI_H
#define MDC_MCAPI_H

extern "C"
{

    [[nodiscard]] int mcGetApiBufferSize() noexcept;

    int mcInit(void* mcApi) noexcept;

    int mcDestroy(void*) noexcept;

    [[nodiscard]] int mcSetLocation(void*, double longitudeDeg, double latitudeDeg) noexcept;

    [[nodiscard]] int mcSetTime(void*, double timeInSecondsSinceJ2000, double localTimeZone) noexcept;

    [[nodiscard]] int mcGetGlobalStellarTime(void*, double& globalStellarTime) noexcept;

    [[nodiscard]] int mcGetLocalStellarTime(void*, double& localStellarTime) noexcept;

    [[nodiscard]] int mcGetEclipticPosition(void*, double& lon, double& lat, double& distance) noexcept;

    [[nodiscard]] int mcGetEquatorialPosition(void*, double& ra, double& dec, double& distance) noexcept;

    [[nodiscard]] int mcGetElongation(void*, double& elongation) noexcept;

    [[nodiscard]] int mcGetElongationPrecise(void*, double& elongation) noexcept;

    [[nodiscard]] int mcGetPhaseInformation(void*, double& phase, double& age, double& luminance) noexcept;

    [[nodiscard]] int mcGetPhaseInformationPrecise(void*, double& phase, double& age, double& luminance) noexcept;

    [[nodiscard]] int mcGetRelativePlanetshine(void*, double& planetshine) noexcept;

    [[nodiscard]] int mcGetMoonHorizontalPosition(void*, double& altitude, double& azimuth, double& posAngleDeg) noexcept;

    // NaN - Moon does not rise or set this day
    [[nodiscard]] int mcMoonGetRiseSet(void*, double& rise, double& set) noexcept;

    [[nodiscard]] int mcMoonGetNextRise(void*, double dateFrom, double& rise) noexcept;

    [[nodiscard]] int mcGetNextMoonDayStart(void*, double dateFrom, double& time) noexcept;

    [[nodiscard]] int mcGetNextMoonZodiacLon(void*, double dateFrom, double& occurTime, double& lon) noexcept;

    [[nodiscard]] int mcGetSunHorizontalPosition(void*, double& altitude, double& azimuthFromNorth, double& distance) noexcept;

    // NaN - Moon does not rise or set this day
    [[nodiscard]] int mcGetSunRiseSet(void*, double& rise, double& set) noexcept;

    [[nodiscard]] int mcEnumeratePhases(void* mcApi, double dateStart, double dateEnd) noexcept;

    [[nodiscard]] int mcNextPhase(void* mcApi, double& when, int& phaseKind) noexcept;

    [[nodiscard]] int mcGetNewMoon(void* mcApi, double& when) noexcept;

    [[nodiscard]] int mcGetRiseCount(void* mcApi, int& count) noexcept;
}

#endif
