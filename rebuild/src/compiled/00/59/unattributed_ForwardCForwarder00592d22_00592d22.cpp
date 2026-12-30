// std::__copy_ptrs<std::pair<long, long>*, std::pair<long, long>*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAU?$pair@JJ@std@@PAU12@@std@@YIPAU?$pair@JJ@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592D22, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy<std::pair<long, long>*, std::pair<long, long>*, int> 0x0059269B (landed).
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
typedef std::pair<long, long> CLongPair;
#pragma optimize("s", on)
namespace std {
template <> CLongPair* FABLE_FASTCALL __copy(CLongPair* first, CLongPair* last, CLongPair* result, const random_access_iterator_tag&, ptrdiff_t*);   // 0x0059269B
}
template CLongPair* FABLE_FASTCALL std::__copy_ptrs<CLongPair*, CLongPair*>(CLongPair*, CLongPair*, CLongPair*, const std::__false_type&);
