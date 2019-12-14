#include "src/mcapi.h"
#include <iostream>
#include <functional>

void CallFunction(void* obj, const char* function, int(*f)(void*, double&))
{
    double v1;
    int status = f(obj, v1);
    std::cout << function << ": " << status << std::endl;
    if (status == 0)
    {
        std::cout << v1 << std::endl;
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
        std::cout << v1 << std::endl;
        std::cout << v2 << std::endl;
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
        std::cout << v1 << std::endl;
        std::cout << v2 << std::endl;
        std::cout << v3 << std::endl;
    }

    std::cout << std::endl;
}

#define CheckFunction(obj, F) CallFunction((obj), #F, F)

int main()
{
    int size = mcGetApiBufferSize();
    void* obj = new char[size];
    mcInit(obj);
    auto time = 86400. * 1461. * 5 + 3600.;
    mcSetTime(obj, time); // Jan 1, 2020, 13.00 GMT
    mcSetLocation(obj, 27.33, 53.90); // Minsk

    CheckFunction(obj, mcGetEclipticPosition);
    CheckFunction(obj, mcGetEquatorialPosition);
    CheckFunction(obj, mcGetElongation);
    CheckFunction(obj, mcGetElongationPrecise);
    CheckFunction(obj, mcGetPhaseInformation);
    CheckFunction(obj, mcGetPhaseInformationPrecise);
    CheckFunction(obj, mcGetRelativePlanetshine);
    CheckFunction(obj, mcGetMoonHorizontalPosition);
    CheckFunction(obj, mcMoonGetRiseSet);
    CheckFunction(obj, mcGetSunHorizontalPosition);
    CheckFunction(obj, mcGetSunRiseSet);

    mcEnumeratePhases(obj, time - 100 * 86400., time + 100 * 86400.);
    double when;
    int kind;
    while (mcNextPhase(obj, when, kind) == 0)
    {
        std::cout << "Phase " << kind << " " << when << std::endl;
    }

	return 0;
}