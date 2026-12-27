// C3DAnimationInfo::CAnimationData::Sizeof() const -- bytes of the shared animation, the file data and every animation of the map
// Leaf: ?Sizeof@CAnimationData@C3DAnimationInfo@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A25B20, 161 bytes. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimation2.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/GFSizeof.h"

unsigned long C3DAnimationInfo::CAnimationData::Sizeof() const
{
    unsigned long size = GFPSizeof(SharedAnimation) + GFPSizeof(FileData)
        + (Animations.size() + 1) * sizeof(TAnimationMap::value_type);
    for (TAnimationMap::const_iterator it = Animations.begin(); it != Animations.end(); ++it)
        size += it->second->Sizeof();
    return size;
}
