// std::vector<NInventory::CItem>::operator=(const vector& x) -- STLport 4.6 copy assignment for inventory items: reallocate and copy when x outgrows the capacity, else assign over the live items and destroy the surplus, or assign the overlap and copy-construct the rest; size becomes x.size()
// Leaf: ??4?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe @ 0x005C1F42, 209 bytes, `ret 4` (thiscall, returns this). Callers: NInventory::CCategory::operator= 0x006255B0
//   (ItemsInCategory) and NInventory::CTCInventoryBase::Copy 0x005BFB96 (ConfiscatedItems).
// Port (agent DEF41, 2026-12-07; DEF40 NAME_FIXES): the row-local CInvItem / CItemVector / __false_type stand-ins are replaced by
//   stlport/fable_containers.h's _vector.c operator= (FABLE_RETAIL_STLP_VECTOR_C, the NF68 0x009F6890 recipe) over NInventory::CItem from
//   the shared header (FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED, Ego_r.pdb 0x14 bytes). Was the made-up ??4CItemVector@@QAEAAU0@ABU0@@Z;
//   the spelling is the STLport member of the Ego_r.pdb types of ConfiscatedItems / ItemsInCategory (template structure).
// Callees (all out of line in retail, each spelling the callee's landed self or table binding): _M_allocate_and_copy<const CItem*>
//   0x005C144A (thiscall; FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL), _M_clear 0x005C1F1F (FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL),
//   the random-access __copy(first, last, result, const random_access_iterator_tag&, int*) 0x005C132C (`__fastcall`, reached through the
//   inline __copy_ptrs; FABLE_RETAIL_STLP_COPY_NOINLINE), __destroy_aux(first, last, const __false_type&) 0x005C18C6 (`__fastcall`,
//   declaration only: FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, the _Destroy / __destroy dispatch expanded:
//   FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE) and __uninitialized_copy 0x005C10CC (`__fastcall`, FABLE_STLP_OUTOFLINE_UNINIT_COPY).
// Shape: frame-pointer size TU (`idiv` by 0x14, `leave`); xlen in the dead `x` slot ([ebp+8]), x._M_finish in the `push ecx` word, the
//   tag temporaries in the high byte of that slot ([ebp+0Bh]); __copy's null distance pointer pushed once above the size() >= xlen test.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"

template std::vector<NInventory::CItem>& std::vector<NInventory::CItem>::operator=(const std::vector<NInventory::CItem>&);
