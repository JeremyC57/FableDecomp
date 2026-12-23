// std::__unguarded_partition(pair<CCharString,C3DDummyObject>* first, pair<CCharString,C3DDummyObject>* last, pair<CCharString,C3DDummyObject> pivot, CCompareString<C3DDummyObject> comp) -- quicksort partition of the dummy-object map entries around a by-value pivot (name order); returns the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIPAU?$pair@VCCharString@@VC3DDummyObject@@@0@PAU10@0U10@V?$CCompareString@VC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6F6F0, 198 bytes, /Gr `__fastcall` (first in ecx, last in edx; the
//   56-byte pivot and the 4-byte comparator by value on the stack, `ret 3Ch`).
// Callees: CCharString::FastCompare(const CCharString&) const 0x009E6530 (the CCompareString "less"),
//   CCharString::CCharString(const CCharString&) 0x0099EC30, CCharString::operator= 0x0099EFB0 (x2),
//   CCharString::~CCharString 0x0099EAE0 (the swap temporary and the by-value pivot).
// Identity: the manifest's "QuickSort_Partition_CCharString" is descriptive. 56-byte pair<CCharString,
//   C3DDummyObject> entries of CPhysicsMesh::DummyObjects ordered by CCompareString.
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }` -- here (unlike the 20-byte twin 0x00A6F610,
//   which calls swap out of line) the swap is inlined: a 0x38-byte frame temporary built by STLport's explicit pair
//   copy constructor (string copy + 13-dword `rep movsd`), two implicit pair assignments, the temporary's destructor.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"
typedef std::pair<CCharString, C3DDummyObject> TElem;
typedef CCompareString<C3DDummyObject> TLess;
template TElem* __fastcall std::__unguarded_partition(TElem*, TElem*, TElem, TLess);
