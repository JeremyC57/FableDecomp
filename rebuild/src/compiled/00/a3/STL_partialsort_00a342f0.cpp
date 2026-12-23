// std::__partial_sort(pair<unsigned long, C3DHelperPoint>* first, pair<unsigned long, C3DHelperPoint>* middle, pair<unsigned long, C3DHelperPoint>* last, pair<unsigned long, C3DHelperPoint>*, CKeyPairCompareLess comp) -- heap-based partial sort of the helper-point table: heapify [first, middle), pop every smaller later entry into it, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@000V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A342F0, 110 bytes (+ int3 padding), `ret 0Ch` (__fastcall: first in ecx,
//   middle in edx, last, the value-type pointer and the empty comparator on the stack).
// Identity: the depth-limit fallback of the C3DMeshStats helper-point introsort (20-byte family of 0x00A31280 / 0x00A329B0 /
//   0x00A32C20); the catalog's "Heap_PartialSort_Pair" is descriptive. Callees: __make_heap @ 0x00A32C20 (landed),
//   __pop_heap(first, last, result, T value, comp, int*) @ 0x00A32B50, sort_heap @ 0x00A338C0.
// Element: pair<unsigned long, C3DHelperPoint> (Ego_r.pdb C3DHelperPoint = C3DVector Position + long BoneIndex; C3DVector has
//   a user copy constructor, the landed 0x00A32440 / 0x00A32C20 model), so the by-value copy is five dword moves.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first,
//   middle, i, T(*i), comp, (int*)0); sort_heap(first, middle, comp);` -- make_heap inlined to __make_heap with null
//   value-type and distance pointers, comp in ebp, the copy built straight in the argument area.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__partial_sort(TElem*, TElem*, TElem*, TElem*, TLess);
