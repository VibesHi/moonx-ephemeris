#include "src/mcapi.h"
#include <iostream>
#include <functional>
#include <chrono>
#include <iomanip>
#include <sstream>

void CallFunction(void* obj, const char* function, int (*f)(void*, int&))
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

void CallFunction(void* obj, const char* function, int (*f)(void*, double&))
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

void CallFunction(void* obj, const char* function, int (*f)(void*, double&, double&))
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

void CallFunction(void* obj, const char* function, int (*f)(void*, double&, double&, double&))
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

std::string PrintTime(double when, double tz);

const double J2000Seconds = 946727936.0;

int main()
{
    int size = mcGetApiBufferSize();
    void* obj = new char[size];
    (void)mcInit(obj);
    const double time = 876507936 - J2000Seconds;
    const double tz = 3.0;
    std::cout << PrintTime(time, tz) << std::endl;

    (void)mcSetTime(obj, time, tz);
    (void)mcSetLocation(obj, 27.5589717, 53.9006);

    CHECK_FUNCTION(obj, mcGetGlobalStellarTime);

    CHECK_FUNCTION(obj, mcGetRiseCount);
    CHECK_FUNCTION(obj, mcMoonGetRiseSet);

    const double riseFrom = 1690664400.0 - 946727936.0 - 4 * 60 * 60 - 40 * 60 + 110;
    double nextRise;
    (void)mcMoonGetNextRise(obj, riseFrom, nextRise);
    std::cout << PrintTime(riseFrom, tz) << PrintTime(nextRise, tz) << std::endl << std::endl;

    double nr, ns;
    (void)mcMoonGetRiseSet(obj, nr, ns);
    std::cout << PrintTime(nr, tz) << PrintTime(ns, tz) << std::endl;

    CHECK_FUNCTION(obj, mcGetNewMoon);
    return 0;
}

std::string PrintTime(double when, double tz)
{
    if (std::isnan(when))
    {
        return "nan";
    }
    const double J2000Seconds = 946727936.0;
    double localTimeSeconds = when + J2000Seconds + tz * 3600;

    const time_t localTime = (time_t)localTimeSeconds;
    struct tm* gmTime = gmtime(&localTime);
    return asctime(gmTime);
}