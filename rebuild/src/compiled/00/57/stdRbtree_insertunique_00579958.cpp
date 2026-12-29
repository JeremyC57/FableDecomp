// std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >>::insert_unique(std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> const &) -- STLport 4.6 insert_unique(const value_type&): descend comparing keys, --j on a left-most miss, insert through _M_insert unless the key exists; pair<iterator,bool> through the hidden pointer
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579958, 134 bytes.
// Types (proven, agentFAM11, 2026-11-12): map<EHeroTrainableStatType, NUISystem::CComponent*> (node 0x18 = 0x10 + 4 + 4). Sources: (1) retail: the landed
//   CTCInventoryExperience::AddStatToList 0x005729D8 / AddStatToListPC 0x00573792 insert into UpgradableStats through this tree's
//   insert_unique 0x00579958 and bind it as _Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, NUISystem::CComponent*>, ...>;
//   insert_unique calls _M_insert 0x005796FE, which builds the node with _M_create_node 0x005794A1; (2) Ego_r.pdb
//   CTCInventoryExperience::UpgradableStats is map<EHeroTrainableStatType, NUISystem::CComponent*>.
//   Was the placeholder std::_Rb_tree<CUnprovenKey_005794a1,CUnprovenValue_005794a1,CUnprovenKeyOfValue_005794a1,std::less<CUnprovenKey_005794a1>,std::allocator<CUnprovenValue_005794a1> >::insert_unique (leaf ?insert_unique@?$_Rb_tree@UCUnprovenKey_005794a1@@UCUnprovenValue_005794a1@@UCUnprovenKeyOfValue_005794a1@@U?$less@UCUnprovenKey_005794a1@@@std@@V?$allocator@UCUnprovenValue_005794a1@@@5@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@UCUnprovenValue_005794a1@@U?$_Nonconst_traits@UCUnprovenValue_005794a1@@@std@@@std@@_N@2@ABUCUnprovenValue_005794a1@@@Z); name-only change: the
//   same body, the placeholder types replaced by the proven ones.
// Model: STLport 4.6 _tree.c in stlport/fable_map.h (/Os TU, frame pointers; _M_decrement 0x004294E2 out of line); explicit instantiation emits the member as
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was CRetailTree_longkey_ins005796fe::insert).
// Leaf: ?insert_unique@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@2@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "stlport/fable_map.h"
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
namespace std {
template pair<_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, less<EHeroTrainableStatType >, allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*>  > >::iterator, bool> _Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> , std::_Select1st<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> >, less<EHeroTrainableStatType >, allocator<std::pair<EHeroTrainableStatType const, NUISystem::CComponent*>  > >::insert_unique(const std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> &);
}
