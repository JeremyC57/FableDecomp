// std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::~vector() -- destroy the elements (the out-of-line __fastcall
//   std::__destroy_aux 0x005F9A7D: first in ecx, last in edx, the __false_type tag by reference), then free the storage (the null-tested free):
//   the destructor of CTCInventoryAbilities::Abilities (+0x160; ~CTCInventoryAbilities 0x005F3CFE).
// Leaf: ??1?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA0E7, 33 bytes: `push ecx ; push esi ; mov esi,ecx ; mov edx,[esi+4] ; mov ecx,[esi] ; lea eax,[esp+7] ;
//   push eax ; call 0x005F9A7D ; mov esi,[esi] ; test esi,esi ; je ; push esi ; call free ; pop ecx ; pop esi ; pop ecx ; ret` (size TU).
// Respell (agent DEF39, 2026-12-07, the 0x005F3CFE dtor): explicit instantiation on stlport/fable_containers.h with the declaration-only
//   __fastcall __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL; its self at 0x005F9A7D is that template spelling) and the dispatch
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE: /Os otherwise calls _Destroy out of line); was the made-up free
//   __fastcall ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z (catalog _global::StdList_Dtor_005fa0e7) whose callee bound the made-up
//   ?AutoTinyFinishRead_005f9a7d@@YIXPAX0PAD@Z. Element type: Ego_r.pdb CTCInventoryAbilities::Abilities; the dtor spelling is in FableWin.pdb
//   (one PDB).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
template std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::~vector();
