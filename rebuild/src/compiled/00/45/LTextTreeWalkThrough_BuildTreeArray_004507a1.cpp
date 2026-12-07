// std::_Rb_tree<unsigned long, pair<const unsigned long, long>, _Select1st<..>, less<unsigned long>, allocator<..> >::_M_erase(_Rb_tree_node*) --
//   STLport 4.6 _tree.c: erase a subtree without rebalancing (recurse right, destroy and free the node, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKJ@std@@@2@@Z
// Respell (agent DEF47, 2026-12-07, DEF46 NAME_FIXES): was the made-up ?BuildTreeArray@CTreeWalk@@QAEXPAVTreeNode@@@Z (row-local class).
//   Template structure: the spelling the landed CVertexGroupBlock-family rows already bind here; its callers clear 0x00451046 and the
//   map<unsigned long, long> members (Ego_r.pdb) are this tree. The 45-byte size-optimised body is the copy the cv opt-in keeps (pk EQ).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004507A1, 45 bytes, `ret 4`; size-optimised TU.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std {
template void _Rb_tree<unsigned long, pair<unsigned long const, long>, _Select1st<pair<unsigned long const, long> >, less<unsigned long>, allocator<pair<unsigned long const, long> > >::_M_erase(_Rb_tree_node<pair<unsigned long const, long> >*);
} // namespace std
