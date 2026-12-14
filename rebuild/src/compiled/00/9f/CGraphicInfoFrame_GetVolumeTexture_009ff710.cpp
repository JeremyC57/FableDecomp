// CGraphicInfoFrame::GetVolumeTexture(CVolumeTexture** out, unsigned long mipLevel) -- make sure the frame is loaded (start loading at that mip level, finish any pending read and upload it); when it has volume data, refresh the resources' LRU positions once per frame-stamp (unless this mip level is already resident) and return the volume texture through `out`
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FF710, length 330 bytes, `ret 8`.
// Callees: CGraphicInfoFrame::BeginLoading(unsigned long, unsigned long) @ 0x009FE620, CBankFileAsyncData::IsFinished
//   @ 0x009D54E0 / WaitUntilFinished @ 0x009D5B60, CGraphicInfoFrame::CResource's load completion @ 0x009FC440 and UploadFrame(bool)
//   @ 0x009FF220 (as the landed InternalGetFrameForcedLoading 0x009FF6B0), CResource::ListRemove @ 0x009FBFB0 /
//   ListInsert(CResource*, CResource*) @ 0x009FBF90, operator delete @ 0x00BFE9BC (the texture's count block).
// Layout: Ego_r.pdb CGraphicInfoFrame (Data +0x08, GraphicInfo +0x0C); CGraphicInfoFrame::CResource as used here: CResource base (owner list
//   +0x08, list stamp +0x18), volume holder +0x20 (resource pointer +0x24), AsyncRead +0x30, resident mip limits +0x38
//   / +0x3A (signed char), last frame stamp +0x3C; the volume resource holds a counted texture pointer at +0x28/+0x2C; the
//   resource list's head +0x04, tail +0x10 and stamp +0x2C; the graphic info's frame stamp at (+0x20)->+0x194.
// Shape: the LRU refresh is a `__forceinline` CResource member applied to the volume then to the frame data; the texture
//   pointer is read through a full-expression CTexturePointer copy (+1 then -1 on its count, before the null test); the
//   success path is nested so the callee-saved pushes stay at entry and both failures share one `xor al,al` exit.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009ff710 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
