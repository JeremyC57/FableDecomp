// Leaf: ?FrameEnd@CResourceList@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_FRAME_END_PASS33
#include "engine/CResourceList.h"

void CResourceList::FrameEnd()
{
    ++CurrentFrame;
    UnloadedThisFrame = 0;
}
