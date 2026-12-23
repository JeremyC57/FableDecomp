// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x00527860 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00528340, 51 bytes.
// Type: that of the landed callee 0x00527860. Pair with 0x00528B40, the same bytes over the same callee in one unit: the lower address is
//   _Rb_tree::clear, the higher the container's clear (EXTRA_RULES, ruling corrected 2026-12-23). STLport instances are in no PDB name set:
//   descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity >, std::_Select1st<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity > > >::clear();
