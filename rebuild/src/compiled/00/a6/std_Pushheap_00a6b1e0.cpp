// std::_Push_heap(std::pair<unsigned long,unsigned long>* first, int hole, int top, std::pair<unsigned long,unsigned long> val, std::less<std::pair<unsigned long,unsigned long> > pred) -- percolate a pair up a max-heap ordered by pair operator<
// Leaf: ??$__push_heap@PAU?$pair@KK@std@@HU12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@HHU10@U?$less@U?$pair@KK@std@@@0@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x00A6B1E0, 87 bytes (/O2, rotated loop).
// STLport `__push_heap` (catalog `_Push_heap`) with the default `less<pair>` predicate: the lexicographic
// `a.first < b.first || !(b.first < a.first) && a.second < b.second` gives the unsigned
// `cmp edi,edx ; ja move ; jb done` on the unsigned key and the unsigned `cmp [..+4],ebp ; jae done`
// on the second word. /Gr: first=ecx, hole=edx; `ret 10h` = top + 8-byte pair + empty predicate.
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
template void __fastcall std::__push_heap(TElem*, int, int, TElem, TLess);
