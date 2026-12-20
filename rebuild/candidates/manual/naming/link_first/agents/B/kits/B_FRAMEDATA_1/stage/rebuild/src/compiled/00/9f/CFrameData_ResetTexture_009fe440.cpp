// 009fe440 CGraphicInfoFrame::CFrameData::ResetTexture
// Leaf: ?ResetTexture@CFrameData@CGraphicInfoFrame@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FE440; Ego_r.pdb ?ResetTexture@CFrameData@CGraphicInfoFrame@@QAEXXZ.
// Callees: CManagedTexture::Release 0x00A69AD0 (ManagedTexture +0x20), CGraphicFrame::UnInitialise 0x00A00B90 (Frame +0x1c);
// CurrentMipmapLevel (+0x38) = -1, TouchedMipmapLevel (+0x3a) = 127. Same body as the one ~CFrameData (row 0x009FE6C0) expands;
// both rows spell it inline (rule-3 home change form (a)); the scaffolding below emits this row's pick-any copy, which row 0x009FE460
// FreeTextureMemory calls and which is comdat_cmp IDENTICAL to the one row 0x009FE6C0 emits.
#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CFRAMEDATA_RESETTEXTURE
#include "engine/CGraphicInfo.h"
inline void CGraphicInfoFrame::CFrameData::ResetTexture()
{
    ManagedTexture.Release();
    Frame.UnInitialise();
    CurrentMipmapLevel = -1;
    TouchedMipmapLevel = 127;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef void (CGraphicInfoFrame::CFrameData::*ResetTexturePtr)();
template<ResetTexturePtr F> struct CAddressOfResetTexture { static ResetTexturePtr Get() { return F; } };
template struct CAddressOfResetTexture<&CGraphicInfoFrame::CFrameData::ResetTexture>;
}
