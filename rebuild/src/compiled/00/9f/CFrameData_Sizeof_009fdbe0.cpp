// 009fdbe0 CGraphicInfoFrame::CFrameData::Sizeof
// Leaf: ?Sizeof@CFrameData@CGraphicInfoFrame@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FDBE0, length 64 bytes; Ego_r.pdb / FableWin.pdb ?Sizeof@CFrameData@CGraphicInfoFrame@@QBEKXZ.
// The body is the header's inline CFrameData::Sizeof (engine/CGraphicInfoFrame.h, FABLE_RETAIL_CGRAPHICINFOFRAME_FREE: sizeof(*this) 0x44,
// plus CGraphicFrame::Sizeof = GFPSizeof(FrameData) (CGraphicFrameData::Sizeof @ 0x009FCBF0 + 4, or 4), plus LoadingManagedTexture's
// size (+0x28, CManagedTexture::Sizeof @ 0x00A69E60) when it is valid). Retail keeps one out-of-line copy here, which the callers that do not
// expand it (row 0x009FE460 FreeTextureMemory) reach.
#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#include "engine/CGraphicInfo.h"
#include "engine/CTextureManager.h"
#include "engine/GFSizeof.h"
inline unsigned long CGraphicFrame::Sizeof() const {return GFPSizeof(FrameData);}   // as row 0x009FE460
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef unsigned long (CGraphicInfoFrame::CFrameData::*FrameDataSizeofPtr)() const;
template<FrameDataSizeofPtr F> struct CAddressOfFrameDataSizeof { static FrameDataSizeofPtr Get() { return F; } };
template struct CAddressOfFrameDataSizeof<&CGraphicInfoFrame::CFrameData::Sizeof>;
}
