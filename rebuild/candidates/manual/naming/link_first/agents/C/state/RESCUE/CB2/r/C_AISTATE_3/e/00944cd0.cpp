// CAIStateGroup_WorkHammerAnvil::InitStateGroup(const CWorld&, CThingAICreature&) -- no action point taken yet, the next hammer frame is 0
// Leaf: ?InitStateGroup@CAIStateGroup_WorkHammerAnvil@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00944CD0, 14 bytes, thiscall; slot 13 of the class table 0x0128BCF8. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_WorkHammerAnvil.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_OVERRIDES
#include "engine/CAIStateGroup_WorkHammerAnvil.h"

void CAIStateGroup_WorkHammerAnvil::InitStateGroup(const CWorld&, CThingAICreature&)
{
    ActionPointIndex = 0;
    TookActionPoint = false;
    NextFrameHammer = 0;
}
