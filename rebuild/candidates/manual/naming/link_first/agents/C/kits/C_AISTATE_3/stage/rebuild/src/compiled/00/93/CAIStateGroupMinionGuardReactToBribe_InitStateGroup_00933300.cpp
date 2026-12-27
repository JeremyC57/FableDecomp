// CAIStateGroup_MinionGuardReactToBribe::InitStateGroup(const CWorld&, CThingAICreature&) -- no reaction yet: the frame of the last one is the smallest long
// Leaf: ?InitStateGroup@CAIStateGroup_MinionGuardReactToBribe@@UAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00933300, 10 bytes, thiscall; slot 13 of the class table 0x0128B26C. Name and access: Ego_r.pdb and FableWin.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionGuardReactToBribe.h, in place of a stand-in function or class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#include "engine/CAIStateGroup_MinionGuardReactToBribe.h"

void CAIStateGroup_MinionGuardReactToBribe::InitStateGroup(const CWorld&, CThingAICreature&)
{
    FrameLastReactedToReceiveing = 0x80000000;
}
