#pragma once
#ifndef MDC_MCAPI_H
#define MDC_MCAPI_H

// DEPRECATED (v1 surface). As of 2.0.0 the primary API is the stateless mdc.h (mdc* functions);
// this mc* surface is scaffolding kept for existing embedders and is REMOVED in 3.0.0.
// It is C++-only (reference out-params), stateful (one object = one thread), and carries the
// pinned v1 quirks documented in docs/api.md. New integrations must use mdc.h.

// Only the mc* API is exported; internals live in namespace mdc and builds should use
// -fvisibility=hidden (verified by tests/check_exports.sh).
#ifndef MDC_API
#if defined(__GNUC__) || defined(__clang__)
#define MDC_API __attribute__((visibility("default")))
#else
#define MDC_API
#endif
#endif

extern "C"
{

    [[nodiscard]] MDC_API int mcGetApiBufferSize() noexcept;

    MDC_API int mcInit(void* mcApi) noexcept;

    MDC_API int mcDestroy(void*) noexcept;

    [[nodiscard]] MDC_API int mcSetLocation(void*, double longitudeDeg, double latitudeDeg) noexcept;

    [[nodiscard]] MDC_API int mcSetTime(void*, double timeInSecondsSinceJ2000, double localTimeZone) noexcept;

    [[nodiscard]] MDC_API int mcGetGlobalStellarTime(void*, double& globalStellarTime) noexcept;

    [[nodiscard]] MDC_API int mcGetLocalStellarTime(void*, double& localStellarTime) noexcept;

    [[nodiscard]] MDC_API int mcGetEclipticPosition(void*, double& lon, double& lat, double& distance) noexcept;

    [[nodiscard]] MDC_API int mcGetEquatorialPosition(void*, double& ra, double& dec, double& distance) noexcept;

    [[nodiscard]] MDC_API int mcGetElongation(void*, double& elongation) noexcept;

    [[nodiscard]] MDC_API int mcGetElongationPrecise(void*, double& elongation) noexcept;

    [[nodiscard]] MDC_API int mcGetPhaseInformation(void*, double& phase, double& age, double& luminance) noexcept;

    [[nodiscard]] MDC_API int mcGetPhaseInformationPrecise(void*, double& phase, double& age, double& luminance) noexcept;

    [[nodiscard]] MDC_API int mcGetRelativePlanetshine(void*, double& planetshine) noexcept;

    // posAngle is in RADIANS despite the historical name; it is also the quadrant-ambiguous v1
    // formula (defect D9) — mdcMoonBrightLimbAngle in mdc.h is the corrected replacement.
    [[nodiscard]] MDC_API int mcGetMoonHorizontalPosition(void*, double& altitude, double& azimuth, double& posAngleRad) noexcept;

    // NaN - Moon does not rise or set this day. Requires mcSetTime (returns InvalidDate without
    // one, since 2.0.0); the window is the local CIVIL day containing the set time.
    [[nodiscard]] MDC_API int mcMoonGetRiseSet(void*, double& rise, double& set) noexcept;

    [[nodiscard]] MDC_API int mcMoonGetNextRise(void*, double dateFrom, double& rise) noexcept;

    [[nodiscard]] MDC_API int mcGetNextMoonDayStart(void*, double dateFrom, double& time) noexcept;

    [[nodiscard]] MDC_API int mcGetNextMoonZodiacLon(void*, double dateFrom, double& occurTime, double& lon) noexcept;

    [[nodiscard]] MDC_API int mcGetSunHorizontalPosition(void*, double& altitude, double& azimuthFromNorth, double& distance) noexcept;

    // NaN - Sun does not rise or set this day. Requires mcSetTime (returns InvalidDate without
    // one, since 2.0.0); the window is the local CIVIL day containing the set time.
    [[nodiscard]] MDC_API int mcGetSunRiseSet(void*, double& rise, double& set) noexcept;

    [[nodiscard]] MDC_API int mcEnumeratePhases(void* mcApi, double dateStart, double dateEnd) noexcept;

    [[nodiscard]] MDC_API int mcNextPhase(void* mcApi, double& when, int& phaseKind) noexcept;

    [[nodiscard]] MDC_API int mcGetNewMoon(void* mcApi, double& when) noexcept;

    [[nodiscard]] MDC_API int mcGetRiseCount(void* mcApi, int& count) noexcept;
}

#endif
