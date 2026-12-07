// std::vector<NInventory::CItem>::reserve(size_type n) -- STLport 4.6 reserve: when the capacity is below n, take the old size, then either
//   _M_allocate_and_copy + _M_clear (storage exists) or the allocator's allocate(n, 0), and set start / finish / end of storage
// Leaf: ?reserve@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2013, 115 bytes, thiscall `ret 4`; frame-pointer size TU (`push 14h ; pop edi` for the
//   20-byte element's `idiv`, the old size in the frame word, `&_M_end_of_storage` kept in ebx).
// Callees: _M_allocate_and_copy<NInventory::CItem*> 0x005C10F7, _M_clear 0x005C1F1F, std::allocator<NInventory::CItem>::allocate 0x005C0436.
//   Only caller: NInventory::CTCInventoryBase::ConfiscateItems 0x005BFB01 (reserves size() + n).
// Identity: Ego_r.pdb + FableWin.pdb ?reserve@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXI@Z.
// Port (agent DEF44, 2026-12-07; DEF43 HELD / NAME_FIXES 005c1f1f): from the made-up ?reserve@CRetailVector20@@QAEXK@Z (a local 20-byte
//   stand-in whose calls bound the made-up ?_M_allocate_and_copy@CRetailVector20@@, ?_M_clear@CRetailVector20@@ and ?allocate@CAllocProxy20@@)
//   onto stlport/fable_containers.h's reserve with the shared NInventory::CItem, explicitly instantiated. No header change: the body is the
//   existing FABLE_RETAIL_STLP_VECTOR_RESERVE + _RESERVE_ALLOCATE_AND_COPY opt-in (the 0x0077E580 form; DEF43's "no body" note predates
//   reading that block); _M_allocate_and_copy and _M_clear are declaration only (ALLOCATE_COPY_DECL, CLEAR_DECL: retail calls them) and
//   allocate is declared as an explicit specialization. Every call binds its target's self / existing table spelling. Matched on the first
//   compile.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> NInventory::CItem* allocator<NInventory::CItem>::allocate(size_t n, const void* hint);
}
template void std::vector<NInventory::CItem>::reserve(size_type);
