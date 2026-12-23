// std::__insertion_sort(first, last, comp) on pair<unsigned long, C3DHelperPoint> with CKeyPairCompareLess -- STLport 4.6: insertion sort of a short range
// Leaf: ??$__insertion_sort@PAU?$pair@KVC3DHelperPoint@@@std@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A340F0, `__fastcall`. Callers: 0x00A34720; callee __linear_insert 0x00A33780.
// Element: the sort chain of CVectorMap<unsigned long, C3DHelperPoint>.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
