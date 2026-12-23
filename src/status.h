#pragma once
#ifndef MDC_STATUS_H
#define MDC_STATUS_H

namespace mdc
{

// NOLINTNEXTLINE(cert-int09-c) -- the codes after Success are consecutive, as the public headers list them
enum class mcStatus
{
    NotImplemented = -1,

    Success = 0,

    Complete,

    InvalidObject,
    InvalidDate,
    LocationRequired,
    ArgumentRange,
};


} // namespace mdc

#endif
