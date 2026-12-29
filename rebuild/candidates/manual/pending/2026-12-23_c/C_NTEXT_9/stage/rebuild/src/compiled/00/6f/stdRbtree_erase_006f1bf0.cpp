// std::_Rb_tree::erase(iterator __first, iterator __last) -- (map<unsigned __int64, CThingCreatureBase*>) erase a range: the whole tree is a clear(), else node by node
// Leaf: ?erase@?$_Rb_tree@_KU?$pair@$$CB_KPAVCThingCreatureBase@@@std@@U?$_Select1st@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F1BF0, 189 bytes, thiscall, `ret 8`.
// Identity (probable): its only caller is 0x006F3200, an erase(const unsigned __int64&) (bound with the stand-in CAttackerMap) called by CCombatManager::DeregisterAttackingCombatant 0x006ED510; the trivially destroyed value matches CDefendingCombatantInfo::Attackers, map<unsigned __int64, CThingCreatureBase*> (Ego_r.pdb; CCombatManager::Combatants holds CCombatantInfo records).
// Callees: this tree's _M_erase(_Rb_tree_node*) 0x006EFC70, std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (cdecl),
//   free 0x00BFEA14.
// Shape (family M118, representative 0x00528EF0): STLport 4.6 `if (__first._M_node == _M_leftmost() && __last._M_node ==
//   _M_header._M_data) clear(); else while (__first != __last) erase(__first++);` -- clear() inline (`if (_M_node_count != 0)
//   { _M_erase(_M_root()); _M_leftmost() = _M_header; _M_root() = 0; _M_rightmost() = _M_header; _M_node_count = 0; }`),
//   _M_increment inline in the post-increment, erase(iterator) as in family M063 with a trivial value destructor.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "stlport/fable_map.h"
class CThingCreatureBase;
template void std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CThingCreatureBase*>, std::_Select1st<std::pair<const unsigned __int64, CThingCreatureBase*> >, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, CThingCreatureBase*> > >::erase(std::_Rb_tree_iterator<std::pair<const unsigned __int64, CThingCreatureBase*>, std::_Nonconst_traits<std::pair<const unsigned __int64, CThingCreatureBase*> > >, std::_Rb_tree_iterator<std::pair<const unsigned __int64, CThingCreatureBase*>, std::_Nonconst_traits<std::pair<const unsigned __int64, CThingCreatureBase*> > >);
