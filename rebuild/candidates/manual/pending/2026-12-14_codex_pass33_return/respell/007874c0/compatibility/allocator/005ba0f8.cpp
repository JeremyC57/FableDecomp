// Leaf: ?ReleaseData@?$CCountedPointer@VC3DSkeletalMorph@@@@QAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template void CCountedPointer<C3DSkeletalMorph>::ReleaseData();
