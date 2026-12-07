// std::vector<NInventory::CCategory>::~vector() -- destroy the categories (the out-of-line __fastcall std::__destroy_aux 0x005C2A8E: first
//   in ecx, last in edx, the __false_type tag by reference), then free the storage (the null-tested free): the destructor of the
//   NInventory::CTCInventoryBase::Categories member (+0x20; ~CTCInventoryBase 0x005C00A0)
// Leaf: ??1?$vector@VCCategory@NInventory@@V?$allocator@VCCategory@NInventory@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2C1F, 35 bytes, thiscall, plain `ret`; size-optimised TU.
// Retail bytes:  push ecx ; push esi ; mov esi,ecx ; mov edx,[esi+4] ; mov ecx,[esi] ; lea eax,[esp+7] ; push eax ; call 0x005C2A8E ;
//   mov esi,[esi] ; test esi,esi ; je ; push esi ; call free ; pop ecx ; pop esi ; pop ecx ; ret
// Identity: FableWin.pdb ??1?$vector@VCCategory@NInventory@@V?$allocator@VCCategory@NInventory@@@std@@@std@@QAE@XZ (one PDB); the shape
//   is the landed ~vector<NInventory::CItem> 0x005C1E30 with the 0x2C element.
// Respell (agent DEF44, 2026-12-07): the 0x005C1E30 recipe. Explicit instantiation on stlport/fable_containers.h with the declaration-only
//   __fastcall __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL) and the dispatch expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
//   Element type NInventory::CCategory from the shared header. Was the made-up free __fastcall ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z
//   (catalog CActiveFile::OnReadFinished, a byte twin) whose callee bound the made-up ?AutoTinyFinishRead_005c2a8e@@YIXPAX0PAD@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
template std::vector<NInventory::CCategory>::~vector();
