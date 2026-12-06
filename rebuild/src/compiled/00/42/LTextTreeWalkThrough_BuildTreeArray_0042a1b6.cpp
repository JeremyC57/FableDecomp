// std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, _Select1st<...>, less<unsigned long>, allocator<...> >::_M_erase(_Rb_tree_node*)
//   -- STLport 4.6 recursive subtree erase of the map<unsigned long, CUIState> tree (CComponent::States): erase the right subtree, take
//   the left child, free the node (CUIState is trivially destroyed; free 0x00BFEA14), continue left.
// Leaf: ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A1B6, 45 bytes (size TU, `ret 4`).
// Name fix (agent DEF21, 2026-12-06; landing def20_cp recipe step 1): retail ~CComponent (0x00532D90, call at 0x005330EA) erases its States
//   map through this address, and the /Os map<unsigned long, CUIState> clear 0x0042ABE1 (call at 0x0042ABEF; landed caller 0x0042CE7A binds
//   that clear's STLport spelling) is its only other caller; the junk LTextTreeWalkThrough::BuildTreeArray / Tree::BuildTreeArray stand-in
//   is replaced by stlport/fable_map.h + the shared engine/NUISystem_CUIState.h, explicit instantiation (precedent NF202, 0x00579D97).
//   STL instance names are in no PDB name set: descriptive-by-library (the repo STLport header spelling).
#pragma optimize("s", on)
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
namespace std {
template void _Rb_tree<unsigned long, pair<unsigned long const, NUISystem::CUIState>, _Select1st<pair<unsigned long const, NUISystem::CUIState> >, less<unsigned long>, allocator<pair<unsigned long const, NUISystem::CUIState> > >::_M_erase(_Rb_tree_node<pair<unsigned long const, NUISystem::CUIState> >*);
}
