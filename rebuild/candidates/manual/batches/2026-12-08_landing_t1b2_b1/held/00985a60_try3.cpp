// 0x00985A60 CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate (752 B)
// Identity: Ego_r.pdb ?MarriageCommentUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (declared in the shared header).
// Callees: CTCVillageMember::GetPVillage 0x007EE540, CTCHeroStats::GetWivesInMarriageState 0x0057AE53,
//   CTCHeroStats::PeekMarriageInfo 0x0057AC89, std::_List_base<const CThingAICreature*> dtor 0x00685BC0,
//   TurnToFace 0x0095EDF0, WaitForTextToLoadThenSpeak 0x0095ED80, CCreatureAction_PlayAnimation ctor 0x008424F0,
//   AIAction_PerformActionTargetFaceAndWait 0x0097DCB0, AIAction_DoNothing 0x0097E200, CTCTalk::IsTalking 0x006E28A0.
// Model: MarriageCommentIsRunnable 0x00986510 (wife scan), PointLaughUpdate 0x00984490 (animation tail).
// Shape: jump table over EMarriageState 1..5 (Ego_r LF_ENUM EMarriageState), cases in retail layout order.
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
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_WIVES
#define FABLE_RETAIL_CHEROMARRIAGEINFO_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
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
#include "engine/CTCTalk.h"
#include "engine/CTCVillageMember.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCHeroStats.h"

enum EMarriageState {   // Ego_r.pdb LF_ENUM EMarriageState (int)
    MARRIAGE_NONE = 0, MARRIAGE_JUST_MARRIED = 1, MARRIAGE_BAD = 2, MARRIAGE_GOOD = 3,
    MARRIAGE_HAD_CHILDREN = 4, MARRIAGE_DIVORCED = 5, MARRIAGE_WIFE_DIED = 6, MARRIAGE_WIFE_MURDERED_BY_HUSBAND = 7
};

bool CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate()
{
    EMarriageState state = MARRIAGE_NONE;
    const CTCVillageMember* member;
    if (GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &member)) {
        CTCVillage* village = member->GetPVillage();
        if (village) {
            const CTCHeroStats* stats;
            if (ThingReactingTo->PeekTC(TCI_HERO_STATS, &stats)) {
                std::list<const CThingAICreature*> wives;
                stats->GetWivesInMarriageState(wives, MARRIAGE_NONE);
                std::list<const CThingAICreature*>::iterator end = wives.end();
                for (std::list<const CThingAICreature*>::iterator it = wives.begin(); it != end; ++it) {
                    const CTCVillageMember* wife_member;
                    if (*it && !(*it)->IsDead() && (*it)->PeekTC(TCI_VILLAGE_MEMBER, &wife_member)
                        && wife_member->GetPVillage() == village) {
                        CHeroMarriageInfo info;
                        if (stats->PeekMarriageInfo((*it)->GetUniqueID(), info))
                            state = info.State;
                    }
                }
            }
        }
    }
    if (state == MARRIAGE_NONE || !TurnToFace())
        return false;
    CCharString text("TEXT_AI_OPINION_ACT_MARRIAGE_", -1);
    switch (state) {
    case MARRIAGE_JUST_MARRIED: text += "JUSTMARRIED"; break;
    case MARRIAGE_GOOD: text += "GOOD"; break;
    case MARRIAGE_BAD: text += "BAD"; break;
    case MARRIAGE_HAD_CHILDREN: text += "HADCHILDREN"; break;
    case MARRIAGE_DIVORCED: text += "DIVORCED"; break;
    }
    text += "_ABOUT_HERO";
    if (WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED)
        return false;
    EAIActionReturn result;
    {
        CCharString anim("ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND", -1);
        result = AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
            ThingReactingTo, false);
    }
    bool done = false;
    if (result == AI_ACTION_FINISHED) {
        for (;;) {
            EAIActionReturn wait = AIAction_DoNothing();
            if (wait != AI_ACTION_IN_PROGRESS) {
                if (wait == AI_ACTION_FINISHED)
                    done = true;
                break;
            }
            if (!PTCTalk->IsTalking()) {
                done = true;
                break;
            }
        }
    }
    return done;
}
