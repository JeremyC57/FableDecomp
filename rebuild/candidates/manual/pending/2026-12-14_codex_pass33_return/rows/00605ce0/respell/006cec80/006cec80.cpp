// Leaf: ?IsMarriedToThePlayer@CTCWife@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCWife.h"
#include "engine/CWorld.h"

bool CTCWife::IsMarriedToThePlayer() const
{
    if (FrameGotMarriedToThePlayer <= CWorld::GetFrame())
        return true;
    return false;
}
