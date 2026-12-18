// Leaf: ?FrameUnlock@CSalOutputNull@@UAEXPAX@Z
// Retail 0x00C5EEB0. Silent output slot 8 records one frame even though the data pointer is unused.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

void CSalOutputNull::FrameUnlock(void*)
{
    ++m_frameCount;
}
