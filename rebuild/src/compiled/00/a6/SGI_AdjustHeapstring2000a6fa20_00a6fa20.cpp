// 00a6fa20 SGI::AdjustHeap_string20_00a6fa20
// Leaf: ??$__adjust_heap@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@HU12@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@HHU10@V?$CCompareString@VC3DHelperPoint@@@@@Z
// Flags: /O2 /Oy /Gr
// Layout: no engine CCharString header exists; retail holds one data pointer, ctor 0099ec30, assignment 0099efb0, dtor 0099eae0.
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
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__adjust_heap(TElem*, int, int, TElem, TLess);
