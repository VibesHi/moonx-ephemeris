#include "ayanamsa.h"

namespace mdc::astro
{

double GeneralPrecessionArcsec(double tt)
{
    const double t = tt / 36525.0;
    return ((((-0.0000000383 * t - 0.000023857) * t + 0.00007964) * t + 1.1054348) * t + 5028.796195) * t;
}

double LahiriMeanArcsec(double tt)
{
    return 85885.53 + GeneralPrecessionArcsec(tt); // 23 deg 51' 25.53"
}

} // namespace mdc::astro
