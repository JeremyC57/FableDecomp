// std::_Rb_tree<long, std::pair<long const, NUISystem::CComponent*> , std::_Select1st<std::pair<long const, NUISystem::CComponent*> >, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent*> >>::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<long const, NUISystem::CComponent*>  const &, std::_Rb_tree_node_base *) -- STLport 4.6 _M_insert(x, y, v, w): create the node, hang it left or right of y (fixing leftmost/rightmost), _Rebalance, ++count
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593BD6, 136 bytes.
// Types (proven, agentFAM11, 2026-11-12): map<long, NUISystem::CComponent*> (node 0x18 = 0x10 + 4 + 4, signed key). Sources: (1) retail: the landed hinted
//   insert_unique(iterator, const value_type&) 0x005940EC (proven: its only caller is the map<long, NUISystem::CComponent*>::insert(iterator,
//   const value_type&) forwarder 0x00594821, bound with these types) calls this tree's _M_insert 0x00593BD6 and insert_unique(const
//   value_type&) 0x00593C5E; _M_insert builds the node with _M_create_node 0x0059388F; (2) Ego_r.pdb CTCInventory::ItemsMenuEntries /
//   AssignedIcons are map<long, NUISystem::CComponent*>, and FableWin.pdb has the _Tmap_traits<long, NUISystem::CComponent*> tree.
//   Was the placeholder std::_Rb_tree<CUnprovenKey_0059388f,CUnprovenValue_0059388f,CUnprovenKeyOfValue_0059388f,std::less<CUnprovenKey_0059388f>,std::allocator<CUnprovenValue_0059388f> >::_M_insert (leaf ?_M_insert@?$_Rb_tree@UCUnprovenKey_0059388f@@UCUnprovenValue_0059388f@@UCUnprovenKeyOfValue_0059388f@@U?$less@UCUnprovenKey_0059388f@@@std@@V?$allocator@UCUnprovenValue_0059388f@@@5@@std@@AAE?AU?$_Rb_tree_iterator@UCUnprovenValue_0059388f@@U?$_Nonconst_traits@UCUnprovenValue_0059388f@@@std@@@2@PAU_Rb_tree_node_base@2@0ABUCUnprovenValue_0059388f@@0@Z); name-only change: the
//   same body, the placeholder types replaced by the proven ones.
// Model: the STLport 4.6 _tree.c body of stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, as the landed 0x0042CB08) in a
//   size TU with frame pointers; explicit instantiation emits the member as its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was CRetailTree_longkey_buy0059388f::Insert).
// Leaf: ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJPAVCComponent@NUISystem@@@2@0@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's inline _Construct (placement new of the pair copy) inside this unit's copy of _M_create_node: retail expands it
//   there (0x0059388F), plain VC7.1 /Os keeps it a call. The same flag as the rows of the other tree inserts have; the row's own function has the same bytes without it.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
namespace std {
template _Rb_tree<long, pair<const long, NUISystem::CComponent*>, _Select1st<pair<const long, NUISystem::CComponent*> >, less<long>, allocator<pair<const long, NUISystem::CComponent*> > >::iterator _Rb_tree<long, pair<const long, NUISystem::CComponent*>, _Select1st<pair<const long, NUISystem::CComponent*> >, less<long>, allocator<pair<const long, NUISystem::CComponent*> > >::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const pair<const long, NUISystem::CComponent*>&, _Rb_tree_node_base*);
}
