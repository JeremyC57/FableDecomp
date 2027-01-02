// CGraphicInfo::GetFrame(CGraphicFrame&, unsigned long, unsigned long, unsigned long) const -- one frame of a bank graphic: Frames[frame_index].GetFrame(frame, mipmap_level, flags), expanded
// Leaf: ?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FF8D0, length 578 bytes (`ret 10h`).
// Callees: those of CGraphicInfoFrame::GetFrame 0x0041C260, whose body engine/CGraphicInfo.h has.
// Layout: CGraphicInfo has Bank at +0x20, Index at +0x24 and Frames at +0x28, records of 16 bytes (Ego_r.pdb).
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
#define FABLE_RETAIL_CGRAPHICINFO_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE
#include "engine/CGraphicInfo.h"
bool CGraphicInfo::GetFrame(CGraphicFrame& frame, unsigned long frame_index, unsigned long mipmap_level, unsigned long flags) const
{
    return Frames[frame_index].GetFrame(frame, mipmap_level, flags);
}
