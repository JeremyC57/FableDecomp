// std::sort_heap(SHelperPair* first, SHelperPair* last, CCompareString comp) -- SGI sort_heap over (name, C3DHelperPoint) pairs: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@0V?$CCompareString@VC3DHelperPoint@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A719A0, length 145 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<unsigned long,CRandomAppearanceMorph::CTextureMorph>*,...>` is propagated
// over the byte-identical skeleton (twin shape of 0x00A466F0). The callee is the landed SGI `__pop_heap` @ 0x00A701D0 of
// pair<CCharString, C3DHelperPoint> under CCompareString<C3DHelperPoint> (stride 0x14); element model reused
// (Ego_r.pdb C3DHelperPoint: C3DVector Position, long BoneIndex).
// Callees: __pop_heap @ 0x00A701D0 (out of line, __fastcall, `ret 20h`), CCharString copy constructor @ 0x0099EC30.
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline. The value copy in the argument area is the implicit pair copy: the name string, then the
// helper point member by member (C3DVector's memberwise user copy constructor, then BoneIndex): four dword moves.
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
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::sort_heap(TElem*, TElem*, TLess);
