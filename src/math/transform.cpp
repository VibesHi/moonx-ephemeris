#include "transform.h"
#include "utils.h"
#include <cmath>

double CorrectLatitude(double geographicalDeg)
{
    auto phi = Deg() * geographicalDeg;
    return phi - sec(692.72) * sin(2 * phi) + sec(1.16) * sin(4 * phi);
}

double StellarTime(double time)
{
    double T = time / (36525.0 * 86400.0) + 1;
    double A = HMS(18, 38, 45.836) + HMS(0, 0, 8640184.542) * T + HMS(0, 0, 0.093) * T * T;
    return norm(A, 86400);
}

double TimeEquationRad(double sunLongitudeRad)
{
    return HMS(0, 7.7) * sin(sunLongitudeRad + DMS(78)) - HMS(0, 9.5) *sin(2 * sunLongitudeRad);
}

double EclipticInclination(double time)
{
    double T = time / (36525.0 * 86400.) + 0.5;
    return DMS(23, 26, 44.84) - sec(47) * T;
}

void q2h(double t, double delta, double phi, double lambda, double& azimuth, double& altitude)
{
    const double cosZ = sin(phi) * sin(delta) + cos(phi) * cos(delta) * cos(t);
    const double sinZsinA = cos(delta) * sin(t);
    const double sinZcosA = -cos(phi) * sin(delta) + sin(phi) * cos(delta) * cos(t);

    azimuth = atan2(sinZsinA, sinZcosA);
    altitude = asin(cosZ);
}

void h2q(double azimuth, double altitude, double phi, double lambda, double& t, double& delta)
{
    const double sinD = sin(phi) * sin(altitude) - cos(phi)*cos(altitude) * cos(azimuth);
    const double cosDsinT = cos(altitude) * sin(azimuth);
    const double cosDcosT = sin(altitude) * cos(phi) + cos(altitude) * sin(phi) * cos(azimuth);
    delta = asin(sinD);
    t = atan2(cosDsinT, cosDcosT);
}

void e2q(double lambda, double beta, double epsilon, double& ra, double& dec)
{
    const double sinDelta = cos(epsilon) * sin(beta) + sin(epsilon) * cos(beta) * sin(lambda);
    const double cosDeltaCosAlpha = cos(beta) * cos(lambda);
    const double cosDeltaSinAlpha = -sin(lambda) * sin(epsilon) + cos(beta) * cos(epsilon) * sin(lambda);

    dec = asin(sinDelta);
    ra = atan2(cosDeltaCosAlpha, cosDeltaSinAlpha);    
}

void q2e(double ra, double dec, double epsilon, double& lambda, double& beta)
{
    const double sinBeta = cos(epsilon) * sin(dec) - sin(epsilon) * cos(dec) * sin(ra);
    const double cosBetaCosLambda = cos(dec) * cos(ra);
    const double cosBetaSinLambda = sin(dec) * sin(epsilon) + cos(dec) * cos(epsilon) * sin(ra);

    beta = asin(sinBeta);
    lambda = atan2(cosBetaCosLambda, cosBetaSinLambda);
}

