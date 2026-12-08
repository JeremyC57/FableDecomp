// CAIStateGroup_OpinionReactionRoot::BackAwayUpdate() -- the back-away (fear) reaction: done once the thing reacted to is 5.0f
// away; otherwise face it and say the backing-away line, then edge backwards to a nearby position directed away from it (a combat
// animation targeted at it when it is a creature), or, with no such position, play the shrinking-away animation facing it
// Leaf: ?BackAwayUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986830, 733 bytes, thiscall, plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?BackAwayUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool); the shared header
//   declares it at 0x00986830 (the Behaviours table entry of BackAwayIsRunnable 0x009831F0).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0, TurnToFace 0x0095EDF0,
//   WaitForTextToLoadThenSpeak 0x0095ED80, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (the inline GetTC),
//   CTCCreatureNavigation::GetNearbyDirectedPosition 0x006CB780, CCreatureAction_PlayCombatAnimation ctors 0x008B7F80 / 0x008B7FF0,
//   ~CCombatActionBase 0x0062E900, AIAction_PerformActionAndWait 0x0097DB70, CIntelligentPointer<const CThing> converting copy
//   0x007C2930, CCreatureAction_PlayAnimation ctor 0x008424F0, ~CCreatureActionBase 0x00693EF0,
//   AIAction_PerformActionTargetFaceAndWait 0x0097DCB0, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0.
// Literals: "TEXT_AI_OPINION_ACT_BACKING_AWAY_IN_FEAR_TO_HERO" 0x01299FF4, "ST_OPINION_FEAR_WALK_EDGING_BACKWARDS" 0x01299FCC,
//   "ST_OPINION_FEAR_REACTION_SHRINKING_AWAY" 0x0128F1D4; 5.0f 0x01299878, 1.0f / 10/360 immediates.
// Form: the landed siblings BackAwayIsRunnable 0x009831F0 (the distance test), AngryPointUpdate 0x00983110 (speech + target-face
//   animation) and FleeUpdate 0x00984F60 (GetTC navigation, GetNearbyDirectedPosition).
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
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
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NEARBYDIRECTED
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
class CTCBase;
template<> CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >::iterator
CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >::LowerBound(const ETCInterfaceType& key);   // 0x0040F020
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

bool CAIStateGroup_OpinionReactionRoot::BackAwayUpdate()
{
    if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() < 5.0f) {
        if (!TurnToFace())
            return false;
        bool in_progress;
        {
            CCharString text("TEXT_AI_OPINION_ACT_BACKING_AWAY_IN_FEAR_TO_HERO", -1);
            in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND) != AI_ACTION_FINISHED;
        }
        if (in_progress)
            return false;
        const CTCCreatureNavigation* ptc_nav;
        GetCreature().GetTC(&ptc_nav);
        C3DVector direction = GetCreature().GetPos() - ThingReactingTo->GetPos();
        direction.Normalise();
        C3DVector ret_pos;
        if (ptc_nav->GetNearbyDirectedPosition(GetCreature().GetPos(), 1.0f, direction, (float)(10.0 / 360.0), ret_pos)) {
            if (ThingReactingTo->GetTypeFlags() & 8) {
                CThingCreatureBase& target = *static_cast<CThingCreatureBase*>(ThingReactingTo.Get());
                return AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), target,
                    "ST_OPINION_FEAR_WALK_EDGING_BACKWARDS", true), false) == AI_ACTION_FINISHED;
            }
            return AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ST_OPINION_FEAR_WALK_EDGING_BACKWARDS", true),
                false) == AI_ACTION_FINISHED;
        }
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), "ST_OPINION_FEAR_REACTION_SHRINKING_AWAY",
            CSoundPair(), false, true, false, 0, 0), ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
    return true;
}
