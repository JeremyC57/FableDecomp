// std::map<long, NProfileTimer::CProfilingInfo>: ~map() -- frees all nodes, then the header node
// Leaf: ??1?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8570, 66 bytes.
// Name: FableWin.pdb and Ego_d.pdb; the map is NProfileTimer::ProfilingInfo 0x013CA86C.
// Evidence: ~_Rb_tree() 0x009D84E0 has the same bytes; see 0x0099A020 for the order of two such functions.
// Model: the shared stlport/fable_map.h and the PDB class CProfilingInfo.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NProfileTimer_CProfilingInfo.h"

typedef std::map<long, NProfileTimer::CProfilingInfo> TProfilingMap;
namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline destructor out of line; never called)
void DestroyMap(TProfilingMap* m) { m->~map(); }
void (*ReferenceDestroyMap())(TProfilingMap*) { return &DestroyMap; }
}
