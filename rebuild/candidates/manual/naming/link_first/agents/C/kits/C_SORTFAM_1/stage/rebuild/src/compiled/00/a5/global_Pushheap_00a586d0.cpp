// _global::_Push_heap(float*, long, long, float, SFloatLess) -- heap sift-up over a float array (less-than, max-heap)
// Leaf: ??$__push_heap@PAMHMU?$less@M@std@@@std@@YIXPAMHHMU?$less@M@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A586D0, 72 bytes, `ret 0xc`.  No callees.
// Called by the landed _Adjust_heap @ 0x00A5A580 (same instantiation; its model is reused here).
// Label correction: the catalog pair<float,CCharString> label is propagated; the elements are 4-byte
// floats (the value is loaded onto the FPU once, `fld [esp+8]`, and compared in place with
// `fcom [parent] ; test ah,41h ; jne` = `parent < value`; the final drop is `fstp`).
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the float value and
// the empty std::less (4 + 4 + 4 = 0xc).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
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
typedef float TElem;
typedef std::less<float> TLess;
template void __fastcall std::__push_heap(TElem*, int, int, TElem, TLess);
