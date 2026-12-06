// CAIStateGroup_OpinionReactionRoot::CheerLargeUpdate() -- turn to face the thing reacted to, say "TEXT_AI_OPINION_ACT_CHEER_LARGE_AT_HERO"
//   (background layer), then play the three ecstatic-gesturing animations (INTO, LOOP, OUTOF) at it, turning to face it again before the
//   second and third; true once the last finished
// Leaf: ?CheerLargeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00983770, 461 bytes: the BEH3 b2 prologue (layer 2), then three PlayAnimation 0x008424F0 /
//   AIAction_PerformActionTargetFaceAndWait 0x0097DCB0 steps; VC7.1 inlines the first by-value CIntelligentPointer<const CThing> conversion and
//   calls the template COMDAT 0x007C2930 for the other two; every early exit shares one `return false` block.
// Identity: Ego_r.pdb + FableWin.pdb ?CheerLargeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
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
bool CAIStateGroup_OpinionReactionRoot::CheerLargeUpdate()
{
    if (!TurnToFace())
        return false;
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_CHEER_LARGE_AT_HERO", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    EAIActionReturn result;
    {
        CCharString anim("ST_OPINION_APPROVAL_ECSTATIC_GESTURING_INTO", -1);
        result = AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false);
    }
    if (result != AI_ACTION_FINISHED)
        return false;
    if (!TurnToFace())
        return false;
    {
        CCharString anim("ST_OPINION_APPROVAL_ECSTATIC_GESTURING_LOOP", -1);
        result = AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false);
    }
    if (result != AI_ACTION_FINISHED)
        return false;
    if (!TurnToFace())
        return false;
    {
        CCharString anim("ST_OPINION_APPROVAL_ECSTATIC_GESTURING_OUTOF", -1);
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
}