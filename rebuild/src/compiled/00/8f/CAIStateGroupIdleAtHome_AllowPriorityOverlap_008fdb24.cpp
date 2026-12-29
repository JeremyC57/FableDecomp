// Leaf: ?AllowPriorityOverlap@CAIStateGroup_IdleAtHome@@UAE_NXZ
// Size mode: 0x008FDB24 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_IDLEATHOME_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_IdleAtHome.h"
bool CAIStateGroup_IdleAtHome::AllowPriorityOverlap()
{
    return true;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_IdleAtHome_AllowPriorityOverlap -> CAIStateGroup_IdleAtHome::AllowPriorityOverlap, the RTTI-placed PDB member; class model: engine/CAIStateGroup_IdleAtHome.h under FABLE_RETAIL_CAISTATEGROUP_IDLEATHOME_VIRTUAL_MODEL (preamble of CAIStateGroupIdleAtHome_InitStateGroup_00917300.cpp).
