// std::__unguarded_partition(pair<unsigned long,unsigned long>* first, pair<unsigned long,unsigned long>* last, pair<unsigned long,unsigned long> pivot, less<pair<unsigned long,unsigned long> > comp) -- quicksort partition of the pairs around a by-value pivot; returns the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@KK@std@@U12@U?$less@U?$pair@KK@std@@@2@@std@@YIPAU?$pair@KK@0@PAU10@0U10@U?$less@U?$pair@KK@std@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B420, 87 bytes (+9 int3), `ret 0Ch` (link-time __fastcall: first in
//   ecx, last in edx, the 8-byte pivot and the empty comparator on the stack). No callees.
// Caller: 0x00A6BF6E, the same TU's __introsort_loop (catalogued "QuickSort_Introsort_u64Pair" 0x00A6C080 family).
// Identity: the manifest's "QuickSort_Partition_u64Pair" is descriptive. Element = std::pair<unsigned long, unsigned
//   long> under the default less<pair> (as the catalogued _Push_heap 0x00A6B1E0 / _Adjust_heap 0x00A6B4F0 of this TU).
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- the pivot words stay in edi/ebx, the
//   inlined __iter_swap temporary in ecx/esi.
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
template TElem* __fastcall std::__unguarded_partition(TElem*, TElem*, TElem, TLess);
