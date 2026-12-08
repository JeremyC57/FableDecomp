// CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate() -- comment on the hero's marriage: find the marriage state of the hero's
// living wife from this creature's village, turn to face the hero, speak TEXT_AI_OPINION_ACT_MARRIAGE_<state>_ABOUT_HERO, then point
// and call (ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND) and wait while talking
// Leaf: ?MarriageCommentUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00985A60, 752 bytes (with the 5-entry switch table at 0x00985D3C), thiscall, `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?MarriageCommentUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ; engine/CAIStateGroup_OpinionReactionRoot.h.
// Form: the landed sibling 0x00986510 MarriageCommentIsRunnable (the same wives loop, states in source order 1,3,2,4,5) and
//   0x00986830 BackAwayUpdate (speak, PlayAnimation with CSoundPair(), PerformActionTargetFaceAndWait).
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
#define FABLE_RETAIL_CTHING_HASTC_MATERIALISED
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_WIVES
#define FABLE_RETAIL_CHEROMARRIAGEINFO_CTOR
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_CTCTALK
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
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
#include "engine/CTCVillageMember.h"
#include "engine/CTCHeroStats.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCTalk.h"

bool CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate()
{
    EMarriageState state = (EMarriageState)0;
    const CTCVillageMember* member;
    if (GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &member)) {
        CTCVillage* village = member->GetPVillage();
        const CTCHeroStats* stats;
        if (village && ThingReactingTo->PeekTC(TCI_HERO_STATS, &stats)) {
            std::list<const CThingAICreature*> wives;
            stats->GetWivesInMarriageState(wives, (EMarriageState)0);
            std::list<const CThingAICreature*>::iterator end = wives.end();
            for (std::list<const CThingAICreature*>::iterator it = wives.begin(); it != end; ++it) {
                const CTCVillageMember* wife_member;
                if (*it && !(*it)->IsDead() && (*it)->PeekTC(TCI_VILLAGE_MEMBER, &wife_member) && wife_member->GetPVillage() == village) {
                    CHeroMarriageInfo info;
                    if (stats->PeekMarriageInfo((*it)->GetUniqueID(), info))
                        state = info.State;
                }
            }
        }
    }
    if (state == 0 || !TurnToFace())
        return false;
    CCharString text("TEXT_AI_OPINION_ACT_MARRIAGE_", -1);
    switch (state) {
    case 1: text += "JUSTMARRIED"; break;
    case 3: text += "GOOD"; break;
    case 2: text += "BAD"; break;
    case 4: text += "HADCHILDREN"; break;
    case 5: text += "DIVORCED"; break;
    }
    text += "_ABOUT_HERO";
    if (WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED)
        return false;
    if (AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), "ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND",
            CSoundPair(), false, true, false, 0, 0), ThingReactingTo, false) != AI_ACTION_FINISHED)
        return false;
    EAIActionReturn result;
    do {
        result = AIAction_DoNothing();
    } while (result == AI_ACTION_IN_PROGRESS && PTCTalk->IsTalking());
    return result == AI_ACTION_IN_PROGRESS || result == AI_ACTION_FINISHED;
}
