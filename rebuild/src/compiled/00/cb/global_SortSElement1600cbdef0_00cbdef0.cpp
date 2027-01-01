// std::sort over the (UID, active entity script) pairs of CScriptBase::EntityScripts -- introsort to depth 2*lg(n), then the final insertion sort
// Leaf: ??$sort@PAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@std@@YIXPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@0V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBDEF0, 115 bytes, __fastcall (first ecx, last edx), `ret 4`. Callers: CScriptBase::OnScriptedEntityActivated 0x00CB8960, Sort 0x00CBDFD0, Update 0x00CBE010.
// Map: CScriptBase::EntityScripts, CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (Ego_r.pdb), 16-byte entries.
// Callees: __introsort_loop 0x00CBD700, __insertion_sort 0x00CBCF20, __unguarded_insertion_sort_aux 0x00CBB270.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CActiveEntityScriptBase;

typedef CCountedPointer<CActiveEntityScriptBase> TScript;
typedef std::pair<unsigned __int64, TScript> TEntry;
typedef CKeyPairCompareLess<unsigned __int64, TScript> TCompare;
template void __fastcall std::sort<TEntry*, TCompare>(TEntry*, TEntry*, TCompare);
