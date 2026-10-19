// Phase-0 probe (_analysis/16): astronomy-engine v2.1.19 (test-only oracle) at a pinned TT.
//   planets_ae apparent <body>     -> JD lonDeg latDeg distAu   (GeoVector aberration=true, EQJ->ECT)
//   planets_ae astrometric <body>  -> JD raDeg decDeg distAu    (GeoVector aberration=false, EQJ)
// stdin: one TT Julian date per line. body: AE enum name (Mercury..Pluto, Sun, Moon).
#include <cstdio>
#include <cstring>
#include <cmath>
extern "C" {
#include "astronomy.h"
}
static astro_body_t BodyOf(const char* n) {
    const char* names[] = {"Mercury","Venus","Earth","Mars","Jupiter","Saturn","Uranus","Neptune","Pluto","Sun","Moon"};
    astro_body_t ids[] = {BODY_MERCURY,BODY_VENUS,BODY_EARTH,BODY_MARS,BODY_JUPITER,BODY_SATURN,BODY_URANUS,BODY_NEPTUNE,BODY_PLUTO,BODY_SUN,BODY_MOON};
    for (int i = 0; i < 11; ++i) if (!strcmp(n, names[i])) return ids[i];
    return BODY_INVALID;
}
int main(int argc, char** argv) {
    if (argc < 3) return 2;
    const bool apparent = !strcmp(argv[1], "apparent");
    const astro_body_t body = BodyOf(argv[2]);
    double jd;
    while (scanf("%lf", &jd) == 1) {
        astro_time_t t = Astronomy_TerrestrialTime(jd - 2451545.0);
        astro_vector_t v = Astronomy_GeoVector(body, t, apparent ? ABERRATION : NO_ABERRATION);
        if (v.status != ASTRO_SUCCESS) { printf("%.6f nan nan nan\n", jd); continue; }
        const double d = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
        if (apparent) {
            astro_rotation_t r = Astronomy_Rotation_EQJ_ECT(&t);
            astro_spherical_t s = Astronomy_SphereFromVector(Astronomy_RotateVector(r, v));
            printf("%.6f %.10f %.10f %.12f\n", jd, s.lon, s.lat, d);
        } else {
            astro_equatorial_t e = Astronomy_EquatorFromVector(v);
            printf("%.6f %.10f %.10f %.12f\n", jd, e.ra * 15.0, e.dec, d);
        }
    }
}
