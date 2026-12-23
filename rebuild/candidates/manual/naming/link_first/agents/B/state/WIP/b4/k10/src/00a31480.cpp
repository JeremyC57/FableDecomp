// std::__copy_backward(first, last, result, const random_access_iterator_tag&, int*) on pair<unsigned long, C3DHelperPoint> with CKeyPairCompareLess -- STLport 4.6: backward copy of a range
// Leaf: ??$__copy_backward@PAU?$pair@KVC3DHelperPoint@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DHelperPoint@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31480, `__fastcall`. Callers: 0x00A33780.
// Element: the sort chain of CVectorMap<unsigned long, C3DHelperPoint>.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DHelperPoint> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;
template TElem* __fastcall std::__copy_backward<TElem*, TElem*, int>(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
