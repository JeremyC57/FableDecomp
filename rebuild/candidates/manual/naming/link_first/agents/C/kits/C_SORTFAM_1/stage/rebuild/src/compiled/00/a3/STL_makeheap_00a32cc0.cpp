// std::__make_heap(pair<unsigned long, C3DDummyObject>* first, pair<unsigned long, C3DDummyObject>* last, CKeyPairCompareLess comp, pair<unsigned long, C3DDummyObject>*, int*) -- SGI make_heap of the dummy-object table: sift every parent down from (len-2)/2 to the root with __adjust_heap, each fed a by-value copy of the parent
// Leaf: ??$__make_heap@PAU?$pair@KVC3DDummyObject@@@std@@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@U12@H@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@0V?$CKeyPairCompareLess@KVC3DDummyObject@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32CC0, 127 bytes (+ int3 padding), `ret 0Ch` (__fastcall: first in ecx,
//   last in edx, the empty comparator's slot, the value-type pointer and the Distance* on the stack).
// Identity: the 0x38-byte twin of the landed __make_heap 0x00A32C20 (20-byte helper points); called by __partial_sort
//   0x00A34360. The catalog's "make_heap_generic" is descriptive. Callee: __adjust_heap(first, holeIndex, len, T value,
//   comp) @ 0x00A32500.
// Shape: `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) { __adjust_heap(first,
//   parent, len, T(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- the count divides by 56 (reciprocal
//   0x92492493, `sar edx,5`), first and len spilled to the frame, the by-value copy built in the argument area by
//   STLport's pair copy constructor (the key, then the 52-byte second as `rep movsd` x13).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template void __fastcall std::__make_heap(TElem*, TElem*, TLess, TElem*, int*);
