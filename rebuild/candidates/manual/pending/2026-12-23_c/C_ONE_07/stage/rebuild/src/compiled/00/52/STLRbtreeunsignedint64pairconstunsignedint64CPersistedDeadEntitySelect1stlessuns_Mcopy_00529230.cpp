// std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CPersistedDeadEntity>, _Select1st, less<unsigned __int64> >::_M_copy(_Rb_tree_node<value_type>* x, _Rb_tree_node<value_type>* p) -- STLport structural subtree copy of CEntityRuntimePersistence::PersistedDeadEntities: clone x under parent p, recurse into every right subtree and walk the left spine iteratively; returns the new subtree root
// Leaf: ?_M_copy@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529230, 180 bytes, `ret 8` (thiscall: x, p).
// Callees: _M_clone_node 0x00528930 (the out-of-line copy of the inline member: create + colour + null children;
//   manifest "CCreatureAction_NavToPos::Clone" is propagated), malloc 0x00BFEA0E (the inlined clone in the loop:
//   the 0x28-byte node), itself (the right subtrees).
// Callers: itself (0x00529259, 0x005292C9) and the tree's operator= / copy 0x0052A0D4.
// Label correction: catalogued as "CCreatureAction_TreeClone"; it is STLport `_Rb_tree::_M_copy` of
//   map<unsigned __int64, CPersistedDeadEntity> (the 0x28-byte nodes of the twin _M_insert 0x00529150).
// Layout: nodes = { _M_color (bool) +0, _M_parent +4, _M_left +8, _M_right +0xc, value +0x10 (UID key, then the
//   16-byte record) }.
// Shape: STLport 4.x `_M_copy` verbatim (the _STLP_TRY / _STLP_UNWIND(_M_erase(top)) pair compiles away without
//   exceptions); VC7.1 calls the out-of-line `_M_clone_node` for `top` and inlines the in-loop clone (its inline-once
//   band: one expansion, the other site calls the copy). `this` lives in the `push ecx` frame word (every callee-saved
//   register holds x, p/y, top); the colour byte goes through dl, the two null children share `xor ecx,ecx`.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_STLP_TREE_CLONE_NODE_PLAIN
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity CDeadEntityRecord;
typedef std::pair<const unsigned __int64, CDeadEntityRecord> CDeadEntityPair;
typedef std::_Rb_tree<unsigned __int64, CDeadEntityPair, std::_Select1st<CDeadEntityPair>, std::less<unsigned __int64>, std::allocator<CDeadEntityPair> > CDeadEntityTree;
template std::_Rb_tree_node<CDeadEntityPair>* CDeadEntityTree::_M_copy(std::_Rb_tree_node<CDeadEntityPair>* x, std::_Rb_tree_node<CDeadEntityPair>* p);
