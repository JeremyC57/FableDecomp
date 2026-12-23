// std::vector<CReverbEnvironmentEntry>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046117A, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x00461017 of this vector; CSoundDef::operator= 0x00460A61 calls it for ReverbEnvironmentEntries (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)
template void std::vector<CReverbEnvironmentEntry>::_M_clear();
