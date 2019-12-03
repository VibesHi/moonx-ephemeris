#pragma once
#ifndef _MCAPI_H_
#define _MCAPI_H_

enum class mcStatus
{
    NotImplemented = -1,

    Success = 0,
	InvalidObject,

	InvalidDate,

    LocationRequired,
    ArgumentRange,

};

class MCObject;


int mcGetApiBufferSize();

mcStatus mcInit(void* mcApi);

mcStatus mcSetLocation(MCObject* mcApi, double longitudeDeg, double latitudeDeg);

mcStatus mcRun(const void* mcApi, double timeInSecondsSinceJ2000);

mcStatus mcGetEclipticPosition(const void* mcApi, double& lon, double& lat, double& distance);

mcStatus mcGetEquatorialPosition(const void* mcApi, double& ra, double& dec, double& distance);

mcStatus mcGetElongation(const void* mcApi, double& elongation);

mcStatus mcGetElongationPrecise(const void* mcApi, double& elongation);

mcStatus mcGetPhaseInformation(const void* mcApi, double& phase, double& age, double& luminance);

mcStatus mcRelativePlanetshine(const void* mcApi, double& planetshine);

mcStatus mcGetHorizontalPosition(const void* mcApi, double& altitude, double& azimuth);

// NaN - Moon does not rise or set this day
mcStatus mcGetRiseSet(const void* mcApi, double& rise, double& set);


#endif
