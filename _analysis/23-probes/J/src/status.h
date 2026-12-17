#pragma once
#ifndef MDC_STATUS_H
#define MDC_STATUS_H

namespace mdc
{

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
