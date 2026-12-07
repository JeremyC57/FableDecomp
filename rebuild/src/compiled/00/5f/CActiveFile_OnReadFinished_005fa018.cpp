// std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::_M_clear() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ?_M_clear@?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FA018, 35 bytes, thiscall: `push ecx ; push esi ; mov esi,ecx ; mov edx,[esi+4] ;
//   mov ecx,[esi] ; lea eax,[esp+7] ; push eax ; call 0x005F9A7D ; mov esi,[esi] ; test esi,esi ; je ; push esi ; call free ; pop ecx ;
//   pop esi ; pop ecx ; ret` (size TU). Caller: vector<pair<long, CDefPointer<const CHeroAbilityDef> > >::operator= 0x005FA1BA (grow arm).
// Respell (agent DEF41, 2026-12-07; DEF40 NAME_FIXES): the landed 0x004EABC2 recipe (STLport 4.6 protected member, explicit instantiation on
//   stlport/fable_containers.h with the declaration-only __fastcall __destroy_aux, FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, and the
//   dispatch expanded, FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE). Was the shared made-up free __fastcall
//   ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z (catalog _global::StdList_Dtor_005fa018) whose callee bound the made-up
//   ?AutoTinyFinishRead_005f9a7d@@YIXPAX0PAD@Z; the __destroy_aux call now binds 0x005F9A7D's landed STLport self.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;

template void std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::_M_clear();
