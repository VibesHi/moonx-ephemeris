#include "math/deltat.h"
#include "math/utils.h"

// Expose only the time conversion for the diagnostic. Measurements call the C API directly.
extern "C" double modelDeltaT(double t)
{
    return mdc::DeltaTSeconds((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}
