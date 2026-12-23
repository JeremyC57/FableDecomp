// std::__partial_sort(pair<unsigned long,unsigned long>* first, pair<unsigned long,unsigned long>* middle, pair<unsigned long,unsigned long>* last, pair<unsigned long,unsigned long>*, less<pair<unsigned long,unsigned long> > comp) -- heap-select the smallest (middle - first) pairs into [first, middle) and heap-sort them
// Leaf: ??$__partial_sort@PAU?$pair@KK@std@@U12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@000U?$less@U?$pair@KK@std@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6BBB0, 119 bytes, `ret 0Ch` (link-time __fastcall: first in ecx,
//   middle in edx, last, the value-type tag pointer and the empty comparator on the stack).
// Callees: 0x00A6B780 std::__make_heap(first, last, comp, T*, ptrdiff_t*) (the two null tag pointers are the
//   `push 0 ; push 0`), 0x00A6B4F0 std::__adjust_heap(first, hole, len, val, comp) (catalogued _Adjust_heap of
//   pair<unsigned long,unsigned long>), 0x00A6B990 std::sort_heap(first, last, comp).
// Callers: 0x00A6BDFC, 0x00A6BFAC (the same TU's partial_sort / introsort depth-limit fallback).
// Identity: the manifest's "HeapSort_PartialSort_u64PairLarge" is descriptive. Element = std::pair<unsigned long,
//   unsigned long> under the default less<pair> (unsigned `ja/jb` on first, `jae` on second).
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, T(*i), comp, (ptrdiff_t*)0); sort_heap(first, middle, comp);` with make_heap's
//   front end and __pop_heap (`*result = *first; __adjust_heap(first, 0, last - first, val, comp)`) inlined; the
//   value copy T(*i) is taken before the `*i = *first` store (its words in ecx/edx) and rebuilt in the argument area.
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
template void __fastcall std::__partial_sort(TElem*, TElem*, TElem*, TElem*, TLess);
