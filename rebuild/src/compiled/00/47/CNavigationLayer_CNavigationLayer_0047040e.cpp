// CSoundMap::CSoundMap() -- the constructor the compiler makes: the two vector maps SoundMap and CriteriaMap emptied
// Leaf: ??0CSoundMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047040E. Compiled for size.
// Name: FableWin.pdb (one PDB); CPersistContext::Transfer<CSoundMap> 0x00470301 calls it at 0x00470317.
// Class: engine/CSoundMap.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP_SHARED_CSOUNDPAIR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "engine/CSoundMap.h"

namespace {
// Fidelity: scaffolding, not retail: makes this unit emit the constructor as a pick-any function. Internal to this file; never called.
inline void DefineConstructor() { CSoundMap map; }   // unused: first use, with normal inlining
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CSoundMap; }   // unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
