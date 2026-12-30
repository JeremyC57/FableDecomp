// Leaf: ?IsTargetable@CTCTargeted@@QBE_NXZ
// public: bool __thiscall CTCTargeted::IsTargetable(void) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EA280.
#define FABLE_RETAIL_CTCTARGETED_PASS22_TARGETABLE
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCTargeted.h"

bool CTCTargeted::IsTargetable() const
{
    if (!TargetingFlags)
        return false;
    return Targetable;
}
