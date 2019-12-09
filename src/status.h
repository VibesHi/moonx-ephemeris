#pragma once
#ifndef _STATUS_H_
#define _STATUS_H_
#include <yvals_core.h>


_NODISCARD 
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


#endif
