// Leaf: ?IsHeroTrespassingPerceived@CAIStateGroup_GoToBed@@IBE_NXZ
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_SENSED_PASS23
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_GoToBed.h"

bool CAIStateGroup_GoToBed::IsHeroTrespassingPerceived() const
{
    const CThingPlayerCreature* player=GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    const CTCTrespassable* tc_trespassable;
    const CTCPerceiveThing* tc_perceive;
    const CTCVolumeContainmentTracker* tc_tracker;
    if (IS_THING_ALIVE(player) && player->PeekTC(&tc_tracker) &&
        IS_THING_ALIVE(GetCreature().GetHomeBuilding()) && GetCreature().GetHomeBuilding()->PeekTC(&tc_trespassable) &&
        tc_trespassable->GetTrespassable() &&
        tc_tracker->GetPThingInside()==GetCreature().GetHomeBuilding() &&
        GetCreature().PeekTC(&tc_perceive) && tc_perceive->IsThingHeard())
        return true;
    if (IS_THING_ALIVE(player) && player->PeekTC(&tc_tracker) &&
        IS_THING_ALIVE(GetCreature().GetWorkBuilding()) && GetCreature().GetWorkBuilding()->PeekTC(&tc_trespassable) &&
        tc_trespassable->GetTrespassable() &&
        tc_tracker->GetPThingInside()==GetCreature().GetWorkBuilding() &&
        GetCreature().PeekTC(&tc_perceive) && tc_perceive->IsThingHeard())
        return true;
    return false;
}
