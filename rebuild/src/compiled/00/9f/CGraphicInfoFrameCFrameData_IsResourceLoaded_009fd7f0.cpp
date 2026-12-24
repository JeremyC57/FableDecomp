// CGraphicInfoFrame::CFrameData::IsResourceLoaded() const -- loaded unless an asynchronous bank read (FileData +0x30) is still running
// Leaf: ?IsResourceLoaded@CFrameData@CGraphicInfoFrame@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD7F0, length 20 bytes.
// Identity: slot 4 of CFrameData's vftable 0x0129C89C and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished @ 0x009D54E0 (thiscall, bool in al).
// Shape: `if (p && !p->IsFinished()) return false; return true;` -- the `||` expression form gives the 32-bit `xor eax,eax` / `mov eax,1`
//   pair instead; here the null test jumps to the shared `mov al,1`, a finished read jumps there too, and the unfinished case returns the
//   call's own zero al (`ret` straight after the `jne`).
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
#include "engine/CGraphicInfo.h"
#include "engine/CBankFileAsyncData.h"
bool CGraphicInfoFrame::CFrameData::IsResourceLoaded() const
{
    if (!FileData.IsNull() && !FileData->IsFinished())
        return false;
    return true;
}
