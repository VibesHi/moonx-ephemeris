#include "src/mcapi.h"
#include <iostream>
#include <functional>
#include <chrono>
#include <iomanip>
#include <sstream>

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

std::string PrintTime(double when);

int main()
{
    int size = mcGetApiBufferSize();
    void* obj = new char[size];
    mcInit(obj);
    const auto time = -12*3600 + 86400. * 1461. * 5 + /*(31 + 15) * 86400.*/ + 11 * 3600 + 23 * 60 + 21;
    std::cout << sizeof(time) << std::endl;
    std::cout << PrintTime(time) << std::endl;
    mcSetTime(obj, time, -5);
    //mcSetLocation(obj, 27.33, 80); // Minsk
    mcSetLocation(obj, -74.1299, 40.8302);

    CHECK_FUNCTION(obj, mcGetGlobalStellarTime);

    //CHECK_FUNCTION(obj, mcGetEclipticPosition);
    //CHECK_FUNCTION(obj, mcGetEquatorialPosition);
    //CHECK_FUNCTION(obj, mcGetElongation);
    //CHECK_FUNCTION(obj, mcGetElongationPrecise);
    //CHECK_FUNCTION(obj, mcGetPhaseInformation);
    //CHECK_FUNCTION(obj, mcGetPhaseInformationPrecise);
    //CHECK_FUNCTION(obj, mcGetRelativePlanetshine);
    //CHECK_FUNCTION(obj, mcGetMoonHorizontalPosition);
    //CHECK_FUNCTION(obj, mcMoonGetRiseSet);
    //CHECK_FUNCTION(obj, mcGetSunHorizontalPosition);
    CHECK_FUNCTION(obj, mcGetSunRiseSet);

    CHECK_FUNCTION(obj, mcGetNewMoon);
    return 0;

    //mcEnumeratePhases(obj, time/* - 100 * 86400.*/, time + 100 * 86400.);
    std::cout << PrintTime(630649425) << "\t" << PrintTime(634537425) << std::endl;
    mcEnumeratePhases(obj, 630649425, 634537425);
    double when;
    int kind;
    while (mcNextPhase(obj, when, kind) == 0)
    {
        std::cout << "Phase\t" << kind << "\t" << PrintTime(when) << "\t" << std::fixed << when << std::endl;
    }

    CHECK_FUNCTION(obj, mcGetRiseCount);

	return 0;
}

std::time_t J2000()
{
    std::tm t{};
    t.tm_year = 2000 - 1900;
    t.tm_mon = 1;
    t.tm_mday = 1;
    t.tm_hour = 12;
    t.tm_min = 0;
    t.tm_sec = 0;
    return mktime(&t);
}

std::string PrintTime(double when)
{
    //static const std::time_t g = J2000();
    //const std::time_t g2 = g + when + 0.5;

    //std::tm t2 = *std::gmtime(&g2);
    std::stringstream ss;
    ss << (long)when;
    //ss << std::put_time(&t2, "%F %T");
    return ss.str();
}