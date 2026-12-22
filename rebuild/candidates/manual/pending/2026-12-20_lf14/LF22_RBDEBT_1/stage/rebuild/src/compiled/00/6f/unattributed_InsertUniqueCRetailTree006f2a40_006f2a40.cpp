// std::_Rb_tree<CThingCreatureBase*, pair<CThingCreatureBase* const, CAttackingCombatantInfo*> >::insert_unique(value_type const&) -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@2@@std@@_N@2@ABU?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F2A40, 180 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x006EC850 (CDefendingCombatantInfo::CCombatWheel::Init); 0x006ECEA0 (CCombatManager::SetupDefenderPlacementWheel) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?InsertUnique_CRetailTree_006f2a40@CRetailTree_006f2a40@@QAE?AUSPairIB@@ABUSValue@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingCreatureBase;
class CAttackingCombatantInfo;

template std::pair<std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*>, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> > >, bool> std::_Rb_tree<CThingCreatureBase*, std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*>, std::_Select1st<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> >, std::less<CThingCreatureBase*>, std::allocator<std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> > >::insert_unique(std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> const&);
