/* The Moon's osculating ascending node from JPL DE441, for tests/goldens/de441_moon_node.h. Built and
 * run ONLY by tests/gen_de441_node.sh, linked against the official IAU SOFA release (checksum-pinned
 * there); no SOFA code is part of this repository or of any shipping build.
 *
 * Reads JPL Horizons vector tables (stdin; geocentric Moon, ICRF, TT, km and km/s, CSV — the query is in
 * the .sh) and prints "JD(TT) node" per epoch: the node of the plane through r and v on the ecliptic of
 * date, longitude from the true equinox of date, radians [0, 2pi). r and v are rotated by SOFA's IAU
 * 2006/2000A bias-precession-nutation matrix (iauPnm06a) to the true equator and equinox of date, then
 * about x by the true obliquity (iauObl06 + iauNut06a); the node of h = r x v is atan2(h_x, -h_y). */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "sofa.h"

static void Ecliptic(double jdTt, double in[3], double out[3])
{
    double npb[3][3], q[3], dpsi, deps;
    iauPnm06a(2451545.0, jdTt - 2451545.0, npb);
    iauRxp(npb, in, q);
    iauNut06a(2451545.0, jdTt - 2451545.0, &dpsi, &deps);
    const double e = iauObl06(2451545.0, jdTt - 2451545.0) + deps;
    out[0] = q[0];
    out[1] = q[1] * cos(e) + q[2] * sin(e);
    out[2] = -q[1] * sin(e) + q[2] * cos(e);
}

int main(void)
{
    char line[512];
    int inData = 0;
    while (fgets(line, sizeof line, stdin))
    {
        if (strncmp(line, "$$SOE", 5) == 0) { inData = 1; continue; }
        if (strncmp(line, "$$EOE", 5) == 0) { inData = 0; continue; }
        if (!inData) continue;
        double jd, r[3], v[3], re[3], ve[3], h[3];
        char cal[64];
        if (sscanf(line, " %lf, %63[^,], %lf, %lf, %lf, %lf, %lf, %lf", &jd, cal, &r[0], &r[1], &r[2], &v[0], &v[1],
                   &v[2]) != 8)
            continue;
        Ecliptic(jd, r, re);
        Ecliptic(jd, v, ve);
        iauPxp(re, ve, h);
        double node = atan2(h[0], -h[1]);
        if (node < 0) node += 2 * M_PI;
        printf("%.9f %.17e\n", jd, node);
    }
    return 0;
}
