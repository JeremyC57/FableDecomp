// std::map<long, NProfileTimer::CProfilingInfo>: map() -- an empty map
// Leaf: ??0?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8530, 54 bytes.
// Name: FableWin.pdb and Ego_d.pdb; the map is NProfileTimer::ProfilingInfo 0x013CA86C.
// Model: the shared stlport/fable_map.h and the PDB class CProfilingInfo.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NProfileTimer_CProfilingInfo.h"

typedef std::map<long, NProfileTimer::CProfilingInfo> TProfilingMap;
namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline constructor out of line; never called)
TProfilingMap* ConstructMap(void* p) { return new (p) TProfilingMap; }
TProfilingMap* (*ReferenceConstructMap())(void*) { return &ConstructMap; }
}
