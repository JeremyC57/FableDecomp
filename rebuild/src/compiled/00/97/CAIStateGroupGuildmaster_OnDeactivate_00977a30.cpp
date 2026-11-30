// CAIStateGroup_Guildmaster::OnDeactivate() -- drop the Guildmaster's combat creature mode (0x3B) when the group ends.
// Leaf: ?OnDeactivate@CAIStateGroup_Guildmaster@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00977A30, length 88 bytes, `ret`.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (the inlined GetTC<CTCCreatureModeManager>, interface 0x31), CTCCreatureModeManager::IsModeActive
//   @ 0x0073A8A0 and RemoveMode @ 0x0073ABA0.
// NF559 (2026-11-30, NF554-1 slot-named row, slot 14 of vftable 0x0128D444): onto engine/CAIStateGroup_Guildmaster.h
//   (FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_VIRTUAL_MODEL declares the public virtual OnDeactivate, slot 14) as the landed sibling 0x00977760;
//   Ego_r.pdb / FableWin.pdb ?OnDeactivate@CAIStateGroup_Guildmaster@@UAEXXZ. Second check (NF542-2): the Ego_r twin 0x0099CF60 calls
//   LowerBound, IsModeActive, RemoveMode (`ret`), FableWin's 0x02BFF020 GetCreature, GetTC<CTCCreatureModeManager>, IsModeActive, RemoveMode.
//   Was the row-local public non-virtual ?OnDeactivate@CAIStateGroup_Guildmaster@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_Guildmaster.h"
#include "engine/CAIBrain.h"

void CAIStateGroup_Guildmaster::OnDeactivate()
{
    CTCCreatureModeManager* modes;
    GetCreature().GetTC(&modes);
    if (modes->IsModeActive(0x3b))
        modes->RemoveMode(0x3b);
}
