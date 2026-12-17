#pragma once
#ifndef MDC_MATH_TRANSFORM_H
#define MDC_MATH_TRANSFORM_H

namespace mdc
{

double GlobalStellarTime(double time);

double LocalStellarTime(double time, double longitudeRad);

double EclipticInclination(double time);

void q2h(double t, double delta, double phi, double& azimuth, double& altitude);

void h2q(double azimuth, double altitude, double phi, double& t, double& delta);

void e2q(double lambda, double beta, double epsilon, double& ra, double& dec);

void q2e(double ra, double dec, double epsilon, double& lambda, double& beta);


} // namespace mdc

#endif
