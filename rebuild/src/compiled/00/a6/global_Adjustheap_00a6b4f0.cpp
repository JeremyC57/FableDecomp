// _global::_Adjust_heap(std::pair<unsigned long,unsigned long>*, long, long, std::pair<unsigned long,unsigned long>, std::less<pair>) -- Dinkumware heap sift-down of (unsigned long, unsigned long) pairs under the lexicographic std::pair operator<, then _Push_heap @ 0x00A6B1E0
// Leaf: ??$__adjust_heap@PAU?$pair@KK@std@@HU12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@HHU10@U?$less@U?$pair@KK@std@@@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00a6b4f0, 122 bytes.
// Callee: 0x00A6B1E0 _Push_heap (same instantiation).  first in ecx, hole in edx (link-time
// __fastcall); bottom, the pair by value (built in its slot by the pair's user copy constructor:
// `sub esp,8 ; mov eax,esp`) and the empty std::less<> (4-byte slot) follow (`ret 10h`).
// Shape: the child test is Dinkumware's pair operator<
//   `x.first < y.first || (!(y.first < x.first) && x.second < y.second)`:
// UNSIGNED `cmp left,right ; ja dec ; jb skip` on the first, then an unsigned `jae` on the
// second.  Matches the label pair<unsigned long,unsigned long> exactly.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
typedef std::pair<unsigned long, unsigned long> TElem;
typedef std::less<TElem> TLess;
template void __fastcall std::__adjust_heap(TElem*, int, int, TElem, TLess);
