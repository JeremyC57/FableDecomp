//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00605ce0/respell/006cec80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
