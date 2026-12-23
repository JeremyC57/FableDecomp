// std::__partial_sort(pair<unsigned long, C3DDummyObject>* first, pair<unsigned long, C3DDummyObject>* middle, pair<unsigned long, C3DDummyObject>* last, pair<unsigned long, C3DDummyObject>*, CKeyPairCompareLess comp) -- heap-based partial sort of the dummy-object table: heapify [first, middle), pop every smaller later entry into it, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@KVC3DDummyObject@@@std@@U12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@000V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A34360, 177 bytes (+ int3 padding), `ret 0Ch` (__fastcall: first in ecx,
//   middle in edx, last, the value-type pointer and the empty comparator on the stack).
// Identity: the depth-limit fallback of the C3DMeshStats dummy-object introsort (0x38-byte family of 0x00A31320 /
//   0x00A32500 / 0x00A32CC0); the catalog's "swap<CDebugSphere>" is propagated. Callees: __make_heap @ 0x00A32CC0,
//   __adjust_heap(first, holeIndex, len, T value, comp) @ 0x00A32500, sort_heap @ 0x00A339A0.
// Element: pair<unsigned long, C3DDummyObject> (0x38 bytes; Ego_r.pdb C3DDummyObject = CMatrix3x4 Transform + long
//   BoneIndex), ordered by the unsigned key.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first,
//   middle, i, T(*i), comp, (int*)0); sort_heap(first, middle, comp);` -- here __pop_heap is inlined: its by-value T(*i)
//   is a frame local (pair copy constructor: key, `rep movsd` x13), `*result = *first` the 14-dword assignment, then
//   __adjust_heap(first, 0, middle - first, value, comp) re-copies the local into the argument area (divide by 56 via
//   0x92492493); middle spilled to the frame.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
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
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template void __fastcall std::__partial_sort(TElem*, TElem*, TElem*, TElem*, TLess);
