// std::_Push_heap(std::pair<unsigned long,C3DHelperPoint>* first, int hole, int top, std::pair<unsigned long,C3DHelperPoint> val, CKeyPairCompareLess<unsigned long,C3DHelperPoint> pred) -- percolate a CRC-keyed helper point up a max-heap ordered by the unsigned key
// Leaf: ??$__push_heap@PAU?$pair@KVC3DHelperPoint@@@std@@HU12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@HHU10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Flags: /Gr
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x00A31380, 144 bytes incl. int3 padding (/O2). Called from the landed
// _Adjust_heap @ 0x00A32440 (same instantiation).
// Shape: STLport `__push_heap` (catalog `_Push_heap`) (`hole > top` test, rotated loop) over a 20-byte element
// (`lea edx,[eax+eax*4]`): Ego_r.pdb C3DHelperPoint = C3DVector Position + long BoneIndex (16 bytes),
// so pair<unsigned long, C3DHelperPoint> is 20 bytes, as labelled. Assignment is the implicit
// five-dword copy (C3DVector has a memberwise user copy constructor but no user operator=); the key
// test is UNSIGNED (`jae`). /Gr: first=ecx, hole=edx; `ret 1Ch` = top + 20-byte pair + comparator.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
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
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__push_heap(TElem*, int, int, TElem, TLess);
