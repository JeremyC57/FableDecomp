// _global::CopyBackward_PairCharStringValue10_00a6e7c0(PairCharStringValue10*, PairCharStringValue10*, PairCharStringValue10*, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over 20-byte (CCharString, 16-byte value) pairs, returns the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6E7C0, length 117 bytes.
// Callees: CCharString::operator= @ 0x0099EFB0.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in ecx,
// last in edx, result + the two tag arguments on the stack, `ret 0Ch`): `for (n = last - first; n > 0; --n) *--result = *--last;`
// with the signed count computed once; the moved-back result is returned.
// Element: 20 bytes (0x66666667 multiply + `sar 3` = / 20) = a CCharString key (out-of-line operator=) + a 16-byte
// trivially copyable value at +4, moved as an inline dword block through the strength-reduced src+4/dst+4 pointers
// (re-addressed in eax/ecx); the count is decremented in the dead `result` argument slot. The manifest label
// pair<pair<long,long>, CEngineTextureDecal> is propagated.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<CCharString, C3DHelperPoint> TElem;
typedef CCompareString<C3DHelperPoint> TLess;
template TElem* __fastcall std::__copy_backward(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
