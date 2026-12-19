/* Convert the pole and periapsis of a JPL Horizons orbit to the mean ecliptic of date
 * with IAU SOFA. Measure omega from the new ascending node, then add Omega, pi and
 * the nutation in longitude. Input rows: JD TDB, IN, OM, W (degrees). */
#include "sofa.h"
#include <math.h>
#include <stdio.h>

int main(void)
{
    const double pi = acos(-1.), rad = pi/180;
    double jd, i, node, arg;
    while (scanf("%lf%lf%lf%lf", &jd, &i, &node, &arg) == 4) {
        i *= rad;
        node *= rad;
        arg *= rad;
        const double s = sin(node), c = cos(node), ci = cos(i), si = sin(i);
        double h[3] = {si*s, -si*c, ci};
        double r[3] = {c*cos(arg)-s*ci*sin(arg), s*cos(arg)+c*ci*sin(arg), si*sin(arg)};
        double date[3][3], p[3], e[3], psi, eps;
        iauEcm06(2451545., jd-2451545., date);
        for (int k=0; k<2; ++k) {
            double q[3][3], v[3];
            iauIr(q);
            iauRx(-84381.448*rad/3600, q);
            iauRxp(q, k ? r : h, v);
            iauRxp(date, v, k ? e : p);
        }
        double n[3] = {-p[1], p[0], 0}, tangent[3];
        iauPxp(p, n, tangent);
        double w = atan2(iauPdp(e, tangent), iauPdp(e, n));
        iauNut06a(2451545., jd-2451545., &psi, &eps);
        double t = (jd-2451545.)/36525;
        double mean = iauFaf03(t) + iauFaom03(t) - iauFal03(t) + 0.2766*t*rad/3600;
        printf("%.17g %.17g\n", iauAnp(mean+pi+psi), iauAnp(atan2(n[1], n[0])+w+pi+psi));
    }
}
