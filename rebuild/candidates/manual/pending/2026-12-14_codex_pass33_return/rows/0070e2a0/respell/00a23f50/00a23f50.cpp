// Leaf: ?IsLoaded@C3DAnimationInfo@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_ISLOADED
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncData.h"
bool C3DAnimationInfo::IsLoaded() const {
    if (!Data.IsNull() && (!Data->SharedAnimation.IsNull() || (!Data->FileData.IsNull() && Data->FileData->IsFinished()))) return true;
    return false;
}
