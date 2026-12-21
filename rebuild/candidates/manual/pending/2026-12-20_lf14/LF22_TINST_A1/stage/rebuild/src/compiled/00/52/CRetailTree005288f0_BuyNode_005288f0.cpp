// protected: struct std::_Rb_tree_node<struct std::pair<unsigned __int64 const, class NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>> * __thiscall std::_Rb_tree<unsigned __int64, struct
// Leaf: ?_M_create_node@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@ABU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005288F0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00529150 (NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>>>::_M_insert) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?BuyNode@CRetailTree_005288f0@@QAEPAUSNode_005288f0@@ABUSValue_005288f0@@@Z.
// Model: the caller 0x00529150's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_node<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> > * std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>, std::_Select1st<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> > >::_M_create_node(std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> const &);
