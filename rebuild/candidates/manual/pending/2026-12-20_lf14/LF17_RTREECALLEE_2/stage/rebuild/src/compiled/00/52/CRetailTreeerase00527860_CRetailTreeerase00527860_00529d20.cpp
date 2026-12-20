// std::map<unsigned __int64, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>::~map() -- STLport 4.6 container destructor: the member tree's
//   ~_Rb_tree inline (clear(): _M_erase 0x00527860 on the root when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529D20, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF17, R-B1-2 form): map<unsigned __int64, CPersistedDeadEntity> (Ego_r CEntityRuntimePersistence::PersistedDeadEntities), whose tree's _M_erase is
//   0x00527860; the spelling is in FableWin.pdb (one PDB name set). Twin of 0x00528CA0 (the tree destructor). Order: this body directly follows map::map()
//   0x00529CE0 (agree_pdb).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00527860@@QAE@XZ over a local node model, shared with 0x00528CA0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/NThingManager_CEntityRuntimePersistence.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned __int64, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>::~map();
