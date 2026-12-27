// std::vector<CGraphicInfoFrame>::resize(unsigned int) -- cuts the list, or fills it up with default frames
// Leaf: ?resize@?$vector@VCGraphicInfoFrame@@V?$allocator@VCGraphicInfoFrame@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A016F0, 149 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Caller: CGraphicInfo::InitFrames 0x009FF440.
// Callees: erase 0x00A00ED0, _M_fill_insert 0x00A00F50, CBaseClass::CBaseClass 0x0099A2D0, CBaseClass::~CBaseClass 0x0099A2E0.
// Unit: the class table 0x0129C878 of CGraphicInfoFrame comes with the default frame, whose constructor 0x009FDB80 is defined here; the compiler adds the deleting destructor 0x00A009A0.
// Compiled with /Gr: Fable.exe calls STLport's helpers in this file with arguments in ecx and edx; STLport gives these functions no calling convention.
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfoFrame.h"

// 0x009FDB80
CGraphicInfoFrame::CGraphicInfoFrame()
{
}

// 0x00A016F0
template void std::vector<CGraphicInfoFrame>::resize(unsigned int);
