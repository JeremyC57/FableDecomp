// Leaf: ?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICINFO_TEXTURETYPE
#define FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CRESOURCE_SET_AS_UNLOADABLE_PASS33
#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"

bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long flags) const
{
    if (Data->FileData.IsNull())
        return false;
    if (!Data->FileData->IsFinished())
        Data->FileData->WaitUntilFinished();
    Data->RemoveFromResourceList();
    if (Data->UploadFrame(true)) {
        if (flags & 8)
            Data->SetAsUnloadable();
        return true;
    }
    return false;
}
