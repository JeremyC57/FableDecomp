// Leaf: ??$sort_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// std::sort_heap over (UID, persist info) pairs -- pops the root to the back until one element is left
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBB9D0, 135 bytes, __fastcall (first ecx, last edx), `ret 4`. Caller: __partial_sort 0x00CBBEB0.
// Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).
// The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no sort_heap of this form.
// Callees: CCharString copy constructor 0x0099EC30, __pop_heap 0x00CBA750.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
template void __fastcall std::sort_heap<TEntry*, TCompare>(TEntry*, TEntry*, TCompare);
