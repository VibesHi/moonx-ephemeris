// Placidus cusps from the routine behind mdcHouseCusps, with a printed table's frame supplied
// directly: fixed obliquity 23 deg 27 min 15 sec and the printed local sidereal time.
// Reads "sidereal seconds, latitude degrees" lines; prints cusps 10, 11, 12, 1, 2, 3 in degrees.
#include "astro/chart.h"
#include <cmath>
#include <iomanip>
#include <iostream>

int main()
{
    using namespace mdc::astro;
    constexpr double rad = 3.14159265358979323846 / 180;
    constexpr double eps = (23 + 27.0 / 60 + 15.0 / 3600) * rad;
    std::cout << std::setprecision(17);
    double seconds, latitude;
    while (std::cin >> seconds >> latitude)
    {
        std::array<double, 12> cusps{};
        if (HouseCusps(HouseSystem::Placidus, seconds * rad / 240, eps, latitude * rad, 0, cusps)
            != HouseSystem::Placidus)
            return 1;
        for (int h : {10, 11, 12, 1, 2, 3})
        {
            double degrees = cusps[h - 1] / rad;
            if (!std::isfinite(degrees) || degrees < 0 || degrees >= 360) return 2;
            std::cout << degrees << (h == 3 ? '\n' : ' ');
        }
    }
    return std::cin.eof() ? 0 : 3;
}
