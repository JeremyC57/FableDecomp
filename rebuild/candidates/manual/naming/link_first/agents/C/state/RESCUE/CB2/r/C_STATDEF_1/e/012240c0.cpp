// `dynamic initializer for 'NProfileTimer::ProfilingInfo'' (0x013CA86C) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x0122A7C0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012240C0, 60 bytes.
// Name: Ego_r.pdb lib_profile_timer.obj and FableWin.pdb have `dynamic initializer for 'NProfileTimer::ProfilingInfo''; second source: its neighbour 0x013CA878 is the log file of the same object, and the 0x28 bytes of a node fit CProfilingInfo (kit E4_STATICS_1).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace NProfileTimer {
class CProfilingInfo {                     // Ego_r.pdb: 16 bytes
public:
    bool        Profiling;                 // +0x00
    CCharString CurrentProfileName;        // +0x04
    double      ProfileStartTime;          // +0x08
};
std::map<long, CProfilingInfo> ProfilingInfo;   // 0x013CA86C
}
