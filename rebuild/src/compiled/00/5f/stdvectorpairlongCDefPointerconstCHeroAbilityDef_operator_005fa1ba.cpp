// std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::operator=(const vector& x) -- STLport 4.6 copy assignment of {key, def pointer} pairs: reallocate when x outgrows the capacity, else assign over the live elements and destroy the surplus, or assign the overlap and copy-construct the rest; size becomes x.size()
// Leaf: ??4?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FA1BA, 177 bytes, `ret 4` (thiscall, returns this); caller CTCInventoryAbilities::Copy
//   0x005F3DC6 (it assigns the Abilities member, retail +0x160).
// Port (agent DEF41, 2026-12-07; DEF40 NAME_FIXES / HELD): the row-local one-argument vector / pair / CDefPointer stand-ins are replaced by
//   stlport/fable_containers.h's _vector.c operator= (FABLE_RETAIL_STLP_VECTOR_C, the NF68 0x009F6890 recipe, as vector<NInventory::CItem>
//   0x005C1F42) over std::pair<long, CDefPointer<const CHeroAbilityDef> > (engine/CDefPointer.h, the landed ~vector 0x005FA0E7 form). The
//   self was ??4?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAEAAV01@ABV01@@Z (no allocator argument); the
//   spelling is now the STLport vector<T, allocator<T> > member (template structure; the landed callees 0x005F9A7D / 0x005FA0E7 carry the
//   same allocator form).
// Callees (out of line in retail): _M_allocate_and_copy<const pair*> 0x005F9A3C (thiscall; FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL),
//   _M_clear 0x005FA018 (FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL), the random-access __copy(first, last, result, const random_access_iterator_tag&,
//   int*) 0x005F8C63 (`__fastcall`, reached through the inline __copy_ptrs; FABLE_RETAIL_STLP_COPY_NOINLINE), __destroy_aux(first, last,
//   const __false_type&) 0x005F9A7D (`__fastcall`, declaration only: FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, the dispatch expanded:
//   FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE) and __uninitialized_copy 0x005F9132 (`__fastcall`, FABLE_STLP_OUTOFLINE_UNINIT_COPY).
// Shape: frame-pointer size TU (`sar 3` element counts, `leave`-free epilogue with `pop ebp`); x._M_finish in the dead `x` slot, the
//   tag temporaries in its high byte ([ebp+0Bh]); __copy's null distance pointer pushed once above the size() >= xlen test.
//   No `#pragma optimize("y", off)` (the old row's): the frame comes in size mode without it.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;

template std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >& std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::operator=(const std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >&);
