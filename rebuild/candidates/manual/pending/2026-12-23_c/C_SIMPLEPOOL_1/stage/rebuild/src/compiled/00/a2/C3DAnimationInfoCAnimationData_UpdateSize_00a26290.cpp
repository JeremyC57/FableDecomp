// C3DAnimationInfo::CAnimationData::UpdateSize() -- tells the resource its present size (Sizeof() 0x00A25B20)
// Leaf: ?UpdateSize@CAnimationData@C3DAnimationInfo@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A26290, 18 bytes. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#include "engine/C3DAnimationInfo.h"


void C3DAnimationInfo::CAnimationData::UpdateSize()
{
    SetResourceSize(Sizeof());
}
