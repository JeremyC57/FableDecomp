// CAIStateGroup_OpinionReactionRoot::RespectfulGreetUpdate() -- turn to face the thing reacted to, say "TEXT_AI_OPINION_ACT_GREET_OR_REGREET_AT_HERO_RESPECT",
//   mark it greeted (first time only), then play "ST_OPINION_NEUTRAL_REACTION_HAND_UP_GREET" at it; true once the animation action finished
// Leaf: ?RespectfulGreetUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009845D0, 236 bytes: the 218-byte <Act>Update shape (BEH3 b2: TurnToFace 0x0095EDF0, WaitForTextToLoadThenSpeak
//   0x0095ED80 at layer 1, `!= 2` in bl across ~CCharString, then the PlayAnimation action through AIAction_PerformActionTargetFaceAndWait 0x0097DCB0
//   (.., false) and `== 2`) with GreetedThingReactingToBefore 0x0095F7D0 / SetGreetedThingReactingTo 0x0095F830 between the two steps.
// Identity: Ego_r.pdb + FableWin.pdb ?RespectfulGreetUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in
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
bool CAIStateGroup_OpinionReactionRoot::RespectfulGreetUpdate()
{
    if (!TurnToFace())
        return false;
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_GREET_OR_REGREET_AT_HERO_RESPECT", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    if (!GreetedThingReactingToBefore())
        SetGreetedThingReactingTo();
    {
        CCharString anim("ST_OPINION_NEUTRAL_REACTION_HAND_UP_GREET", -1);
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
}