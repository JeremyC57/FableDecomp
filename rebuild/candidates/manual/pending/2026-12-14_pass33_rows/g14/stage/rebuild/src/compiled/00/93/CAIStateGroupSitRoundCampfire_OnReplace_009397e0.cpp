#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
// Leaf: ?OnReplace@CAIStateGroup_SitRoundCampfire@@UAEXXZ
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#include "fable_game.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/GFROR13.h"
namespace {
CCharString SIT_ON_FLOOR_ANIM_NAME("ST_SIT_ON_FLOOR");
CCharString GET_UP_FROM_FLOOR_ANIM_NAME("ST_STAND_UP_FROM_FLOOR");
const long MIN_TIME_TO_SIT = CMainGameComponent::GetConstantFPS() * 20;
const long RANGE_TIME_TO_SIT = CMainGameComponent::GetConstantFPS() * 120;
const long MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS = CMainGameComponent::GetConstantFPS() * 10;
const long RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS = CMainGameComponent::GetConstantFPS() * 50;
}
// Retail-asm: GFROR13 at 0x00497890 applies GF_ROR13 to its argument home; the state calls that function at 0x009398D4.
#include "engine/GFROR13Inline.h"                      // the inline GFROR13 definition (shared with its owner row 0x00497890)

#include "engine/GFRandom.h"

void CAIStateGroup_SitRoundCampfire::OnReplace()
{
    CTCCreatureModeManager* ptc_mode_manager;
    if (GotSeatPos && IS_THING_ALIVE(PCampfire)) {
        CTCSingleUserActionPoints* ptc_action_points;
        if (!PCampfire->GetTC(&ptc_action_points)) {
            FABLE_RETAIL_ASSERT(false);
        }
        ptc_action_points->SetActionPointAsFree(SeatPosIndex);
    }
    if (!GetCreature().GetTC(&ptc_mode_manager)) {
        FABLE_RETAIL_ASSERT(false);
    }
    if (Sitting || ptc_mode_manager->GetCurrentMode().GetType() == NCreatureMode::MODE_SIT_FLOOR) {
        FrameToNextSitOnSeat = PeekWorld().GetFrame() + MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS
            + GFRandom(RANGE_TIME_TO_LEAVE_BETWEEN_SITTINGS, GetPWorldSeed());
        CBrainOutput output;
        const CCreatureActionBase& action = CCreatureAction_GetUpFromSitting(
            GetCreature(), GET_UP_FROM_FLOOR_ANIM_NAME, 0, false);
        if (GetCreature().IsFreeToPerformAction(action)) {
            output.SetAsPerformAction(action);
            PBrain->SetOutput(output);
        }
        ptc_mode_manager->RemoveMode(NCreatureMode::MODE_SIT_FLOOR);
        Sitting = false;
    }
    CTCIdleScheduler* scheduler;
    if (GetCreature().GetTC(&scheduler))
        scheduler->ChooseNewIdle();
}
