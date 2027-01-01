// std::__partial_sort over (UID, persist info) pairs -- a heap of the first part, every smaller later pair popped in, then sorted
// Leaf: ??$__partial_sort@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@U12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@000V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBBEB0, 123 bytes, __fastcall (first ecx, middle edx), `ret 0Ch`. Caller: __introsort_loop 0x00CBCA50.
// Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).
// The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no __partial_sort.
// Callees: __make_heap 0x00CBAAB0, CCharString copy constructor 0x0099EC30, __pop_heap 0x00CBA750, sort_heap 0x00CBB9D0.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
template void __fastcall std::__partial_sort<TEntry*, TEntry, TCompare>(TEntry*, TEntry*, TEntry*, TEntry*, TCompare);
