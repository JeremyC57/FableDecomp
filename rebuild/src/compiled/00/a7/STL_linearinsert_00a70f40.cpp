// std::__linear_insert(pair<CCharString,C3DHelperPoint>* first, pair<CCharString,C3DHelperPoint>* last, pair<CCharString,C3DHelperPoint> val, CCompareString<C3DHelperPoint> comp) -- insertion-sort step over the helper-point map entries: a value whose name sorts before *first shifts [first, last) up one slot and goes first, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@0U10@V?$CCompareString@VC3DHelperPoint@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A70F40, 167 bytes (+9 int3), /Gr `__fastcall` (first in ecx, last in
//   edx; the 20-byte value and the 4-byte comparator by value on the stack, `ret 18h`).
// Callees: CCharString::FastCompare 0x009E6530 (the CCompareString "less"), std::__copy_backward 0x00A6E7C0 (landed
//   "CopyBackward_PairCharStringValue10": first/last in ecx/edx, result, the tag reference and a null distance
//   pointer), CCharString::operator= 0x0099EFB0, CCharString::CCharString(const CCharString&) 0x0099EC30,
//   std::__unguarded_linear_insert 0x00A6EFD0 (same chunk), CCharString::~CCharString 0x0099EAE0 (val).
// Identity: the manifest's "Vector_ConstructElement_Pair" is descriptive. 20-byte pair<CCharString, C3DHelperPoint>
//   entries of CPhysicsMesh::HelperPoints ordered by CCompareString.
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- copy_backward inlined down to the out-of-line SGI __copy_backward
//   with the random-access tag homed in the dead comparator slot (`lea eax,[esp+24h]`) and a null distance pointer;
//   `*first = val` is the pair's implicit assignment (string operator=, then four words); the else arm rebuilds val in
//   the argument area (pair copy constructor); the callee destroys its by-value val on both paths.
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
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);
