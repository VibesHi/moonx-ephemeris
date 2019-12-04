#include "src/mcapi.h"
#include <iostream>
#include <functional>

void CallFunction(MCObject* obj, const char* function, mcStatus(*f)(MCObject*, double&))
{
    double v1;
    mcStatus status = f(obj, v1);
    std::cout << function << ": " << int(status) << std::endl;
    if (status == mcStatus::Success)
    {
        std::cout << v1 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(MCObject* obj, const char* function, mcStatus(*f)(MCObject*, double&, double&))
{
    double v1, v2;
    mcStatus status = f(obj, v1, v2);
    std::cout << function << ": " << int(status) << std::endl;
    if (status == mcStatus::Success)
    {
        std::cout << v1 << std::endl;
        std::cout << v2 << std::endl;
    }

    std::cout << std::endl;
}

void CallFunction(MCObject* obj, const char* function, mcStatus(*f)(MCObject*, double&, double&, double&))
{
    double v1, v2, v3;
    mcStatus status = f(obj, v1, v2, v3);
    std::cout << function << ": " << int(status) << std::endl;
    if (status == mcStatus::Success)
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
    auto* obj = mcInit(new char[size]);
    mcSetTime(obj, 86400*1461*5 + 3600); // Jan 1, 2020, 13.00 GMT
    mcSetLocation(obj, 27.33, 53.90); // Minsk

    CheckFunction(obj, mcGetEclipticPosition);
    CheckFunction(obj, mcGetEquatorialPosition);
    CheckFunction(obj, mcGetElongation);
    CheckFunction(obj, mcGetElongationPrecise);
    CheckFunction(obj, mcGetPhaseInformation);
    CheckFunction(obj, mcGetPhaseInformationPrecise);
    CheckFunction(obj, mcGetRelativePlanetshine);
    CheckFunction(obj, mcGetHorizontalPosition);
    CheckFunction(obj, mcGetRiseSet);

	return 0;
}