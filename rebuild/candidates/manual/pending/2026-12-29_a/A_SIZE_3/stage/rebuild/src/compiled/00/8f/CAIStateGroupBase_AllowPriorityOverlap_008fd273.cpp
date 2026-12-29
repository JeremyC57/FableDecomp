// Leaf: ?AllowPriorityOverlap@CAIStateGroupBase@@UAE_NXZ
// Switch route (flatten pilot --switch): the class model is engine/CAIStateGroupBase.h under FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; preamble copied from the landed precedent CAIStateGroupBase_Terminate_008fcf40.cpp.
// Size mode: 0x008FD273 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"

bool CAIStateGroupBase::AllowPriorityOverlap()
{
    return false;
}
