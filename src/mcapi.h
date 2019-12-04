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

extern "C" {

    int mcGetApiBufferSize();

    MCObject* mcInit(void* mcApi);

    mcStatus mcDestroy(MCObject*);

    mcStatus mcSetLocation(MCObject*, double longitudeDeg, double latitudeDeg);

    mcStatus mcSetTime(MCObject*, double timeInSecondsSinceJ2000);

    mcStatus mcGetEclipticPosition(MCObject*, double& lon, double& lat, double& distance);

    mcStatus mcGetEquatorialPosition(MCObject*, double& ra, double& dec, double& distance);

    mcStatus mcGetElongation(MCObject*, double& elongation);

    mcStatus mcGetElongationPrecise(MCObject*, double& elongation);

    mcStatus mcGetPhaseInformation(MCObject*, double& phase, double& age, double& luminance);

    mcStatus mcGetPhaseInformationPrecise(MCObject*, double& phase, double& age, double& luminance);

    mcStatus mcGetRelativePlanetshine(MCObject*, double& planetshine);

    mcStatus mcGetHorizontalPosition(MCObject*, double& altitude, double& azimuth, double& posAngleDeg);

    // NaN - Moon does not rise or set this day
    mcStatus mcGetRiseSet(MCObject*, double& rise, double& set);
}

#endif
