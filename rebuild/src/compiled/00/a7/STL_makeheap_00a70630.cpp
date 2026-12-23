// std::__make_heap(pair<CCharString,C3DHelperPoint>* first, pair<CCharString,C3DHelperPoint>* last, CCompareString<C3DHelperPoint> comp, pair<CCharString,C3DHelperPoint>*, int*) -- build a heap over the helper-point map entries (name order) by sifting down every parent from the last one to the root
// Leaf: ??$__make_heap@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$CCompareString@VC3DHelperPoint@@@@U12@H@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@0V?$CCompareString@VC3DHelperPoint@@@@0PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A70630, 124 bytes (+4 int3), /Gr `__fastcall` (first in ecx, last in
//   edx; the comparator, the value-type and distance-type tag pointers on the stack, `ret 0Ch`).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (the by-value element copy), std::__adjust_heap
//   0x00A6FA20 (landed "SGI_AdjustHeapstring20"; __fastcall first/hole, then len, the 20-byte value, the comparator).
// Identity: the manifest's "HeapSort_MakeHeap_PairStringHelperPoint" is descriptive. 20-byte (0x66666667 + `sar 3`)
//   pair<CCharString, C3DHelperPoint> entries of CPhysicsMesh::HelperPoints ordered by CCompareString.
// Shape: STLport `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) {
//   __adjust_heap(first, parent, len, _Tp(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- first
//   is kept in the `push ecx` frame word; the by-value copy is built in the argument area by STLport's pair copy
//   constructor (string copy call, then the C3DHelperPoint words through a pointer at element + 0xC).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__make_heap(TElem*, TElem*, TLess, TElem*, int*);
