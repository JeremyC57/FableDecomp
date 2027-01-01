// Leaf: ??$__pop_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@U12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@H@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@00U10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@PAH@Z
// std::__pop_heap over (UID, persist info) pairs -- *result = *first, then the value is sifted down from the root
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA750, 137 bytes, __fastcall (first ecx, last edx), `ret 24h`. Callers: __partial_sort 0x00CBBEB0, sort_heap 0x00CBB9D0.
// Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).
// The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no __pop_heap.
// Callees: CCharString::operator= 0x0099EFB0, its copy constructor 0x0099EC30 and destructor 0x0099EAE0, __adjust_heap 0x00CB9FA0.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
template void FABLE_FASTCALL std::__pop_heap<TEntry*, TEntry, TCompare, int>(TEntry*, TEntry*, TEntry*, TEntry, TCompare, int*);
