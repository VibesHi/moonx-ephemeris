#include "sunpos.h"
#include "../math/utils.h"
#include <cmath>

void SunPos(double time, double& longitude, double& distance)
{
    const double T = time + 0.5;
    const double t = T * 100;

    //const double L = DMS(270, 26, 2.99) + sec(1732564379.31)*T - sec(4.08)*T*T;
    const double L = norm(DMS(100.00532) + DMS(359.9937288) * t, 360 * Deg());
    const double l = DMS(358, 28, 33) + sec(129596579.1)*T - sec(0.54)*T*T;

    longitude = norm(L + DMS(180) + DMS(1.9171) * sin(l) + DMS(0.0200)*sin(2 * l) + DMS(0.0003) * sin(3 * l), 360*Deg());
    distance = 1.00014 - 0.01673*cos(l) - 0.00014*cos(2 * l);
}
