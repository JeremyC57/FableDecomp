// Original STLport tree erase-by-key; map reference passed into AssignAttackersToRing.
// Leaf: ?erase@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@@std@@QAEIABQAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F3340, 83 bytes, thiscall `ret 4`: STLport 4.6 _tree.c erase by key.
// Callees: equal_range 0x006F2810 (hidden pair result), std::__distance 0x006F03A0 (cdecl, the input-iterator loop), erase(first, last) 0x006F1CF0.
// Model: stlport/fable_map.h's own text, as the landed 0x00639590; erase(first, last) is only declared, its home is the address above.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0 is size code
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CThingCreatureBase; class CAttackingCombatantInfo;
namespace std { template<> void _Rb_tree<CThingCreatureBase*, pair<CThingCreatureBase* const, CAttackingCombatantInfo*>, _Select1st<pair<CThingCreatureBase* const, CAttackingCombatantInfo*> >, less<CThingCreatureBase*>, allocator<pair<CThingCreatureBase* const, CAttackingCombatantInfo*> > >::erase(iterator, iterator); }   // 0x006F1CF0
template size_t std::_Rb_tree<CThingCreatureBase*, std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*>, std::_Select1st<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> >, std::less<CThingCreatureBase*>, std::allocator<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> > >::erase(CThingCreatureBase* const&);
