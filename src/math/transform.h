#pragma once
#ifndef MDC_MATH_TRANSFORM_H
#define MDC_MATH_TRANSFORM_H

namespace mdc
{

double GlobalStellarTime(double time);

double LocalStellarTime(double time, double longitudeRad);

void e2q(double lambda, double beta, double epsilon, double& ra, double& dec);


} // namespace mdc

#endif
