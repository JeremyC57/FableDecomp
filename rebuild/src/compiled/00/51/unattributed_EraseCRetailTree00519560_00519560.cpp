// std::map<CThingBuilding*, std::list<CThingAICreature*> >: the erase(iterator) of its _Rb_tree -- unlink the node, destroy its list, free it, count down
// Leaf: ?erase@?$_Rb_tree@PAVCThingBuilding@@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Select1st@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00519560, oracle length 66 bytes.
// Callees: _Rb_global::_Rebalance_for_erase 0x0042A34E (__cdecl: node, &header->parent, &header->left, &header->right), ~list 0x004AB4F0 on the
//   list at node +0x14, free 0x00BFEA14.
// Identity: the tree's own copy. Nothing in retail refers to it: map::erase(iterator) 0x0051A2F0 holds this body inlined, and the compiler
//   emits both (see 0x0051A2F0; the landed pairs 0x007921C0 / 0x00792640 and 0x00797760 / 0x00797A60 are the same).
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::map<CThingBuilding*, std::list<CThingAICreature*> > TMap;
template void TMap::erase(TMap::iterator);
