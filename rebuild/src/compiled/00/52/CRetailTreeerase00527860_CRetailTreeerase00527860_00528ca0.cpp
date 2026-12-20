// std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CPersistedDeadEntity>, ...>::~_Rb_tree() -- STLport 4.6 _tree.h destructor: clear() inline
//   (when the tree holds nodes, _M_erase 0x00527860 on the root, then the header reset and the count zeroed), then the header node freed (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00528CA0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF17, R-B1-2 form): the tree type is the callee's, map<unsigned __int64, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> (see row
//   0x00527860). Retail holds two bodies over that callee that differ only in their rel32 call displacements, 0x00528CA0 and 0x00529D20: the tree's destructor
//   and the map's. Retail links without identical-COMDAT folding (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name; FableWin.pdb holds the ~map spelling (no address of ours); (b) $MAP has no name at
//   either address; (c) retail neighbours decide: this body directly follows the tree constructor 0x00528C60 (agree_std) and 0x00529D20 directly follows
//   map::map() 0x00529CE0 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00527860@@QAE@XZ over a local node model, shared with 0x00529D20 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "engine/NThingManager_CEntityRuntimePersistence.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>, std::_Select1st<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity> > >::~_Rb_tree();
