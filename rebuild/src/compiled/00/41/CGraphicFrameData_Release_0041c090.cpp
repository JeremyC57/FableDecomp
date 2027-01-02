// CGraphicFrameData::Release() -- drop one reference; on the last one destroy the frame data (Uninitialise when initialised, release the counted texture) and free it
// Leaf: ?Release@CGraphicFrameData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C090, 78 bytes (row padded to 80), plain `ret`. No call in Fable.exe: every user expands it.
// Name: FableWin.pdb ?Release@CGraphicFrameData@@QAEXXZ, an inline function of lib_graphic_frame.hpp, line 37. The body is the member of
//   engine/CGraphicFrame.h, so the function is pick-any here as in retail.
// Body: `dec dword ptr [esi] ; jne` on the count at +0, then the expanded destructor (Uninitialise 0x009FCBA0 when IsInitialised, bit 4 of the
//   flag byte +0x1A, is set; the counted texture at +8: count down on its block, at zero the block's destroy function (+4) on the object (+8, in ecx) and
//   operator delete on the block), then operator delete 0x00BFE9BC on the frame data.
// Unit: the inline functions of the frame that ui_sprite.obj has (FableWin.pdb), all without a caller in Fable.exe. Thin rows of this file: CGraphicFrame::operator= 0x0041C0E0,
//   CGraphicFrame::ReleaseData 0x0041C150, CGraphicInfoFrame::GetFrame 0x0041C260, CGraphicFrame::~CGraphicFrame 0x0041C700.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE
#include "engine/CGraphicInfo.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the inline members; internal to this unit, never called.
bool UseFrame(const CGraphicInfoFrame& source, CGraphicFrame& frame)
{
    bool found = source.GetFrame(frame, 0, 0);
    frame.~CGraphicFrame();
    return found;
}
bool (*const UseFramePointer)(const CGraphicInfoFrame&, CGraphicFrame&) = &UseFrame;
}
