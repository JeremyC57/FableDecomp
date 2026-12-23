// std::__destroy_aux<NInventory::CItem*>(CItem* first, CItem* last, const __false_type&) -- STLport range destroy: each element's destructor
//   in turn (retail: NInventory::CItem's scalar deleting destructor 0x005C1390 with flag 0, the implicit ~CItem)
// Leaf: ??$__destroy_aux@PAVCItem@NInventory@@@std@@YIXPAVCItem@NInventory@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C18C6, 29 bytes, __fastcall (first in ecx, last in edx, the tag reference on the stack,
//   `ret 4`); size-optimised TU.
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; jmp C ; L: push 0 ; mov ecx,esi ; call ??_GCItem ; add esi,14h ;
//   C: cmp esi,edi ; jne L ; pop edi ; pop esi ; ret 4
// Identity: the table binds this STLport spelling here (witness 0x005C1ECC erase; runs/ia binds it too). Template structure; T3 nf409
//   (respell). Callers: vector<NInventory::CItem>::_M_clear 0x005C1F1F, erase 0x005C1ECC, ~vector 0x005C1E30.
// Port (agent DEF43, 2026-12-07; DEF41 NAME_FIXES 005c18c6, T3 nf409): from the made-up free ?Destroy_range_flash@@YIXPAUCFlash@@0PAUAllocTag@@@Z
//   (local CFlash) onto stlport/fable_containers.h's __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL: the body visible, the
//   out-of-line __fastcall COMDAT) and the shared NInventory::CItem with its implicit destructor (FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN, the
//   0x005C1390 ??_GCItem form): VC7.1 calls the scalar deleting destructor with 0 for `p->~CItem()`. The made-up ?Dtor_005c1390@CFlash@@ call
//   now binds ??_GCItem@NInventory@@QAEPAXI@Z (0x005C1390's landed self).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // ~CCountedPointer<CPerItemData> calls ReleaseData 0x005C04BF, as retail
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"

template void __fastcall std::__destroy_aux<NInventory::CItem*>(NInventory::CItem*, NInventory::CItem*, const std::__false_type&);
