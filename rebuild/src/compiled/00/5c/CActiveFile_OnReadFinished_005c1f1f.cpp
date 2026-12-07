// std::vector<NInventory::CItem>::_M_clear() -- STLport: destroy every element (the out-of-line __fastcall __destroy_aux 0x005C18C6), then
//   give the buffer back (the allocator's inline `if (p) free(p)`)
// Leaf: ?_M_clear@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1F1F, 35 bytes, thiscall plain `ret`; size-optimised TU.
// Retail bytes:  push ecx ; push esi ; mov esi,ecx ; mov edx,[esi+4] ; mov ecx,[esi] ; lea eax,[esp+7] ; push eax ; call __destroy_aux ;
//   mov esi,[esi] ; test esi,esi ; je E ; push esi ; call free ; pop ecx ; E: pop esi ; pop ecx ; ret
// Identity: the table already binds ?_M_clear@?$vector@VCItem@NInventory@@...@IAEXXZ here (witness 0x005C276C _M_insert_overflow, the landed
//   STLport self); its other caller is vector<NInventory::CItem>::reserve 0x005C2013. Template structure (STLport 4.6 protected _M_clear of
//   vector<NInventory::CItem>); in no PDB name set (STLport member of a template instance).
// Port (agent DEF43, 2026-12-07; DEF41 NAME_FIXES 005c1f1f): from the generated stand-in ?_M_clear@CRetailVector20@@QAEXXZ (manifest label
//   StdList_Dtor) onto stlport/fable_containers.h's vector and the shared NInventory::CItem, with the 0x005C1E30 ~vector macro set
//   (__destroy_aux declared __fastcall and out of line, the _Destroy / __destroy dispatch expanded). The made-up ?DestroyRange20@@ binder goes.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"

template void std::vector<NInventory::CItem>::_M_clear();
