#include "moonpos.h"
#include "../math/utils.h"
#include <cmath>

void MoonPos(double time, double& lambda, double& beta, double& distance)
{
    const double T = time / (36525. * 86400.) + 1;
    const double t = T * 100;

    const double D = DMS(350, 44, 14.95) + sec(1602961911.18) * T - sec(5.17) * T* T;
    const double l = DMS(296, 6, 16.59) + sec(1717915856.79) * T + sec(33.09) * T * T;
    const double F = DMS(11, 15, 3.20) + sec(1739527290.54) * T - sec(11.56) * T * T;
    const double L = DMS(270, 26, 2.99) + sec(1732564379.31)*T - sec(4.08)*T*T;
    const double l1 = DMS(358, 28, 33) + sec(129596579.1)*T - sec(0.54)*T*T;

    const double dLDeg = 6.298 * sin(l) - 1.273 * sin(l - 2 * D)
        + 0.658 * sin(2 * D) + 0.214 * sin(2 * l)
        - 0.186 * sin(l1) - 0.114*sin(2 * F)
        - 0.059 * sin(2 * l - 2 * D) - 0.057 * sin(l + l1 - 2 * D)
        + 0.053 * sin(l + 2 * D) - 0.046 * sin(l1 - 2 * D)
        + 0.051 * sin(l - l1) - 0.035 * sin(D)
        - 0.03 * sin(l + l1);
    lambda = norm(L + DMS(dLDeg), 360 * Deg());

    const double bDeg = 5.128 + 0.281 * sin(l + F)
        - 0.278 * sin(F - l) - 0.173 * sin(F - 2 * D)
        + 0.055 * sin(F + 2 * D - l) - 0.046 * sin(l + F - 2 * D)
        + 0.033 * sin(F + 2 * D);
    beta = DMS(bDeg);

    distance = 1 / (1 + 0.0545 * cos(l) + 0.0100 * cos(l - 2 * D)
        + 0.0082 * cos(2 * D) + 0.0030 * cos(2 * l)
        + 0.0009 * cos(l + 2 * D) + 0.0006 * cos(l1 - 2 * D)
        + 0.0004 * cos(l + l1 - 2 * D) + 0.0003 * cos(l - l1));
}
