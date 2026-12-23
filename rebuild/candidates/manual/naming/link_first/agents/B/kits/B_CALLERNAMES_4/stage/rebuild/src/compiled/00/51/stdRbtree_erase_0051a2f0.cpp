// std::map<CThingBuilding*, std::list<CThingAICreature*> >::erase(iterator position) -- STLport 4.6 `_M_t.erase(position)` with the tree's erase inlined: unlink the node through _Rebalance_for_erase, destroy its list, free it, count down
// Leaf: ?erase@?$map@PAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051A2F0, 66 bytes (+ int3 padding to 80), thiscall `ret 4` (the iterator by value).
// Identity: the map's member. Its only callers 0x0050045B and 0x0050050B stand in 0x005003E0 (AddToWorkBuildingList) and 0x00500490
//   (AddToHomeBuildingList), which take a map<CThingBuilding*, list<CThingAICreature*> >& (FableWin.pdb). Compiled on the shared header with the
//   erase body visible, 0x005003E0 calls the map's erase and emits both bodies: the tree's (0x00519560, no caller in retail) and this one.
//   The landed pairs 0x007921C0 / 0x00792640 and 0x00797760 / 0x00797A60 have the same order. Until 2026-12-23 this row had the tree's name.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (__cdecl), _List_base<CThingAICreature*>::~_List_base 0x004AB4F0 on the value at
//   +0x14, free 0x00BFEA14 (allocator::deallocate, null-tested).
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::map<CThingBuilding*, std::list<CThingAICreature*> > TMap;
template void TMap::erase(TMap::iterator);
