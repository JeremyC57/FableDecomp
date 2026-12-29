// Leaf: ?UseLineOfSight@CAIStateGroup_MinionGossip@@MAE_NXZ
// Size mode: 0x008FD3D9 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_MinionGossip.h"
bool CAIStateGroup_MinionGossip::UseLineOfSight()
{
    return true;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_MinionGossip_UseLineOfSight -> CAIStateGroup_MinionGossip::UseLineOfSight, the RTTI-placed PDB member; class model: engine/CAIStateGroup_MinionGossip.h under FABLE_RETAIL_CAISTATEGROUP_GOSSIP (preamble of CAIStateGroupMinionGossip_IsTimingCritical_008fd3dc.cpp).
