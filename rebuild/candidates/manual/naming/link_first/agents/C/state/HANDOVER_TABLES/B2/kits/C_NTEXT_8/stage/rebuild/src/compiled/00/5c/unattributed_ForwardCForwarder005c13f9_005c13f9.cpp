// std::__copy_ptrs<NInventory::CItem*, NInventory::CItem*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C13F9, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy<NInventory::CItem*, NInventory::CItem*, int> 0x005C12FA (landed).
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NInventory { class CItem; }
#pragma optimize("s", on)
namespace std {
template <> NInventory::CItem* FABLE_FASTCALL __copy(NInventory::CItem* first, NInventory::CItem* last, NInventory::CItem* result, const random_access_iterator_tag&, ptrdiff_t*);   // 0x005C12FA
}
template NInventory::CItem* FABLE_FASTCALL std::__copy_ptrs<NInventory::CItem*, NInventory::CItem*>(NInventory::CItem*, NInventory::CItem*, NInventory::CItem*, const std::__false_type&);
