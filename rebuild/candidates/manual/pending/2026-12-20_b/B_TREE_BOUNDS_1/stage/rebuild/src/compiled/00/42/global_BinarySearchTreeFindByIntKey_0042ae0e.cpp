// std::_Rb_tree of map<NUISystem::CManager::EUsedKeys, long >::_M_lower_bound(const key_type&) const -- STLport 4.6 _tree.c
// Leaf: ?_M_lower_bound@?$_Rb_tree@W4EUsedKeys@CManager@NUISystem@@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@U?$_Select1st@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@U?$less@W4EUsedKeys@CManager@NUISystem@@@5@V?$allocator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@2@ABW4EUsedKeys@CManager@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042AE0E, thiscall `ret 4`; returns the node pointer.
// Identity: map<NUISystem::CManager::EUsedKeys, long> = NUISystem::CManager::Keys (Ego_r.pdb); callers: its operator[] 0x0042D201 and two lower_bound wrappers.
// Model: explicit instantiation of the shared stlport/fable_map.h member (form of landed 0x00CD28F4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "engine/NUISystem_CManager.h"
#pragma optimize("s", on)
template std::_Rb_tree_node<std::pair<NUISystem::CManager::EUsedKeys const, long > >* std::_Rb_tree<NUISystem::CManager::EUsedKeys, std::pair<NUISystem::CManager::EUsedKeys const, long >, std::_Select1st<std::pair<NUISystem::CManager::EUsedKeys const, long > >, std::less<NUISystem::CManager::EUsedKeys >, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long > > >::_M_lower_bound(NUISystem::CManager::EUsedKeys const&) const;
