// std::vector<std::pair<EAttackHistoryType, EDamageAttribute> >::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F962F, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x004F9508 of this vector; the element is that of CAttackHistoryCombo::AttackCombo (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAttackHistoryCombo.h"
#pragma optimize("s", on)
template void std::vector<std::pair<EAttackHistoryType, EDamageAttribute> >::_M_clear();
