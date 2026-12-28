#include "fable_compiler.h"
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#include "engine/CGraphicFrame.h"
void (CGraphicFrameData::*volatile_free_ref)() = &CGraphicFrameData::Release;
