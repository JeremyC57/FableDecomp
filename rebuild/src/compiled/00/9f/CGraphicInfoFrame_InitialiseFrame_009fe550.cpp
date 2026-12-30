// CGraphicInfoFrame::InitialiseFrame -- initialise resource frame, replace shared graphic and managed texture
// Leaf: ?InitialiseFrame@CGraphicInfoFrame@@AAEXAAVCGraphicFrame@@AAVCManagedTexture@@C@Z
// Retail 009FE550, 208 bytes. CFrameData ctor 009FE380; managed texture assignment A69B20 and ClearHandle A69AD0.
// Form: the classes of engine/CGraphicInfoFrame.h.
#define FABLE_RETAIL_CGRAPHICINFOFRAME_INITIALISEFRAME_ONE
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICINFO_TEXTURETYPE
#define FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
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

void CGraphicInfoFrame::InitialiseFrame(CGraphicFrame& frame, CManagedTexture& managed_texture, signed char mipmap_level)
{
    if (Data.IsNull())
        Data.Reset(new CFrameData(this));
    Data->Frame = frame;
    Data->ManagedTexture = managed_texture;
    managed_texture.Release();
    Data->CurrentMipmapLevel = mipmap_level;
}
