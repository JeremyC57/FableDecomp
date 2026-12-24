// std::_Rb_tree<EHeroTrainableStatType, pair<EHeroTrainableStatType const, SExpSpendUndo>, _Select1st<pair<EHeroTrainableStatType const, SExpSpendUndo> >, less<EHeroTrainableStatType >, allocator<pair<EHeroTrainableStatType const, SExpSpendUndo> > >::_M_insert(x, y, v, w) -- STLport 4.6 _tree.c: create the node (_M_create_node 0x00579F3E), link it as y's left or right child (fixing root / leftmost / rightmost), rebalance (_Rb_global<bool>::_Rebalance 0x0042971D), count it, return the iterator
// Leaf: ?_M_insert@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00579FD8, 136 bytes, thiscall `ret 14h` (hidden iterator result + x, y, &v, w);
//   frame-pointer size TU (`optimize("y",off)` + `("s",on)`).
// Identity (NF58, round 7): the map<EHeroTrainableStatType, SExpSpendUndo> tree; Ego_r.pdb members of this type:
//   CTCInventoryExperience::UndoableStatBuys. Landed callers of its insert_unique 0x0057A124: 0x005786B5
//   CTCInventoryExperience::BuyStat.
// Retail facts: signed (`jl`) key compare; _M_create_node 0x00579F3E allocates 0x48-byte nodes (`push 48h`) = 0x10 links + the 56-byte
//   value_type.
//   STLport 4.6.2 _tree.c (private member), descriptive-by-library (both PDBs are Dinkumware builds). Was the stand-in
//   `CRetailTree_longkey_buy00579f3e::Insert`; now the explicit instantiation of stlport/fable_map.h
//   FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY (the landed 0x0042CB08 pattern).
#define FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/EHeroTrainableStatType.h"
#include "engine/CTCInventoryExperience.h"
// Behind the headers: inline functions of the headers then keep the speed setting that their landed homes have.
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
template _Rb_tree<EHeroTrainableStatType, pair<EHeroTrainableStatType const, SExpSpendUndo>, _Select1st<pair<EHeroTrainableStatType const, SExpSpendUndo> >, less<EHeroTrainableStatType >, allocator<pair<EHeroTrainableStatType const, SExpSpendUndo> > >::iterator _Rb_tree<EHeroTrainableStatType, pair<EHeroTrainableStatType const, SExpSpendUndo>, _Select1st<pair<EHeroTrainableStatType const, SExpSpendUndo> >, less<EHeroTrainableStatType >, allocator<pair<EHeroTrainableStatType const, SExpSpendUndo> > >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const pair<EHeroTrainableStatType const, SExpSpendUndo>&, _Rb_tree_node_base*);
}
// VC7.1 compiles template functions with the setting that stands at the end of the file: size, as their landed homes.
#pragma optimize("", on)
#pragma optimize("s", on)
