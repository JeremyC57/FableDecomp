// std::__unguarded_linear_insert(last, value, comp) on pair<unsigned long, C3DHelperPoint> with CKeyPairCompareLess -- STLport 4.6: move greater elements up until the slot for value is found
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31280, `__fastcall`. Callers: 0x00A32340 and 0x00A33780.
// Element: the sort chain of CVectorMap<unsigned long, C3DHelperPoint>.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template void __fastcall std::__unguarded_linear_insert(TElem*, TElem, TLess);
