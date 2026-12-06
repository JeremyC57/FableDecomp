// CAIStateGroup_OpinionReactionRoot::CowerUpdate() -- turn to face the thing reacted to, say "TEXT_AI_OPINION_ACT_COWER_TO_SELF" (background layer),
//   then play "ST_OPINION_FEAR_IDLE_COWERING" at it again and again for 20 + GFRandom(30) frames; true when that time is up or the action is still
//   in progress, false when it failed
// Leaf: ?CowerUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00983BE0, 332 bytes: the BEH3 b2 prologue (TurnToFace 0x0095EDF0, WaitForTextToLoadThenSpeak 0x0095ED80
//   at layer 2), GetPWorldSeed 0x008FCFD0 with the inline GFRandom (engine/GFRandom.h, GFROR13 0x00497890; constant range 30, no zero test),
//   CWorld::GetFrame 0x0049D870, then a loop around PlayAnimation 0x008424F0 / AIAction_PerformActionTargetFaceAndWait 0x0097DCB0.
// Identity: Ego_r.pdb + FableWin.pdb ?CowerUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, _REACTIONHANDLERS).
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
#define FABLE_RETAIL_CWORLD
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
#include "engine/GFRandom.h"
#include "engine/CWorld.h"
bool CAIStateGroup_OpinionReactionRoot::CowerUpdate()
{
    if (!TurnToFace())
        return false;
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_COWER_TO_SELF", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    long end_frame = GFRandom(30, GetPWorldSeed()) + CWorld::GetFrame() + 20;
    EAIActionReturn result;
    do {
        CCharString anim("ST_OPINION_FEAR_IDLE_COWERING", -1);
        result = AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false);
    } while (result == AI_ACTION_FINISHED && CWorld::GetFrame() < end_frame);
    return result == AI_ACTION_FINISHED || result == AI_ACTION_IN_PROGRESS;
}