// C3DAnimationInfo::CAnimationData::IsResourceLoaded() const -- loaded unless the asynchronous bank read (FileData +0x30) is still running
// Leaf: ?IsResourceLoaded@CAnimationData@C3DAnimationInfo@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A23FC0, length 15 bytes.
// Identity: slot 4 of CAnimationData's vftable 0x0129CE50 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callee: CBankFileAsyncData::IsFinished @ 0x009D54E0 (tail jump).
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncData.h"
bool C3DAnimationInfo::CAnimationData::IsResourceLoaded() const
{
    if (!FileData.IsNull())
        return FileData->IsFinished();
    return true;
}
