// `dynamic initializer for 'NProfileTimer::ProfilingInfo'' (0x013CA86C) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x0122A7C0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012240C0, 60 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'ProfilingInfo'' (lib_profile_timer.obj) and the variable as ?ProfilingInfo@NProfileTimer@@3V...; second source: its neighbour 0x013CA878 is the log file of the same object, and the 0x28 bytes of a node fit CProfilingInfo.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NProfileTimer_CProfilingInfo.h"

namespace NProfileTimer {
std::map<long, CProfilingInfo> ProfilingInfo;   // 0x013CA86C
}
