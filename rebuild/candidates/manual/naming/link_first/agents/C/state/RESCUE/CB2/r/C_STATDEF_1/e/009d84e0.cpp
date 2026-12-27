// std::map<long, NProfileTimer::CProfilingInfo>: ~_Rb_tree() -- frees all nodes, then the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D84E0, 66 bytes.
// Name: STLport 4.6; the map is NProfileTimer::ProfilingInfo 0x013CA86C (Ego_r.pdb and FableWin.pdb name the variable; map<long, NProfileTimer::CProfilingInfo>; the class layout is in both: bool, CCharString, double, 16 bytes).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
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
}
typedef std::map<long, NProfileTimer::CProfilingInfo> TProfilingMap;
template std::_Rb_tree<long, TProfilingMap::value_type, std::_Select1st<TProfilingMap::value_type>, std::less<long>, std::allocator<TProfilingMap::value_type> >::~_Rb_tree();
