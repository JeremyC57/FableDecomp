// std::__adjust_heap over (UID, persist info) pairs -- moves the hole down to a leaf, then pushes the value up from there
// Leaf: ??$__adjust_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@HU12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@HHU10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Flags: /O2 /Oy /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB9FA0, __fastcall (first ecx, holeIndex edx), `ret 20h`. Callers: __pop_heap 0x00CBA750, __make_heap 0x00CBAAB0.
// Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).
// The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no __adjust_heap.
// Callees: CCharString::operator= 0x0099EFB0, its copy constructor 0x0099EC30 and destructor 0x0099EAE0, __push_heap 0x00CB93E0.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
template void FABLE_FASTCALL std::__adjust_heap<TEntry*, int, TEntry, TCompare>(TEntry*, int, int, TEntry, TCompare);
