#include "src/mcapi.h"
#include <iostream>
#include <functional>

void CallFunction(void* obj, const char* function, int(*f)(void*, int&))
{
    int v1;
    int status = f(obj, v1);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << v1 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int(*f)(void*, double&))
{
    double v1;
    int status = f(obj, v1);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int(*f)(void*, double&, double&))
{
    double v1, v2;
    int status = f(obj, v1, v2);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
        std::cout << std::fixed << v2 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(void* obj, const char* function, int(*f)(void*, double&, double&, double&))
{
    double v1, v2, v3;
    int status = f(obj, v1, v2, v3);
    std::cout << function << ": " << int(status) << std::endl;
    if (status == 0)
    {
        std::cout << std::fixed << v1 << std::endl;
        std::cout << std::fixed << v2 << std::endl;
        std::cout << std::fixed << v3 << std::endl;
    }

    std::cout << std::endl;
}

#define CHECK_FUNCTION(obj, F) CallFunction((obj), #F, F)

int main()
{
    int size = mcGetApiBufferSize();
    void* obj = new char[size];
    mcInit(obj);
    auto time = 86400. * 1461. * 5 + 3600.;
    mcSetTime(obj, time); // Jan 1, 2020, 13.00 GMT
    mcSetLocation(obj, 27.33, 53.90); // Minsk

    CHECK_FUNCTION(obj, mcGetEclipticPosition);
    CHECK_FUNCTION(obj, mcGetEquatorialPosition);
    CHECK_FUNCTION(obj, mcGetElongation);
    CHECK_FUNCTION(obj, mcGetElongationPrecise);
    CHECK_FUNCTION(obj, mcGetPhaseInformation);
    CHECK_FUNCTION(obj, mcGetPhaseInformationPrecise);
    CHECK_FUNCTION(obj, mcGetRelativePlanetshine);
    CHECK_FUNCTION(obj, mcGetMoonHorizontalPosition);
    CHECK_FUNCTION(obj, mcMoonGetRiseSet);
    CHECK_FUNCTION(obj, mcGetSunHorizontalPosition);
    CHECK_FUNCTION(obj, mcGetSunRiseSet);

    CHECK_FUNCTION(obj, mcGetNewMoon);

    mcEnumeratePhases(obj, time/* - 100 * 86400.*/, time + 100 * 86400.);
    double when;
    int kind;
    while (mcNextPhase(obj, when, kind) == 0)
    {
        std::cout << "Phase\t" << kind << "\t" << when << std::endl;
    }

    CHECK_FUNCTION(obj, mcGetRiseCount);

	return 0;
}
