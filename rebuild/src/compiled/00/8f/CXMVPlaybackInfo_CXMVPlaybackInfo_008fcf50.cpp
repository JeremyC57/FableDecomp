// CAIStateGroupBase::ClearTerminateFlag() -- the group is no longer asked to end
// Leaf: ?ClearTerminateFlag@CAIStateGroupBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FCF50, 5 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#include "engine/CAIStateGroupBase.h"

void CAIStateGroupBase::ClearTerminateFlag()
{
    Terminated = false;
}
