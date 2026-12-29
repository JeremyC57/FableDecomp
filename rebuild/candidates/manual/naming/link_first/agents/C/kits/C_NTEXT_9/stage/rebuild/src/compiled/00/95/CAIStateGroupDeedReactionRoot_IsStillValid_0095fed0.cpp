// CAIStateGroup_DeedReactionRoot::IsStillValid() const -- the reaction stays valid while its reactee is alive (and, for hero-only reactions, still the hero) unless the creature has a pending deed of another type that the reactee ranks above the one being reacted to
// Leaf: ?IsStillValid@CAIStateGroup_DeedReactionRoot@@UBE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095FED0; SW2 sweep (advisor/0095fed0/probe/a2.cpp).
// Layout: engine/CAIStateGroup_DeedReactionRoot.h (ThingReactingTo CIntelligentPointer<CThing> +0x14, CurrentDeedType +0x1c,
//   DeedIsVirtual +0x24) over engine/CAIStateGroupBase.h (PBrain +4).
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_ISEMPTY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_HEADPENDINGDEED
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDREACTIONS
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DEEDREACTIONS
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_PEEKSOURCE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/EOpinionDeedType.h"
#include "engine/ECreatureType.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/COpinionDeed.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "stlport/fable_map.h"
#include "engine/COpinionDeedReaction.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CTCOpinionSource.h"
#include "engine/CTCWife.h"
#include "engine/CTCTalk.h"
#include "engine/CAIStateGroup_DeedReactionRoot.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_DeedReactionRoot::IsStillValid() const
{
    const CThing* source = PeekWorld().PeekOpinionReactionManager().PeekThingOpinionSource();
    const CThing* thing = ThingReactingTo.Get();
    if (thing && !thing->IsDead() && (!DeedIsVirtual || source == ThingReactingTo.Get() || source == 0)) {
        const CTCHeroOpinionDeedLog* log;
        if (ThingReactingTo.Get()->PeekTC(TCI_HERO_OPINION_DEED_LOG, &log)) {
            CTCCreatureOpinionOfHero* opinion;
            GetCreature().GetTC(TCI_CREATURE_OPINION_OF_HERO, &opinion);
            const COpinionDeed* deed = opinion->GetHeadPendingDeed();
            if (deed && deed->DeedType != CurrentDeedType &&
                log->PeekPDeedEffectsDef(deed->DeedType)->ReactionPriority < log->PeekPDeedEffectsDef(CurrentDeedType)->ReactionPriority)
                return false;
        }
        return true;
    }
    return false;
}
