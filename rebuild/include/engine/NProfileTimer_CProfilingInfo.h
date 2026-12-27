#ifndef FABLE_ENGINE_NPROFILETIMER_CPROFILINGINFO_H
#define FABLE_ENGINE_NPROFILETIMER_CPROFILINGINFO_H
// NProfileTimer::CProfilingInfo: the value type of the map NProfileTimer::ProfilingInfo (0x013CA86C). Members, order and size as in Ego_r.pdb (16 bytes).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

namespace NProfileTimer {
class CProfilingInfo {
public:
    bool        Profiling;                 // +0x00
    CCharString CurrentProfileName;        // +0x04
    double      ProfileStartTime;          // +0x08
};
FABLE_STATIC_ASSERT(sizeof(CProfilingInfo) == 0x10);
}
#endif
