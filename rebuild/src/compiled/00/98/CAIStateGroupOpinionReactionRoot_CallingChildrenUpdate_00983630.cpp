// CAIStateGroup_OpinionReactionRoot::CallingChildrenUpdate() -- turn to face the thing reacted to, say "TEXT_AI_OPINION_ACT_CALLING_CHILDREN_OVER_IN_FEAR_ABOUT_HERO", then play "ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND" at it;
//   true once the animation action finished
// Leaf: ?CallingChildrenUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00983630, 218 bytes: the OfferGift*Update prologue (TurnToFace 0x0095EDF0, the text through
//   WaitForTextToLoadThenSpeak 0x0095ED80 at layer 1 (DIALOGUE_LAYER_MIDGROUND), `!= 2` in bl across the CCharString dtor), then in the same stack slot the
//   animation name (CCharString ctor 0x0099EBF0), the by-value CIntelligentPointer<const CThing> from ThingReactingTo (base ctor
//   0x00A01B10, vtable 0x01237F1C, GetPItem 0x00A01B50, SetPItem 0x00A01B90), CCreatureAction_PlayAnimation 0x008424F0 (creature,
//   name, CSoundPair(), false, true, false, 0, 0), CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait 0x0097DCB0 (.., false),
//   ~CCreatureActionBase 0x00693EF0, ~CCharString 0x0099EAE0, `== 2`. Both strings sit in sibling block scopes (one shared slot).
// Identity: Ego_r.pdb + FableWin.pdb ?CallingChildrenUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, add-only opt-in _REACTIONHANDLERS, agent BEH3).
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
bool CAIStateGroup_OpinionReactionRoot::CallingChildrenUpdate()
{
    if (!TurnToFace())
        return false;
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_CALLING_CHILDREN_OVER_IN_FEAR_ABOUT_HERO", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    {
        CCharString anim("ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND", -1);
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
}