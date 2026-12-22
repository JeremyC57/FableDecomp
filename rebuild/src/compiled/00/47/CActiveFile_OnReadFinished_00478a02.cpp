// std::vector<CAbilityTrackLevelDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCAbilityTrackLevelDef@@V?$allocator@VCAbilityTrackLevelDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478A02, 28 bytes, thiscall; size TU
// Identity: called by operator= 0x004788CA and _M_insert_overflow 0x00478DD6 of this vector (CAbilityTrackDef::Abilities, Ego_r.pdb).
//   Retail calls the two-argument range _Destroy out of line here (no tag is pushed), as the vector's erase 0x00478C2D does.
// Callees: std::_Destroy<CAbilityTrackLevelDef*> 0x00478751 (__fastcall), free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL
#include "rebuild_abi.h"
#include "engine/CAbilityTrackLevelDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CAbilityTrackLevelDef>::_M_clear();
