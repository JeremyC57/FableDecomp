// std::vector<NInventory::CItem>::~vector() -- destroy the elements (the out-of-line __fastcall std::__destroy_aux 0x005C18C6: first in ecx,
//   last in edx, the __false_type tag by reference), then free the storage (the null-tested free): the destructor of the
//   NInventory::CTCInventoryBase::ConfiscatedItems member (+0xAC; ~CTCInventoryBase 0x005C00A0), of NInventory::CCategory::ItemsInCategory
//   (~CCategory 0x005C2739) and of the vector<CItem> locals of ConfiscateAllItems 0x005BFA8E / Copy 0x005BFB96 / OnSerialise 0x005BFD5E.
// Leaf: ??1?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C1E30, 35 bytes: `push ecx ; push esi ; mov esi,ecx ; mov edx,[esi+4] ; mov ecx,[esi] ; lea eax,[esp+7] ;
//   push eax ; call 0x005C18C6 ; mov esi,[esi] ; test esi,esi ; je ; push esi ; call free ; pop ecx ; pop esi ; pop ecx ; ret` (size TU).
// Respell (agent DEF40, 2026-12-07; DEF39 NAME_FIXES): the 0x005FA0E7 recipe. Explicit instantiation on stlport/fable_containers.h with the
//   declaration-only __fastcall __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL; the landed 0x005C1ECC already binds
//   ??$__destroy_aux@PAVCItem@NInventory@@@std@@... at 0x005C18C6) and the dispatch expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE:
//   /Os otherwise calls _Destroy out of line). Element type NInventory::CItem from the shared header (FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED,
//   Ego_r.pdb 0x14 bytes). Was the made-up free __fastcall ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z (catalog
//   _global::StdList_Dtor_005c1e30) whose callee bound the made-up ?Consume_005c18c6@@YIXPAX0PAD@Z. The spelling is the tracker's pdb_spelling
//   for the address (a PDB name set) and the one the landed ~CCategory 0x005C2739 and OnSerialise 0x005BFD5E bind here.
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
template std::vector<NInventory::CItem>::~vector();
