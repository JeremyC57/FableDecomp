// CTCTrapBase::ManualTrigger() -- sets the trap off by hand, when it is active and its fade does not run.
// Leaf: ?ManualTrigger@CTCTrapBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00788388. Name: Ego_r.pdb and FableWin.pdb. Callee: the protected Trigger 0x00788229, as a jump.
// Layout: TrapOpener +0x38 (its first byte is Active), Active +0x58.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#include "engine/CRGBColour.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrapBase.h"
#pragma optimize("s", on)

void CTCTrapBase::ManualTrigger()
{
    if (!Active)
        return;
    if (TrapOpener.IsActive())
        return;
    Trigger();
}
