// std::_Rb_tree::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- (map<CThingCreatureBase*, CAttackingCombatantInfo*>) STLport 4.6 node insert
// Leaf: ?_M_insert@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2200, 191 bytes, thiscall, `ret 14h` (the hidden iterator result pointer, then x, y, &v, w).
// Identity (descriptive): its only caller is the insert_unique 0x006F2A40, used by CCombatWheel::PopulateCombatRings 0x006EC850 and CDefendingCombatantInfo::UpdateCombatState 0x006ECEA0 on a map with unsigned 4-byte keys and 4-byte values that no Ego_r.pdb member of those classes holds.
// Form: as row 0x00A21E80 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CThingCreatureBase;
class CAttackingCombatantInfo;
template std::_Rb_tree_iterator<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *>, std::_Nonconst_traits<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> > > std::_Rb_tree<CThingCreatureBase *, std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *>, std::_Select1st<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> >, std::less<CThingCreatureBase *>, std::allocator<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> > >::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> const &, std::_Rb_tree_node_base *);
