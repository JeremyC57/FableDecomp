// void __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, class NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>, struct std::_Select1st<struct std::pair<unsigned __int64 const, class NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, class NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00528B40
// Name: calls the landed _M_erase of this tree at 00527860; the other clear of this tree is 00528b40 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00527860 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00527860 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity >, std::_Select1st<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity > > >::clear();
