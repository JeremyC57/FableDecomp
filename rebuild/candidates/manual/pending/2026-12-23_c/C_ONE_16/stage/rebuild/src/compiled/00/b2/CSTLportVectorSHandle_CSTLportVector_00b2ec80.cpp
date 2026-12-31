// std::vector<CGraphicFrame>::vector(size_type) -- count empty frames
// Leaf: ??0?$vector@VCGraphicFrame@@V?$allocator@VCGraphicFrame@@@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2EC80, 117 bytes.
// Name: Ego_r.pdb. The frames are copies of an empty one (CGraphicFrame(const CGraphicFrame&) is a pointer copy with a reference).
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
template std::vector<CGraphicFrame>::vector(size_t);
