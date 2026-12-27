// CAIStateGroup_WorkSawingWood::InitStateGroup(const CWorld&, CThingAICreature&) -- no action point taken yet
// Leaf: ?InitStateGroup@CAIStateGroup_WorkSawingWood@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009445B0, 11 bytes, thiscall; slot 13 of the class table 0x0128BCBC. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_WorkSawingWood.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_OVERRIDES
#include "engine/CAIStateGroup_WorkSawingWood.h"

void CAIStateGroup_WorkSawingWood::InitStateGroup(const CWorld&, CThingAICreature&)
{
    ActionPointIndex = 0;
    TookActionPoint = false;
}
