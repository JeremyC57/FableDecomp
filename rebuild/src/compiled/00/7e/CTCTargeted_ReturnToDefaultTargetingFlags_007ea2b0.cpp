// CTCTargeted::ReturnToDefaultTargetingFlags() -- the targeting flags of the def, 0 without one
// Leaf: ?ReturnToDefaultTargetingFlags@CTCTargeted@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EA2B0, 22 bytes. Names: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCTARGETED_RETURNTODEFAULTTARGETINGFLAGS
#include "fable_string.h"
#include "engine/CTCTargeted.h"
#include "engine/CTargetingDef.h"

void CTCTargeted::ReturnToDefaultTargetingFlags()
{
    if (!PTargetingDef.IsNull())
        TargetingFlags = PTargetingDef->Type;
    else
        TargetingFlags = 0;
}
