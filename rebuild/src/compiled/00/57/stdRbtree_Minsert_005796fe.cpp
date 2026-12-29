// std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >>::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> const &, std::_Rb_tree_node_base *) -- STLport 4.6 _M_insert(x, y, v, w): create the node, hang it left or right of y (fixing leftmost/rightmost), _Rebalance, ++count
// Retail: Fable.exe (TLC, VC7.1) @ 0x005796FE, 136 bytes.
// Types (proven, agentFAM11, 2026-11-12): map<EHeroTrainableStatType, NUISystem::CComponent*> (node 0x18 = 0x10 + 4 + 4). Sources: (1) retail: the landed
//   CTCInventoryExperience::AddStatToList 0x005729D8 / AddStatToListPC 0x00573792 insert into UpgradableStats through this tree's
//   insert_unique 0x00579958 and bind it as _Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, NUISystem::CComponent*>, ...>;
//   insert_unique calls _M_insert 0x005796FE, which builds the node with _M_create_node 0x005794A1; (2) Ego_r.pdb
//   CTCInventoryExperience::UpgradableStats is map<EHeroTrainableStatType, NUISystem::CComponent*>.
//   Was the placeholder std::_Rb_tree<CUnprovenKey_005794a1,CUnprovenValue_005794a1,CUnprovenKeyOfValue_005794a1,std::less<CUnprovenKey_005794a1>,std::allocator<CUnprovenValue_005794a1> >::_M_insert (leaf ?_M_insert@?$_Rb_tree@UCUnprovenKey_005794a1@@UCUnprovenValue_005794a1@@UCUnprovenKeyOfValue_005794a1@@U?$less@UCUnprovenKey_005794a1@@@std@@V?$allocator@UCUnprovenValue_005794a1@@@5@@std@@AAE?AU?$_Rb_tree_iterator@UCUnprovenValue_005794a1@@U?$_Nonconst_traits@UCUnprovenValue_005794a1@@@std@@@2@PAU_Rb_tree_node_base@2@0ABUCUnprovenValue_005794a1@@0@Z); name-only change: the
//   same body, the placeholder types replaced by the proven ones.
// Model: STLport 4.6 _tree.c in stlport/fable_map.h (/Os TU, frame pointers; FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); explicit instantiation emits the member as
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF).
// Leaf: ?_M_insert@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@2@0@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's inline _Construct (placement new of the pair copy) inside this unit's copy of _M_create_node: Fable.exe expands it
//   there (0x005794A1, 34 bytes; the copy is equal with the flag). Without the flag VC7.1 calls it and the copy has 32 bytes. The row's own 136 bytes are the same both ways.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
namespace std {
template _Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, less<EHeroTrainableStatType >, allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*>  > >::iterator _Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, less<EHeroTrainableStatType >, allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*>  > >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> &, _Rb_tree_node_base*);
}
