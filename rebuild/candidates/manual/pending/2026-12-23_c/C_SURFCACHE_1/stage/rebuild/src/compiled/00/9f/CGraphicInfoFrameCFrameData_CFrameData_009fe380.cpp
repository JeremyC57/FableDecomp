// CGraphicInfoFrame::CFrameData::CFrameData(const CGraphicInfoFrame*) -- construct frame resources and register resource size with the graphic bank
// Leaf: ??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z
// Retail: Fable.exe @ 0x009FE380, 181 bytes. Class table 0x0129C89C (RTTI .?AVCFrameData@CGraphicInfoFrame@@). Ego_r.pdb / FableWin.pdb: the constructor takes a const CGraphicInfoFrame*.
// Classes: engine/CGraphicInfo.h, engine/CGraphicInfoFrame.h, engine/CManagedTexture.h, engine/CResourceBank.h (account C, 2026-12-26; were classes of this file with the two class tables as arrays).
// Callees: CResource::CResource 0x009FBEC0, CBaseClass::CBaseClass 0x0099A2D0 (twice, from CManagedTexture::CManagedTexture 0x00A00600, expanded), CGraphicFrameData::Sizeof 0x009FCBF0,
//   CManagedTexture::Sizeof 0x00A69E60, CResource::SetResourceSize 0x009FBF20, CResourceBank::AddResource 0x009FC380.
// Bank: the CResourceBank of CGraphicDataBank stands at +0x164, its CurrentFrame at +0x194 (0x009FE3D7, 0x009FE421).
#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER   // the destructor of the owner is the compiler's, as both PDBs mark it
#define FABLE_RETAIL_CMANAGEDTEXTURE_CTOR_INLINE
#define FABLE_RETAIL_CMANAGEDTEXTURE_LOCK
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_SIZEOF
#define FABLE_RETAIL_CGRAPHICFRAME_UNINITIALISE_DECLARED
#include "engine/CGraphicInfo.h"
inline CGraphicDataBank* CGraphicInfoFrame::GetBank() const { return GraphicInfo->GetBank(); }   // as engine/CGraphicInfo.h's FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
CGraphicInfoFrame::CFrameData::CFrameData(const CGraphicInfoFrame* info_frame)
    : GraphicInfoFrame(info_frame)
{
    CurrentMipmapLevel = -1;
    TouchedMipmapLevel = 127;
    TouchedFrame = info_frame->GetBank()->GetCurrentFrame() - 1;
    SetResourceSize(Sizeof());
    info_frame->GetBank()->AddResource(*this);
}
