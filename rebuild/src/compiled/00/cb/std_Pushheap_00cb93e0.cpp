// std::__push_heap over (UID, persist info) pairs -- moves the hole up past every parent with a smaller UID and drops the value there
// Leaf: ??$__push_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@HU12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@HHU10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB93E0, 178 bytes, __fastcall (first ecx, holeIndex edx), `ret 20h`. Caller: __adjust_heap 0x00CB9FA0.
// Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).
// The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no __push_heap.
// Callees: CCharString::operator= 0x0099EFB0, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
template void __fastcall std::__push_heap<TEntry*, int, TEntry, TCompare>(TEntry*, int, int, TEntry, TCompare);
