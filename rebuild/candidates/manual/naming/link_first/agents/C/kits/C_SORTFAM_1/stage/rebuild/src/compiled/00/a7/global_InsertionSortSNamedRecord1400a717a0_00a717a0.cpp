// _global::InsertionSort_SNamedRecord14_00a717a0(SNamedRecord14* first, SNamedRecord14* last, SNamedRecordCompare comp) -- SGI/STLport __insertion_sort over 20-byte {CCharString, 12-byte record, word} records ordered by name (empty comparator)
// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$CCompareString@VC3DHelperPoint@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@0V?$CCompareString@VC3DHelperPoint@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A717A0, length 102 bytes (+ int3 padding), `ret 4`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30; __linear_insert(first, last, value, comp) @ 0x00A70F40
// (catalog "Vector_ConstructElement_Pair"; it inlines the comparator as CCharString::operator< @ 0x009E6530 on the names).
// Shape: `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i, *i, comp);` -- /Gr
// algorithm TU (__fastcall: first in ecx -- saved in the frame word --, last in edx, the empty comparator's 4-byte slot on
// the stack, re-pushed as a dword).
// The by-value element argument is built in the argument area by the record's implicit copy constructor (`push comp ;
// sub esp,14h ; mov esi,esp`, the out-of-line CCharString copy, then the 12-byte record's memberwise user copy through
// the strength-reduced i+0xC pointer and the word at +0x10); the callee destroys it. The same element layout as this
// chunk's __uninitialized_copy 0x00A6ED80 (the record before the word moves the pointer from +0x10 to +0xC, cf. 0x00A46680).
// Label correction: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` is propagated.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
