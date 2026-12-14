// Leaf: ?GetVolumeTexture@CGraphicInfoFrame@@QBE_NPAPAVCVolumeTexture@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_VOLUME_TEXTURE_TOUCH_PASS33
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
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
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETVOLUMETEXTURE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CMANAGEDTEXTURE_GETVOLUMETEXTURE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"

bool CGraphicInfoFrame::GetVolumeTexture(CVolumeTexture** texture, unsigned long level) const
{
    BeginLoading(level, 0);
    if (!Data.IsNull() && !Data->FileData.IsNull()) {
        if (!Data->FileData->IsFinished())
            Data->FileData->WaitUntilFinished();
        Data->RemoveFromResourceList();
        Data->UploadFrame(true);
    }
    if (!Data.IsNull() && Data->ManagedTexture.IsValid()) {
        TouchFrame(level);
        CVolumeTexture* result = Data->ManagedTexture.GetVolumeTexture().Get();
        if (result) {
            *texture = result;
            return true;
        }
    }
    return false;
}
