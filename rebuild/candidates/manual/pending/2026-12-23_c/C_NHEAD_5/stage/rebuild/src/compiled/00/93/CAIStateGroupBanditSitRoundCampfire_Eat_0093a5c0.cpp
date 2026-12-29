// CAIStateGroup_BanditSitRoundCampfire::Eat() -- cook a chicken by the campfire for a random 10..20 seconds, then (if that ran to the end) eat it for 5..10 seconds; destroy the carried item
// Leaf: ?Eat@CAIStateGroup_BanditSitRoundCampfire@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093A5C0, 466 bytes.
// Callees: CThingCreatureBase::SheatheAllWeapons 0x006647F0, CAIStateGroupBase::GetPWorldSeed 0x008FCFD0, GFFloatRandom 0x004978A0, CCharString 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, the time form of the CCreatureAction_PlayIntoLoopOutOfAnimation constructor 0x008427E0, ~CCreatureActionBase 0x00693EF0
//   (the derived destructor is the compiler's), AIAction_PerformActionAndWait 0x0097DB70, CAIStateGroupBase::DestroyItem 0x008FD1B0.
// Names: Ego_r.pdb and FableWin.pdb. Shape: as Drink 0x0093A8C0; the second stage stands under `if (result == AI_ACTION_FINISHED)`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_BEDSLEEP
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYINTOLOOPOUTOFANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_EATDRINK
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFFloatRandom.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"
#include "engine/CAIStateGroup_BanditSitRoundCampfire.h"

bool CAIStateGroup_BanditSitRoundCampfire::Eat()
{
    GetCreature().SheatheAllWeapons();
    float duration = GFFloatRandom(10.0f, GetPWorldSeed()) + 10.0f;
    EAIActionReturn result;
    {
        CCharString outAnim("ST_CHICKEN_COOKING_OUTOF");
        CCharString loopAnim("ST_CHICKEN_COOKING_LOOP");
        CCharString intoAnim("ST_CHICKEN_COOKING_INTO");
        CThingCreatureBase& creature = GetCreature();
        result = AIAction_PerformActionAndWait(
            CCreatureAction_PlayIntoLoopOutOfAnimation(creature, intoAnim, loopAnim, outAnim, duration,
                                                        false, 0, 0), false);
    }
    if (result == AI_ACTION_FINISHED) {
        float eatDuration = GFFloatRandom(5.0f, GetPWorldSeed()) + 5.0f;
        CCharString outAnim("ST_CHICKEN_EATING_OUTOF");
        CCharString loopAnim("ST_CHICKEN_EATING_LOOP");
        CCharString intoAnim("ST_CHICKEN_EATING_INTO");
        CThingCreatureBase& creature = GetCreature();
        result = AIAction_PerformActionAndWait(
            CCreatureAction_PlayIntoLoopOutOfAnimation(creature, intoAnim, loopAnim, outAnim, eatDuration,
                                                        false, 0, 0), false);
    }
    DestroyItem("CARRY_SLOT_RIGHT_HAND");
    return result == AI_ACTION_FINISHED;
}
