// std::__partial_sort(pair<CCharString,C3DHelperPoint>* first, pair<CCharString,C3DHelperPoint>* middle, pair<CCharString,C3DHelperPoint>* last, pair<CCharString,C3DHelperPoint>*, CCompareString<C3DHelperPoint> comp) -- heap-select the smallest (middle - first) helper-point entries (name order) into [first, middle) and sort them
// Leaf: ??$__partial_sort@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@000V?$CCompareString@VC3DHelperPoint@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A72300, 126 bytes (+2 int3), /Gr `__fastcall` (first in ecx, middle
//   in edx; last, the value-type tag pointer and the comparator on the stack, `ret 0Ch`).
// Callees: std::__make_heap 0x00A70630, CCharString::FastCompare 0x009E6530 (the CCompareString comparator),
//   CCharString::CCharString(const CCharString&) 0x0099EC30 (the by-value copy for __pop_heap), std::__pop_heap
//   0x00A701D0, std::sort_heap 0x00A719A0.
// Identity: the manifest's "QuickPartition_Generic" is descriptive. 20-byte pair<CCharString, C3DHelperPoint> entries
//   of CPhysicsMesh::HelperPoints ordered by CCompareString (the introsort's depth-limit fallback).
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, _Tp(*i), comp, __DISTANCE_TYPE(first)); sort_heap(first, middle, comp);` -- the
//   inline make_heap reaches __make_heap with the two null tag pointers; the by-value element is copied into
//   __pop_heap's argument area (string copy call, then the C3DHelperPoint words).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__partial_sort(TElem*, TElem*, TElem*, TElem*, TLess);
