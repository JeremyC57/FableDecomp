// std::__unguarded_linear_insert(pair<CCharString,C3DHelperPoint>* last, pair<CCharString,C3DHelperPoint> val, CCompareString<C3DHelperPoint> comp) -- insertion-sort inner step over the helper-point map entries: shift entries whose name sorts after val's up one slot, then drop val in
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@U10@V?$CCompareString@VC3DHelperPoint@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6EFD0, 146 bytes (+14 int3), /Gr `__fastcall` (last in ecx; the
//   20-byte value and the 4-byte comparator by value on the stack, `ret 18h`).
// Callees: CCharString::FastCompare(const CCharString&) const 0x009E6530 (the CCompareString "less"),
//   CCharString::operator=(const CCharString&) 0x0099EFB0, CCharString::~CCharString 0x0099EAE0 (the by-value val).
// Identity: the manifest's "std_fill_Pair_WithComparison" is descriptive. 20-byte pair<CCharString, C3DHelperPoint>
//   entries of CPhysicsMesh::HelperPoints ordered by CCompareString (FastCompare), as the swap 0x00A6E5E0 and the
//   partition 0x00A6F610 of this TU.
// Shape: STLport `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last = val;`
//   -- the comparator inlined to `val.first.FastCompare(next->first)`; each assignment is the pair's implicit
//   operator= (string operator=, then the trivially assigned C3DHelperPoint as four words through a strength-reduced
//   src+4 pointer in ebx); the callee destroys its by-value val (string destructor) before `ret 18h`.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__unguarded_linear_insert(TElem*, TElem, TLess);
