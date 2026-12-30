// std::_Rb_tree::_M_insert(x, y, value, hint) -- Link a new node and rebalance the tree.
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2110.
// Form: as row 0x007ACF70 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
class CCharString;
class CCombatSequenceBase;
class CThingCreatureBase;
template std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>, std::_Nonconst_traits<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> > > std::_Rb_tree<CCharString, std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>, std::_Select1st<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> > >::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)> const &, std::_Rb_tree_node_base *);
