// CGraphicInfoFrame::CFrameData::GetUnloadableMemory() const -- with an async bank read pending (+0x30): its byte count (+0x10) once it has finished, else 0; otherwise the byte length of mip level 0 of the frame's texture
// Leaf: ?GetUnloadableMemory@CFrameData@CGraphicInfoFrame@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD830, length 64 bytes.
// Identity: slot 3 of CFrameData's vftable 0x0129C89C and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0 (a bool in al), CTexture::GetLevelByteLength @ 0x009F9E80 (on the texture, level 0).
// Shape: three `xor eax,eax` returns folded into one tail, the frame pointer walked through esi.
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
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_GETLEVELBYTELENGTH
#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CTexture.h"                       // CTexture::GetLevelByteLength(long) const 0x009F9E80 (Ego_r.pdb QBEJJ)
unsigned long CGraphicInfoFrame::CFrameData::GetUnloadableMemory() const
{
    if (!FileData.IsNull()) {
        if (FileData->IsFinished())
            return FileData->GetLength();
        return 0;
    }
    if (Frame.FrameData && Frame.FrameData->GetTexture())
        return Frame.FrameData->GetTexture()->GetLevelByteLength(0);
    return 0;
}
