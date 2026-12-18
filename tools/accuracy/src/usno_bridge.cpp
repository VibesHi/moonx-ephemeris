// Built as a shared library with the whole library, so usno.py can call the public C API through
// ctypes. This file adds only the library's Delta T at a time in seconds, for a diagnostic.
#include "math/deltat.h"
#include "math/utils.h"

extern "C" double modelDeltaT(double t)
{
    return mdc::DeltaTSeconds((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}
