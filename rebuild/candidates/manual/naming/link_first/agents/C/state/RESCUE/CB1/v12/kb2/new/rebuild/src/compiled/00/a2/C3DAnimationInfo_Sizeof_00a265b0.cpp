// Leaf: ?Sizeof@C3DAnimationInfo@@UBEKXZ
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_GFPSIZEOF_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DAnimationInfo.h"

#include "engine/GFSizeof.h"

unsigned long C3DAnimationInfo::Sizeof() const
{
    // FableWin 03140462 adds 0x14 after measuring the counted pointer.
    return GFPSizeof(Data) + 0x14;
}
