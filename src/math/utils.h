#pragma once
#ifndef MDC_MATH_UTILS_H
#define MDC_MATH_UTILS_H

namespace mdc
{


double DMS(double deg, double min = 0, double sec = 0);

double HMS(double hours, double min = 0, double sec = 0);

double sec(double s);

// radians per degree; constexpr literal is bit-identical to the former atan(1)/45
constexpr double Deg() noexcept
{
    return 0.78539816339744830962 / 45.0;
}

double norm(double value, double range);

} // namespace mdc

#endif
