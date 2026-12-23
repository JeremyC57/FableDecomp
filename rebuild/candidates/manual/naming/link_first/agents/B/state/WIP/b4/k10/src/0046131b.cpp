// std::vector<CObjectFamilyEntry>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046131B, 14 bytes, thiscall; size TU
// Identity: its only caller is the landed vector<CObjectFamilyEntry>::operator= 0x004611F5 (CObjectFamilyDef::Objects, Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#pragma optimize("s", on)
template void std::vector<CObjectFamilyEntry>::_M_clear();
