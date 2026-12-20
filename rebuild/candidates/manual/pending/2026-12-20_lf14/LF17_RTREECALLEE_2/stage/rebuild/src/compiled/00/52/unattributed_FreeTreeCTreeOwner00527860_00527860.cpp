// std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>, ...>::_M_erase(node*) -- STLport 4.6 _tree.c:
//   the recursive node free of map<unsigned __int64, CPersistedDeadEntity> (recurse right, remember left, trivial value, free the node 0x00BFEA14, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00527860, 51-byte trivial-value shape; called by CEntityRuntimePersistence::Clear 0x005236F0 and
//   ~CEntityRuntimePersistence 0x0052C4B0 (both on this+0x18), the tree's two clear() shapes 0x00528340 / 0x00528B40, the tree's operator= 0x0052A070,
//   its own recursion and the pair 0x00528CA0 / 0x00529D20.
// Identity (LF17, EXTRA_RULES "Tree-dtor pairs over a stand-in _M_erase callee"): the map<unsigned __int64, CPersistedDeadEntity> tree, fixed by (1) Ego_r.pdb
//   CEntityRuntimePersistence's only map member PersistedDeadEntities (+32 in Ego_r; +0x18 in retail, whose CArray is 12 bytes), which Clear (agree_pdb) and the
//   destructor free through this body; (2) the pair of destructors that call it: 0x00528CA0 directly follows ??0?$_Rb_tree<u64, pair<const u64, CPersistedDeadEntity>..>
//   0x00528C60 (agree_std) and 0x00529D20 directly follows ??0?$map<u64, CPersistedDeadEntity> 0x00529CE0 (agree_pdb; its ~map is in FableWin.pdb).
//   STLport member name _M_erase; no PDB name set holds this instance's name (descriptive_names line). The body shape is shared by every trivially
//   destructible tree (no ICF in retail), so the type rests on the callers, not the bytes.
// Was the stand-in ?FreeTree_CTreeOwner_00527860@CTreeOwner_00527860@@QAEXPAUSNode@@@Z over a local node model.
#define FABLE_RETAIL_STLP_MAP
#include "engine/NThingManager_CEntityRuntimePersistence.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>, std::_Select1st<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> > >::_M_erase(std::_Rb_tree_node<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> >*);
