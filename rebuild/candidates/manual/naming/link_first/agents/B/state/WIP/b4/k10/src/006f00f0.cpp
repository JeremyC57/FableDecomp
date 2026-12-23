// std map<CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F00F0, 79 bytes.
// Identity: only caller insert_unique 006f2940 (landed, binds this name); Ego_r layout CCombatManager.RegisteredCombatSequences
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
class CCombatSequenceBase;
class CThingCreatureBase;
template std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&) >, std::_Nonconst_traits<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&) > > >& std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&) >, std::_Nonconst_traits<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&) > > >::operator--();
