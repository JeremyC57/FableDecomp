// C3DAnimationInfo::Sizeof() const -- bytes of the counted animation data plus the object itself (0x14)
// Leaf: ?Sizeof@C3DAnimationInfo@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A265B0, 25 bytes. Name: Ego_r.pdb and FableWin.pdb.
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
