// std::__unguarded_insertion_sort_aux(pair<unsigned long,unsigned long>* first, pair<unsigned long,unsigned long>* last, pair<unsigned long,unsigned long>*, less<pair<unsigned long,unsigned long> > comp) -- insertion-sort pass with no lower-bound test: each pair sifted down to its lexicographic place
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KK@std@@U12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@00U?$less@U?$pair@KK@std@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B480, 67 bytes (+13 int3), `ret 8` (link-time __fastcall: first in
//   ecx, last in edx, the value-type tag pointer and the empty comparator on the stack). No callees.
// Callers: 0x00A6B6F7, 0x00A6BB8C, 0x00A6C0DC (the same TU's __final_insertion_sort / introsort helpers).
// Identity: the manifest's "InsertionSort_u64Pair" is descriptive. Element = std::pair<unsigned long, unsigned long>
//   under the default less<pair> (as the catalogued _Push_heap 0x00A6B1E0 / _Adjust_heap 0x00A6B4F0 of this TU).
// Shape: STLport `for (i = first; i != last; ++i) __unguarded_linear_insert(i, T(*i), comp);` with the linear insert
//   inlined: the value's two words ride in edi/ebp, next in eax, the slot being filled in esi.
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
template void __fastcall std::__unguarded_insertion_sort_aux(TElem*, TElem*, TElem*, TLess);
