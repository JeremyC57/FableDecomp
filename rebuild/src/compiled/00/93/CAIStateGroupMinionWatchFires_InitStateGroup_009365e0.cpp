// CAIStateGroup_MinionWatchFires::InitStateGroup(const CWorld&, CThingAICreature&) -- register with the creature's idle scheduler as idle type 6.
// Leaf: ?InitStateGroup@CAIStateGroup_MinionWatchFires@@UAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009365E0, length 75 bytes, `ret 8`.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (the inlined GetTC<CTCIdleScheduler> on the creature argument, interface 0xD3 = bit 19 of
//   the bitset dword at +0x38), CTCIdleScheduler::RegisterIdleStateGroup(CAIStateGroupBase*, EIdleStateGroup) @ 0x00801920.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 13 of vftable 0x0128B44C): onto engine/CAIStateGroup_MinionWatchFires.h
//   (FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_VIRTUAL_MODEL declares the public virtual InitStateGroup, slot 13); Ego_r.pdb / FableWin.pdb
//   ?InitStateGroup@CAIStateGroup_MinionWatchFires@@UAEXABVCWorld@@AAVCThingAICreature@@@Z, with engine/CTCIdleScheduler.h and the expanded
//   CThing::GetTC. Second check (NF542-2): the Ego_r twin 0x00959D20 calls LowerBound then RegisterIdleStateGroup (`ret 8`), FableWin 0x02B6D620 the base InitStateGroup, GetTC<CTCIdleScheduler>, RegisterIdleStateGroup; slot 11 (`ret`) of vftable 0x0128B44C is agree_pdb. Was the row-local
//   ?InitStateGroup@CAIStateGroup_MinionWatchFires@@UAEXAAVCAIBrain@@AAVCThing@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CAIStateGroup_MinionWatchFires.h"

void CAIStateGroup_MinionWatchFires::InitStateGroup(const CWorld&, CThingAICreature& creature)
{
    CTCIdleScheduler* scheduler;
    if (creature.GetTC(&scheduler))
        scheduler->RegisterIdleStateGroup(this, (EIdleStateGroup)6);
}
