// Leaf: ?UseLineOfSight@CAIStateGroup_BanditGossip@@MAE_NXZ
// Size mode: 0x008FD40A is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_BanditGossip.h"
bool CAIStateGroup_BanditGossip::UseLineOfSight()
{
    return false;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_BanditGossip_UseLineOfSight -> CAIStateGroup_BanditGossip::UseLineOfSight, the RTTI-placed PDB member; class model: engine/CAIStateGroup_BanditGossip.h under FABLE_RETAIL_CAISTATEGROUP_GOSSIP (preamble of CAIStateGroupMinionGossip_IsTimingCritical_008fd3dc.cpp).
