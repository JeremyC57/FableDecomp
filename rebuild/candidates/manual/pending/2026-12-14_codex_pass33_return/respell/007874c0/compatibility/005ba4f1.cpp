// Leaf: ??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template CCountedPointer<C3DSkeletalMorph>::~CCountedPointer();
