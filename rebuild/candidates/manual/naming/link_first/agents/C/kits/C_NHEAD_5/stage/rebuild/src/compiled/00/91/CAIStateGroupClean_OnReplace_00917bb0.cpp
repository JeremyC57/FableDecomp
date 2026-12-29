// CAIStateGroup_Clean::OnReplace() -- stop kneeling / stop the cleaning action (posting the ST_WASH_FLOOR_OUTOF get-up animation when the creature is free), reset the clean timer to 100 seconds, pick a new idle and destroy the right-hand item
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917BB0, length 432 bytes. Vtable slot (OnReplace).
// Leaf: ?OnReplace@CAIStateGroup_Clean@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "fable_game.h"
#include "engine/CSoundPair.h"
#include "engine/CAIStateGroup_Clean.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"

void CAIStateGroup_Clean::OnReplace()
{
    if (KneelingIntoCleaning) {
        PBrain->GetCreature().FinishCurrentAction();
        KneelingIntoCleaning = false;
    } else if (Cleaning) {
        if (PBrain->GetCreature().IsPerformingAnyAction() && PBrain->GetCreature().PeekPCurrentAction()->GetActionID() == CleanActionID)
            PBrain->GetCreature().FinishCurrentAction();
        Cleaning = false;
        CBrainOutput output;
        CCreatureAction_PlayAnimation action(PBrain->GetCreature(), "ST_WASH_FLOOR_OUTOF", CSoundPair(), false, true, false, 0, 0);
        if (GetCreature().IsFreeToPerformAction(action)) {
            output.SetAsPerformAction(action);
            PBrain->SetOutput(output);
        }
    }
    CleanActionID = -1;
    long fps = CMainGameComponent::GetConstantFPS();
    FrameToClean = CWorld::GetFrame() + fps * 100;
    CTCIdleScheduler* scheduler;
    if (GetCreature().GetTC(&scheduler))
        scheduler->ChooseNewIdle();
    DestroyItem("CARRY_SLOT_RIGHT_HAND");
}
