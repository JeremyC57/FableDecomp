// CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long flags) const -- when the frame data (+8) has an async read (+0x30): wait for it unless finished (0x009D54E0 / 0x009D5B60), finish the load (0x009FC440), upload the frame (0x009FF220 with 1; false when that fails) and, for flag bit 3, mark the data unloadable (0x009FBF50); true
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FF6B0, length 96 bytes.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0 and WaitUntilFinished @ 0x009D5B60, the load completion @ 0x009FC440 (labelled "CTCActivationTrigger::OnKill",
// propagated), CFrameData::UploadFrame @ 0x009FF220 (1), CResource::SetAsUnloadable @ 0x009FBF50. Shape: the frame data re-read from +8 for every call, the flag byte tested
// in the argument slot, `mov al,1` / `xor al,al`, `ret 4`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009ff6b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
