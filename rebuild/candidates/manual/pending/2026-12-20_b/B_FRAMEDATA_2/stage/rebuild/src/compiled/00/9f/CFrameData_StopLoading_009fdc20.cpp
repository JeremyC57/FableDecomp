// 009fdc20 CGraphicInfoFrame::CFrameData::StopLoading
// Leaf: ?StopLoading@CFrameData@CGraphicInfoFrame@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FDC20, length 136 bytes (+ int3 padding); Ego_r.pdb / FableWin.pdb
// ?StopLoading@CFrameData@CGraphicInfoFrame@@QAE_NXZ.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0, the count block's destroy function (`mov ecx,[eax+8] ; call [eax+4]`),
// operator delete @ 0x00BFE9BC, CManagedTexture::Release @ 0x00A69AD0 on LoadingManagedTexture (+0x28), the inlined CFrameData::Sizeof
// (0x009FDBE0: CGraphicFrameData::Sizeof @ 0x009FCBF0 and CManagedTexture::Sizeof @ 0x00A69E60), CResource::SetResourceSize @ 0x009FBF20.
// If an asynchronous read is attached (FileData +0x30): fail while it is unfinished, else drop the counted read (the inlined
// CCountedPointer::ReleaseData) and release the loading texture; then re-publish the frame's resource size and return true.
// Members: Ego_r's CFrameData on engine/CGraphicInfoFrame.h (FABLE_RETAIL_CGRAPHICINFOFRAME_FREE, the setup of the landed UploadFrame
// 0x009FF220); StopLoading is declared by the opt-in FABLE_RETAIL_CFRAMEDATA_STOPLOADING.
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
#define FABLE_RETAIL_CFRAMEDATA_STOPLOADING
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/GFSizeof.h"
inline unsigned long CGraphicFrame::Sizeof() const {return GFPSizeof(FrameData);}
bool CGraphicInfoFrame::CFrameData::StopLoading()
{
    if (!FileData.IsNull()) {
        if (FileData->IsFinished()) {
            FileData.ReleaseData();
            LoadingManagedTexture.Release();
        } else {
            return false;
        }
    }
    SetResourceSize(Sizeof());
    return true;
}
