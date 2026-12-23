// std::__adjust_heap(pair<unsigned long, C3DDummyObject>* first, int holeIndex, int len, pair<unsigned long, C3DDummyObject> val, CKeyPairCompareLess comp) -- heap sift-down for the dummy-object table: move the larger child up until the hole reaches the bottom, then push val back up from there
// Leaf: ??$__adjust_heap@PAU?$pair@KVC3DDummyObject@@@std@@HU12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@HHU10@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32500, 151 bytes (+ int3 padding), `ret 40h` (__fastcall: first in ecx,
//   holeIndex in edx, then len, the 0x38-byte value and the empty comparator on the stack).
// Identity: called by __make_heap 0x00A32CC0 and __partial_sort 0x00A34360 (the inlined __pop_heap) of the C3DMeshStats
//   dummy-object sort; the catalog's "_Adjust_heap<CDebugBox*,int,CDebugBox>" is propagated. Callee: __push_heap(first,
//   holeIndex, topIndex, val, comp) @ 0x00A31410. The 20-byte twin is the landed 0x00A32440.
// Element: pair<unsigned long, C3DDummyObject> (0x38 bytes; Ego_r.pdb C3DDummyObject = CMatrix3x4 Transform + long
//   BoneIndex), ordered by the unsigned key (`jae`).
// Shape: SGI `topIndex = holeIndex; secondChild = 2 * holeIndex + 2; while (secondChild < len) { if (comp(first[sc],
//   first[sc - 1])) sc--; first[holeIndex] = first[sc]; holeIndex = sc; sc = 2 * (sc + 1); } if (sc == len) { ... }
//   __push_heap(first, holeIndex, topIndex, val, comp);` -- the implicit 14-dword assignments, topIndex spilled to the
//   push-ecx slot, and val re-built in the argument area by STLport's pair copy constructor (key, then `rep movsd` x13).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template void __fastcall std::__adjust_heap(TElem*, int, int, TElem, TLess);
