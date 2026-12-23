// std::_Rb_tree of map<long, NUISystem::CComponent* >::_M_lower_bound(const key_type&) const -- STLport 4.6 _tree.c
// Leaf: ?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593375, thiscall `ret 4`; returns the node pointer.
// Identity: map<long, NUISystem::CComponent*>: its operator[] 0x005949C3 (CTCInventory::ItemsMenuEntries, Ego_r.pdb) and two lower_bound wrappers call it.
// Model: explicit instantiation of the shared stlport/fable_map.h member (form of landed 0x00CD28F4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
template std::_Rb_tree_node<std::pair<long const, NUISystem::CComponent* > >* std::_Rb_tree<long, std::pair<long const, NUISystem::CComponent* >, std::_Select1st<std::pair<long const, NUISystem::CComponent* > >, std::less<long >, std::allocator<std::pair<long const, NUISystem::CComponent* > > >::_M_lower_bound(long const&) const;
