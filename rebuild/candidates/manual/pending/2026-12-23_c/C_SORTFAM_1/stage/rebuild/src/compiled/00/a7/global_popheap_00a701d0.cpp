// _global::__pop_heap(SHelperPair* first, SHelperPair* last, SHelperPair* result, SHelperPair value, CCompareString comp, long*) -- SGI pop_heap core for a heap of (name, C3DHelperPoint) pairs: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@V?$CCompareString@VC3DHelperPoint@@@@H@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@00U10@V?$CCompareString@VC3DHelperPoint@@@@PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A701D0, length 141 bytes (`ret 20h`: result, the 0x14-byte value, the comparator
// and the distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CFlammableDef::operator=" is propagated and wrong; the callee 0x00A6FA20 carries the manifest name
// `_Adjust_heap<std::pair<CCharString,C3DHelperPoint>*,int,std::pair<CCharString,C3DHelperPoint>,CCompareString<C3DHelperPoint>>`, so this
// is the matching __pop_heap of that instantiation (the landed 0x00A70280 is the pair<CCharString, C3DDummyObject> twin).
// Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0, CCharString::CCharString(const CCharString&) @ 0x0099EC30,
// __adjust_heap @ 0x00A6FA20, CCharString::~CCharString @ 0x0099EAE0.
// Element: pair<CCharString, C3DHelperPoint>, 0x14 bytes (Ego_r.pdb C3DHelperPoint: C3DVector Position +0, long BoneIndex +0xc).
// Shape: the pair's IMPLICIT assignment and copy constructor are inlined: C3DVector has a memberwise user copy constructor but no
// operator=, so the assignment copies the helper point as a trivial 4-dword block through re-based pointers while the copy into the
// argument area goes member by member; the count is the reciprocal multiply by 0x66666667 with
// `sar edx,3` (divide by 20); the by-value `value` parameter is destroyed by this callee at the end.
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
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__pop_heap(TElem*, TElem*, TElem*, TElem, TLess, int*);
