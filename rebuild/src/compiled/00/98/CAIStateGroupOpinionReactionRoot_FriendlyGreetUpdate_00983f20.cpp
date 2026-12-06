// CAIStateGroup_OpinionReactionRoot::FriendlyGreetUpdate() -- turn to face the thing reacted to, say "TEXT_AI_OPINION_ACT_GREET_OR_REGREET_AT_HERO_FRIENDLY",
//   mark it greeted (first time only), then wave at it from afar (farther than 3.5) or greet it arms wide; true once the animation action finished
// Leaf: ?FriendlyGreetUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00983F20, 395 bytes: the RespectfulGreetUpdate shape (0x009845D0) whose animation depends on the distance
//   (ThingReactingTo->GetPos() - creature GetPos 0x004C73D0).GetMagnitude() > 3.5f (0x012998A0): "ST_OPINION_APPROVAL_WAVING_AT_DISTANCE", else
//   "ST_OPINION_APPROVAL_REACTION_ARMS_WIDE_GREET"; VC7.1 merges the two returns' PlayAnimation / AIAction_PerformActionTargetFaceAndWait 0x0097DCB0 tail.
// Identity: Ego_r.pdb + FableWin.pdb ?FriendlyGreetUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in
//   the Behaviours table initializer (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, _REACTIONHANDLERS, add-only opt-in _GREETEDTHING, agent BEH4).
// BEST AFTER runs/tfw (0x0097DCB0 respell): the call binds the PDB spelling that run makes the owner define.
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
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
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROIMITATION
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_REACTIONHANDLERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_GREETEDTHING
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::FriendlyGreetUpdate()
{
    if (!TurnToFace())
        return false;
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_GREET_OR_REGREET_AT_HERO_FRIENDLY", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    if (!GreetedThingReactingToBefore())
        SetGreetedThingReactingTo();
    if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() > 3.5f) {
        CCharString anim("ST_OPINION_APPROVAL_WAVING_AT_DISTANCE", -1);
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false) == AI_ACTION_FINISHED;
    } else {
        CCharString anim("ST_OPINION_APPROVAL_REACTION_ARMS_WIDE_GREET", -1);
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
}