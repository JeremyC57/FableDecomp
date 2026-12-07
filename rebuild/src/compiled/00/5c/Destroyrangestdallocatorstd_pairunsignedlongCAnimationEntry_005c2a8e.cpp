// std::__destroy_aux<NInventory::CCategory*>(CCategory* first, CCategory* last, const __false_type&) -- STLport range destroy: each
//   category's destructor in turn (NInventory::CCategory::~CCategory 0x005C2739, the implicit destructor, called directly)
// Leaf: ??$__destroy_aux@PAVCCategory@NInventory@@@std@@YIXPAVCCategory@NInventory@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2A8E, 27 bytes, __fastcall (first in ecx, last in edx, the tag reference on the stack,
//   `ret 4`); size-optimised TU.
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; jmp C ; L: mov ecx,esi ; call ??1CCategory ; add esi,2Ch ;
//   C: cmp esi,edi ; jne L ; pop edi ; pop esi ; ret 4
// Identity: the table binds this STLport spelling here (witness 0x00621A20); template structure (no PDB name set carries a
//   __destroy_aux<NInventory::CCategory*> spelling, as for __destroy_aux<NInventory::CItem*> 0x005C18C6). The 0x2C stride is
//   sizeof(NInventory::CCategory) (engine/CCategory.h, pinned). Callers: vector<NInventory::CCategory>::~vector 0x005C2C1F.
// Port (agent DEF44, 2026-12-07): from the made-up free ?_Destroy_range@@YIXPAUAnimPair@@0PAUAllocPair@@@Z (local AnimPair / AllocPair)
//   onto stlport/fable_containers.h's __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL, the 0x005C18C6 recipe) and the shared
//   NInventory::CCategory (engine/CCategory.h through the inventory header's ALL_ITEMS_CHAIN_PASS22). The TU instantiates CCategory's
//   implicit destructor as its pick-any 0x005C2739 copy; ~vector<NInventory::CItem> is declared as an explicit specialization so that copy
//   calls 0x005C1E30 out of line (as retail) and no vector<CItem> / CItem copy is emitted.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}
template void __fastcall std::__destroy_aux<NInventory::CCategory*>(NInventory::CCategory*, NInventory::CCategory*, const std::__false_type&);
